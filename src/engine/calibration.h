// Wanderer: every number that maps a panel position to sound, in one place.
// The ranges marked "manual" are printed in the instrument's manual. The rest are not given there and are set by
// ear and by how analog circuits of this kind behave: change them here.
#pragma once

#include <algorithm>
#include <cmath>

namespace wanderer::cal
{
    // ---- oscillators
    // manual: "On the 16' setting, MIDI Note On number 93 is A440", so 16' sounds two octaves under the MIDI pitch
    // (a fraction of a step is Pot Mapping moving the switch)
    inline float octaveSemitones (float octaveSwitch)         { return 12.0f * (octaveSwitch - 3.0f); }
    constexpr float kWideFrequencyFactor = 6.0f;      // 3 KB CONT off widens osc 3's FREQUENCY knob: +/-7 st -> +/-42 st
    constexpr float kLowRangeSemitones = -84.0f;      // 3 FREQ at LO: seven octaves down, into clicks and slow sweeps
    constexpr float kWaveSaw = 10.0f / 3.0f;          // WAVE positions of the pure shapes: 0 triangle, then sawtooth,
    constexpr float kWaveSquare = 20.0f / 3.0f;       // square, and the narrow pulse at 10
    constexpr float kNarrowPulseWidth = 0.04f;        // width of the pulse at WAVE = 10 (modulation can go to 0: silence)
    constexpr float kFmDepth = 1.0f;                  // 3-1 FM: osc 3 at full swing moves osc 1 by its own frequency
    // schematics (sheets 9-11): the folded wave reaches the waveshaping amplifier through a 100k / 1k divider.
    // The sawtooth, about 8 V tall after the shifting stage, arrives as +-40 mV, the triangle as half of that,
    // against the 52 mV where the amplifier starts to bend: the sawtooth's tips are pressed in a little.
    constexpr float kShaperDrive = 0.77f;

    // schematics (sheets 9-11): the folded wave and the pulse both leave the oscillator through 220 nF capacitors
    // (into about 100k): a highpass near 6.5 Hz. A square's flat tops sag on low notes, and oscillator 3 in its
    // low range gives pulses rather than a slow steady wave. What the modulation busses take from an
    // oscillator comes from behind the same capacitors.
    constexpr float kOscillatorCouplingHz = 6.5f;

    // ---- mixer
    constexpr float kSourceGain = 0.42f;              // one source at level 10 into the filter
    constexpr float kNoiseGain = 0.9f;
    inline float levelGain (float level)              { return level * 0.1f; }

    // ---- the external input (sheet 3, "Audio IN (compressor & level)"). The panel's control voltages run from
    // -5 V to +5 V (the digital board's DAC and its amplifier), so a knob at k stands at k - 5 volts.
    // EXTERNAL LEVEL does two things. Over its first third it opens the channel's amplifier in the mixer. All
    // the way it raises the gain of the preamplifier before it: the input may reach `externalHeadroomVolts`
    // before the preamplifier's output hits its supply, 9.8 V at 0, 4.8 V at 5, under 0.1 V near 10. The
    // preamplifier bends the signal the opposite way to the mixer's amplifier, so the two together are straight
    // up to that point and flat beyond it: a hard clip, at 0.924 of the channel's full current.
    inline float externalMixLevel (float knob)
    {
        const float level = (0.909f * (knob - 5.0f) + 4.25f) / 3.1f;
        return level < 0.0f ? 0.0f : (level > 1.0f ? 1.0f : level);
    }
    inline float externalHeadroomVolts (float knob)   { return std::max (0.09f, 4.78f - (knob - 5.0f)); }
    constexpr float kExternalClip = 0.924f;
    // not in the schematics: what the host's full scale is in volts at the input jack (a hot line level)
    constexpr float kExternalVoltsAtFullScale = 5.0f;
    // the channel's full current against an oscillator's at level 10: the oscillators reach their channels'
    // amplifiers at about 0.37 of where those bend (tanh 0.37 = 0.354), the clipped input at 0.924
    constexpr float kExternalFull = kSourceGain * kExternalClip / 0.354f;

    // ---- noise (sheet 13, "NOISE SECTION"): a transistor junction's noise through two amplifiers whose
    // feedback networks colour it. First amplifier: nothing under 159 Hz (1k with 1 uF), and above 870 Hz its
    // gain falls to 0.18 by 4.8 kHz (1M across 220k + 150 pF). Second: under 329 Hz its gain rises to 5.5 times
    // by 59 Hz (100k across 22k + 22 nF). The manual's "white/pink hybrid".
    constexpr float kNoiseHighpassHz = 159.0f;
    constexpr float kNoiseShelf1PoleHz = 870.0f, kNoiseShelf1ZeroHz = 4820.0f;
    constexpr float kNoiseShelf2PoleHz = 59.3f, kNoiseShelf2ZeroHz = 329.0f;
    // the trimmer RP3 sets the noise's level on the instrument; here it is set to be about as loud as an oscillator
    constexpr float kNoiseMakeup = 9.0f;

    // ---- the smoothed sample-and-hold (sheet 13): two amplifier-and-capacitor stages one after the other,
    // their current tied to the LFO's rate. Each crosses the full swing in a sixth of a cycle and lands softly
    // over the last third of it (the amplifiers see a sixteenth of the step).
    // not in the schematics: how large the noise is where the sample-and-hold takes it (set so its steps use
    // the whole swing now and then)
    constexpr float kSampleHoldGain = 2.5f;
    constexpr float kSmoothedCyclesToCross = 1.0f / 6.0f;
    constexpr float kSmoothedLanding = 0.33f;

    // ---- filters
    // manual: CUTOFF sweeps 20 Hz .. 12 kHz
    inline float cutoffHz (float knob)                { return 20.0f * std::pow (600.0f, knob * 0.1f); }
    constexpr float kMaxCutoffHz = 21000.0f;
    constexpr float kMinCutoffHz = 4.0f;
    constexpr float kEnvAmountOctaves = 1.8f;         // octaves of sweep per unit of AMOUNT TO FILTER (+/-5 units)
    constexpr float kKbTrackAtTen = 1.0f;             // KB CONT AMOUNT at 10: the cutoff follows the keys one to one
    constexpr float kKbCentreNote = 60.0f;
    // manual: resonance "past 8" starts the self-oscillation
    constexpr float kSelfOscillationKnob = 8.0f;
    constexpr float kFeedbackAtSelfOscillation = 3.98f;   // measured: the ladder's own threshold (see WandererTest)
    // schematics (sheet 4): the resonance amplifier's current grows in a straight line with the knob's voltage
    // and is nothing at 0, so RESONANCE at 10 is 10/8 of the feedback at 8. Just past 8 the ladder sings
    // quietly, as it does on the instrument; it is loud near 10.
    constexpr float kFeedbackAtTen = kFeedbackAtSelfOscillation * 10.0f / 8.0f;
    // schematics (sheets 4, 5): the signal enters the ladder through 1 uF (4.7 Hz), leaves through 4.7 uF
    // (3.4 Hz), and the resonance comes back through 22 uF (0.7 Hz): no standing voltage goes round.
    constexpr float kLadderInputCouplingHz = 4.7f, kLadderOutputCouplingHz = 3.4f, kLadderFeedbackCouplingHz = 0.66f;
    // The two filters are the same circuit on different parts. The schematics give no values for that: the
    // eight 150 nF capacitors are taken as off by these fixed amounts, within their tolerance. Filter A's add up
    // to nothing, so its tuning stays where the trimmers put it.
    constexpr float kLadderSpreadA[4] = { 0.012f, -0.008f, 0.006f, -0.010f };
    constexpr float kLadderSpreadB[4] = { -0.015f, 0.009f, 0.018f, -0.004f };
    inline float resonanceFeedback (float knob)
    {
        if (knob <= kSelfOscillationKnob)
            return kFeedbackAtSelfOscillation * knob / kSelfOscillationKnob;
        return kFeedbackAtSelfOscillation + (kFeedbackAtTen - kFeedbackAtSelfOscillation)
                                              * (knob - kSelfOscillationKnob) / (10.0f - kSelfOscillationKnob);
    }
    // measured (WandererTest --probe): by itself the ladder sings 32 cents under the cutoff it is given, and creeps up
    // near the top of the range. This brings the pitch back, so the singing filter plays in tune from the keys.
    // `ratio` is cutoff / the voice's sample rate; the result multiplies it.
    inline float cutoffCorrection (float ratio)
    {
        // measured (WandererTest --probe, "the singing filter's pitch against the cutoff knob"): the ladder model
        // sings 35 cents under the cutoff it is given and falls further behind as the cutoff rises. The curve
        // below is the fit to that; it is held at half an octave, far above where the filter is played as a voice.
        const float cents = std::min (600.0f, 34.6f + ratio * (8111.0f + ratio * (91400.0f + ratio * 1.326e6f)));
        const float x = cents * 0.00057762f;
        return 1.0f + x + 0.5f * x * x;
    }
    constexpr float kHighPassGap = 3.0f;             // HP/LP: SPACING fully right puts both cutoffs together, so the
                                                      // highpass sits (3 - SPACING) octaves under the lowpass

    // ---- envelopes
    // manual: attack, decay and release run from 1 msec to 10 seconds. Here that is the time of a full-height move.
    inline float envelopeSeconds (float knob)         { return 0.001f * std::pow (10000.0f, knob * 0.1f); }
    // schematics (sheets 6, 7): the segments are straight, and round off within this part of the height before
    // the target. The amplifier's input is a third of the difference between target and output (three 2.2k
    // resistors), it bends at about 52 mV, and the envelope's height is 5 V: 3 * 0.052 / 5.
    constexpr float kContourLanding = 0.031f;
    constexpr float kReleaseOffDivider = 64.0f;       // manual: with Release off the release time is divided, not zero

    // ---- LFO, glide
    // manual: 0.2 .. 50 Hz
    // the factory's calibration guide: RATE at its middle is trimmed to one cycle in 350 msec; the panel's
    // marks double from one to the next (.2 .4 .8 1.5 3 6 12 25 50), eight doublings over the knob's travel
    inline float lfoHz (float knob)                   { return (1.0f / 0.35f) * std::pow (2.0f, 0.8f * (knob - 5.0f)); }
    // schematics (sheet 12, "GLIDE CIRCUIT"): an amplifier with two diodes across its inputs charges a capacitor
    // with a steady current, so the pitch moves at a steady rate (a wide interval takes longer than a narrow
    // one) and lands softly over the last 0.6 of a semitone (52 mV at a volt per octave).
    // The knob's law is not in the schematics: the time it takes to move an octave is set by ear.
    inline float glideSecondsPerOctave (float knob)   { return knob <= 0.0f ? 0.0f : 0.006f * std::pow (600.0f, knob * 0.1f); }
    constexpr float kGlideLandingSemitones = 0.62f;

    // ---- modulation busses: the swing at AMOUNT = 10 with the wheel (or MOD1) full and the shaping fully on
    inline float amountGain (float knob)              { const float a = knob * 0.1f; return a * a; }
    constexpr float kBusPitchSemitones = 36.0f;
    constexpr float kBusFilterSemitones = 60.0f;
    constexpr float kBusWaveUnits = 5.0f;
    constexpr float kBusLfoRateSemitones = 48.0f;
    constexpr float kBusResonanceUnits = 10.0f;
    constexpr float kBusSpacingSemitones = 36.0f;
    constexpr float kBusPan = 1.0f;
    constexpr float kBusLevelUnits = 10.0f;

    // ---- output
    // a plain sawtooth at level 7 with the volume at 7 peaks near -5 dB; a filtered bass sits well under that,
    // three oscillators at full level reach the ceiling (the output is kept under full scale by a soft clip)
    inline float volumeGain (float knob)              { const float v = knob * 0.1f; return 4.0f * v * v; }
    // schematics (sheet 8) and the factory's notes: the envelope and the volume are multiplied (logarithms summed
    // and turned back). The two capacitors drawn for smoothing that sum are not on the boards as built (one
    // left out, the other 470 pF), so nothing is smoothed here either.
    // The instrument's outputs are held inside +-5 V by diodes. The calibration guide sets one oscillator at
    // full level and full volume to 0.95 V AC at the jack, eleven decibels under those diodes: on the
    // instrument they are all but out of reach. A plugin has the host's full scale to stay under instead, far
    // sooner, so it has a ceiling of its own: untouched up to this knee, held ever harder above it and never
    // past the ceiling. The ceiling stands a decibel under full scale: bringing the rate down afterwards
    // rings at sharp edges by up to nine percent, and that has to fit too.
    constexpr float kOutputCeilingKnee = 0.75f;
    constexpr float kOutputCeiling = 0.89f;
    // What that ringing still lifts over this mark after the rate has come down is bent under full scale
    // (engine.cpp); a sound that stays under the ceiling never reaches the mark.
    constexpr float kOutputRingKnee = 0.9f;

    // ---- pitch bend ranges of the Pitch Bend Amt. list, in semitones
    inline float pitchBendSemitones (int choice)
    {
        static const float semitones[] = { 0.0f, 2.0f, 3.0f, 4.0f, 5.0f, 7.0f, 12.0f, 19.0f, 24.0f, 31.0f };
        return semitones[choice < 0 ? 0 : (choice > 9 ? 9 : choice)];
    }
}
