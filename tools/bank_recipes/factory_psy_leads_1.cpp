// Wanderer: the Psy Leads bank, sounds 1-64: melodic full-on leads, acid lines, leads run by the clock,
// frequency modulation, sync, vowels, leads with a pitch of their own at the start, and chance.
// Written to be played around C3-C6.
#include "factory_sounds.h"

namespace wanderer
{
    using namespace at;

    std::vector<Preset> psyLeadSoundsOne()
    {
        return {
            // ---- melodic leads of the full-on kind
            Maker ("Full On Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.12, kSaw, 7.5).osc3 (k2, -0.07, kPulse25, 3.5)
                .filter (6.8, 2.5, 6, 1.2).poles (3, 3).filterEnv (0, 5.6, 4, 4.2).volumeEnv (0, 6, 9, 4).glide (2.6)
                .lfo (6.4).vibrato(),
            // a triangle an octave and a fifth above the pulse, whose width breathes slowly
            Maker ("Morning Lead").osc1 (k4, kPulse35, 7).osc2 (k2, 7, kTriangle, 6).filter (7.4, 1, 6, 0.5).poles (2, 2)
                .filterEnv (2.4, 6.4, 7, 4.6).volumeEnv (2, 6, 9.5, 4.8).lfo (2.8).pedal (kTri, kWave, 3.2),
            Maker ("Night Lead").osc1 (k8, kSaw, 8).osc2 (k4, -0.1, kPulse15, 6).filter (5.6, 4.5, 6, 1.8).poles (4, 2)
                .filterEnv (0, 5.2, 3, 4).volumeEnv (0, 6, 9, 3.8).glide (3),
            Maker ("Sunrise Fifths").osc1 (k4, kPulse35, 7).osc2 (k4, 7, kPulse35, 6).osc3 (k8, 0, kTriangle, 6)
                .filter (6.6, 1.5, 5, 1).filterEnv (3, 6.6, 6, 4.6).volumeEnv (1.5, 6, 9.5, 4.6).lfo (4.4)
                .pedal (kTri, kWave, 3.6),
            Maker ("Thin Reed Lead").osc1 (k4, kPulse10, 8.5).filter (7.6, 3.5, 7, 0).highLow (-0.6).poles (2, 4)
                .volumeEnv (1, 6, 9.5, 3.8).lfo (6.6).vibrato (1.1),
            Maker ("Octave Stack Lead").osc1 (k8, kSaw, 7).osc2 (k4, 0.06, kSaw, 7).osc3 (k2, 0.09, kSaw, 5)
                .filter (6.4, 2, 6, 1.4).filterEnv (0, 6, 5, 4.2).volumeEnv (0, 6, 9.2, 4).velocityToCutoff (2),
            Maker ("Minor Third Lead").osc1 (k4, kSaw, 7.5).osc2 (k4, 3, kSquare, 5.5).filter (6.8, 2, 6, 0.9).poles (3, 3)
                .filterEnv (0.5, 5.8, 5, 4).volumeEnv (0.5, 6, 9.3, 4).glide (3.2).lfo (6.3).vibrato(),
            // oscillator 2 an octave up and a tone down: the minor seventh above the key
            Maker ("Seventh Lead").osc1 (k4, kSaw, 7).osc2 (k2, -2, kPulse25, 4.5).filter (7, 1.5, 6, 0.8)
                .filterEnv (0, 6.2, 6, 4.4).volumeEnv (0.5, 6, 9.4, 4.2).lfo (6.1).vibrato(),

            // ---- acid lines: one oscillator, the resonant filter and a short envelope; harder keys open it further
            Maker ("Acid Line Saw").osc1 (k8, kSaw, 7.5).filter (4.2, 7.6, 3, 2.8).filterEnv (0, 4.6, 0, 3.4)
                .volumeEnv (0, 5.8, 6, 3.2).glide (3.4).velocityToCutoff (3),
            Maker ("Acid Line Square").osc1 (k8, kSquare, 7.5).filter (4.6, 7.8, 3, 2.4).poles (3, 3).filterEnv (0, 5, 1, 3.4)
                .volumeEnv (0, 6, 7, 3.2).glide (3.8).velocityToCutoff (2),
            Maker ("Acid Scream Line").osc1 (k4, kSaw, 8.5).filter (5.2, 7.9, 4, 3.2).filterEnv (0, 5.4, 2, 3.6)
                .volumeEnv (0, 6, 8, 3.4).glide (3).map (2, kPointVelocityAttack, pointOf (kFilterEnvAmount), 2),
            Maker ("Acid Two Pole Line").osc1 (k8, kSaw, 8).osc2 (k8, 0.05, kSaw, 6).filter (4.8, 8.8, 3, 2.6).poles (2, 2)
                .filterEnv (0, 4.4, 0, 3.2).volumeEnv (0, 5.6, 5, 3.2).glide (3.2),
            Maker ("Acid Hollow Line").osc1 (k8, kPulse25, 8).filter (5, 7.4, 4, 2.2).highLow (1.6).filterEnv (0, 4.8, 1, 3.4)
                .volumeEnv (0, 6, 7, 3.2).glide (3.6),
            Maker ("Acid Slow Open").osc1 (k8, kSaw, 8).filter (3.6, 7.7, 3, 3.4).filterEnv (6.2, 5.4, 3, 4)
                .volumeEnv (0, 6, 9, 3.4).retrigger().glide (3.4),
            Maker ("Acid Wobble Line").osc1 (k8, kSaw, 8).filter (4.8, 7.6, 3, 1.4).filterEnv (0, 5, 2, 3.4)
                .volumeEnv (0, 6, 8, 3.2).glide (3.4).lfo (7.3, kToKey).pedal (kTri, kFilter, 3.2),
            Maker ("Acid Twin Peak Line").osc1 (k8, kSaw, 8.5).filter (4.4, 7.2, 3, 2.6).spacing (1.4).filterEnv (0, 5, 1, 3.4)
                .volumeEnv (0, 6, 7.5, 3.2).glide (3.2),

            // ---- run by the clock: the filter's envelope starts again on every tick while the key is held
            Maker ("Clock Acid Lead").osc1 (k4, kSaw, 8).filter (3.2, 7.8, 4, 3.6).filterEnv (0, 4, 0, 3)
                .volumeEnv (0, 6, 10, 3.4).filterGate (kGateClock).clock (12),
            Maker ("Triplet Gate Lead").osc1 (k4, kSquare, 8).osc2 (k2, 0.05, kSquare, 4).filter (3, 2, 4, 3.8)
                .filterEnv (0, 4.4, 0, 3).volumeEnv (0, 6, 10, 3.4).filterGate (kGateClock).clock (16),
            Maker ("Thirty Second Lead").osc1 (k4, kPulse15, 8.5).filter (4, 4, 4, 3.4).poles (2, 2).filterEnv (0, 3.4, 0, 2.6)
                .volumeEnv (0, 6, 10, 3).filterGate (kGateClock).clock (6),
            Maker ("Dotted Pulse Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.12, kSaw, 8).filter (2.6, 5.5, 4, 4.4).highLow (0.8)
                .filterEnv (0, 5.4, 0, 3.4).volumeEnv (0, 6, 10, 3.6).filterGate (kGateClock).clock (36),
            // oscillator 2 sits a tritone up and the square moves it a tritone each way: the key and its octave
            Maker ("Clock Octave Trill").osc2 (k4, 6, kPulse25, 9).filter (4, 5, 5, 3).filterEnv (0, 4.2, 0, 3)
                .volumeEnv (0, 6, 10, 3.4).filterGate (kGateClock).clock (24).lfo (7.2, kToClock)
                .pedal (kSq, kOsc2Pitch, 4.08),
            Maker ("Clock Wave Lead").osc1 (k4, kTriangle, 9).filter (7, 1, 5, 0).poles (2, 2).filterEnv (0, 5, 0, 3.4)
                .volumeEnv (0, 6, 10, 3.6).filterGate (kGateClock).clock (24).pedal (kPgm, kWave, 7)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Clock Zap Lead").osc1 (k4, kSaw, 8).filter (6.6, 3, 5, 1).filterEnv (0, 4, 0, 3).volumeEnv (0, 6, 10, 3.4)
                .filterGate (kGateClock).clock (24).pedal (kPgm, kPitch, 5).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Clock Pan Lead").osc1 (k4, kPulse35, 8).osc2 (k4, 0.1, kPulse25, 7).filter (3.6, 4, 4, 3.4)
                .filterEnv (0, 4.6, 0, 3).volumeEnv (0, 6, 10, 3.4).filterGate (kGateClock).clock (12).lfo (5.6, kToClock)
                .pedal (kSq, kPgmDest, 8).pedalPgm (kNoise, kToPan),

            // ---- frequency modulation: oscillator 3 shakes oscillator 1
            Maker ("FM Glass Lead").osc1 (k4, kTriangle, 8.5).osc3Silent (k2, 0, kTriangle).fm().filter (8.2, 0, 5, 0)
                .volumeEnv (0, 6.8, 5, 4.8).lfo (6).vibrato (0.8),
            Maker ("FM Reed Lead").osc1 (k4, kTriangle, 8.5).osc3Silent (k4, 0, kSquare).fm().filter (6.6, 2, 6, 0.8)
                .filterEnv (0, 6, 5, 4).volumeEnv (0.5, 6, 9.3, 4).glide (3).lfo (6.2).vibrato(),
            Maker ("FM Bark Lead").osc1 (k8, kTriangle, 9).osc3Silent (k4, 7, kSaw).fm().filter (6, 3, 5, 1.6)
                .filterEnv (0, 4.8, 1, 3.6).volumeEnv (0, 6, 8.5, 3.6).retrigger(),
            Maker ("FM Drift Lead").osc1 (k4, kTriangle, 8.5).osc3Silent (k4, 3, kTriangle).osc3Free().fm()
                .filter (7.6, 1, 5, 0).volumeEnv (0.5, 6, 9.5, 4).glide (3.4),
            Maker ("FM Pluck Lead").osc1 (k4, kTriangle, 9).osc3Silent (k1, 0, kTriangle).fm().filter (4.6, 1, 6, 3.2)
                .filterEnv (0, 5, 0, 3.8).volumeEnv (0, 5.6, 0, 3.8).retrigger(),
            Maker ("FM Random Lead").osc1 (k4, kTriangle, 8.5).osc3Silent (k4, 5, kTriangle).fm().filter (7.4, 1.5, 5, 0)
                .volumeEnv (0, 6, 9.5, 4).lfo (7.6).pedal (kSampleHold, kOsc3Pitch, 6),
            Maker ("FM Octave Growl").osc1 (k8, kSaw, 8).osc3Silent (k16, 0, kSquare).fm().filter (5.8, 4, 5, 1.4)
                .filterEnv (0, 6, 4, 4).volumeEnv (0, 6, 9.5, 4).glide (3.2),
            Maker ("FM Fifth Bell Lead").osc1 (k4, kTriangle, 8).osc2 (k4, 7, kTriangle, 5).osc3Silent (k1, 7, kTriangle).fm()
                .filter (8, 0.5, 5, 0.4).filterEnv (0, 6.4, 3, 4.6).volumeEnv (0, 7, 4, 5).lfo (5.8).vibrato (0.8),

            // ---- sync: oscillator 2 is restarted by oscillator 1
            Maker ("Sync Bite Lead").osc1 (k4, kSquare, 5).osc2 (k2, 2, kPulse25, 9).sync().filter (7.2, 2.5, 5, 0.8)
                .poles (3, 3).filterEnv (0, 5, 0, 3.8).volumeEnv (0, 6, 9, 3.8).retrigger().pedal (kPgm, kOsc2Pitch, 6.2)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Sync Upward Lead").osc2 (k4, 7, kSaw, 9).sync().filter (7.8, 1.5, 5, 0).filterEnv (0, 6.2, 0, 4)
                .volumeEnv (0, 6, 9.5, 4).upsideDown().pedal (kPgm, kOsc2Pitch, 6.8).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Sync Drift Lead").osc1 (k8, kSaw, 4).osc2 (k4, 2, kSquare, 9).sync().filter (7.6, 2, 5, 0)
                .volumeEnv (0, 6, 9.5, 4).lfo (5.2).pedal (kPgm, kOsc2Pitch, 5).pedalPgm (kSmoothed, kToLfoRate),
            Maker ("Sync Fast Wobble").osc2 (k4, 5, kSaw, 9).sync().filter (7.6, 2, 5, 0).volumeEnv (0, 6, 9.5, 3.8)
                .lfo (8.4).pedal (kTri, kOsc2Pitch, 4.6),
            Maker ("Sync Clock Sweep").osc2 (k4, 2, kSaw, 9).sync().filter (7.8, 1.5, 5, 0).filterEnv (0, 5.4, 0, 3.4)
                .volumeEnv (0, 6, 10, 3.6).filterGate (kGateClock).clock (24).pedal (kPgm, kOsc2Pitch, 7)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Sync Sub Lead").osc1 (k8, kSquare, 7).osc2 (k4, 6, kSaw, 8).osc3 (k16, 0, kTriangle, 7).sync()
                .filter (6.8, 3, 5, 1).filterEnv (0, 6, 4, 4).volumeEnv (0, 6, 9.3, 4).glide (3),
            Maker ("Sync Formant Lead").osc2 (k4, 5.5, kPulse35, 9).sync().filter (6.4, 6.6, 3, 0.6).spacing (-1.2)
                .filterEnv (0, 6.2, 3, 4).volumeEnv (0, 6, 9.5, 4).pedal (kPgm, kOsc2Pitch, 4.6)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Sync Octave Flip").osc2 (k4, 6, kSaw, 9).sync().filter (7.6, 2, 5, 0).volumeEnv (0, 6, 9.5, 3.6)
                .lfo (6.9, kToKey).pedal (kSq, kOsc2Pitch, 4.08),

            // ---- vowels: two resonant peaks set apart by SPACING
            Maker ("Vowel Opening Lead").osc1 (k4, kSaw, 8).filter (5.2, 6.8, 2, 1.6).spacing (-1.8).filterEnv (6, 6.4, 8, 4.4)
                .volumeEnv (1, 6, 10, 4.2).retrigger(),
            Maker ("Quarter Wah Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.06, kSaw, 6).filter (5.8, 6.2, 3, 0).spacing (0.6)
                .volumeEnv (0.5, 6, 10, 4).lfo (5.9, kToClock).clock (48).pedal (kTri, kFilter, 4.8),
            Maker ("Yai Lead").osc1 (k4, kPulse25, 8).filter (6.6, 6.8, 2, 0).spacing (-0.4).filterEnv (0, 6, 0, 4)
                .volumeEnv (0, 6, 9.5, 4).retrigger().upsideDown().pedal (kPgm, kPgmDest, 7.4)
                .pedalPgm (kFilterEnvSource, kToSpacing),
            Maker ("Robot Vowel Lead").osc1 (k4, kPulse15, 8.5).filter (6.2, 7, 2, 0).spacing (-2.2).volumeEnv (0, 6, 10, 3.6)
                .lfo (7.2, kToKey).pedal (kSampleHold, kFilter, 4.4),
            Maker ("Deep Vowel Lead").osc1 (k8, kSaw, 9).osc2 (k8, 7, kPulse35, 4).filter (5.4, 6.8, 1, 0).spacing (-1)
                .volumeEnv (2.5, 6, 10, 4.4).glide (4).lfo (5.6).vibrato (0.9),
            Maker ("Nasal Vowel Lead").osc1 (k4, kSaw, 8.5).filter (6.8, 6.4, 4, 0.6).highLow (-0.9).filterEnv (0, 6.2, 4, 4)
                .volumeEnv (0.5, 6, 9.5, 4).lfo (6.2).vibrato(),
            Maker ("Gate Vowel Lead").osc1 (k4, kSaw, 8).filter (6.2, 6.8, 2, 0.8).spacing (-2).filterEnv (0, 4.6, 0, 3.4)
                .volumeEnv (0, 6, 10, 3.6).filterGate (kGateSampleHold).lfo (6.8).pedal (kPgm, kPgmDest, 7)
                .pedalPgm (kFilterEnvSource, kToSpacing),
            Maker ("Choir Fifth Lead").osc1 (k4, kPulse35, 7).osc2 (k4, 7, kPulse25, 6).osc3 (k2, 0.05, kSaw, 3)
                .filter (6.4, 6, 2, 0).spacing (-1.6).volumeEnv (4, 6, 10, 4.8).lfo (5.4).pedal (kTri, kPgmDest, 3.4)
                .pedalPgm (kNoise, kToSpacing),

            // ---- leads with a pitch of their own at the start: the filter's envelope bends the note
            Maker ("Kick Pitch Lead").osc1 (k4, kSquare, 8).filter (7, 2, 5, 0.6).filterEnv (0, 3.2, 0, 3)
                .volumeEnv (0, 6, 9.5, 3.6).retrigger().pedal (kPgm, kPitch, 8.2).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Slow Scoop Lead").osc1 (k4, kPulse35, 8).osc2 (k8, 0, kTriangle, 6).filter (6.4, 3, 5, 0.4)
                .filterEnv (0, 6.8, 0, 4).volumeEnv (0, 6, 9.5, 4).retrigger().upsideDown().pedal (kPgm, kPitch, 5.8)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            // the envelope climbs slowly and the bus works upside down: the held note sinks an octave
            Maker ("Sinking Lead").osc1 (k4, kSaw, 8).filter (7, 3, 4, 0).filterEnv (7.4, 5, 10, 4).volumeEnv (0, 6, 10, 4)
                .retrigger().upsideDown().pedal (kPgm, kPitch, 5.77).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Climbing Lead").osc1 (k4, kSquare, 7.5).osc2 (k4, 0.1, kSquare, 6).filter (6.6, 2, 4, 1)
                .filterEnv (7, 5, 10, 4).volumeEnv (0, 6, 10, 4).retrigger().pedal (kPgm, kPitch, 5.77)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Unison Drop Lead").osc1 (k4, kSquare, 8).osc2 (k4, 0, kSaw, 8).filter (7, 2, 5, 0.6).filterEnv (0, 6.2, 0, 4)
                .volumeEnv (0, 6, 9.5, 4).retrigger().pedal (kPgm, kOsc2Pitch, 7).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Blip Lead").osc1 (k2, kTriangle, 9).filter (8.2, 0, 5, 0).filterEnv (0, 3.6, 0, 3)
                .volumeEnv (0, 4.6, 0, 3.4).retrigger().pedal (kPgm, kPitch, 6.4).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Wave Snap Lead").osc1 (k4, kSaw, 8.5).filter (7.2, 1.5, 5, 0.4).poles (2, 2).filterEnv (0, 5, 0, 3.6)
                .volumeEnv (0, 6, 9.5, 3.8).retrigger().pedal (kPgm, kWave, 8).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Double Drop Lead").osc1 (k4, kSaw, 7).osc3 (k2, 0, kSquare, 6).filter (5.6, 5, 5, 2.4)
                .filterEnv (0, 4.8, 0, 3.6).volumeEnv (0, 6, 9.5, 3.8).retrigger().pedal (kPgm, kOsc3Pitch, 7)
                .pedalPgm (kFilterEnvSource, kToLfoRate),

            // ---- chance: the sample and hold, its smoothed twin and the noise as sources
            Maker ("Random Melody Lead").osc1 (k4, kSaw, 8).filter (4, 5, 5, 3).filterEnv (0, 4.4, 0, 3)
                .volumeEnv (0, 6, 10, 3.4).filterGate (kGateSampleHold).lfo (6.9).pedal (kSampleHold, kPitch, 3.5),
            Maker ("Random Octave Lead").osc1 (k4, kSquare, 7).osc2 (k4, 0, kSaw, 7).filter (6.8, 2, 5, 0.6)
                .volumeEnv (0, 6, 9.5, 3.8).lfo (7.4).pedal (kSampleHold, kOsc2Pitch, 5.77),
            Maker ("Random Pan Lead").osc1 (k4, kPulse25, 8).osc2 (k4, 0.09, kSaw, 6).filter (6.8, 2, 5, 0.8)
                .filterEnv (0, 6, 6, 4).volumeEnv (0, 6, 9.5, 4).lfo (7.8).pedal (kSampleHold, kPgmDest, 9)
                .pedalPgm (kNoise, kToPan),
            Maker ("Random Peak Lead").osc1 (k4, kSaw, 8).filter (5.6, 5, 5, 0.8).filterEnv (0, 6, 5, 4)
                .volumeEnv (0, 6, 9.5, 4).lfo (7.6).pedal (kSampleHold, kPgmDest, 8).pedalPgm (kNoise, kToResonance),
            Maker ("Drunk Lead").osc1 (k4, kSquare, 8).filter (6.8, 1.5, 6, 0.4).volumeEnv (0.5, 6, 9.5, 4).lfo (6.2)
                .pedal (kPgm, kPitch, 2).pedalPgm (kSmoothed, kToLfoRate),
            Maker ("Flicker Octave Lead").osc1 (k4, kSaw, 8).osc2 (k2, 0, kSquare, 8).filter (7, 2, 5, 0)
                .volumeEnv (0, 6, 10, 3.6).lfo (8).pedal (kSampleHold, kPgmDest, 9).pedalPgm (kNoise, kToLevel2),
            Maker ("Dirty Pitch Lead").osc1 (k4, kPulse25, 8).filter (6.8, 2, 5, 0.6).filterEnv (0, 6, 5, 4)
                .volumeEnv (0, 6, 9.5, 4).pedal (kPgm, kPitch, 4).pedalPgm (kNoise, kToLfoRate),
            Maker ("Sandpaper Lead").osc1 (k4, kSquare, 8).osc2 (k8, 0, kSaw, 6).filter (6.2, 4.5, 5, 0.6)
                .filterEnv (0, 6, 5, 4).volumeEnv (0, 6, 9.5, 4).pedal (kPgm, kFilter, 5).pedalPgm (kNoise, kToLfoRate),
        };
    }
}
