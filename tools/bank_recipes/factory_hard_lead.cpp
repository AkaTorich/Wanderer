// Wanderer: factory sounds 193-256, the harder leads: sync, frequency modulation, the screaming filter, overdrive.
#include "factory_sounds.h"

namespace wanderer
{
    using namespace at;

    std::vector<Preset> hardLeadSounds()
    {
        return {
            // ---- sync: oscillator 2 is restarted by oscillator 1 and swept
            Maker ("Sync Sweep Lead").osc2 (k4, 3, kSaw, 8.5).sync().filter (7.8, 1, 5, 0.4).filterEnv (0, 6.6, 2, 4)
                .volumeEnv (0, 6, 9, 4).pedal (kPgm, kOsc2Pitch, 7.6).pedalPgm (kFilterEnvSource, kToLfoRate)
                .lfo (6.2).vibrato(),
            Maker ("Sync Rise Lead").osc1 (k4, kSaw, 3).osc2 (k4, 1, kSaw, 8.5).sync().filter (8, 0.5, 5, 0)
                .filterEnv (6.8, 6, 10, 4.4).volumeEnv (0, 6, 9.5, 4).pedal (kPgm, kOsc2Pitch, 7.8)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Static Sync Lead").osc2 (k4, 7, kSaw, 9).sync().filter (7.6, 2, 5, 0.6).filterEnv (0, 6, 6, 4)
                .volumeEnv (0, 6, 9.5, 4).glide (3.2).wheel (kMod2, kOsc2Pitch, 7),
            Maker ("Sync Wave Lead").osc2 (k4, 5, kSaw, 9).sync().filter (8.2, 0, 5, 0).volumeEnv (0, 6, 9.5, 4)
                .lfo (3.8).pedal (kTri, kOsc2Pitch, 5.6),
            Maker ("Square Sync Lead").osc1 (k4, kSquare, 4).osc2 (k4, 6, kSquare, 9).sync().filter (7.2, 2.5, 5, 0.8)
                .filterEnv (0, 5.6, 3, 4).volumeEnv (0, 6, 9.5, 4).pedal (kPgm, kOsc2Pitch, 6.2)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Sync Octave Scream").osc2 (k2, 4, kSaw, 9).sync().filter (8.4, 3, 5, 0).poles (2, 2)
                .filterEnv (0, 7.2, 0, 4.6).volumeEnv (0, 6, 9.5, 4).pedal (kPgm, kOsc2Pitch, 8.2)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Sync Robot Lead").osc2 (k4, 8, kPulse25, 9).sync().filter (7.8, 1.5, 5, 0).volumeEnv (0, 6, 10, 3.6)
                .lfo (7.6).pedal (kSampleHold, kOsc2Pitch, 6.4),
            Maker ("Sync Touch Lead").osc1 (k4, kSaw, 2).osc2 (k4, 2, kSaw, 9).sync().filter (7.8, 1, 5, 0)
                .volumeEnv (0, 6, 9.5, 4).pedal (kMod2, kOsc2Pitch, 8, kVelocity).lfo (6.2).vibrato(),

            // ---- frequency modulation: oscillator 3 shakes oscillator 1
            Maker ("FM Metal Lead").osc1 (k4, kTriangle, 8.5).osc3Silent (k2, 7, kTriangle).fm().filter (7.6, 1, 5, 0.6)
                .filterEnv (0, 6, 5, 4).volumeEnv (0, 6, 9, 4).lfo (6.2).vibrato(),
            Maker ("FM Bell Lead").osc1 (k4, kTriangle, 8).osc3Silent (k1, 3, kTriangle).fm().filter (8.4, 0, 5, 0)
                .volumeEnv (0, 7.2, 6, 5).lfo (5.8).vibrato (0.8),
            Maker ("FM Growl Lead").osc1 (k4, kTriangle, 9).osc3Silent (k8, 0, kSaw).fm().filter (6.6, 2.5, 5, 1)
                .filterEnv (0, 6, 4, 4).volumeEnv (0, 6, 9.5, 4).glide (3.4),
            Maker ("FM Clang Lead").osc1 (k4, kSquare, 8).osc3Silent (k4, 6, kSquare).fm().filter (7.4, 1.5, 5, 0.6)
                .poles (2, 2).filterEnv (0, 5.8, 4, 4).volumeEnv (0, 6, 9, 4),
            Maker ("FM Sweep Lead").osc1 (k4, kTriangle, 8.5).osc3Silent (k4, 0, kTriangle).fm().filter (8, 0.5, 5, 0)
                .filterEnv (0, 6.8, 0, 4.4).volumeEnv (0, 6, 9.5, 4).pedal (kPgm, kOsc3Pitch, 8.4)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("FM Siren Lead").osc1 (k4, kTriangle, 8.5).osc3Silent (k4, 4, kSaw).fm().filter (7.8, 1, 5, 0)
                .volumeEnv (0, 6, 10, 4).lfo (4.4).pedal (kTri, kOsc3Pitch, 6.2),
            Maker ("FM Sync Lead").osc1 (k4, kTriangle, 5).osc2 (k4, 5, kSaw, 8).osc3Silent (k2, 0, kTriangle).sync().fm()
                .filter (7.8, 1.5, 5, 0.4).filterEnv (0, 6.2, 3, 4).volumeEnv (0, 6, 9.5, 4),
            Maker ("Ring Mod Lead").osc1 (k4, kTriangle, 9).osc2 (k2, 0, kSquare, 4).osc3Silent (k4, 1.4, kSaw).osc3Free().fm()
                .filter (8, 0.5, 4, 0).poles (2, 2).volumeEnv (0, 6, 9.5, 4),

            // ---- the screaming filter
            Maker ("Screamer").osc1 (k4, kSaw, 7).osc2 (k2, 0.1, kSaw, 5).filter (5.8, 7.6, 7, 1.6).filterEnv (1, 6.6, 5, 4)
                .volumeEnv (0, 6, 9, 4).glide (3.2).lfo (6.6).wheel (kTri, kFilter, 5),
            Maker ("Acid Saw Lead").osc1 (k4, kSaw, 6.5).filter (4.6, 7.4, 4, 2.2).filterEnv (0, 5.2, 1, 3.5)
                .volumeEnv (0, 6, 7, 3).glide (3.6).wheel (kMod2, kFilter, 5.5),
            Maker ("Acid Square Lead").osc1 (k4, kSquare, 6.5).osc2 (k2, 0, kSquare, 3).filter (5, 7.7, 4, 1.8).poles (3, 3)
                .filterEnv (0, 5.8, 2, 3.6).volumeEnv (0, 6, 8, 3).glide (4.2),
            Maker ("Whistling Saw Lead").osc1 (k4, kSaw, 5).filter (kCutoffTwoOctavesUp, 8.5, 10, 0)
                .volumeEnv (0.5, 6, 9.5, 4).glide (3.4).lfo (6.2).vibrato(),
            Maker ("Two Pole Scream").osc1 (k4, kSaw, 7).osc2 (k4, 0.09, kSaw, 6).filter (6.2, 8.6, 6, 1.4).poles (2, 2)
                .filterEnv (0, 6.4, 3, 4).volumeEnv (0, 6, 9.5, 4),
            Maker ("Band Scream").osc1 (k4, kSaw, 9).osc2 (k4, 0.07, kSquare, 7).filter (6, 7.2, 6, 1.6).highLow (2.2)
                .filterEnv (0, 6.6, 3, 4).volumeEnv (0, 6, 9.5, 4).glide (3),
            Maker ("Formant Scream").osc1 (k4, kSaw, 8).filter (6, 7.4, 4, 1).spacing (1).filterEnv (4.6, 6.4, 4, 4)
                .volumeEnv (0, 6, 9.5, 4).retrigger(),
            Maker ("Laser Lead").osc1 (k4, kSaw, 7).filter (4, 7.2, 5, 3.6).filterEnv (0, 4.4, 0, 3.4)
                .volumeEnv (0, 6, 8.5, 3.6).retrigger(),

            // ---- overdrive and grit
            Maker ("Overdriven Saw Lead").osc1 (k4, kSaw, 10).osc2 (k4, 0.06, kSaw, 10).osc3 (k4, -0.05, kSaw, 10)
                .filter (8, 0, 4, 0).poles (1, 1).volumeEnv (0, 6, 9.5, 3.8).lfo (6.2).vibrato(),
            Maker ("Fuzz Square Lead").osc1 (k4, kSquare, 10).osc2 (k8, 0, kSquare, 10).osc3 (k4, 7, kSquare, 9)
                .filter (6.6, 2, 5, 0.6).poles (2, 2).filterEnv (0, 6, 6, 4).volumeEnv (0, 6, 9.5, 3.8),
            Maker ("Buzzsaw Lead").osc1 (k4, kPulse10, 9).osc2 (k4, 0.13, kPulse10, 9).filter (8.6, 0.5, 4, 0)
                .poles (2, 2).volumeEnv (0, 6, 9.5, 3.8).lfo (6.2).vibrato(),
            Maker ("Grit Lead").osc1 (k4, kSaw, 8).osc3Silent (k4, 0.3, kSaw).filter (6.4, 4, 5, 0.6).filterEnv (0, 6, 5, 4)
                .volumeEnv (0, 6, 9.5, 4).pedal (kOsc3, kFilter, 7),
            Maker ("Noise Burn Lead").osc1 (k4, kSaw, 9).osc2 (k4, 0.08, kSquare, 9).noise (6).filter (6.6, 3, 5, 0.8)
                .filterEnv (0, 6, 5, 4).volumeEnv (0, 6, 9.5, 4),
            Maker ("Chainsaw Lead").osc1 (k4, kSaw, 9).osc2 (k4, 0.1, kSaw, 8).osc3Lfo (k1, 5, kSaw).filter (7.4, 1.5, 5, 0)
                .volumeEnv (0, 6, 9.5, 3.8).pedal (kOsc3, kPitch, 2.6),
            Maker ("Rasp Lead").osc1 (k4, kSquare, 8).osc2 (k8, 0.2, kSaw, 0).filter (6.6, 5, 5, 0.4).volumeEnv (0, 6, 9.5, 4)
                .pedal (kPgm, kFilter, 7).pedalPgm (kOsc2Source, kToLfoRate),
            Maker ("Broken Lead").osc1 (k4, kPulse35, 8).noise (2.5).filter (7, 3, 5, 0).volumeEnv (0, 6, 9.5, 3.6)
                .lfo (8.6).pedal (kSampleHold, kWave, 7.6),

            // ---- trance leads
            Maker ("Psy Squelch Lead").osc1 (k4, kSaw, 7).filter (4.6, 6.8, 5, 2.8).filterEnv (0, 4.8, 0, 3.4)
                .volumeEnv (0, 5.6, 0, 3.4).retrigger().glide (2.8),
            Maker ("Goa Lead").osc1 (k4, kSaw, 7.5).osc2 (k4, 7, kSaw, 5).filter (5.4, 5, 5, 1.8).poles (3, 3)
                .filterEnv (0, 5.8, 2, 4).volumeEnv (0, 6.2, 6, 4).retrigger(),
            Maker ("Twisted Lead").osc1 (k4, kSaw, 8).filter (6, 5.6, 5, 0.6).filterEnv (0, 6, 4, 4).volumeEnv (0, 6, 9.5, 4)
                .lfo (8.8).pedal (kTri, kFilter, 5.6),
            Maker ("Alien Voice Lead").osc1 (k4, kPulse25, 8).filter (6, 7, 3, 0).spacing (1.2).volumeEnv (0.5, 6, 10, 4)
                .glide (3.6).lfo (6.4).pedal (kTri, kPgmDest, 6.4).pedalPgm (kNoise, kToSpacing),
            Maker ("Liquid Lead").osc1 (k4, kSaw, 7.5).osc2 (k4, 0.07, kSaw, 6).filter (5.8, 7.2, 5, 0).volumeEnv (0, 6, 10, 4)
                .lfo (6.6).pedal (kPgm, kFilter, 5.6).pedalPgm (kSmoothed, kToLfoRate),
            Maker ("Zap Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.06, kSquare, 6).filter (6.4, 3.5, 5, 1.6).filterEnv (0, 4.2, 0, 3.6)
                .volumeEnv (0, 6, 9, 3.8).retrigger().pedal (kPgm, kPitch, 5.8).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Rise Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.08, kSaw, 7).filter (7, 2, 5, 0).filterEnv (0, 5.4, 0, 3.6)
                .volumeEnv (0, 6, 9.5, 3.8).retrigger().upsideDown().pedal (kPgm, kPitch, 5).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Hoover Lead").osc1 (k8, kPulse35, 9).osc2 (k4, 0.12, kSaw, 9).osc3 (k2, -0.1, kPulse25, 7)
                .filter (7, 1, 4, 0).poles (2, 2).filterEnv (0, 5.2, 0, 4).volumeEnv (1.5, 6, 9.5, 4.4)
                .lfo (5.6).wheelByVelocity().wheel (kTri, kWave, 5.4).pedal (kPgm, kPitch, 2.6)
                .pedalPgm (kFilterEnvSource, kToLfoRate),

            // ---- jumps, stutters and gates
            // oscillator 2 sits a tritone up and the square moves it a tritone each way: the key and its octave
            Maker ("Octave Jump Lead").osc1 (k8, kTriangle, 6).osc2 (k4, 6, kSaw, 9).filter (7, 2, 5, 0)
                .volumeEnv (0, 6, 9.5, 3.6).lfo (7.2, kToKey).pedal (kSq, kOsc2Pitch, 4.08),
            Maker ("Fifth Flip Lead").osc2 (k4, 3.5, kSaw, 9).filter (7.2, 2, 5, 0.4).volumeEnv (0, 6, 9.5, 3.6)
                .lfo (7.8, kToKey).pedal (kSq, kOsc2Pitch, 3.12),
            Maker ("Stutter Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.09, kSaw, 8).filter (7.4, 1.5, 5, 0).volumeEnv (0, 6, 10, 3.4)
                .lfo (8, kToKey).pedal (kSq, kFilter, 9.4),
            Maker ("Clock Gate Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.1, kSaw, 8).filter (2.6, 1.5, 4, 4).filterEnv (0, 4.6, 0, 3)
                .volumeEnv (0, 6, 10, 3.4).filterGate (kGateClock).clock (12),
            Maker ("Clock Pluck Fifths").osc1 (k4, kSquare, 8).osc2 (k4, 7, kSquare, 6).filter (3.4, 5, 4, 3.2).poles (2, 2)
                .filterEnv (0, 5, 0, 3).volumeEnv (0, 6, 10, 3.6).filterGate (kGateClock).clock (24),
            Maker ("Random Gate Lead").osc1 (k4, kSaw, 8).filter (3, 6, 4, 3.4).filterEnv (0, 4.2, 0, 3)
                .volumeEnv (0, 6, 10, 3.4).filterGate (kGateSampleHold).lfo (8).pedal (kSampleHold, kFilter, 4),
            Maker ("Siren Lead").osc1 (k4, kSquare, 8).osc2 (k4, 0.08, kSaw, 6).filter (7, 2.5, 5, 0)
                .volumeEnv (2, 6, 10, 4).lfo (4.8).pedal (kTri, kPitch, 3.6),
            Maker ("Bit Rot Lead").osc1 (k4, kSquare, 8).filter (7.6, 1, 5, 0).poles (2, 2).volumeEnv (0, 6, 9.5, 3.6)
                .lfo (10).pedal (kSampleHold, kPitch, 2.2),

            // ---- big and loud
            Maker ("Wide Saw Wall Lead").osc1 (k4, kSaw, 9).osc2 (k4, 0.28, kSaw, 9).osc3 (k4, -0.26, kSaw, 9)
                .filter (7.8, 0.5, 5, 0.4).poles (2, 2).filterEnv (0, 6, 7, 4.4).volumeEnv (0, 6, 9.5, 4.2),
            Maker ("Falling Filter Lead").osc1 (k4, kSaw, 8).osc2 (k2, 0.05, kSaw, 5).filter (4.4, 6, 5, 2.6)
                .filterEnv (0, 7.6, 0, 5).volumeEnv (0, 6, 10, 4.4).retrigger(),
            Maker ("Glide Scream").osc1 (k4, kSaw, 7.5).osc2 (k4, 0.1, kSquare, 6).filter (6.4, 7, 7, 0.8)
                .filterEnv (0.5, 6.4, 6, 4).volumeEnv (0.5, 6, 9.5, 4).glide (6).lfo (6.2).vibrato(),
            Maker ("Dirty Fifth Lead").osc1 (k4, kPulse25, 10).osc2 (k4, 7, kPulse35, 10).osc3 (k8, 0, kSaw, 8)
                .filter (6.8, 2.5, 5, 0.8).filterEnv (0, 6, 5, 4).volumeEnv (0, 6, 9.5, 4),
            Maker ("Minor Stab Lead").osc1 (k4, kSaw, 9).osc2 (k4, 3, kSaw, 9).osc3 (k4, 7, kSaw, 9).filter (5.6, 2, 5, 2)
                .filterEnv (0, 4.8, 0, 3.6).volumeEnv (0, 5.4, 0, 3.6).retrigger(),
            Maker ("Octave Scream Lead").osc1 (k4, kSaw, 8).osc2 (k1, 0.04, kSaw, 5).osc3 (k2, 0, kSquare, 4)
                .filter (7, 6, 6, 1).filterEnv (0, 6.4, 5, 4).volumeEnv (0, 6, 9.5, 4).lfo (6.4).vibrato(),
            Maker ("Tearing Lead").osc1 (k4, kSaw, 2).osc2 (k4, 6, kSaw, 9).osc3Silent (k4, 0.25, kSquare).sync()
                .filter (7.2, 3, 5, 0).volumeEnv (0, 6, 9.5, 3.8).pedal (kOsc3, kFilter, 6.6),
            Maker ("Howling Lead").osc1 (k4, kSaw, 4).noise (0.6).filter (kCutoffOctaveUp, 8.7, 10, 0)
                .filterEnv (6.6, 6, 10, 4.4).volumeEnv (3, 6, 10, 4.6).glide (4.6).lfo (6)
                .pedal (kTri, kFilter, 1.1, kFilterEnv),

            // ---- insects and voices of machines
            Maker ("Nasal Hard Lead").osc1 (k4, kPulse15, 9).osc2 (k4, 0.07, kSaw, 7).filter (6.6, 5.2, 6, 0.8).highLow (1.4)
                .filterEnv (0, 6.2, 5, 4).volumeEnv (0, 6, 9.5, 4).glide (3),
            Maker ("Wasp Lead").osc1 (k4, kPulse15, 9).osc2 (k4, 0.3, kPulse10, 8).osc3Lfo (k1, 3, kTriangle)
                .filter (7.6, 3, 5, 0).highLow (0.8).volumeEnv (0, 6, 9.5, 3.6).pedal (kOsc3, kWave, 6),
            Maker ("Hornet Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.15, kSaw, 8).osc3Lfo (k1, 2, kTriangle)
                .filter (7.2, 3, 5, 0).volumeEnv (0, 6, 9.5, 3.8).pedal (kOsc3, kPitch, 1.5),
            Maker ("Sub Scream Lead").osc1 (k4, kSaw, 7).osc2 (k8, 0, kTriangle, 9).filter (5.4, 7.6, 5, 1.8)
                .filterEnv (0, 6, 3, 4).volumeEnv (0, 6, 9.5, 4).glide (3.4),
            Maker ("One Pole Scream").osc1 (k4, kSquare, 9).osc2 (k4, 0.1, kSquare, 9).filter (5.6, 9.6, 6, 1.6).poles (1, 1)
                .filterEnv (0, 6.4, 4, 4).volumeEnv (0, 6, 9.5, 4),
            Maker ("Sync Stack Lead").osc1 (k4, kSaw, 6).osc2 (k4, 9, kSaw, 9).osc3 (k4, 0.14, kSaw, 6).sync()
                .filter (7.6, 2, 5, 0.6).filterEnv (0, 6, 6, 4).volumeEnv (0, 6, 9.5, 4).lfo (6.2).vibrato(),
            Maker ("Touch Scream Lead").osc1 (k4, kSaw, 7.5).osc2 (k4, 0.08, kSaw, 6).filter (5.8, 3, 6, 1.2)
                .filterEnv (0, 6.2, 5, 4).volumeEnv (0, 6, 9.5, 4).map (2, kPointVelocityAttack, pointOf (kResonance), 2),
            Maker ("Vowel Morph Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.05, kPulse25, 6).filter (6.8, 6.6, 2, 0).spacing (-1.2)
                .filterEnv (0, 6.6, 3, 4.4).volumeEnv (0.5, 6, 10, 4.2).pedal (kPgm, kPgmDest, 7)
                .pedalPgm (kFilterEnvSource, kToSpacing),
        };
    }
}
