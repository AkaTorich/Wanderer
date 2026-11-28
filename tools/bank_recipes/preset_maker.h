// Wanderer: a short way to write a factory sound: start from Init and name only what differs.
// Every number is the position of a knob as the panel prints it.
#pragma once

#include "presets.h"

namespace wanderer
{
    // Positions of the panel switches and the menu lists, for readable preset code
    namespace at
    {
        enum Octave { k32, k16, k8, k4, k2, k1 };
        enum Source { kTri, kSq, kSampleHold, kOsc3, kMod2, kPgm };
        enum Destination { kPitch, kOsc2Pitch, kOsc3Pitch, kFilter, kWave, kPgmDest };
        enum Shaping { kFilterEnv, kVelocity, kPressure, kOn };
        enum PgmSource { kNoise, kFilterEnvSource, kAmpEnvSource, kSmoothed, kOsc1Source, kOsc2Source };
        enum PgmDestination { kToLfoRate, kToResonance, kToSpacing, kToPan, kToLevel1, kToLevel2, kToLevel3, kToNoiseLevel };
        enum LfoSync { kFree, kToClock, kToKey, kToEnvGate };
        enum KeyMode { kLower, kHigher, kLast, kFirst };
        // Fil./Amp. ENV Gate SRC
        enum GateSource { kGateInput, kGateSampleHold, kGateClock, kGateKeyboard, kGateOn, kGateOff };
        // WAVE: the pure shapes, and the pulses between the square and the narrow pulse
        constexpr double kTriangle = 0.0, kSaw = 3.33, kSquare = 6.67, kPulse = 10.0;
        constexpr double kPulse35 = 7.7, kPulse25 = 8.5, kPulse15 = 9.2, kPulse10 = 9.6;
        // CUTOFF where the singing filter (RESONANCE past 8, KB CONT. AMOUNT at 10) plays the key's own pitch, an
        // octave above it and two octaves above it
        constexpr double kCutoffAtKey = 4.019, kCutoffOctaveUp = 5.103, kCutoffTwoOctavesUp = 6.186;
    }

    // A panel knob as a Pot Mapping place
    inline int pointOf (Param param)
    {
        for (int point = kFirstPanelPoint; point < kNumControlPoints; ++point)
            if (controlPointParam (point) == param)
                return point;
        return kFirstPanelPoint;
    }

    class Maker
    {
    public:
        explicit Maker (const juce::String& name)
        {
            preset = initPreset();
            preset.name = name.substring (0, kNameLength);
            set (kOsc1On, 0.0);
            set (kKeyboardMode, at::kLast);
        }

        operator Preset() const { return preset; }

        Maker& set (Param param, double value)       { preset.values[(size_t) param] = (float) value; return *this; }

        // ---- oscillators and mixer
        Maker& osc1 (int octave, double wave, double level)
        {
            return set (kOsc1On, 1.0).set (kOsc1Octave, octave).set (kOsc1Wave, wave).set (kOsc1Level, level);
        }
        Maker& osc2 (int octave, double frequency, double wave, double level)
        {
            return set (kOsc2On, 1.0).set (kOsc2Octave, octave).set (kOsc2Frequency, frequency)
                  .set (kOsc2Wave, wave).set (kOsc2Level, level);
        }
        Maker& osc3 (int octave, double frequency, double wave, double level)
        {
            return set (kOsc3On, 1.0).set (kOsc3Octave, octave).set (kOsc3Frequency, frequency)
                  .set (kOsc3Wave, wave).set (kOsc3Level, level);
        }
        // Oscillator 3 as a modulator only: set, but not heard in the mixer
        Maker& osc3Silent (int octave, double frequency, double wave)
        {
            return set (kOsc3On, 0.0).set (kOsc3Octave, octave).set (kOsc3Frequency, frequency).set (kOsc3Wave, wave);
        }
        // Oscillator 3 as a second LFO: off the keys and in its low range (4' and FREQUENCY 0 is about 2 Hz,
        // an octave switch doubles or halves it, FREQUENCY moves it by half an octave a step)
        Maker& osc3Lfo (int octave, double frequency, double wave)
        {
            return osc3Silent (octave, frequency, wave).set (kOsc3Range, 0.0).set (kOsc3KbControl, 0.0);
        }
        Maker& osc3Low()                             { return set (kOsc3Range, 0.0); }
        Maker& osc3Free()                            { return set (kOsc3KbControl, 0.0); }
        Maker& noise (double level)                  { return set (kNoiseOn, 1.0).set (kNoiseLevel, level); }
        Maker& sync()                                { return set (kOscSync, 1.0); }
        Maker& fm()                                  { return set (kOscFm, 1.0); }

        // ---- filters
        Maker& filter (double cutoff, double resonance, double keyboard, double envelope)
        {
            return set (kCutoff, cutoff).set (kResonance, resonance).set (kKbAmount, keyboard).set (kFilterEnvAmount, envelope);
        }
        Maker& spacing (double octaves)              { return set (kSpacing, octaves); }
        Maker& highLow (double spacingOctaves)       { return set (kFilterMode, 1.0).set (kSpacing, spacingOctaves); }
        Maker& poles (int a, int b)                  { return set (kFilterAPoles, a - 1).set (kFilterBPoles, b - 1); }

        // ---- envelopes
        Maker& filterEnv (double a, double d, double s, double r)
        {
            return set (kFilterAttack, a).set (kFilterDecay, d).set (kFilterSustain, s).set (kFilterRelease, r);
        }
        Maker& volumeEnv (double a, double d, double s, double r)
        {
            return set (kVolumeAttack, a).set (kVolumeDecay, d).set (kVolumeSustain, s).set (kVolumeRelease, r);
        }
        // The filter envelope starts again from the LFO's square or from the clock while the keys hold the volume
        Maker& filterGate (int source)
        {
            return set (kEnvGate, 1.0).set (kFilterEnvGateSource, source).set (kAmpEnvGateSource, at::kGateKeyboard);
        }
        Maker& clock (int divider)                   { return set (kLfoClockDivider, divider); }

        // ---- LFO and the modulation busses. The wheel's bus is heard as the wheel goes up; the pedal's bus is
        // fully on while no pedal is connected.
        Maker& lfo (double rate, int syncPlace = at::kFree) { return set (kLfoRate, rate).set (kLfoSync, syncPlace); }
        Maker& wheel (int source, int destination, double amount, int shaping = at::kOn)
        {
            return set (kMwSource, source).set (kMwDestination, destination).set (kMwAmount, amount).set (kMwShaping, shaping);
        }
        Maker& pedal (int source, int destination, double amount, int shaping = at::kOn)
        {
            return set (kPedalSource, source).set (kPedalDestination, destination).set (kPedalAmount, amount).set (kPedalShaping, shaping);
        }
        // The programmable places of the two busses (EDIT menu); a bus uses them at SOURCE = PGM, DESTINATION = PGM
        Maker& wheelPgm (int source, int destination) { return set (kPgmMwSource, source).set (kPgmMwDestination, destination); }
        Maker& pedalPgm (int source, int destination) { return set (kPgmPedalSource, source).set (kPgmPedalDestination, destination); }
        // The usual wheel: vibrato from the LFO's triangle
        Maker& vibrato (double amount = 1.0)         { return wheel (at::kTri, at::kPitch, amount); }
        // PGM Shaping 1 at a fixed -64: a bus whose SHAPING is at ON/PGM works upside down
        Maker& upsideDown()                          { return set (kShaping1High, -64.0); }

        // ---- playing
        Maker& glide (double rate)                   { return set (kGlideOn, 1.0).set (kGlideRate, rate); }
        Maker& volume (double level)                 { return set (kMasterVolume, level); }
        Maker& keys (int mode, bool multiTrigger)    { return set (kKeyboardMode, mode).set (kTriggerMode, multiTrigger ? 1.0 : 0.0); }
        Maker& retrigger()                           { return set (kTriggerMode, 1.0); }
        Maker& bend (int choice)                     { return set (kPitchBendAmount, choice); }

        // ---- Pot Mapping (amount 1: 25 %, 2: 50 %, 3: 100 %). Places are control points: the playing controls
        // (kPointVelocityAttack ...) or pointOf (a knob).
        Maker& map (int slot, int source, int destination, int amount, bool inverted = false)
        {
            const int first = kPotMap1Source + (slot - 1) * 4;
            return set ((Param) first, source).set ((Param) (first + 1), destination)
                  .set ((Param) (first + 2), inverted ? 1.0 : 0.0).set ((Param) (first + 3), amount);
        }
        // Map 1 as the instrument ships it: key velocity to the master volume
        Maker& velocityToVolume (int amount)         { return set (kPotMap1Amount, amount); }
        // Map 2: harder keys open the filter
        Maker& velocityToCutoff (int amount)         { return map (2, kPointVelocityAttack, pointOf (kCutoff), amount); }
        // Map 3: the key's velocity lifts the mod wheel, so the wheel's bus is heard without touching the wheel
        Maker& wheelByVelocity()                     { return map (3, kPointVelocityAttack, kPointModWheel, 3); }

    private:
        Preset preset;
    };
}
