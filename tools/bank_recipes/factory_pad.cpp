// Wanderer: factory sounds 321-384, pads, atmospheres and drones. One voice: the chords come from the three
// oscillators.
#include "factory_sounds.h"

namespace wanderer
{
    using namespace at;

    std::vector<Preset> padSounds()
    {
        return {
            // ---- trance pads
            Maker ("Slow Saw Pad").osc1 (k4, kSaw, 7).osc2 (k4, 0.15, kSaw, 7).osc3 (k4, -0.17, kSaw, 6).filter (6.2, 1, 5, 0.6)
                .filterEnv (6, 7, 8, 6.5).volumeEnv (6.2, 7, 10, 6.6).lfo (5.8).vibrato(),
            Maker ("Thin Saw Pad").osc1 (k4, kSaw, 8).osc2 (k4, 0.09, kSaw, 6).filter (7, 2, 5, 0.3).highLow (-0.6)
                .filterEnv (5.4, 6, 9, 5).volumeEnv (5.2, 6, 10, 5.4),
            Maker ("Three Octave Pad").osc1 (k4, kSaw, 7).osc2 (k2, 0.08, kSaw, 6).osc3 (k8, -0.06, kSaw, 5).filter (6.6, 0.5, 5, 0.4)
                .poles (2, 2).filterEnv (6, 7, 8, 6.4).volumeEnv (5.8, 7, 10, 6.4),
            Maker ("Pulse Ensemble Pad").osc1 (k4, kPulse35, 7).osc2 (k4, 0.1, kPulse25, 7).osc3 (k8, -0.1, kPulse35, 5)
                .filter (6.4, 1, 5, 0.4).filterEnv (5.8, 7, 8, 6.4).volumeEnv (5.6, 7, 10, 6.6).lfo (4.4).pedal (kTri, kWave, 5.4),
            Maker ("Low Saw Pad").osc1 (k8, kSaw, 8).osc2 (k8, 0.12, kSaw, 7).filter (5.6, 1.5, 5, 0.5).highLow (-1.2)
                .filterEnv (6.2, 7, 8, 6.4).volumeEnv (6, 7, 10, 6.6),
            Maker ("Shivering Pad").osc1 (k4, kSaw, 8).osc2 (k4, 0.13, kSaw, 8).filter (6.8, 1, 5, 0).highLow (-1)
                .volumeEnv (5, 6, 10, 5.6).lfo (7.6).pedal (kTri, kPgmDest, 6.6).pedalPgm (kNoise, kToLevel1),
            Maker ("Glass Pad").osc1 (k2, kSaw, 7).osc2 (k2, 0.14, kSaw, 7).osc3 (k1, -0.1, kSaw, 4).filter (8.2, 2, 4, 0)
                .highLow (1).poles (2, 2).volumeEnv (6.4, 7, 10, 6.8),
            Maker ("Dusk Pad").osc1 (k4, kSaw, 7).osc2 (k8, 0.1, kSaw, 7).osc3 (k4, -0.14, kSquare, 5).filter (4.6, 2.5, 4, 0.7)
                .filterEnv (6.6, 7.4, 6, 6.8).volumeEnv (6.2, 7, 10, 7),

            // ---- chords
            Maker ("Major Pad").osc1 (k4, kSaw, 7).osc2 (k4, 4, kSaw, 6.5).osc3 (k4, 7, kSaw, 6.5).filter (5.8, 1, 4, 0.6)
                .filterEnv (6.2, 7, 7, 6.5).volumeEnv (6, 7, 10, 6.8),
            Maker ("Minor Pad").osc1 (k4, kPulse35, 7).osc2 (k4, 3, kPulse25, 6.5).osc3 (k4, 7, kPulse35, 6.5).filter (5.4, 2, 4, 0.6)
                .filterEnv (6.4, 7, 7, 6.6).volumeEnv (6, 7, 10, 6.8).lfo (3.8).pedal (kTri, kWave, 4.6),
            Maker ("Suspended Pad").osc1 (k4, kTriangle, 9).osc2 (k4, 5, kTriangle, 8).osc3 (k4, 7, kSaw, 4).filter (6.6, 0, 5, 0.3)
                .poles (2, 2).filterEnv (6, 7, 8, 6.4).volumeEnv (5.8, 7, 10, 6.6),
            Maker ("Open Fifth Pad").osc1 (k4, kSaw, 7).osc2 (k4, 6.96, kSaw, 6).osc3 (k8, 0.08, kSquare, 5).filter (5.6, 2, 5, 0.8)
                .filterEnv (6, 7.2, 7, 6.5).volumeEnv (5.6, 7, 10, 6.6),
            Maker ("Minor Seventh Pad").osc1 (k4, kSaw, 7).osc2 (k4, 3, kSaw, 6).osc3 (k2, -2, kTriangle, 7).filter (5.6, 1.5, 4, 0.5)
                .spacing (0.6).filterEnv (6.4, 7, 7, 6.6).volumeEnv (6, 7, 10, 6.8),
            Maker ("Major Seventh Air").osc1 (k4, kTriangle, 9).osc2 (k4, 4, kTriangle, 8).osc3 (k2, -1, kTriangle, 7).noise (0.6)
                .filter (7.2, 0, 5, 0).poles (2, 2).volumeEnv (6.2, 7, 10, 6.8),
            Maker ("Fourths Pad").osc1 (k4, kSquare, 7).osc2 (k4, 5, kSquare, 6.5).osc3 (k2, -2, kSquare, 5).filter (5.4, 1, 5, 0.6)
                .filterEnv (6.2, 7, 7, 6.6).volumeEnv (5.8, 7, 10, 6.6),
            Maker ("Cluster Pad").osc1 (k4, kSaw, 7).osc2 (k4, 1, kSaw, 6.5).osc3 (k4, 6, kSaw, 6.5).filter (5.2, 3, 4, 0.5)
                .filterEnv (6.6, 7.4, 6, 6.8).volumeEnv (6.2, 7, 10, 7),

            // ---- sweeps
            Maker ("Slow Sweep Pad").osc1 (k4, kSaw, 7).osc2 (k4, 0.12, kSquare, 6.5).filter (5.4, 4.5, 4, 0)
                .volumeEnv (6, 7, 10, 6.8).lfo (1.6).pedal (kTri, kFilter, 4.4),
            Maker ("Opening Pad").osc1 (k4, kSaw, 7).osc2 (k4, 0.1, kSaw, 7).osc3 (k8, -0.08, kSquare, 5).filter (3.6, 2.5, 4, 2)
                .filterEnv (8.4, 7, 10, 6.6).volumeEnv (5.6, 7, 10, 6.8),
            Maker ("Closing Pad").osc1 (k4, kSaw, 7).osc2 (k4, 0.11, kPulse35, 7).filter (3.9, 3, 4, 2.2)
                .filterEnv (3, 8.6, 0, 6.6).volumeEnv (4.4, 7, 10, 6.8),
            Maker ("Resonant Sweep Pad").osc1 (k4, kSaw, 7).osc2 (k8, 0.08, kSaw, 6).filter (5, 7.2, 4, 0)
                .volumeEnv (5.8, 7, 10, 6.6).lfo (0.8).pedal (kTri, kFilter, 5.2),
            Maker ("Stereo Sweep Pad").osc1 (k4, kSaw, 7).osc2 (k4, 0.1, kSaw, 7).osc3 (k8, -0.08, kSquare, 5).filter (5.6, 5, 4, 0)
                .spacing (0.6).volumeEnv (5.6, 7, 10, 6.6).lfo (2.2).pedal (kTri, kPgmDest, 6.4).pedalPgm (kNoise, kToSpacing),
            Maker ("Band Sweep Pad").osc1 (k4, kSaw, 8).osc2 (k4, 0.12, kSaw, 8).noise (1.2).filter (5.8, 4.5, 4, 0).highLow (1.4)
                .volumeEnv (5.8, 7, 10, 6.6).lfo (2).pedal (kTri, kFilter, 4.8),
            Maker ("Drifting Pad").osc1 (k4, kSquare, 7).osc2 (k4, 0.09, kSaw, 7).filter (5.4, 5.6, 4, 0).volumeEnv (6, 7, 10, 6.8)
                .lfo (3.6).pedal (kPgm, kFilter, 4.8).pedalPgm (kSmoothed, kToLfoRate),
            Maker ("Vowel Sweep Pad").osc1 (k4, kSaw, 7).osc2 (k4, 0.07, kPulse25, 6).filter (6.1, 6.4, 2, 0).spacing (-1)
                .volumeEnv (5.8, 7, 10, 6.6).lfo (1.4).pedal (kTri, kPgmDest, 5).pedalPgm (kNoise, kToSpacing),

            // ---- voices that are not human
            Maker ("Vowel Aah Pad").osc1 (k4, kSaw, 7).osc2 (k4, 0.1, kSaw, 6).osc3 (k4, -0.12, kPulse35, 5).filter (6.3, 6.2, 2, 0)
                .spacing (-0.65).volumeEnv (5.8, 6.6, 10, 6.2).lfo (5.6).vibrato (0.8),
            Maker ("Vowel Ooh Pad").osc1 (k4, kPulse25, 7).osc2 (k4, 0.09, kPulse35, 6).osc3 (k4, -0.1, kTriangle, 6).filter (5.9, 6.4, 2, 0)
                .spacing (-1.5).volumeEnv (6, 6.6, 10, 6.4).lfo (5.6).vibrato (0.8),
            Maker ("Deep Vowel Pad").osc1 (k8, kSaw, 8).osc2 (k8, 0.1, kPulse35, 6).osc3 (k8, -0.09, kSaw, 6).filter (5.9, 6, 1, 0)
                .spacing (-0.9).volumeEnv (5.8, 6.6, 10, 6.2),
            Maker ("Whisper Pad").noise (9).osc1 (k4, kSaw, 2).filter (6.3, 7.2, 2, 0).spacing (-0.65)
                .volumeEnv (6, 6.6, 10, 6.4).lfo (2.4).pedal (kTri, kPgmDest, 3.6).pedalPgm (kNoise, kToSpacing),
            Maker ("High Vowel Pad").osc1 (k2, kTriangle, 8).osc2 (k2, 0.07, kPulse15, 5).filter (7.6, 6, 3, 0).spacing (-2.4)
                .filterEnv (7, 6, 10, 5).volumeEnv (6.2, 6.6, 10, 6.6).lfo (6).pedal (kTri, kPitch, 0.5, kFilterEnv),
            Maker ("Throat Drone").osc1 (k8, kSaw, 9).osc2 (k8, 0.04, kPulse25, 5).filter (6.6, 7.6, 0, 0).spacing (-2)
                .volumeEnv (5.4, 6.6, 10, 6).lfo (1.8).pedal (kTri, kFilter, 4),
            Maker ("Humming Pad").osc1 (k4, kTriangle, 9).osc2 (k4, 0.06, 1.8, 6).filter (4.9, 5, 3, 0).spacing (0.8)
                .volumeEnv (5.8, 6.6, 10, 6.2).lfo (5.4).vibrato (0.7),
            Maker ("Robot Choir Pad").osc1 (k4, kPulse10, 8).osc2 (k4, 7, kPulse15, 5).filter (6.2, 7, 2, 0).spacing (-1)
                .volumeEnv (4.6, 6.6, 10, 5.6).lfo (6.4).pedal (kSampleHold, kPgmDest, 6).pedalPgm (kNoise, kToSpacing),

            // ---- air, noise and night
            Maker ("Wind Pad").osc1 (k4, kTriangle, 4).noise (6).filter (5.4, 6.5, 8, 0.4).filterEnv (6, 7, 8, 6.5)
                .volumeEnv (6, 7, 10, 6.8).lfo (2.2).pedal (kTri, kFilter, 3.4),
            Maker ("Breath Pad").osc1 (k4, kTriangle, 8).osc2 (k2, 7, kTriangle, 3).noise (3).filter (6.4, 1, 7, 0).poles (2, 2)
                .volumeEnv (5.8, 7, 10, 6.4),
            Maker ("Noise Tide Pad").osc1 (k8, kTriangle, 7).noise (8).filter (4.8, 2, 0, 0).spacing (0.9).poles (2, 2)
                .volumeEnv (6.6, 7, 10, 7).lfo (0.6).pedal (kTri, kFilter, 5.4),
            Maker ("Glass Whistle Pad").osc1 (k2, kTriangle, 3).filter (kCutoffOctaveUp, 10, 10, 0).filterEnv (7.4, 6, 10, 5)
                .volumeEnv (6.4, 7, 10, 6.6).lfo (5.6).pedal (kTri, kFilter, 0.7, kFilterEnv).volume (8),
            Maker ("Bell Haze Pad").osc1 (k4, kTriangle, 8).osc3Silent (k1, 3, kTriangle).fm().filter (7.6, 0, 5, 0.4)
                .filterEnv (7, 7, 8, 6.6).volumeEnv (6.6, 7, 10, 7),
            // a drone, with the filter chirping over it at random moments
            Maker ("Night Forest Atmosphere").osc1 (k8, kTriangle, 6).noise (2).filter (7.4, 8.1, 0, 1).highLow (1.8)
                .filterEnv (2, 4.4, 0, 4).volumeEnv (6, 7, 10, 6.8).filterGate (kGateSampleHold).lfo (5.4)
                .pedal (kPgm, kFilter, 4.4).pedalPgm (kSmoothed, kToLfoRate),
            Maker ("Dripping Cave Atmosphere").osc1 (k8, kSaw, 5).osc2 (k1, 0, kTriangle, 6).filter (2.4, 7.4, 0, 3.8)
                .spacing (2).filterEnv (0, 4.4, 0, 4).volumeEnv (5.6, 7, 10, 6.8).filterGate (kGateSampleHold).lfo (4.6)
                .pedal (kSampleHold, kOsc2Pitch, 5.4),
            Maker ("Dust Pad").osc1 (k4, kSaw, 6).osc2 (k4, 0.1, kSaw, 6).noise (2).filter (5.6, 1, 4, 0).poles (2, 2).highLow (-0.4)
                .volumeEnv (6, 7, 10, 6.8).lfo (9.4).pedal (kSampleHold, kPgmDest, 7).pedalPgm (kNoise, kToNoiseLevel),

            // ---- movement
            Maker ("Pulse Width Pad").osc1 (k4, kPulse35, 8).filter (6.2, 1, 5, 0.4).filterEnv (5.8, 7, 8, 6.4)
                .volumeEnv (5.6, 7, 10, 6.6).lfo (3.2).pedal (kTri, kWave, 6.6),
            Maker ("Beating Pad").osc1 (k4, kTriangle, 9).osc2 (k4, 0.22, kTriangle, 9).filter (7, 0, 5, 0)
                .volumeEnv (6, 7, 10, 6.8),
            Maker ("Tremolo Pad").osc1 (k4, kSquare, 7).osc2 (k4, 0.08, kTriangle, 8).filter (6, 1, 5, 0)
                .volumeEnv (5.4, 7, 10, 6.4).lfo (6.2).pedal (kSq, kPgmDest, 6).pedalPgm (kNoise, kToLevel1),
            Maker ("Auto Pan Pad").osc1 (k4, kSaw, 7).osc2 (k4, 0.1, kPulse35, 6).filter (6, 2, 5, 0.4).filterEnv (6, 7, 8, 6.4)
                .volumeEnv (5.6, 7, 10, 6.6).lfo (3.4).pedal (kTri, kPgmDest, 9).pedalPgm (kNoise, kToPan),
            Maker ("Worn Tape Pad").osc1 (k4, kSaw, 7).osc2 (k4, 0.07, kSaw, 7).filter (5.4, 1, 5, 0.3).poles (2, 2)
                .volumeEnv (5.8, 7, 10, 6.6).lfo (3.9).pedal (kPgm, kPitch, 1.6).pedalPgm (kSmoothed, kToLfoRate),
            Maker ("Shimmer Pad").osc1 (k4, kSaw, 6).osc2 (k1, 0.1, kSaw, 5).osc3 (k2, -0.1, kTriangle, 6).filter (7.2, 4, 5, 0)
                .poles (2, 2).volumeEnv (6, 7, 10, 6.8).lfo (8.2).pedal (kTri, kFilter, 2.6),
            Maker ("Clock Pulse Pad").osc1 (k4, kSaw, 7).osc2 (k4, 0.12, kSaw, 7).osc3 (k8, -0.1, kSquare, 5).filter (3.6, 2, 4, 2.4)
                .filterEnv (4.4, 5.4, 0, 4).volumeEnv (5, 7, 10, 6.4).filterGate (kGateClock).clock (24),
            Maker ("Bubbling Pad").osc1 (k4, kSquare, 7).osc2 (k4, 0.1, kSaw, 6).filter (4.2, 6, 4, 1.6).filterEnv (0, 4.8, 0, 4)
                .volumeEnv (5.6, 7, 10, 6.6).filterGate (kGateSampleHold).lfo (6.6).pedal (kSampleHold, kFilter, 4.4),

            // ---- dark and strange
            Maker ("Dark Pad").osc1 (k8, kSaw, 8).osc2 (k8, 0.1, kSquare, 7).osc3 (k4, -0.12, kTriangle, 4).filter (4.2, 3, 3, 0.8)
                .filterEnv (6.6, 7.6, 6, 6.8).volumeEnv (6.2, 7, 10, 7),
            Maker ("Drone Under Pad").osc1 (k4, kSaw, 7).osc2 (k4, 0.1, kSaw, 6).osc3 (k16, 0, kSaw, 7).osc3Free()
                .filter (5.4, 2, 3, 0.4).filterEnv (6.4, 7, 7, 6.6).volumeEnv (6, 7, 10, 6.8),
            Maker ("Sub Pad").osc1 (k8, kTriangle, 10).osc2 (k4, 0.05, kTriangle, 6).filter (4.6, 0, 5, 0.4)
                .filterEnv (6, 7, 8, 6.4).volumeEnv (5.8, 7, 10, 6.6),
            Maker ("Growling Pad").osc1 (k8, kSaw, 8).osc2 (k8, 0.14, kSaw, 8).osc3Lfo (k2, 2, kSaw).filter (4.8, 4, 3, 0.4)
                .filterEnv (6.4, 7, 7, 6.6).volumeEnv (5.8, 7, 10, 6.6).pedal (kOsc3, kFilter, 4.6),
            Maker ("Metal Pad").osc1 (k4, kTriangle, 8).osc2 (k4, 0.08, kTriangle, 6).osc3Silent (k4, 6.3, kTriangle).fm()
                .filter (6.6, 2, 4, 0.5).filterEnv (6.8, 7.4, 6, 6.8).volumeEnv (6.2, 7, 10, 7),
            Maker ("Sync Pad").osc1 (k4, kSaw, 4).osc2 (k4, 4, kSaw, 8).osc3 (k8, 0.1, kTriangle, 6).sync().filter (6.6, 1.5, 4, 0)
                .volumeEnv (5.8, 7, 10, 6.6).lfo (1.2).pedal (kTri, kOsc2Pitch, 5.2),
            Maker ("Unstable Pad").osc1 (k4, kSaw, 7).osc2 (k4, 0, kSaw, 7).osc3 (k8, 0.06, kSquare, 5).filter (5.2, 2.5, 4, 0.4)
                .filterEnv (6.4, 7, 7, 6.6).volumeEnv (6, 7, 10, 6.8).lfo (4.6).pedal (kPgm, kOsc2Pitch, 1.8)
                .pedalPgm (kSmoothed, kToLfoRate),
            Maker ("Ring Drone Pad").osc1 (k4, kTriangle, 9).osc3Silent (k8, 2.7, kTriangle).osc3Free().fm().osc2 (k8, 0, kTriangle, 6)
                .filter (6, 3, 3, 0).volumeEnv (6.4, 7, 10, 7).lfo (1).pedal (kTri, kOsc3Pitch, 1.4),

            // ---- bright, swelling, evolving
            Maker ("Bright Saw Pad").osc1 (k4, kSaw, 8).osc2 (k4, 0.2, kSaw, 8).osc3 (k4, -0.22, kSaw, 8).filter (7.8, 0, 5, 0)
                .poles (2, 2).volumeEnv (5.4, 7, 10, 6.4),
            Maker ("Hollow Pad").osc1 (k4, kSquare, 7).osc2 (k4, 0.09, kSquare, 7).osc3 (k2, -0.07, kSquare, 3).filter (5.8, 0.5, 5, 0.3)
                .filterEnv (6, 7, 8, 6.4).volumeEnv (5.8, 7, 10, 6.6),
            Maker ("Soft Triangle Pad").osc1 (k4, kTriangle, 9).osc2 (k2, 0.05, kTriangle, 4).filter (6.4, 0, 6, 0)
                .volumeEnv (6, 7, 10, 6.8).lfo (5.4).vibrato (0.7),
            Maker ("Swelling Saw Pad").osc1 (k4, kSaw, 8).osc2 (k4, 0.1, kSaw, 8).osc3 (k8, -0.06, kSaw, 5).filter (4.6, 1, 5, 1.6)
                .filterEnv (5.4, 6.4, 5.5, 5.6).volumeEnv (4.6, 6.6, 10, 5.8),
            Maker ("Acid Drone Pad").osc1 (k8, kSaw, 8).osc2 (k4, 0.06, kSquare, 5).filter (4.8, 7.8, 2, 0)
                .volumeEnv (5.6, 7, 10, 6.6).lfo (0.9).pedal (kTri, kFilter, 5.6),
            Maker ("Nasal Pad").osc1 (k4, kPulse15, 8).osc2 (k4, 0.08, kPulse10, 7).filter (6.6, 3.5, 5, 0).highLow (1.2)
                .volumeEnv (5.6, 7, 10, 6.2).lfo (4.4).pedal (kTri, kWave, 2.6),
            Maker ("Evolving Pad").osc1 (k4, 1.7, 8).osc2 (k4, 0.08, 5, 7).osc3 (k8, -0.06, 6.67, 5).filter (4.6, 3, 4, 1.4)
                .filterEnv (8, 8, 5, 6.8).volumeEnv (6, 7, 10, 7).lfo (1).pedal (kTri, kWave, 8.4),
            Maker ("Sunrise Pad").osc1 (k4, kTriangle, 8).osc2 (k4, 0.1, kTriangle, 8).osc3 (k2, 7, kTriangle, 4).filter (4.4, 1.5, 4, 1.8)
                .filterEnv (9, 7, 10, 6.8).volumeEnv (6.6, 7, 10, 7).pedal (kPgm, kWave, 8.2).pedalPgm (kFilterEnvSource, kToLfoRate),
        };
    }
}
