// Wanderer: the one voice of the instrument, computed sample by sample above the output rate:
// LFO and sample-and-hold, glide, the two modulation busses, three oscillators, noise, the mixer,
// the two filters and the output amplifier. The envelopes come in ready (the engine runs them a block ahead).
#pragma once

#include "analog_oscillator.h"
#include "dual_filter.h"
#include "modulators.h"

namespace wanderer
{
    // What the engine sets before each block: where the knobs and switches stand now
    struct VoiceTargets
    {
        float keyNote = 60.0f;              // the sounding key, MIDI note number (transpose included)
        float oscSemitones[3] = {};         // octave + FREQUENCY + fine tune + pitch bend, per oscillator
        bool osc3Keyboard = true;           // 3 KB CONT
        float wave[3] = {};                 // WAVE 0..10
        float level[5] = {};                // external, osc 1, 2, 3, noise: gains, 0 when switched off
        float externalGain = 1.0f;          // the input's preamplifier: full scale in, against where it clips
        float cutoffNote = 60.0f;           // CUTOFF as a note number
        float spacingSemitones = 0.0f;
        float resonance = 0.0f;             // RESONANCE 0..10
        float keyTrack = 0.0f;              // KB CONT AMOUNT 0..1
        float envelopeSemitones = 0.0f;     // AMOUNT TO FILTER: sweep at full envelope
        float volume = 0.0f;                // MASTER VOLUME as a gain
        float lfoHz = 1.0f;
        float glideSecondsPerOctave = 0.0f; // 0: glide off
        float busAmount[2] = {};            // AMOUNT x wheel (or MOD1), 0..1
        float shapingProgrammed = 1.0f;     // the ON/PGM shaping value
        float velocity = 1.0f, pressure = 0.0f, mod2 = 1.0f;

        int busSource[2] = {}, busDestination[2] = {}, busShaping[2] = {};
        int programmedSource[2] = {}, programmedDestination[2] = {};
        bool sync = false, fm = false;
        bool highLow = false;               // filter MODE: HP/LP
        int polesA = 4, polesB = 4;
    };

    class Voice
    {
    public:
        void prepare (float sampleRate);
        void reset();

        // `envelopes` holds the filter envelope in lane 0 and the volume envelope in lane 1, 0..1.
        // `external` is the input signal (may be null). The stereo result goes to lanes 0 (left) and 1 (right).
        void process (const VoiceTargets& targets, const vital::poly_float* envelopes, const float* external,
                      vital::poly_float* out, int numSamples);

        Lfo& lfo()                     { return lfo_; }
        float externalDrive() const    { return externalDrive_; }   // the external input against its clip: 1 and over clips

        // Lets the free-running parts keep time through a stretch that is not computed
        void skip (float lfoHz, int numSamples);

    private:
        float sampleRate_ = 176400.0f;
        float smoothing_ = 1.0f, levelSmoothing_ = 1.0f, duckStep_ = 1.0f;

        AnalogOscillator oscillators_[3];
        NoiseSource noise_;
        Lfo lfo_;
        DualFilter filter_;

        // the key after glide; kept in double: the last cents of a slow glide are steps too small for a float
        double note_ = 60.0;
        float outputs_[3] = {};             // the oscillators' last samples: modulation sources
        float lfoIncrement_ = 0.0f;

        // the capacitors the oscillators' waves leave through: what they hold back
        float oscillatorLow_[3] = {};
        float oscillatorCoupling_ = 0.0f;

        Smooth pitch_[3], wave_[3], level_[5], externalGain_;
        Smooth cutoff_, spacing_, resonance_, keyTrack_, envelopeAmount_, volume_, busAmount_[2], fm_;
        float volumeRound_ = 0.0f;          // the volume after its second smoothing step

        // the switches the filter is running with; a change is made at the bottom of a short dip in volume
        bool highLow_ = false;
        int polesA_ = 4, polesB_ = 4;
        float duck_ = 1.0f;
        bool ducking_ = false;

        float externalDrive_ = 0.0f;
        bool started_ = false;
    };
}
