// Wanderer: factory sounds 257-320, plucks, blips and stabs: the short sounds of trance arpeggios. Written to be
// played around C3-C5.
#include "factory_sounds.h"

namespace wanderer
{
    using namespace at;

    std::vector<Preset> pluckSounds()
    {
        return {
            // ---- trance plucks
            Maker ("Saw Pluck").osc1 (k4, kSaw, 7.5).osc2 (k4, 0.07, kSaw, 6).filter (4.4, 2, 5, 2.2).filterEnv (0, 5, 0, 4.6)
                .volumeEnv (0, 6.4, 0, 5).retrigger().velocityToVolume (1),
            Maker ("Square Pluck").osc1 (k4, kSquare, 8).filter (4.8, 3, 6, 1.8).filterEnv (0, 4.6, 0, 4.4)
                .volumeEnv (0, 6, 0, 4.8).retrigger().velocityToVolume (1),
            Maker ("Wet Pluck").osc1 (k4, kSaw, 7).osc2 (k8, 0.05, kSquare, 5).filter (3.6, 7.2, 5, 2.6)
                .filterEnv (0, 5.2, 0, 4.5).volumeEnv (0, 6.4, 0, 5).retrigger(),
            Maker ("Sparkle Pluck").osc1 (k4, kSaw, 7).osc2 (k2, 0.06, kSaw, 6).osc3 (k1, -0.05, kSaw, 5).filter (6, 1.5, 5, 2)
                .poles (2, 2).filterEnv (0, 4.4, 0, 4.4).volumeEnv (0, 5.9, 0, 4.8).retrigger(),
            Maker ("Fifth Pluck").osc1 (k4, kSquare, 7).osc2 (k4, 7, kSaw, 6).filter (4.6, 3.5, 5, 2.2).filterEnv (0, 4.8, 0, 4.4)
                .volumeEnv (0, 6.2, 0, 4.8).retrigger(),
            Maker ("Tin Pluck").osc1 (k4, kSaw, 9).filter (6.6, 5, 6, 1.2).highLow (2.2).filterEnv (0, 4.8, 0, 4.4)
                .volumeEnv (0, 6, 0, 4.8).retrigger(),
            Maker ("Wide Pluck").osc1 (k4, kSaw, 7.5).osc2 (k4, 0.09, kSaw, 7).filter (4.4, 4.5, 5, 2).spacing (1.5)
                .filterEnv (0, 5.2, 0, 4.6).volumeEnv (0, 6.6, 0, 5).retrigger(),
            Maker ("Felt Pluck").osc1 (k4, 1.6, 8).osc2 (k8, 0.03, kTriangle, 5).filter (4.6, 0, 6, 1).filterEnv (2.6, 5.4, 0, 5)
                .volumeEnv (2.6, 6.8, 0, 5.4).retrigger().velocityToVolume (2),

            // ---- blips
            Maker ("Robot Blip").osc1 (k2, kSquare, 8).filter (6.6, 5, 6, 1.4).filterEnv (0, 3.6, 0, 3).volumeEnv (0, 4.4, 0, 3.2)
                .retrigger(),
            Maker ("Droplet").osc1 (k4, kTriangle, 6).filter (kCutoffOctaveUp, 9.6, 10, 0.5).filterEnv (0, 3.6, 0, 3.6)
                .volumeEnv (0, 5.4, 0, 4.4).retrigger(),
            Maker ("Sonar Ping").osc1 (k1, kTriangle, 2).filter (kCutoffTwoOctavesUp, 8.6, 10, 0).volumeEnv (0, 7.6, 0, 6.6)
                .retrigger().volume (8),
            // oscillator 2 starts on the key and jumps an octave up with the LFO's square
            Maker ("Arcade Jump Blip").osc2 (k2, 6, kSquare, 8).filter (8.4, 0, 5, 0).poles (2, 2)
                .volumeEnv (0, 6, 0, 4.4).retrigger().lfo (6, kToKey).pedal (kSq, kOsc2Pitch, 4.08).upsideDown(),
            Maker ("Zap Pluck").osc1 (k4, kSaw, 8).filter (6.6, 4, 5, 1).filterEnv (0, 4, 0, 3.6).volumeEnv (0, 5.4, 0, 3.8)
                .retrigger().pedal (kPgm, kPitch, 7.4).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Rising Chirp Pluck").osc1 (k4, kSquare, 8).filter (7, 3, 5, 0).filterEnv (0, 4.4, 0, 3.6)
                .volumeEnv (0, 5.2, 0, 3.6).retrigger().upsideDown().pedal (kPgm, kPitch, 5.8)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Click Pluck").osc1 (k4, kTriangle, 8).filter (6, 2, 7, 1).poles (2, 2).filterEnv (0, 3, 0, 3)
                .volumeEnv (0, 5.6, 0, 4.2).retrigger().pedal (kPgm, kPgmDest, 9).pedalPgm (kFilterEnvSource, kToNoiseLevel),
            Maker ("Pure Bleep").osc1 (k2, kTriangle, 9).filter (8.4, 0, 5, 0).volumeEnv (0, 5, 0, 3.6).retrigger(),

            // ---- frequency modulation: metal and glass
            Maker ("Metal Pluck").osc1 (k4, kTriangle, 9).osc3Silent (k2, 5, kSaw).fm().filter (6.4, 1, 5, 1.6)
                .filterEnv (0, 4.4, 0, 4).volumeEnv (0, 5.8, 0, 4.4).retrigger(),
            Maker ("Bell Pluck").osc1 (k4, kTriangle, 8).osc3Silent (k2, 6, kTriangle).fm().filter (8, 0, 5, 0.4)
                .filterEnv (0, 6.4, 0, 5.6).volumeEnv (0, 7.2, 0, 6).retrigger().velocityToVolume (2),
            Maker ("Glass Pluck").osc1 (k2, kTriangle, 8).osc3Silent (k1, 2, kTriangle).fm().filter (8.6, 2, 5, 0).highLow (0)
                .volumeEnv (0, 6.6, 0, 5.6).retrigger().velocityToVolume (1),
            Maker ("Clang Pluck").osc1 (k4, kSquare, 8).osc2 (k4, 6.2, kSquare, 8).osc3Silent (k1, 3.3, kSquare).fm()
                .filter (7.4, 4, 4, 0).highLow (2.4).volumeEnv (0, 4.6, 0, 4).retrigger(),
            Maker ("Beating Bell Pluck").osc1 (k4, kTriangle, 8).osc2 (k4, 0.3, kTriangle, 6).osc3Silent (k2, 1.4, kTriangle).fm()
                .filter (7.2, 1, 5, 0.6).filterEnv (0, 6, 0, 5.4).volumeEnv (0, 7, 0, 5.6).retrigger().velocityToVolume (2),
            Maker ("Tine Pluck").osc1 (k4, kTriangle, 8).osc3Silent (k4, 0, kTriangle).fm().filter (5.2, 0, 7, 1.6)
                .filterEnv (0, 5.4, 0, 4.6).volumeEnv (0, 6.8, 0, 5).retrigger().velocityToVolume (2).velocityToCutoff (2),
            Maker ("Thumb Pluck").osc1 (k4, kTriangle, 9).osc2 (k1, 5, kTriangle, 4).filter (5.2, 0, 7, 2.6).filterEnv (0, 3.6, 0, 4)
                .volumeEnv (0, 6.2, 0, 4.6).retrigger().velocityToVolume (2),
            Maker ("High Chime Pluck").osc1 (k1, kTriangle, 8).osc3Silent (k1, 6.6, kTriangle).fm().filter (9, 0, 5, 0)
                .volumeEnv (0, 6.6, 0, 5.6).retrigger().velocityToVolume (2),

            // ---- sync, wave and vowel plucks
            Maker ("Sync Pluck").osc2 (k4, 4, kSaw, 9).sync().filter (7, 1, 5, 0.8).filterEnv (0, 4.6, 0, 4)
                .volumeEnv (0, 5.8, 0, 4.4).retrigger().pedal (kPgm, kOsc2Pitch, 7.6).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Pulse Morph Pluck").osc1 (k4, kSquare, 8).osc2 (k4, 0.05, kSquare, 6).filter (6.4, 1, 5, 0.6)
                .filterEnv (0, 5.2, 0, 4.6).volumeEnv (0, 6.4, 0, 5).retrigger().pedal (kPgm, kWave, 8)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Opening Pluck").osc1 (k4, kSaw, 7.5).osc2 (k4, 0.08, kSquare, 6).filter (7.4, 3, 5, -2.4)
                .filterEnv (0, 5.4, 0, 4.6).volumeEnv (0, 6.6, 0, 5).retrigger(),
            Maker ("Sync Blip").osc1 (k4, kSquare, 3).osc2 (k2, 5, kSquare, 9).sync().filter (8, 2, 5, 0).poles (2, 2)
                .filterEnv (0, 3.6, 0, 3).volumeEnv (0, 4.6, 0, 3.4).retrigger().upsideDown().pedal (kPgm, kOsc2Pitch, 6)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Triangle To Saw Pluck").osc1 (k4, kTriangle, 9).osc2 (k4, 0.05, kTriangle, 7).filter (7.4, 0.5, 5, 0)
                .filterEnv (0, 5, 0, 4.4).volumeEnv (0, 6.4, 0, 4.8).retrigger().pedal (kPgm, kWave, 8.2)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Ring Pluck").osc1 (k4, kTriangle, 5).osc2 (k4, 4.5, kSaw, 8).osc3Silent (k2, 0.5, kTriangle).sync().fm()
                .filter (7, 2, 5, 1).filterEnv (0, 4.6, 0, 4).volumeEnv (0, 5.8, 0, 4.4).retrigger(),
            Maker ("Vowel Pluck").osc1 (k4, kSaw, 8).filter (6.3, 6.6, 2, 0.6).spacing (-0.65).filterEnv (0, 4.8, 0, 4.4)
                .volumeEnv (0, 6, 0, 4.6).retrigger(),
            Maker ("Talking Pluck").osc1 (k4, kPulse25, 8).filter (6.6, 6.8, 2, 0).spacing (-2.6).filterEnv (0, 5, 0, 4.4)
                .volumeEnv (0, 6.2, 0, 4.6).retrigger().pedal (kPgm, kPgmDest, 7.6).pedalPgm (kFilterEnvSource, kToSpacing),

            // ---- chords and stabs
            Maker ("Major Chord Pluck").osc1 (k4, kSaw, 7).osc2 (k4, 4, kSaw, 7).osc3 (k4, 7, kSaw, 7).filter (4.8, 1.5, 5, 2)
                .filterEnv (0, 5, 0, 4.6).volumeEnv (0, 6.2, 0, 5).retrigger(),
            Maker ("Minor Chord Pluck").osc1 (k4, kPulse35, 7).osc2 (k4, 3, kPulse25, 7).osc3 (k4, 7, kSquare, 7)
                .filter (5.2, 2.5, 5, 1.6).poles (2, 2).filterEnv (0, 5.4, 0, 4.6).volumeEnv (0, 6.6, 0, 5).retrigger(),
            Maker ("Seventh Chord Stab").osc1 (k4, kSaw, 8).osc2 (k4, 4, kSaw, 8).osc3 (k2, -2, kSaw, 6).filter (6.2, 1, 5, 1)
                .filterEnv (0, 4.4, 2, 3.4).volumeEnv (0, 4.9, 0, 3.4).retrigger(),
            Maker ("Hollow Octave Stab").osc1 (k4, kSquare, 8).osc2 (k2, 0, kSquare, 6).osc3 (k8, 0, kTriangle, 7).filter (6.6, 0, 5, 0.6)
                .filterEnv (0, 4, 0, 3).volumeEnv (0, 5, 4, 2.6).retrigger(),
            Maker ("Suspended Stab").osc1 (k4, kSaw, 8).osc2 (k4, 5, kSaw, 7).osc3 (k4, 7, kPulse25, 7).filter (5.6, 3, 5, 1.6)
                .spacing (0.8).filterEnv (0, 4.6, 0, 3.6).volumeEnv (0, 5.4, 0, 3.6).retrigger(),
            Maker ("Rave Stab").osc1 (k8, kPulse35, 10).osc2 (k4, 0.14, kSaw, 10).osc3 (k2, -0.12, kSaw, 9).filter (6.8, 1, 4, 0.6)
                .poles (2, 2).filterEnv (0, 4.8, 0, 3.6).volumeEnv (0, 5.6, 0, 3.6).retrigger().pedal (kPgm, kPitch, 2.4)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Fourths Stab").osc1 (k4, kSquare, 8).osc2 (k4, 5, kSquare, 7).osc3 (k2, -2, kTriangle, 7).filter (5.4, 4.5, 5, 1.8)
                .filterEnv (0, 4.4, 0, 3.6).volumeEnv (0, 5.2, 0, 3.6).retrigger(),
            Maker ("Sustained Synth Keys").osc1 (k4, kSaw, 7).osc2 (k4, 0.05, kPulse25, 6).filter (5, 1, 6, 1.6).filterEnv (0, 6, 2.5, 4.6)
                .volumeEnv (0, 7, 3.5, 4.6).retrigger().velocityToVolume (2).velocityToCutoff (1),

            // ---- for arpeggios
            Maker ("Short Saw Arp").osc1 (k4, kSaw, 8).filter (5, 1, 5, 1.6).poles (3, 3).filterEnv (0, 4, 0, 3.4)
                .volumeEnv (0, 4.8, 0, 3.4).retrigger(),
            Maker ("Hollow Arp").osc1 (k4, kSquare, 7).osc2 (k2, 0.04, kTriangle, 5).filter (6.4, 4, 6, 0.6).highLow (0.6)
                .filterEnv (0, 4.4, 0, 3.6).volumeEnv (0, 5.2, 0, 3.8).retrigger(),
            Maker ("Acid Blip Arp").osc1 (k4, kSaw, 6.5).filter (4, 7.6, 5, 2.4).filterEnv (0, 4.2, 0, 3.4)
                .volumeEnv (0, 5, 0, 3.4).retrigger(),
            Maker ("Thin Pulse Arp").osc1 (k4, kPulse10, 9).filter (7, 2, 5, 0.8).highLow (0.8).filterEnv (0, 4.2, 0, 3.4)
                .volumeEnv (0, 4.9, 0, 3.6).retrigger(),
            Maker ("Slide Pluck").osc1 (k4, kSaw, 8).filter (4.6, 4, 5, 2.2).filterEnv (0, 4.8, 0, 4.4).volumeEnv (0, 6.2, 0, 4.8)
                .retrigger().glide (4.6),
            Maker ("Touch Pluck").osc1 (k4, kSaw, 7.5).osc2 (k4, 0.06, kPulse35, 6).filter (3.4, 3, 5, 1.2).filterEnv (0, 5, 0, 4.6)
                .volumeEnv (0, 6.4, 0, 5).retrigger().velocityToCutoff (3).velocityToVolume (2),
            Maker ("Long Ringing Pluck").osc1 (k4, kSaw, 7).osc2 (k2, 0.04, kTriangle, 5).filter (4.4, 2.5, 5, 2.2)
                .filterEnv (0, 7.4, 0, 6.6).volumeEnv (0, 8.4, 0, 7).retrigger(),
            Maker ("Low Octave Pluck").osc1 (k8, kSaw, 8).osc2 (k4, 0.05, kSquare, 5).filter (4.2, 2.5, 4, 2.4).filterEnv (0, 4.8, 0, 4)
                .volumeEnv (0, 6, 0, 4.4).retrigger(),

            // ---- echoes and repeats
            Maker ("Echo Pluck").osc1 (k4, kSaw, 8).osc2 (k4, 0.07, kSaw, 6).filter (3, 2.5, 5, 3.2).filterEnv (0, 4.8, 0, 4)
                .volumeEnv (0, 7.6, 0, 5).retrigger().filterGate (kGateClock).clock (24),
            Maker ("Ratchet Pluck").osc1 (k4, kSquare, 8).filter (3.2, 4, 5, 3).filterEnv (0, 3.8, 0, 3).volumeEnv (0, 6.6, 0, 4.4)
                .retrigger().filterGate (kGateSampleHold).lfo (8.2, kToKey),
            Maker ("Tremolo Pluck").osc1 (k4, kSaw, 8).osc2 (k4, 0.12, kPulse25, 6).filter (6.2, 1, 6, 0.6).highLow (-1)
                .volumeEnv (0, 7, 0, 4.6).retrigger().lfo (8.3, kToKey).pedal (kSq, kPgmDest, 9).pedalPgm (kNoise, kToLevel1),
            Maker ("Gated Chord Sixteenths").osc1 (k4, kSaw, 8).osc2 (k4, 3, kSaw, 7).osc3 (k4, 7, kSaw, 7).filter (2.8, 2, 4, 3.4)
                .filterEnv (0, 4.4, 0, 3).volumeEnv (0, 6, 10, 3.4).filterGate (kGateClock).clock (12),
            Maker ("Random Rain Pluck").osc1 (k2, kTriangle, 9).osc2 (k1, 0, kSquare, 2).filter (2.6, 5, 0, 4).filterEnv (0, 4.2, 0, 3)
                .volumeEnv (0, 6, 10, 4).filterGate (kGateSampleHold).lfo (7).pedal (kSampleHold, kPitch, 5),
            // the repeats come faster as the note dies away
            Maker ("Bouncing Pluck").osc1 (k4, kTriangle, 9).osc2 (k2, 0, kSquare, 3).filter (3, 3, 5, 3.4).filterEnv (0, 3.8, 0, 3)
                .volumeEnv (0, 8, 0, 4.4).retrigger().filterGate (kGateSampleHold).lfo (5.2, kToKey).upsideDown()
                .pedal (kPgm, kPgmDest, 7).pedalPgm (kAmpEnvSource, kToLfoRate),
            Maker ("Stutter Pluck").osc1 (k4, kSaw, 8).osc2 (k4, 0.08, kSaw, 7).filter (6.8, 1.5, 5, 0).volumeEnv (0, 6.6, 0, 4)
                .retrigger().lfo (8.6, kToKey).pedal (kSq, kFilter, 9.4),
            Maker ("Clock Octave Echo").osc1 (k4, kSquare, 8).osc2 (k2, 0, kSquare, 5).filter (3, 5, 5, 3).poles (2, 2)
                .filterEnv (0, 4.6, 0, 3.6).volumeEnv (0, 8, 0, 5).retrigger().filterGate (kGateClock).clock (16),

            // ---- odd ones
            Maker ("Rubber Band").osc1 (k4, kSaw, 8).filter (4.8, 3, 5, 1.4).filterEnv (0, 6.2, 0, 5).volumeEnv (0, 6.6, 0, 5)
                .retrigger().pedal (kPgm, kPitch, 2.9).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Spring").osc1 (k4, kTriangle, 9).osc2 (k2, 0, kSquare, 3).filter (6, 5, 6, 0.4).filterEnv (0, 6.4, 0, 5)
                .volumeEnv (0, 6.8, 0, 5).retrigger().lfo (7.4, kToKey).pedal (kTri, kPitch, 3.4, kFilterEnv),
            Maker ("Bottle Pluck").noise (10).filter (kCutoffTwoOctavesUp, 8.3, 10, 0.6).filterEnv (0, 4, 0, 4)
                .volumeEnv (2, 6, 0, 4.6).retrigger(),
            Maker ("Buzz Pluck").osc1 (k4, kTriangle, 9).osc2 (k1, 5, kTriangle, 3).osc3Silent (k8, 0.3, kSaw)
                .filter (5.6, 2, 7, 1.6).filterEnv (0, 4.4, 0, 4).volumeEnv (0, 6.2, 0, 4.6).retrigger()
                .pedal (kOsc3, kFilter, 5.4, kFilterEnv),
            Maker ("Breathy Pluck").osc1 (k4, 1.2, 9).noise (4).filter (6.8, 3, 8, 1).highLow (-0.4).filterEnv (0, 4.6, 0, 4)
                .volumeEnv (1.5, 6, 0, 4.6).retrigger(),
            Maker ("Twang Pluck").osc1 (k4, kSaw, 8).filter (5.2, 4.5, 6, 2).filterEnv (0, 5.2, 0, 4.6).volumeEnv (0, 6.9, 0, 5)
                .retrigger().velocityToVolume (2).pedal (kPgm, kPitch, 1.5).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Wood Knock Pluck").osc1 (k4, kTriangle, 10).filter (4.6, 2, 7, 1.4).filterEnv (0, 3.6, 0, 3.6)
                .volumeEnv (0, 5.4, 0, 4).retrigger().velocityToVolume (2).pedal (kPgm, kPitch, 2.4)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Crystal Pluck").osc1 (k1, kSaw, 7).osc2 (k1, 0.1, kSaw, 7).filter (7.6, 3, 5, 1).poles (2, 2)
                .filterEnv (0, 4.6, 0, 4.6).volumeEnv (0, 6, 0, 5).retrigger(),
        };
    }
}
