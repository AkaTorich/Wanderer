#include "engine.h"

#include "calibration.h"
#include "../vital/synth_parameters.h"

#include <algorithm>
#include <cmath>

namespace wanderer
{
    namespace
    {
        constexpr int kChunk = 32;                      // output samples per block: gates and knobs move this often
        constexpr float kQuiet = 1.0e-6f;
        constexpr int kQuietSamplesToIdle = 512;

        enum { kGateInput, kGateSampleHold, kGateClock, kGateKeyboard, kGateOn, kGateOff };
        enum { kLfoFree, kLfoClock, kLfoKeyboard, kLfoEnvelopeGate };

        inline float clampTo (float v, float low, float high) { return v < low ? low : (v > high ? high : v); }
        inline int choice (float v) { return (int) std::lround (v); }

        // The voice's ceiling holds the signal a decibel under full scale (voice.cpp); bringing the rate down
        // rings at sharp edges and can lift that again. What rises over the mark is bent so that it never
        // reaches full scale.
        inline float ceiling (float x)
        {
            const float size = std::abs (x);
            if (size <= cal::kOutputRingKnee)
                return x;
            const float room = 1.0f - cal::kOutputRingKnee;
            const float over = (size - cal::kOutputRingKnee) / room;
            const float held = cal::kOutputRingKnee + room * over / (1.0f + over);
            return x < 0.0f ? -held : held;
        }
    }

    Patch defaultPatch()
    {
        Patch patch {};
        for (int i = 0; i < kNumParams; ++i)
            patch[(size_t) i] = vital::Parameters::getDetails (i)->default_value;
        return patch;
    }

    float paramMin (int param) { return vital::Parameters::getDetails (param)->min; }
    float paramMax (int param) { return vital::Parameters::getDetails (param)->max; }

    // The playing controls as Pot Mapping may have moved them
    struct Engine::Performance
    {
        float pitchBend, modWheel, pressure, velocity, releaseVelocity, mod1, mod2, keyNote;
    };

    Engine::Engine()
    {
        static_assert (kChunk * 4 <= kMaxVoiceSamples, "a block at the voice's rate has to fit the envelope buffer");
        patch_ = defaultPatch();

        voiceOut_ = std::make_unique<vital::Output> (vital::kMaxBufferSize);
        half1_ = std::make_unique<vital::IirHalfbandDecimator>();
        half2_ = std::make_unique<vital::IirHalfbandDecimator>();

        prepare (44100.0);
    }

    Engine::~Engine() = default;

    void Engine::prepare (double sampleRate)
    {
        sampleRate_ = sampleRate;
        // four times above the output rate at 44.1/48 kHz, twice at 88.2/96, as it is higher up
        oversampling_ = sampleRate < 70000.0 ? 4 : (sampleRate < 140000.0 ? 2 : 1);
        const int voiceRate = (int) std::lround (sampleRate * oversampling_);

        voice_.prepare ((float) voiceRate);

        if (oversampling_ == 4)
        {
            half1_->plug (voiceOut_.get(), vital::IirHalfbandDecimator::kAudio);
            half1_->setSharpCutoff (false);
            half2_->plug (half1_->output(), vital::IirHalfbandDecimator::kAudio);
        }
        else
            half2_->plug (voiceOut_.get(), vital::IirHalfbandDecimator::kAudio);
        half2_->setSharpCutoff (true);

        reset();
    }

    void Engine::reset()
    {
        keys_.clear();
        voice_.reset();
        contours_[0].reset();
        contours_[1].reset();
        half1_->reset (vital::constants::kFullMask);
        half2_->reset (vital::constants::kFullMask);
        voiceOut_->clearBuffer();
        gate_[0] = gate_[1] = false;
        keyTrigger_ = noteOnSeen_ = false;
        clockGate_ = false;
        lastExternal_ = 0.0f;
        idle_ = true;
        quietSamples_ = 0;
        power_ = patch_[kPower] > 0.5f ? 1.0f : 0.0f;
        sustain_[0] = patch_[kFilterSustain] * 0.1f;
        sustain_[1] = patch_[kVolumeSustain] * 0.1f;
    }

    void Engine::setPatch (const Patch& patch)
    {
        patch_ = patch;

        // the Glide and Release switches live in the patch and are also flipped by controllers 65 and 64
        if (patch_[kGlideOn] != lastGlideParam_)
        {
            lastGlideParam_ = patch_[kGlideOn];
            glideOn_ = lastGlideParam_ > 0.5f;
        }
        if (patch_[kReleaseOn] != lastReleaseParam_)
        {
            lastReleaseParam_ = patch_[kReleaseOn];
            releaseOn_ = lastReleaseParam_ > 0.5f;
        }
        keys_.setMode (choice (patch_[kKeyboardMode]));
        keys_.setMultiTrigger (patch_[kTriggerMode] > 0.5f);
    }

    void Engine::noteOn (int note, float velocity)
    {
        const KeyAssigner::Change change = keys_.noteOn (note, velocity);
        keyTrigger_ = keyTrigger_ || change.trigger;
        noteOnSeen_ = true;
        idle_ = false;
    }

    void Engine::noteOff (int note, float releaseVelocity)
    {
        const KeyAssigner::Change change = keys_.noteOff (note, releaseVelocity);
        keyTrigger_ = keyTrigger_ || change.trigger;
    }

    void Engine::allNotesOff()
    {
        keys_.clear();
        keyTrigger_ = false;
    }

    void Engine::setTransport (bool playing, double quarterNotes, double beatsPerMinute)
    {
        hostPlaying_ = playing;
        if (playing)
            quarterNotes_ = quarterNotes;
        if (beatsPerMinute > 1.0)
            beatsPerMinute_ = beatsPerMinute;
    }

    // A control point as 0..1 (pitch bend and key pitch as -1..1). `centred`: the two-sided ones rest at 0, so a
    // mapping from them adds nothing when the wheel is at rest.
    float Engine::pointValue (int point, const Performance& p, bool centred) const
    {
        switch (point)
        {
            case kPointPitchBend:        return centred ? p.pitchBend * 0.5f : p.pitchBend;
            case kPointModWheel:         return p.modWheel;
            case kPointPressure:         return p.pressure;
            case kPointVelocityAttack:   return p.velocity;
            case kPointVelocityRelease:  return p.releaseVelocity;
            case kPointMod1:             return p.mod1;
            case kPointMod2:             return p.mod2;
            case kPointKeyPitch:         return clampTo ((p.keyNote - 60.0f) / 60.0f, -1.0f, 1.0f) * (centred ? 0.5f : 1.0f);
            default: break;
        }
        const int param = controlPointParam (point);
        return (patch_[(size_t) param] - paramMin (param)) / (paramMax (param) - paramMin (param));
    }

    // Turns the panel into what the voice needs for the next block
    void Engine::aim (VoiceTargets& t, Performance& performance)
    {
        Performance played { pitchBend_, modWheel_, pressure_, keys_.velocity(), keys_.releaseVelocity(), mod1_, mod2_,
                             (float) keys_.note() };
        performance = played;
        Patch knobs = patch_;

        // ---- Pot Mapping: four links from a control to another control
        static const float mapAmount[] = { 0.0f, 0.25f, 0.5f, 1.0f };
        for (int map = 0; map < 4; ++map)
        {
            const int first = kPotMap1Source + map * 4;
            const float amount = mapAmount[std::min (3, std::max (0, choice (patch_[(size_t) first + 3])))];
            if (amount <= 0.0f)
                continue;
            const int source = choice (patch_[(size_t) first]);
            const int destination = choice (patch_[(size_t) first + 1]);
            float move = pointValue (source, played, true) * amount;
            if (patch_[(size_t) first + 2] > 0.5f)
                move = -move;

            switch (destination)
            {
                case kPointPitchBend:        performance.pitchBend = clampTo (performance.pitchBend + 2.0f * move, -1.0f, 1.0f); break;
                case kPointModWheel:         performance.modWheel = clampTo (performance.modWheel + move, 0.0f, 1.0f); break;
                case kPointPressure:         performance.pressure = clampTo (performance.pressure + move, 0.0f, 1.0f); break;
                case kPointVelocityAttack:   performance.velocity = clampTo (performance.velocity + move, 0.0f, 1.0f); break;
                case kPointVelocityRelease:  performance.releaseVelocity = clampTo (performance.releaseVelocity + move, 0.0f, 1.0f); break;
                case kPointMod1:             performance.mod1 = clampTo (performance.mod1 + move, 0.0f, 1.0f); break;
                case kPointMod2:             performance.mod2 = clampTo (performance.mod2 + move, 0.0f, 1.0f); break;
                case kPointKeyPitch:         performance.keyNote += move * 120.0f; break;
                default:
                {
                    const int param = controlPointParam (destination);
                    float& knob = knobs[(size_t) param];
                    knob = clampTo (knob + move * (paramMax (param) - paramMin (param)), paramMin (param), paramMax (param));
                    break;
                }
            }
        }

        // ---- the programmable shapers: two sources and two fixed values, summed. Left as they come
        // (both "Fixed Value", both zero) the ON/PGM position is simply ON.
        const int shapingSource[2] = { choice (patch_[kShaping1Source]), choice (patch_[kShaping2Source]) };
        const float fixed[2] = { patch_[kShaping1High] / 64.0f + patch_[kShaping1Low] / 4096.0f,
                                 patch_[kShaping2High] / 64.0f + patch_[kShaping2Low] / 4096.0f };
        if (shapingSource[0] == 0 && shapingSource[1] == 0 && fixed[0] == 0.0f && fixed[1] == 0.0f)
            t.shapingProgrammed = 1.0f;
        else
        {
            float sum = fixed[0] + fixed[1];
            for (int i = 0; i < 2; ++i)
                if (shapingSource[i] > 0)
                    sum += pointValue (shapingSource[i] - 1, performance, false);
            t.shapingProgrammed = clampTo (sum, -2.0f, 2.0f);
        }

        // ---- pitch
        const float transpose = patch_[kKeyTranspose];
        const float bend = performance.pitchBend * cal::pitchBendSemitones (choice (patch_[kPitchBendAmount]));
        const float common = knobs[kFineTune] + bend;
        const bool keyboard3 = patch_[kOsc3KbControl] > 0.5f;

        t.keyNote = performance.keyNote + transpose;
        t.osc3Keyboard = keyboard3;
        t.oscSemitones[0] = common + cal::octaveSemitones (knobs[kOsc1Octave]);
        t.oscSemitones[1] = common + cal::octaveSemitones (knobs[kOsc2Octave]) + knobs[kOsc2Frequency];
        t.oscSemitones[2] = common + cal::octaveSemitones (knobs[kOsc3Octave])
                          + knobs[kOsc3Frequency] * (keyboard3 ? 1.0f : cal::kWideFrequencyFactor)
                          + (patch_[kOsc3Range] > 0.5f ? 0.0f : cal::kLowRangeSemitones);
        t.wave[0] = knobs[kOsc1Wave];
        t.wave[1] = knobs[kOsc2Wave];
        t.wave[2] = knobs[kOsc3Wave];
        t.sync = patch_[kOscSync] > 0.5f;
        t.fm = patch_[kOscFm] > 0.5f;

        // ---- mixer
        // EXTERNAL LEVEL opens the channel over its first third and raises the preamplifier's gain all the way
        t.level[0] = patch_[kExternalOn] > 0.5f ? cal::externalMixLevel (knobs[kExternalLevel]) * cal::kExternalFull : 0.0f;
        t.externalGain = cal::kExternalVoltsAtFullScale
                         / (cal::externalHeadroomVolts (knobs[kExternalLevel]) * cal::kExternalClip);
        t.level[1] = patch_[kOsc1On] > 0.5f ? cal::levelGain (knobs[kOsc1Level]) * cal::kSourceGain : 0.0f;
        t.level[2] = patch_[kOsc2On] > 0.5f ? cal::levelGain (knobs[kOsc2Level]) * cal::kSourceGain : 0.0f;
        t.level[3] = patch_[kOsc3On] > 0.5f ? cal::levelGain (knobs[kOsc3Level]) * cal::kSourceGain : 0.0f;
        t.level[4] = patch_[kNoiseOn] > 0.5f ? cal::levelGain (knobs[kNoiseLevel]) * cal::kNoiseGain : 0.0f;

        // ---- filters
        t.cutoffNote = 69.0f + 12.0f * std::log2 (cal::cutoffHz (knobs[kCutoff]) / 440.0f);
        t.spacingSemitones = knobs[kSpacing] * 12.0f;
        t.resonance = knobs[kResonance];
        t.keyTrack = knobs[kKbAmount] * 0.1f * cal::kKbTrackAtTen;
        t.envelopeSemitones = knobs[kFilterEnvAmount] * cal::kEnvAmountOctaves * 12.0f;
        t.highLow = patch_[kFilterMode] > 0.5f;
        t.polesA = choice (patch_[kFilterAPoles]) + 1;
        t.polesB = choice (patch_[kFilterBPoles]) + 1;

        // ---- envelopes
        const float releaseDivider = releaseOn_ ? 1.0f : cal::kReleaseOffDivider;
        // SUSTAIN is followed over a few milliseconds: a jump of the level under a held note would click
        const float follow = 1.0f - std::exp (-(float) kChunk / (0.006f * (float) sampleRate_));
        sustain_[0] += (knobs[kFilterSustain] * 0.1f - sustain_[0]) * follow;
        sustain_[1] += (knobs[kVolumeSustain] * 0.1f - sustain_[1]) * follow;
        // a stage's knob is the time of a full-height move: the height moved per sample at the voice's rate
        const float perSecond = 1.0f / (float) (sampleRate_ * oversampling_);
        auto step = [perSecond] (float seconds) { return perSecond / seconds; };
        contours_[0].set (step (cal::envelopeSeconds (knobs[kFilterAttack])), step (cal::envelopeSeconds (knobs[kFilterDecay])),
                          sustain_[0], step (cal::envelopeSeconds (knobs[kFilterRelease]) / releaseDivider));
        contours_[1].set (step (cal::envelopeSeconds (knobs[kVolumeAttack])), step (cal::envelopeSeconds (knobs[kVolumeDecay])),
                          sustain_[1], step (cal::envelopeSeconds (knobs[kVolumeRelease]) / releaseDivider));

        // ---- LFO, glide, output
        t.lfoHz = cal::lfoHz (knobs[kLfoRate]);
        t.glideSecondsPerOctave = glideOn_ ? cal::glideSecondsPerOctave (knobs[kGlideRate]) : 0.0f;
        t.volume = cal::volumeGain (knobs[kMasterVolume]) * power_;

        // ---- modulation busses
        t.busAmount[0] = cal::amountGain (knobs[kMwAmount]) * performance.modWheel;
        t.busAmount[1] = cal::amountGain (knobs[kPedalAmount]) * performance.mod1;
        t.busSource[0] = choice (patch_[kMwSource]);
        t.busSource[1] = choice (patch_[kPedalSource]);
        t.busDestination[0] = choice (patch_[kMwDestination]);
        t.busDestination[1] = choice (patch_[kPedalDestination]);
        t.busShaping[0] = choice (patch_[kMwShaping]);
        t.busShaping[1] = choice (patch_[kPedalShaping]);
        t.programmedSource[0] = choice (patch_[kPgmMwSource]);
        t.programmedSource[1] = choice (patch_[kPgmPedalSource]);
        t.programmedDestination[0] = choice (patch_[kPgmMwDestination]);
        t.programmedDestination[1] = choice (patch_[kPgmPedalDestination]);
        t.velocity = performance.velocity;
        t.pressure = performance.pressure;
        t.mod2 = performance.mod2;
    }

    // Opens and closes the two envelopes. With ENV. GATE at KEYB. the keys do it; at ON/EXT each envelope has its
    // own programmable source.
    void Engine::runGates()
    {
        const bool external = patch_[kEnvGate] > 0.5f;
        const int sources[2] = { external ? choice (patch_[kFilterEnvGateSource]) : (int) kGateKeyboard,
                                 external ? choice (patch_[kAmpEnvGateSource]) : (int) kGateKeyboard };
        const int lfoSync = choice (patch_[kLfoSync]);

        for (int e = 0; e < 2; ++e)
        {
            bool gate = false;
            switch (sources[e])
            {
                case kGateInput:
                case kGateOn:          gate = true; break;
                case kGateSampleHold:  gate = voice_.lfo().gate(); break;
                case kGateClock:       gate = clockGate_; break;
                case kGateKeyboard:    gate = keys_.gate(); break;
                default:               gate = false; break;
            }

            const bool again = gate && sources[e] == kGateKeyboard && keyTrigger_;
            if ((gate && ! gate_[e]) || again)
            {
                contours_[e].gateOn();
                if (e == 1 && lfoSync == kLfoEnvelopeGate)
                    voice_.lfo().restart();
            }
            else if (! gate && gate_[e])
                contours_[e].gateOff();
            gate_[e] = gate;
        }

        if (noteOnSeen_ && lfoSync == kLfoKeyboard)
            voice_.lfo().restart();
        keyTrigger_ = false;
        noteOnSeen_ = false;
    }

    // Whether something other than a key can start a sound: then the engine has to keep watching
    bool Engine::canWake() const
    {
        if (patch_[kEnvGate] < 0.5f)
            return false;
        const int source = choice (patch_[kAmpEnvGateSource]);
        return source != kGateKeyboard && source != kGateOff;
    }

    void Engine::render (float* left, float* right, const float* external, int numSamples)
    {
        int done = 0;
        while (done < numSamples)
        {
            const bool wake = (keys_.gate() || keyTrigger_ || canWake()) && patch_[kPower] > 0.5f;
            if (idle_ && ! wake)
            {
                restSilent (left + done, right + done, external != nullptr ? external + done : nullptr,
                            numSamples - done);
                return;
            }
            const int count = std::min (kChunk, numSamples - done);
            renderChunk (left + done, right + done, external != nullptr ? external + done : nullptr, count);
            done += count;
        }
    }

    // Silence: nothing is computed. The free-running LFO and the clock only keep their place.
    void Engine::restSilent (float* left, float* right, const float* external, int numSamples)
    {
        std::fill (left, left + numSamples, 0.0f);
        std::fill (right, right + numSamples, 0.0f);

        if (patch_[kLfoRate] != restLfoKnob_)
        {
            restLfoKnob_ = patch_[kLfoRate];
            restLfoHz_ = cal::lfoHz (restLfoKnob_);
        }
        voice_.skip (restLfoHz_, numSamples * oversampling_);
        quarterNotes_ += beatsPerMinute_ / (60.0 * sampleRate_) * numSamples;
        power_ = patch_[kPower] > 0.5f ? 1.0f : 0.0f;
        keyTrigger_ = noteOnSeen_ = false;
        lastExternal_ = external != nullptr ? external[numSamples - 1] : 0.0f;
        lfoLamp_.store (voice_.lfo().gate() ? 1.0f : 0.0f, std::memory_order_relaxed);
        externalLamp_.store (0.0f, std::memory_order_relaxed);
    }

    void Engine::renderChunk (float* left, float* right, const float* external, int numSamples)
    {
        // ---- the clock: the host's while it plays, the engine's own tempo otherwise
        const double beatsPerSample = beatsPerMinute_ / (60.0 * sampleRate_);
        const double period = std::max (1.0, (double) patch_[kLfoClockDivider]) / 48.0;
        const double place = quarterNotes_ / period;
        const bool clockGate = (place - std::floor (place)) < 0.5;
        const bool tick = clockGate && ! clockGate_;
        clockGate_ = clockGate;
        quarterNotes_ += beatsPerSample * numSamples;

        // ---- POWER, moved over a few milliseconds
        const float powerTarget = patch_[kPower] > 0.5f ? 1.0f : 0.0f;
        if (power_ != powerTarget)
        {
            const float step = (float) numSamples / (0.006f * (float) sampleRate_);
            power_ = powerTarget > power_ ? std::min (1.0f, power_ + step) : std::max (0.0f, power_ - step);
        }

        idle_ = false;

        Performance performance;
        aim (targets_, performance);
        if (tick && choice (patch_[kLfoSync]) == kLfoClock)
            voice_.lfo().restart();

        const int voiceSamples = numSamples * oversampling_;

        // ---- envelopes for this block
        runGates();
        for (int i = 0; i < voiceSamples; ++i)
        {
            const float filterEnvelope = contours_[0].next();
            envelopes_[i] = vital::poly_float (filterEnvelope, contours_[1].next());
        }
        const vital::poly_float* envelopes = envelopes_;

        // ---- the input signal, brought up to the voice's rate
        const float* externalUp = nullptr;
        if (external != nullptr && targets_.level[0] > 0.0f)
        {
            const float inverse = 1.0f / (float) oversampling_;
            for (int i = 0; i < numSamples; ++i)
            {
                const float next = external[i];
                for (int k = 0; k < oversampling_; ++k)
                    externalUp_[i * oversampling_ + k] = lastExternal_ + (next - lastExternal_) * (float) (k + 1) * inverse;
                lastExternal_ = next;
            }
            externalUp = externalUp_;
        }
        else
            lastExternal_ = external != nullptr ? external[numSamples - 1] : 0.0f;

        // ---- the voice, then down to the output rate
        voice_.process (targets_, envelopes, externalUp, voiceOut_->buffer, voiceSamples);

        const vital::poly_float* result = voiceOut_->buffer;
        if (oversampling_ == 4)
        {
            half1_->process (numSamples * 2);
            half2_->process (numSamples);
            result = half2_->output()->buffer;
        }
        else if (oversampling_ == 2)
        {
            half2_->process (numSamples);
            result = half2_->output()->buffer;
        }

        float peak = 0.0f;
        for (int i = 0; i < numSamples; ++i)
        {
            left[i] = ceiling (result[i][0]);
            right[i] = ceiling (result[i][1]);
            peak = std::max (peak, std::max (std::abs (left[i]), std::abs (right[i])));
        }

        // ---- has the sound died away?
        const float volumeEnvelope = envelopes[voiceSamples - 1][1];
        if (peak < kQuiet && volumeEnvelope <= 0.0f && ! gate_[1])
        {
            quietSamples_ += numSamples;
            if (quietSamples_ >= kQuietSamplesToIdle && ! canWake())
            {
                idle_ = true;
                std::fill (left, left + numSamples, 0.0f);
                std::fill (right, right + numSamples, 0.0f);
            }
        }
        else if (peak < kQuiet && power_ <= 0.0f)
        {
            quietSamples_ += numSamples;
            if (quietSamples_ >= kQuietSamplesToIdle)
                idle_ = true;
        }
        else
            quietSamples_ = 0;

        lfoLamp_.store (voice_.lfo().gate() ? 1.0f : 0.0f, std::memory_order_relaxed);
        externalLamp_.store (voice_.externalDrive(), std::memory_order_relaxed);
    }
}
