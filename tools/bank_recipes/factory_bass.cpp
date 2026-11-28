// Wanderer: factory sounds 001-064, bass. Written to be played around C1-C3.
#include "factory_sounds.h"

namespace wanderer
{
    using namespace at;

    std::vector<Preset> bassSounds()
    {
        return {
            // ---- one oscillator, the plain shapes
            Maker ("Round Saw Bass").osc1 (k4, kSaw, 8).filter (5.2, 1.5, 4, 1.5).filterEnv (0, 5.6, 3, 3.5)
                .volumeEnv (0, 6.5, 8.5, 3.2),
            Maker ("Hollow Square Bass").osc1 (k4, kSquare, 7).filter (5.2, 0.5, 5, 0.8).filterEnv (0, 6, 4, 3.5)
                .volumeEnv (1.5, 6, 9, 3.4),
            Maker ("Deep Sine Sub").osc1 (k4, kTriangle, 10).filter (4.8, 0, 8, 0).volumeEnv (2, 6, 10, 3.6),
            Maker ("Nasal Pulse Bass").osc1 (k4, kPulse10, 8).filter (6.4, 2.5, 4, 0.6).poles (2, 2)
                .filterEnv (0, 5, 5, 3).volumeEnv (0, 6, 9, 3),
            Maker ("Thump Bass").osc1 (k4, kTriangle, 10).filter (5.4, 0, 3, 1.2).filterEnv (0, 3.6, 0, 3)
                .volumeEnv (0, 6.4, 6, 3.4).pedal (kPgm, kPitch, 5.6).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Rubber Bass").osc1 (k4, kSaw, 7).filter (3.2, 6.4, 3, 2.6).filterEnv (0, 4.6, 0, 3)
                .volumeEnv (0, 6, 7, 3).retrigger(),
            Maker ("Plucked Bass").osc1 (k4, 1.7, 9).filter (4.4, 0.5, 5, 1.6).filterEnv (0, 4.4, 1, 3)
                .volumeEnv (0, 6.6, 0, 3.4).retrigger().velocityToVolume (2),
            Maker ("Pure Octaves Bass").osc1 (k8, kTriangle, 9).osc2 (k4, 0, kSquare, 4).osc3 (k2, 0, kTriangle, 3)
                .filter (5.6, 0, 5, 0).volumeEnv (2.5, 6, 10, 3.5),

            // ---- two and three oscillators
            Maker ("Detuned Saw Bass").osc1 (k4, kSaw, 7).osc2 (k4, 0.12, kSaw, 7).filter (4.8, 1.2, 4, 1.4)
                .filterEnv (0, 5.8, 3, 3.5).volumeEnv (0, 6.5, 9, 3.2),
            Maker ("Reese Bass").osc1 (k4, kSaw, 8).osc2 (k4, 0.34, kSaw, 8).filter (3.9, 2, 3, 0)
                .volumeEnv (2, 6, 10, 4.5),
            Maker ("Octave Saw Bass").osc1 (k8, kSaw, 8).osc2 (k4, 0.04, kSaw, 6).filter (5.6, 3, 4, 1.4).poles (3, 3)
                .filterEnv (0, 5.4, 3, 3.5).volumeEnv (0, 6.5, 8.5, 3),
            Maker ("Fifth Stack Bass").osc1 (k4, kSaw, 8).osc2 (k4, 7, kSaw, 5).osc3 (k8, 0, kTriangle, 7)
                .filter (4.8, 1.5, 4, 1.6).filterEnv (0, 5.5, 2.5, 3.5).volumeEnv (0, 6.5, 8.5, 3.2),
            Maker ("Three Saw Wall").osc1 (k4, kSaw, 10).osc2 (k4, 0.14, kSaw, 10).osc3 (k8, -0.1, kSaw, 10)
                .filter (5.2, 1, 4, 1).filterEnv (0, 6, 4, 3.5).volumeEnv (0, 6.5, 9.5, 3.4),
            Maker ("Square And Sub").osc1 (k4, kSquare, 6).osc2 (k8, 0, kTriangle, 9).filter (4.9, 1, 4, 1.2)
                .filterEnv (0, 5.2, 3, 3.5).volumeEnv (0, 6, 9, 3),
            Maker ("Pulse Width Bass").osc1 (k4, kPulse25, 8).osc2 (k8, 0.05, kPulse35, 6).filter (6.2, 1, 4, 0.4).poles (2, 2)
                .filterEnv (0, 6, 4, 3.4).volumeEnv (0, 6.2, 9, 3).lfo (5.2).pedal (kTri, kWave, 6.4),
            Maker ("Sync Growl Bass").osc1 (k4, kSaw, 3).osc2 (k4, 5, kSaw, 9).sync().filter (5.6, 1.5, 3, 1.2)
                .filterEnv (0, 5.6, 1, 3.4).volumeEnv (0, 6.4, 8, 3).pedal (kPgm, kOsc2Pitch, 7.4)
                .pedalPgm (kFilterEnvSource, kToLfoRate),

            // ---- frequency modulation and filter characters
            Maker ("Metal FM Bass").osc1 (k4, kTriangle, 9).osc3Silent (k4, 7, kTriangle).fm().filter (6, 1, 4, 1.4)
                .filterEnv (0, 5.4, 2, 3.2).volumeEnv (0, 6.4, 8, 3),
            Maker ("Knock FM Bass").osc1 (k4, kTriangle, 9).osc3Silent (k2, 0, kSaw).fm().filter (4.2, 0, 3, 2.4)
                .filterEnv (0, 3.8, 0, 3).volumeEnv (0, 5.8, 5, 3).retrigger(),
            Maker ("Buzz Bass").osc1 (k4, kSaw, 8).osc3Silent (k4, 0.2, kSquare).filter (4.6, 3, 3, 0.8)
                .filterEnv (0, 6, 4, 3.4).volumeEnv (0, 6.2, 9, 3).pedal (kOsc3, kFilter, 6),
            Maker ("Two Pole Bass").osc1 (k4, kSaw, 8).osc2 (k4, 0.07, kSquare, 5).filter (4.4, 3.5, 4, 1.6).poles (2, 2)
                .filterEnv (0, 5.6, 2.5, 3.4).volumeEnv (0, 6.4, 9, 3),
            Maker ("Fuzz Bass").osc1 (k4, kSquare, 10).osc2 (k4, 0.1, kSaw, 10).osc3 (k8, 0, kSquare, 10)
                .filter (6.6, 0, 3, 0).poles (1, 1).volumeEnv (0, 6, 9.5, 3),
            Maker ("Telephone Bass").osc1 (k4, kSaw, 9).osc2 (k4, 0.08, kSaw, 7).filter (6, 3.5, 4, 0.6).highLow (1.6)
                .filterEnv (0, 5.6, 5, 3.2).volumeEnv (0, 6, 9, 3),
            Maker ("Split Bass").osc1 (k4, kSaw, 8).osc2 (k8, 0.06, kSquare, 7).filter (4.6, 4.5, 4, 1.2).spacing (1.4)
                .filterEnv (0, 5.8, 3, 3.4).volumeEnv (0, 6.4, 9, 3.2),
            Maker ("Singing Filter Bass").osc1 (k8, kTriangle, 6).filter (kCutoffAtKey, 10, 10, 1.2).filterEnv (0, 4.4, 0, 3).volumeEnv (0, 6.6, 7, 3.6)
                .volume (8),

            // ---- moving by itself
            Maker ("Slow Wobble Bass").osc1 (k4, kSaw, 8).osc2 (k8, 0.08, kSquare, 6).filter (4.4, 4.5, 3, 0)
                .volumeEnv (0, 6, 10, 3.2).lfo (3.9, kToKey).pedal (kTri, kFilter, 5.2),
            Maker ("Chopper Bass").osc1 (k4, kSaw, 9).filter (3, 2, 3, 0).volumeEnv (0, 6, 10, 3)
                .lfo (6.8, kToKey).pedal (kSq, kFilter, 6.6),
            Maker ("Dice Bass").osc1 (k4, kSquare, 8).filter (4.4, 6, 3, 0).volumeEnv (0, 6, 10, 3)
                .lfo (6.6, kToKey).pedal (kSampleHold, kFilter, 5.6),
            Maker ("Dirty Bass").osc1 (k4, kSaw, 8).noise (4.5).filter (4.4, 2.5, 4, 1.4).filterEnv (0, 5.4, 3, 3.2)
                .volumeEnv (0, 6.2, 9, 3),
            Maker ("Talking Bass").osc1 (k4, kSaw, 8).filter (4.9, 6.6, 3, 1).spacing (1.3).filterEnv (4.6, 6, 3, 4)
                .volumeEnv (0, 6, 9.5, 3.4),
            Maker ("Swell Bass").osc1 (k4, kSaw, 7).osc2 (k4, 0.06, kSaw, 5).filter (4.2, 1.5, 4, 1.2)
                .filterEnv (6, 6.5, 8, 5).volumeEnv (5.4, 6, 10, 5),
            Maker ("Inverse Bass").osc1 (k4, kSaw, 8).osc2 (k4, 0.09, kSquare, 6).filter (6.6, 3, 3, -1.8)
                .filterEnv (0, 5.8, 0, 4).volumeEnv (0, 6, 10, 3.4).retrigger(),
            Maker ("Sliding Bass").osc1 (k4, kSaw, 8).osc2 (k8, 0, kSquare, 5).filter (5.4, 5, 4, 1.2)
                .filterEnv (0, 5.6, 4, 3.4).volumeEnv (0, 6, 10, 3.2).glide (5.6),

            // ---- trance basses with a voice of their own
            Maker ("Donk Bass").osc1 (k4, kTriangle, 9).osc3Silent (k4, 0, kSaw).fm().filter (5, 2, 3, 2).filterEnv (0, 4, 1, 3)
                .volumeEnv (0, 6, 6, 3).retrigger().wheelByVelocity().wheel (kPgm, kPitch, 3.4)
                .wheelPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Progressive Bass").osc1 (k4, kSaw, 8).osc2 (k4, 0, kTriangle, 8).filter (4.8, 1, 3, 1.3).poles (2, 2)
                .filterEnv (0, 5.4, 4, 4).volumeEnv (0, 6.4, 8, 4),
            Maker ("Hard Zap Bass").osc1 (k4, kSaw, 9).filter (4.2, 5.4, 3, 2.6).filterEnv (0, 3.9, 0.5, 3)
                .volumeEnv (0, 6, 7.5, 3).retrigger().pedal (kPgm, kPitch, 7.6).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Wide Octave Bass").osc1 (k8, kSaw, 8).osc2 (k4, 0.08, kPulse35, 7).filter (4.6, 3, 3, 1.2).spacing (0.9)
                .filterEnv (0, 5.6, 3, 3.4).volumeEnv (0, 6.2, 9, 3.2).lfo (4.2).pedal (kTri, kWave, 4.6),
            Maker ("Yoi Bass").osc1 (k4, kSaw, 9).filter (4.4, 7, 2, 0.8).spacing (0.4).filterEnv (0, 5.6, 0, 3.6)
                .volumeEnv (0, 6.2, 9, 3.2).retrigger().pedal (kPgm, kPgmDest, 7.4).pedalPgm (kFilterEnvSource, kToSpacing),
            Maker ("Vowel Wobble Bass").osc1 (k4, kSaw, 8).osc2 (k4, 0.06, kPulse25, 6).filter (4.8, 6.6, 2, 0).spacing (0.9)
                .volumeEnv (0, 6, 10, 3.2).lfo (4.9, kToKey).pedal (kTri, kPgmDest, 6.6).pedalPgm (kNoise, kToSpacing),
            Maker ("Noise Thump Bass").osc1 (k4, kTriangle, 10).noise (7).filter (3.4, 1, 4, 2).filterEnv (0, 4.4, 0, 3)
                .volumeEnv (0, 6.2, 7, 3.2).retrigger(),
            Maker ("Glide Square Bass").osc1 (k4, kSquare, 8).osc2 (k8, 0, kSquare, 5).filter (4.4, 4.5, 6, 1.2)
                .filterEnv (0, 5.4, 4, 3.4).volumeEnv (0, 6, 10, 3).glide (4.4),

            // ---- short, and drum-like
            Maker ("Blip Bass").osc1 (k4, kSquare, 9).filter (5.4, 3.5, 4, 1.4).filterEnv (0, 3.4, 0, 3)
                .volumeEnv (0, 4.6, 0, 3).retrigger(),
            Maker ("Click Sub").osc1 (k4, kTriangle, 10).noise (6).filter (3.4, 0, 6, 3.6).filterEnv (0, 2.4, 0, 2.4)
                .volumeEnv (0, 6, 9, 3.2).retrigger(),
            Maker ("Boom Bass").osc1 (k4, kTriangle, 10).osc2 (k4, 0, kSaw, 4).filter (5.4, 0, 4, 1.8).filterEnv (0, 4.8, 0, 4)
                .volumeEnv (0, 7.6, 0, 5.4).retrigger().pedal (kPgm, kPitch, 7.2).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Long Drop Bass").osc1 (k4, kTriangle, 10).osc2 (k4, 0, kSquare, 2).filter (4.2, 0, 5, 0.8)
                .filterEnv (0, 6.4, 0, 5).volumeEnv (0, 8.2, 0, 6).retrigger().pedal (kPgm, kPitch, 3.4)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Driven Drop Bass").osc1 (k4, 1.6, 10).osc2 (k4, 0, 1.6, 10).osc3 (k4, 0, kTriangle, 10)
                .filter (5.2, 0, 4, 1).poles (2, 2).filterEnv (0, 5, 0, 4).volumeEnv (0, 7.8, 0, 5.4).retrigger()
                .pedal (kPgm, kPitch, 5).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Morph Bass").osc1 (k4, kSaw, 8).osc2 (k8, 0.04, kSaw, 6).filter (5.6, 1.5, 4, 0.4)
                .filterEnv (0, 6.2, 0, 4).volumeEnv (0, 6.4, 9, 3.2).pedal (kPgm, kWave, 9.4)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Octave Trill Bass").osc1 (k4, kSquare, 7).osc2 (k4, 0, kSaw, 7).filter (5.2, 2, 4, 0.8)
                .filterEnv (0, 6, 4, 3.4).volumeEnv (0, 6, 10, 3).lfo (7.4, kToKey).pedal (kSq, kOsc2Pitch, 5.8),
            Maker ("Fifth Drone Bass").osc1 (k8, kSaw, 8).osc2 (k8, 7, kSaw, 6).osc3 (k16, 0, kTriangle, 8)
                .filter (5.4, 2, 2, 0).volumeEnv (4.5, 6, 10, 5.5),

            // ---- oscillator 3 as a second, faster LFO, and other growls
            Maker ("Growl Bass").osc1 (k4, kSaw, 9).osc2 (k4, 0.1, kSquare, 6).osc3Lfo (k1, 4, kSaw).filter (4.6, 4, 3, 0.6)
                .filterEnv (0, 6, 5, 3.4).volumeEnv (0, 6, 10, 3.2).pedal (kOsc3, kFilter, 5.4),
            Maker ("Purr Bass").osc1 (k4, kSquare, 8).osc3Lfo (k2, 3, kTriangle).filter (4.8, 1.5, 4, 0.8)
                .filterEnv (0, 6, 5, 3.4).volumeEnv (0, 6, 10, 3.2).pedal (kOsc3, kWave, 7),
            Maker ("Tremolo Bass").osc1 (k4, kSaw, 8).osc2 (k8, 0, kTriangle, 8).filter (5, 1, 4, 0.6)
                .volumeEnv (0, 6, 10, 3.2).lfo (7.2, kToKey).pedal (kTri, kPgmDest, 8).pedalPgm (kNoise, kToLevel1),
            Maker ("Ring Bass").osc1 (k4, kTriangle, 4).osc2 (k4, 3.5, kSquare, 9).osc3Silent (k4, 5, kSaw).sync().fm()
                .filter (6.6, 2, 4, 1).poles (2, 2).filterEnv (0, 5.6, 3, 3.4).volumeEnv (0, 6.2, 9, 3),
            Maker ("Beating Square Bass").osc1 (k4, kSquare, 8).osc2 (k4, 0.07, kSquare, 8).filter (5.6, 0.5, 4, 0.4)
                .filterEnv (0, 6, 5, 3.4).volumeEnv (0, 6.2, 9.5, 3.2),
            Maker ("Power Bass").osc1 (k4, kTriangle, 10).osc2 (k2, 7, kSaw, 3).osc3 (k4, 0.05, kSaw, 5)
                .filter (5.4, 1, 5, 1.4).filterEnv (0, 5, 3, 3.4).volumeEnv (0, 6.2, 9, 3),
            Maker ("Sync Sweep Bass").osc1 (k8, kSaw, 2).osc2 (k4, 2, kSquare, 9).sync().filter (6.4, 1, 3, 0)
                .volumeEnv (0, 6, 10, 3.2).lfo (3.4, kToKey).pedal (kTri, kOsc2Pitch, 6.4),
            Maker ("Underwater Bass").osc1 (k4, kSaw, 8).osc2 (k4, 0.2, kSaw, 7).filter (3.9, 7.2, 3, 0)
                .volumeEnv (3, 6, 10, 4.6).lfo (4.4).pedal (kPgm, kFilter, 4.6).pedalPgm (kSmoothed, kToLfoRate),

            // ---- touch and tone
            Maker ("Pillow Bass").osc1 (k4, kTriangle, 9).osc2 (k4, 0.05, kTriangle, 7).filter (4.4, 0, 6, 0.3)
                .filterEnv (4, 6, 6, 5).volumeEnv (3.8, 6.4, 9, 5.2),
            Maker ("Punch Bass").osc1 (k4, kSaw, 9).osc2 (k4, 0.05, kSquare, 5).filter (3.9, 1, 4, 3)
                .filterEnv (0, 3.3, 1.2, 3).volumeEnv (0, 6, 8.5, 3).retrigger(),
            Maker ("Pulse Tower Bass").osc1 (k8, kPulse25, 10).osc2 (k4, 0, kPulse15, 10).osc3 (k2, 0, kPulse35, 8)
                .filter (5.8, 0.5, 4, 0.6).filterEnv (0, 6, 5, 3.4).volumeEnv (0, 6.2, 9.5, 3.2),
            Maker ("Touch Bass").osc1 (k4, kSaw, 8).osc2 (k4, 0.06, kSaw, 5).filter (3.6, 3, 4, 1).filterEnv (0, 5.4, 2, 3.4)
                .volumeEnv (0, 6.2, 9, 3).retrigger().velocityToCutoff (2).velocityToVolume (1),
            Maker ("Wow Bass").osc1 (k4, kSaw, 8).filter (3.4, 6.6, 3, 2).filterEnv (4.9, 5.6, 2, 3.6)
                .volumeEnv (0, 6.2, 9.5, 3.2).retrigger(),
            Maker ("Saw Square Bass").osc1 (k4, 5, 9).filter (6, 2, 5, 0.6).poles (2, 2).filterEnv (0, 5.8, 3.5, 3.4)
                .volumeEnv (0, 6.4, 9, 3.2),
            Maker ("Cellar Drone Bass").osc1 (k8, kSquare, 8).osc2 (k8, 0.09, kSaw, 8).osc3 (k16, 0, kTriangle, 6)
                .filter (3.6, 3, 2, 0.6).filterEnv (7, 7, 6, 6.6).volumeEnv (5.6, 6, 10, 6.8),
            Maker ("Bright Buzz Bass").osc1 (k4, kPulse15, 9).osc2 (k4, 0.1, kSaw, 6).filter (7.6, 2, 3, 0).poles (1, 1)
                .volumeEnv (0, 6, 9.5, 3),
        };
    }
}
