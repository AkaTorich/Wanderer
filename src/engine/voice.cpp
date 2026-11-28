#include "voice.h"

#include "calibration.h"
#include "../vital/futils.h"

namespace wanderer
{
    namespace
    {
        // modulation bus places, in the order of the panel switches and of the PGM menu lists
        enum { kSourceTriangle, kSourceSquare, kSourceSampleHold, kSourceOsc3, kSourceMod2, kSourceProgrammed };
        enum { kProgrammedNoise, kProgrammedFilterEnv, kProgrammedAmpEnv, kProgrammedSmoothed,
               kProgrammedOsc1, kProgrammedOsc2 };
        enum { kShapeFilterEnv, kShapeVelocity, kShapePressure, kShapeProgrammed };
        enum { kToPitch, kToOsc2, kToOsc3, kToFilter, kToWave, kToProgrammed,
               kToLfoRate = kToProgrammed, kToResonance, kToSpacing, kToPan,
               kToLevel1, kToLevel2, kToLevel3, kToNoiseLevel, kNumDestinations };

        constexpr float kA4 = 69.0f;
        constexpr float kFixedOsc3Note = 60.0f;     // osc 3 with 3 KB CONT off sits here before its own knobs
        constexpr float kDuckSeconds = 0.004f;      // a filter switch is made at the bottom of a dip this long each way

        inline float clampTo (float v, float low, float high) { return v < low ? low : (v > high ? high : v); }

        // Keeps the output under the host's full scale whatever the panel is set to: untouched up to the knee,
        // then held ever harder (calibration.h says where the instrument's own limit lies)
        inline float clamped (float x)
        {
            const float size = std::abs (x);
            if (size <= cal::kOutputCeilingKnee)
                return x;
            const float room = cal::kOutputCeiling - cal::kOutputCeilingKnee;
            const float over = (size - cal::kOutputCeilingKnee) / room;
            const float held = cal::kOutputCeilingKnee + room * over / (1.0f + over);
            return x < 0.0f ? -held : held;
        }
    }

    void Voice::prepare (float sampleRate)
    {
        sampleRate_ = sampleRate;
        smoothing_ = onePoleCoefficient (0.002f, sampleRate);
        levelSmoothing_ = onePoleCoefficient (0.004f, sampleRate);
        duckStep_ = 1.0f / (kDuckSeconds * sampleRate);
        oscillatorCoupling_ = cornerCoefficient (cal::kOscillatorCouplingHz, sampleRate);
        noise_.prepare (sampleRate);
        filter_.prepare (sampleRate);
        reset();
    }

    void Voice::reset()
    {
        // the three oscillators start apart, as free-running analog ones are found
        oscillators_[0].reset (0.0f);
        oscillators_[1].reset (0.37f);
        oscillators_[2].reset (0.71f);
        noise_.seed (0x2545f491u);
        lfo_.reset();
        filter_.reset();
        outputs_[0] = outputs_[1] = outputs_[2] = 0.0f;
        oscillatorLow_[0] = oscillatorLow_[1] = oscillatorLow_[2] = 0.0f;
        duck_ = 1.0f;
        ducking_ = false;
        externalDrive_ = 0.0f;
        started_ = false;
    }

    void Voice::skip (float lfoHz, int numSamples)
    {
        lfo_.skip (lfoHz / sampleRate_ * (float) numSamples);
        externalDrive_ = 0.0f;
    }

    void Voice::process (const VoiceTargets& t, const vital::poly_float* envelopes, const float* external,
                         vital::poly_float* out, int numSamples)
    {
        using vital::poly_float;

        // knobs: aim the smoothed values
        for (int i = 0; i < 3; ++i)
        {
            pitch_[i].target = t.oscSemitones[i];
            wave_[i].target = t.wave[i];
        }
        for (int i = 0; i < 5; ++i)
            level_[i].target = t.level[i];
        externalGain_.target = t.externalGain;
        cutoff_.target = t.cutoffNote;
        spacing_.target = t.spacingSemitones;
        resonance_.target = t.resonance;
        keyTrack_.target = t.keyTrack;
        envelopeAmount_.target = t.envelopeSemitones;
        volume_.target = t.volume;
        busAmount_[0].target = t.busAmount[0];
        busAmount_[1].target = t.busAmount[1];
        fm_.target = t.fm ? cal::kFmDepth : 0.0f;

        if (! started_)
        {
            for (int i = 0; i < 3; ++i) { pitch_[i].snap (pitch_[i].target); wave_[i].snap (wave_[i].target); }
            for (int i = 0; i < 5; ++i) level_[i].snap (level_[i].target);
            externalGain_.snap (externalGain_.target);
            cutoff_.snap (cutoff_.target);
            spacing_.snap (spacing_.target);
            resonance_.snap (resonance_.target);
            keyTrack_.snap (keyTrack_.target);
            envelopeAmount_.snap (envelopeAmount_.target);
            volume_.snap (volume_.target);
            volumeRound_ = volume_.target;
            busAmount_[0].snap (busAmount_[0].target);
            busAmount_[1].snap (busAmount_[1].target);
            fm_.snap (fm_.target);
            note_ = t.keyNote;
            highLow_ = t.highLow;
            polesA_ = t.polesA;
            polesB_ = t.polesB;
            started_ = true;
        }

        if (t.highLow != highLow_ || t.polesA != polesA_ || t.polesB != polesB_)
            ducking_ = true;

        // glide: semitones a sample at its steady rate (0: the key is taken at once)
        const double glideStep = t.glideSecondsPerOctave > 0.0f
                                     ? 12.0 / ((double) t.glideSecondsPerOctave * (double) sampleRate_) : 0.0;
        const float inverseRate = 1.0f / sampleRate_;
        const float maxCutoff = std::min (cal::kMaxCutoffHz, 0.42f * sampleRate_) * inverseRate;
        const float minCutoff = cal::kMinCutoffHz * inverseRate;
        const float maxOscillator = 20000.0f * inverseRate;
        const float lfoBase = t.lfoHz * inverseRate;
        float externalPeak = 0.0f;

        for (int i = 0; i < numSamples; ++i)
        {
            const float filterEnvelope = envelopes[i][0];
            const float volumeEnvelope = envelopes[i][1];

            const float noise = noise_.next();
            lfo_.process (lfoIncrement_ > 0.0f ? lfoIncrement_ : lfoBase, noise);

            if (glideStep > 0.0)
                note_ -= towards (note_ - (double) t.keyNote, glideStep, (double) cal::kGlideLandingSemitones);
            else
                note_ = (double) t.keyNote;
            const float note = (float) note_;

            // ---- the two modulation busses: source x shaping x amount, sent to one destination each
            float to[kNumDestinations] = {};
            for (int bus = 0; bus < 2; ++bus)
            {
                const float amount = busAmount_[bus].next (smoothing_);
                if (amount <= 1.0e-6f)
                    continue;

                float source = 0.0f;
                switch (t.busSource[bus])
                {
                    case kSourceTriangle:    source = lfo_.triangle(); break;
                    case kSourceSquare:      source = lfo_.square(); break;
                    case kSourceSampleHold:  source = lfo_.held(); break;
                    case kSourceOsc3:        source = outputs_[2]; break;
                    case kSourceMod2:        source = t.mod2; break;
                    default:
                        switch (t.programmedSource[bus])
                        {
                            case kProgrammedNoise:      source = noise; break;
                            case kProgrammedFilterEnv:  source = filterEnvelope; break;
                            case kProgrammedAmpEnv:     source = volumeEnvelope; break;
                            case kProgrammedSmoothed:   source = lfo_.smoothed(); break;
                            case kProgrammedOsc1:       source = outputs_[0]; break;
                            default:                    source = outputs_[1]; break;
                        }
                        break;
                }

                float shaping = 1.0f;
                switch (t.busShaping[bus])
                {
                    case kShapeFilterEnv:  shaping = filterEnvelope; break;
                    case kShapeVelocity:   shaping = t.velocity; break;
                    case kShapePressure:   shaping = t.pressure; break;
                    default:               shaping = t.shapingProgrammed; break;
                }

                int destination = t.busDestination[bus];
                if (destination == kToProgrammed)
                    destination = kToProgrammed + std::min (7, std::max (0, t.programmedDestination[bus]));
                to[destination] += source * shaping * amount;
            }

            // ---- pitches and cutoffs, all turned from semitones to frequency in two passes
            const float pitchAll = to[kToPitch] * cal::kBusPitchSemitones;
            const float base3 = t.osc3Keyboard ? note : kFixedOsc3Note;
            const float note1 = note + pitch_[0].next (smoothing_) + pitchAll;
            const float note2 = note + pitch_[1].next (smoothing_) + pitchAll + to[kToOsc2] * cal::kBusPitchSemitones;
            const float note3 = base3 + pitch_[2].next (smoothing_) + pitchAll + to[kToOsc3] * cal::kBusPitchSemitones;

            const float cutoffNote = cutoff_.next (smoothing_)
                                   + keyTrack_.next (smoothing_) * (note - cal::kKbCentreNote)
                                   + envelopeAmount_.next (smoothing_) * filterEnvelope
                                   + to[kToFilter] * cal::kBusFilterSemitones;
            const float spacing = spacing_.next (smoothing_) + to[kToSpacing] * cal::kBusSpacingSemitones;
            // Dual LP: filter B is the cutoff plus SPACING. HP/LP: the highpass sits under the lowpass, and
            // SPACING fully right brings them together.
            const float cutoffNoteB = highLow_ ? cutoffNote + spacing - cal::kHighPassGap * 12.0f : cutoffNote + spacing;

            const poly_float ratios = vital::futils::midiOffsetToRatio (
                poly_float (note1 - kA4, note2 - kA4, note3 - kA4, cutoffNote - kA4)) * (440.0f * inverseRate);
            const poly_float ratios2 = vital::futils::midiOffsetToRatio (
                poly_float (cutoffNoteB - kA4, to[kToLfoRate] * cal::kBusLfoRateSemitones, 0.0f, 0.0f));

            float cutoffA = clampTo (ratios[3], minCutoff, maxCutoff);
            float cutoffB = clampTo (ratios2[0] * 440.0f * inverseRate, minCutoff, maxCutoff);
            cutoffA *= cal::cutoffCorrection (cutoffA);
            cutoffB *= cal::cutoffCorrection (cutoffB);
            lfoIncrement_ = std::min (0.25f, lfoBase * ratios2[1]);

            // ---- oscillators: 3 first (it modulates 1), then 1, then 2 (it may be reset by 1)
            // Each wave leaves its oscillator through a capacitor (calibration.h): what the mixer, the FM input
            // and the busses get has no standing level, and slow flat stretches sag.
            auto coupled = [this] (int index, float wave)
            {
                oscillatorLow_[index] += (wave - oscillatorLow_[index]) * oscillatorCoupling_;
                return wave - oscillatorLow_[index];
            };
            const float waveShift = to[kToWave] * cal::kBusWaveUnits;
            const float out3 = coupled (2, oscillators_[2].process (std::min (ratios[2], maxOscillator),
                                                                    wave_[2].next (smoothing_) + waveShift));
            const float increment1 = std::min (ratios[0], maxOscillator) * (1.0f + fm_.next (smoothing_) * out3);
            const float out1 = coupled (0, oscillators_[0].process (increment1, wave_[0].next (smoothing_) + waveShift));
            const float out2 = coupled (1, oscillators_[1].process (std::min (ratios[1], maxOscillator),
                                                                    wave_[1].next (smoothing_) + waveShift,
                                                                    t.sync ? &oscillators_[0].sync() : nullptr));
            outputs_[0] = out1;
            outputs_[1] = out2;
            outputs_[2] = out3;

            // ---- mixer. Loud sources push the filter's input into soft clipping: the "fat" of the instrument.
            const float in = external != nullptr ? external[i] : 0.0f;
            const float levelExternal = level_[0].next (levelSmoothing_);
            const float level1 = std::max (0.0f, level_[1].next (levelSmoothing_) + to[kToLevel1] * cal::kBusLevelUnits * 0.1f * cal::kSourceGain);
            const float level2 = std::max (0.0f, level_[2].next (levelSmoothing_) + to[kToLevel2] * cal::kBusLevelUnits * 0.1f * cal::kSourceGain);
            const float level3 = std::max (0.0f, level_[3].next (levelSmoothing_) + to[kToLevel3] * cal::kBusLevelUnits * 0.1f * cal::kSourceGain);
            const float levelNoise = std::max (0.0f, level_[4].next (levelSmoothing_) + to[kToNoiseLevel] * cal::kBusLevelUnits * 0.1f * cal::kNoiseGain);

            // the external input: its preamplifier and the channel's amplifier are straight together up to the
            // point where the preamplifier runs out of supply, and flat beyond it (calibration.h)
            const float driven = in * externalGain_.next (levelSmoothing_);
            externalPeak = std::max (externalPeak, std::abs (driven));
            const float externalIn = clampTo (driven, -1.0f, 1.0f) * levelExternal;
            // a trace of noise at the input lets the resonance start to sing by itself, as circuit noise does
            const float mix = externalIn + out1 * level1 + out2 * level2 + out3 * level3 + noise * levelNoise
                            + noise * 1.0e-5f;

            // ---- filters
            const float resonance = clampTo (resonance_.next (smoothing_) + to[kToResonance] * cal::kBusResonanceUnits,
                                             0.0f, 10.0f);
            float left = 0.0f, right = 0.0f;
            filter_.process (mix, cutoffA, cutoffB, cal::resonanceFeedback (resonance), highLow_, polesA_, polesB_,
                             left, right);

            // ---- output amplifier
            if (ducking_)
            {
                duck_ -= duckStep_;
                if (duck_ <= 0.0f)
                {
                    duck_ = 0.0f;
                    highLow_ = t.highLow;
                    polesA_ = t.polesA;
                    polesB_ = t.polesB;
                    ducking_ = false;
                }
            }
            else if (duck_ < 1.0f)
                duck_ = std::min (1.0f, duck_ + duckStep_);

            // the dip is rounded at both ends (a raised cosine), so it adds no edge of its own
            const float dip = duck_ * duck_ * (3.0f - 2.0f * duck_);

            // The envelope times the volume, as the instrument multiplies them (logarithms summed and turned back,
            // sheet 8; the capacitors that would smooth that sum are left out on the boards as built).
            // A knob thrown from one block to the next is the plugin's own matter: the volume is led to its new
            // place in two steps, so the move starts without a corner.
            volumeRound_ += (volume_.next (smoothing_) - volumeRound_) * smoothing_;
            const float gain = volumeEnvelope * volumeRound_ * dip;
            const float pan = clampTo (to[kToPan] * cal::kBusPan, -1.0f, 1.0f);
            const float gainLeft = gain * (pan > 0.0f ? 1.0f - pan : 1.0f);
            const float gainRight = gain * (pan < 0.0f ? 1.0f + pan : 1.0f);
            // the plugin's own ceiling, made here above the output rate so that it adds no stray tones
            out[i] = poly_float (clamped (left * gainLeft), clamped (right * gainRight));
        }

        externalDrive_ = externalPeak;
    }
}
