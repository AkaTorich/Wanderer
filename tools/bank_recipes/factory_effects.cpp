// Wanderer: factory sounds 385-448, effects. Hold a key; most of them unfold by themselves.
#include "factory_sounds.h"

namespace wanderer
{
    using namespace at;

    std::vector<Preset> effectSounds()
    {
        return {
            // ---- rises and falls
            Maker ("Noise Riser").noise (9).filter (2.5, 5.5, 0, 4).filterEnv (8.2, 5, 10, 5).volumeEnv (7.4, 5, 10, 5),
            Maker ("Tone Riser").osc1 (k4, kSaw, 8).osc2 (k4, 0.14, kSaw, 8).filter (5, 2, 5, 1.6).filterEnv (8.6, 5, 10, 5)
                .volumeEnv (7, 5, 10, 5).pedal (kPgm, kPitch, 8.2).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Sync Riser").osc1 (k8, kSaw, 3).osc2 (k8, 0, kSaw, 9).sync().filter (8, 1, 0, 0).filterEnv (8.4, 5, 10, 5)
                .volumeEnv (6, 5, 10, 5).pedal (kPgm, kOsc2Pitch, 9.6).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Resonant Riser").noise (4).filter (3, 10, 0, 3.4).filterEnv (8.6, 5, 10, 5).volumeEnv (6.6, 5, 10, 5)
                .volume (8),
            Maker ("Falling Whistle").osc1 (k1, kTriangle, 8).osc2 (k1, 0.1, kSquare, 2).filter (9, 0, 0, 0)
                .filterEnv (8.6, 5, 10, 5).volumeEnv (2, 8.8, 0, 5).upsideDown().pedal (kPgm, kPitch, 8.2)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Noise Fall").noise (9).filter (9.4, 4, 0, -3.6).filterEnv (8.4, 5, 10, 6).volumeEnv (0, 8.6, 0, 6),
            Maker ("Power Down").osc1 (k4, kSaw, 8).osc2 (k4, 0.1, kSquare, 7).filter (7.4, 1, 3, -1.6).filterEnv (8, 5, 10, 6)
                .volumeEnv (0, 8.2, 0, 6).upsideDown().pedal (kPgm, kPitch, 9.4).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Dive Bomb").osc1 (k8, kSaw, 3).osc2 (k4, 7, kSaw, 9).sync().filter (8.4, 2, 0, 0).filterEnv (0, 7.8, 0, 6)
                .volumeEnv (0, 8, 0, 6).pedal (kPgm, kOsc2Pitch, 9.2).pedalPgm (kFilterEnvSource, kToLfoRate),

            // ---- sirens, twisters and squelches
            Maker ("Siren Sweep").osc1 (k2, kSquare, 8).filter (7.4, 2, 4, 0).volumeEnv (2, 6, 10, 4).lfo (4.6)
                .pedal (kTri, kPitch, 4.4),
            Maker ("Two Tone Siren").osc2 (k2, 2.5, kPulse35, 9).filter (7.6, 1, 4, 0).highLow (-0.4).volumeEnv (1, 6, 10, 3.6)
                .lfo (3.5, kToKey).pedal (kSq, kOsc2Pitch, 2.635),
            Maker ("Slow Wide Siren").osc1 (k4, kSaw, 8).osc2 (k4, 0.2, kSaw, 6).filter (6.6, 3, 6, 0).volumeEnv (6, 6, 10, 6.4)
                .lfo (0.6, kToKey).pedal (kTri, kPitch, 5.6),
            // the filter's envelope, started again by the LFO, is the ramp the pitch climbs
            Maker ("Rising Alarm").osc1 (k4, kSaw, 8).filter (7, 3.5, 4, 0).filterEnv (6.1, 0, 0, 0).volumeEnv (0, 6, 10, 3)
                .filterGate (kGateSampleHold).lfo (4.2).pedal (kPgm, kPitch, 5.8).pedalPgm (kFilterEnvSource, kToLfoRate),
            // the wobble speeds up as the filter's envelope rises
            Maker ("Twister Up").osc1 (k4, kSaw, 8).osc2 (k4, 0.1, kSquare, 6).filter (4.6, 5, 4, 1.8).filterEnv (8.4, 5, 10, 5)
                .volumeEnv (2, 6, 10, 4.4).lfo (4).pedal (kTri, kPitch, 4).wheelByVelocity().wheel (kPgm, kPgmDest, 9)
                .wheelPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Twister Down").osc1 (k2, kSquare, 8).osc2 (k4, 0.1, kSaw, 6).filter (8, 5, 4, -1.8).filterEnv (8.2, 5, 10, 5)
                .volumeEnv (0, 8.6, 0, 5).lfo (8.2).pedal (kTri, kPitch, 4.4).upsideDown().wheelByVelocity()
                .wheel (kPgm, kPgmDest, 9).wheelPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Squelch Sweep").osc1 (k8, kSaw, 8).noise (2).filter (5.4, 7.6, 0, 0).volumeEnv (3, 6, 10, 5)
                .lfo (1.6, kToKey).pedal (kTri, kFilter, 6.6),
            Maker ("Acid Blip Rain").osc1 (k2, kSaw, 8).filter (3, 7.8, 0, 3.4).filterEnv (0, 3.8, 0, 3).volumeEnv (0, 6, 10, 3)
                .filterGate (kGateSampleHold).lfo (8).pedal (kSampleHold, kPitch, 4),

            // ---- space
            Maker ("Saucer Hover").osc1 (k4, kTriangle, 8).osc2 (k2, 7, kTriangle, 3)
                .filter (7.4, 2, 5, 0).volumeEnv (4, 6, 10, 5.4).lfo (5.6).pedal (kTri, kPitch, 3.4),
            Maker ("Laser Zap").osc1 (k2, kSaw, 8).filter (7.6, 5, 0, 0).filterEnv (0, 4.6, 0, 3).volumeEnv (0, 5, 0, 3)
                .retrigger().pedal (kPgm, kPitch, 8.6).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Ray Gun").osc1 (k2, kSquare, 8).filter (8, 3, 0, 0).filterEnv (0, 4.2, 0, 3).volumeEnv (0, 6, 10, 2.6)
                .filterGate (kGateSampleHold).lfo (7).pedal (kPgm, kPitch, 8).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Computer Thinking").osc1 (k2, kSquare, 8).filter (8, 2, 4, 0).poles (2, 2).volumeEnv (0, 6, 10, 2.4)
                .lfo (7.8).pedal (kSampleHold, kPitch, 6.4),
            Maker ("Droid Chatter").osc1 (k2, kTriangle, 8).osc2 (k1, 0, kSquare, 3).filter (4.4, 6, 4, 2.4)
                .filterEnv (0, 4.4, 0, 3).volumeEnv (0, 6, 10, 2.6).filterGate (kGateSampleHold).lfo (7.2)
                .pedal (kPgm, kPitch, 7).pedalPgm (kSmoothed, kToLfoRate),
            Maker ("Warp Drive").osc1 (k8, kSaw, 8).osc2 (k8, 0.2, kSaw, 8).filter (4.4, 5, 0, 2).filterEnv (8.2, 5, 10, 5.6)
                .volumeEnv (4, 6, 10, 5.6).lfo (4.6).pedal (kPgm, kPgmDest, 8.4).pedalPgm (kFilterEnvSource, kToLfoRate)
                .wheelByVelocity().wheel (kTri, kFilter, 5.6),
            Maker ("Tractor Beam").osc1 (k4, kSaw, 2).osc2 (k4, 5, kSaw, 9).osc3Lfo (k2, 2, kTriangle).sync()
                .filter (7.6, 3, 0, 0).volumeEnv (3, 6, 10, 4.6).pedal (kOsc3, kOsc2Pitch, 5.4),
            Maker ("Black Hole").osc1 (k8, kSaw, 8).osc2 (k8, 0.3, kSquare, 7).noise (3).filter (6, 7, 0, -1.2)
                .filterEnv (9.6, 5, 10, 7).volumeEnv (5, 6, 10, 7.4).upsideDown().pedal (kPgm, kPitch, 8)
                .pedalPgm (kFilterEnvSource, kToLfoRate),

            // ---- wind, noise and the night forest
            Maker ("Wind").noise (9).filter (5.6, 5, 0, 0).highLow (1.4).volumeEnv (6.4, 6, 10, 6.8).lfo (1.2)
                .pedal (kTri, kFilter, 4.4),
            Maker ("Noise Whoosh").noise (9).filter (3.6, 4.5, 0, 3).highLow (1.8).filterEnv (6.8, 7.2, 0, 6)
                .volumeEnv (6, 7.4, 0, 6).retrigger(),
            Maker ("Thunder").noise (10).osc1 (k32, kSaw, 6).filter (3.6, 0, 0, 2.4).poles (2, 2).filterEnv (0, 7, 0, 6.6)
                .volumeEnv (0, 8.4, 0, 7).lfo (7).pedal (kPgm, kPgmDest, 7).pedalPgm (kSmoothed, kToNoiseLevel),
            Maker ("Reverse Cymbal").noise (9).filter (9.6, 2, 0, 0).highLow (2).poles (2, 2).volumeEnv (7.6, 5, 10, 3)
                .retrigger(),
            Maker ("Cricket").osc1 (k1, kPulse10, 9).filter (9, 6, 0, 0).highLow (2.4).volumeEnv (0, 6, 10, 2.6)
                .lfo (8.6, kToKey).pedal (kSq, kPgmDest, 10).pedalPgm (kNoise, kToLevel1),
            Maker ("Bird Song").noise (0.4).filter (7.6, 8.8, 4, 1.4).filterEnv (3, 4.6, 3, 4).volumeEnv (2, 6, 10, 3.6)
                .filterGate (kGateSampleHold).lfo (6.5).pedal (kPgm, kFilter, 4).pedalPgm (kSmoothed, kToLfoRate).volume (8),
            Maker ("Frog Croak").osc1 (k16, kSaw, 9).filter (5.4, 7, 0, 0).spacing (1).volumeEnv (0, 6, 10, 3)
                .lfo (7.4, kToKey).pedal (kSq, kPgmDest, 10).pedalPgm (kNoise, kToLevel1),
            Maker ("Slow Heartbeat").osc1 (k16, kTriangle, 10).filter (1.5, 0, 0, 3.4).filterEnv (0, 4.6, 0, 3)
                .volumeEnv (0, 6, 10, 3).filterGate (kGateSampleHold).lfo (3.1),

            // ---- machines
            Maker ("Engine Idle").osc1 (k16, kSaw, 9).osc2 (k16, 0.3, kSquare, 7).osc3Lfo (k2, 3, kSaw).filter (4.8, 3, 0, 0)
                .volumeEnv (2, 6, 10, 4).pedal (kOsc3, kFilter, 5.4),
            Maker ("Helicopter").noise (9).osc1 (k16, kSaw, 4).filter (3.6, 2, 0, 0).volumeEnv (4, 6, 10, 5).lfo (6.9)
                .pedal (kTri, kFilter, 6.2),
            Maker ("Motor Rev").osc1 (k16, kSaw, 9).osc2 (k16, 0.15, kPulse25, 7).osc3Lfo (k1, 2, kSaw).filter (5.4, 2, 3, 0.6)
                .filterEnv (7.6, 7, 6, 6.6).volumeEnv (2, 6, 10, 5).pedal (kPgm, kPitch, 7).pedalPgm (kFilterEnvSource, kToLfoRate)
                .wheelByVelocity().wheel (kOsc3, kFilter, 5),
            Maker ("Static Crackle").noise (4).filter (8, 3, 0, 0).highLow (1).volumeEnv (0, 6, 10, 3).lfo (9.4)
                .pedal (kSampleHold, kPgmDest, 9).pedalPgm (kNoise, kToNoiseLevel),
            Maker ("Radio Tuning").noise (5).filter (6.5, 8.3, 0, 0).volumeEnv (2, 6, 10, 4).lfo (4)
                .pedal (kPgm, kFilter, 6).pedalPgm (kSmoothed, kToLfoRate).volume (8),
            Maker ("Modem").osc1 (k2, kSquare, 7).osc2 (k2, 7, kSquare, 6).noise (2).filter (8.2, 1, 0, 0).highLow (0.6)
                .volumeEnv (0, 6, 10, 2).lfo (9.2).pedal (kSampleHold, kPitch, 5),
            Maker ("Noise Chug").noise (9).filter (3, 2, 0, 3.6).filterEnv (0, 4.8, 0, 3).volumeEnv (0, 6, 10, 3.4)
                .filterGate (kGateSampleHold).lfo (6),
            Maker ("Drill").osc1 (k4, kSaw, 9).osc3Lfo (k1, 6, kSquare).filter (7.6, 2, 0, 0).poles (2, 2)
                .volumeEnv (0, 6, 10, 2.4).pedal (kOsc3, kPitch, 3),

            // ---- music from chance, and dread
            Maker ("Random Notes").osc1 (k4, kTriangle, 9).osc2 (k2, 0, kSquare, 2).filter (7, 1, 5, 0).volumeEnv (0, 6, 10, 3.6)
                .lfo (6.6).pedal (kSampleHold, kPitch, 4.1),
            Maker ("Wind Chimes").osc1 (k1, kTriangle, 9).osc3Silent (k1, 5, kTriangle).fm().filter (2.4, 1, 0, 4.4)
                .filterEnv (0, 6, 0, 5).volumeEnv (0, 6, 10, 6).filterGate (kGateSampleHold).lfo (5.6)
                .pedal (kSampleHold, kPitch, 5),
            Maker ("Water Drops").osc1 (k1, kTriangle, 9).filter (2, 7.6, 0, 4).filterEnv (0, 4, 0, 3).volumeEnv (0, 6, 10, 4)
                .filterGate (kGateSampleHold).lfo (5.9).pedal (kSampleHold, kPitch, 6),
            Maker ("Horror Sting").osc1 (k4, kSaw, 10).osc2 (k4, 1, kSaw, 10).osc3 (k4, 6, kSaw, 10).filter (6.6, 3, 4, 1)
                .filterEnv (0, 7.4, 0, 6.4).volumeEnv (0, 7.8, 0, 6.6).lfo (6.6).pedal (kTri, kPitch, 1.8, kFilterEnv),
            Maker ("Rising Dread").osc1 (k8, kSaw, 8).osc2 (k8, 1, kSaw, 7).osc3 (k4, 6, kSaw, 5).filter (4.4, 4, 3, 1.4)
                .filterEnv (9.4, 5, 10, 6.6).volumeEnv (6.6, 6, 10, 6.8).pedal (kPgm, kPitch, 2.4)
                .pedalPgm (kFilterEnvSource, kToLfoRate).lfo (7.4).wheelByVelocity().wheel (kTri, kPgmDest, 6)
                .wheelPgm (kNoise, kToLevel1),
            Maker ("Tension Drone").osc1 (k8, kSaw, 8).osc2 (k8, 1, kSaw, 8).filter (4.6, 6, 0, 0).volumeEnv (6, 6, 10, 7)
                .lfo (1).pedal (kTri, kFilter, 3.4),
            Maker ("Ghost Whistle").noise (0.4).filter (6.2, 8.8, 5, 0).volumeEnv (7, 7, 10, 7).lfo (3.2)
                .pedal (kPgm, kFilter, 3).pedalPgm (kSmoothed, kToLfoRate).volume (8),
            Maker ("Banshee").osc1 (k2, kSaw, 6).noise (3).filter (7.4, 8.2, 5, -1).filterEnv (0, 8, 0, 6).volumeEnv (3, 8.2, 0, 6)
                .pedal (kPgm, kPitch, 6).pedalPgm (kFilterEnvSource, kToLfoRate).lfo (6.4).wheelByVelocity()
                .wheel (kTri, kPitch, 2.2),

            // ---- hits, zips and pops
            Maker ("Explosion").noise (10).osc1 (k32, kSaw, 10).filter (6, 1, 0, 2).poles (2, 2).filterEnv (0, 7.4, 0, 7)
                .volumeEnv (0, 8.2, 0, 7.4).retrigger(),
            Maker ("Gunshot").noise (10).osc1 (k16, kTriangle, 8).filter (8, 0, 0, 2).poles (2, 2).filterEnv (0, 4, 0, 4)
                .volumeEnv (0, 5.2, 0, 4.6).retrigger().pedal (kPgm, kPitch, 7).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Long Laser Fall").osc1 (k1, kSquare, 8).filter (6, 6, 8, 2).filterEnv (0, 7, 0, 5).volumeEnv (0, 7.2, 0, 5)
                .retrigger().pedal (kPgm, kPitch, 10).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Zipper").osc1 (k4, kPulse15, 9).osc3Lfo (k1, 4, kSaw).filter (5.4, 3, 0, 0).filterEnv (6, 3, 0, 3)
                .volumeEnv (0, 6.2, 0, 3).retrigger().pedal (kOsc3, kFilter, 8).wheelByVelocity().wheel (kPgm, kPitch, 7)
                .wheelPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Whip").noise (9).filter (4, 5, 0, 3).highLow (2.4).filterEnv (4.4, 3, 0, 3).volumeEnv (3.6, 4.4, 0, 3.6)
                .retrigger(),
            Maker ("Bubble Pop").osc1 (k4, kTriangle, 5).filter (5, 9.8, 0, 1.5).filterEnv (4.2, 3, 0, 3)
                .volumeEnv (0, 4.6, 0, 3.4).retrigger(),
            Maker ("Jaw Harp").osc1 (k8, kSaw, 7).filter (5.4, 7.6, 0, 0).filterEnv (0, 6.6, 0, 5).volumeEnv (0, 6.8, 0, 5)
                .retrigger().lfo (6.8, kToKey).pedal (kTri, kFilter, 5.4, kFilterEnv),
            Maker ("Howling Wind").noise (9).filter (5.6, 7.9, 0, 0).volumeEnv (6.6, 6, 10, 7).lfo (2.6)
                .pedal (kPgm, kFilter, 4.6).pedalPgm (kSmoothed, kToLfoRate),

            // ---- creatures and textures
            Maker ("Robot Talk").osc1 (k8, kPulse25, 9).filter (6, 7, 0, 0).spacing (-1).volumeEnv (0, 6, 10, 3).lfo (6.6)
                .pedal (kSampleHold, kPgmDest, 7).pedalPgm (kNoise, kToSpacing).wheelByVelocity()
                .wheel (kSampleHold, kFilter, 3.6),
            Maker ("Alien Chatter").osc1 (k4, kSaw, 2).osc2 (k4, 6, kSaw, 9).sync().filter (7.6, 4, 0, 0).volumeEnv (0, 6, 10, 3)
                .lfo (7.6).pedal (kPgm, kOsc2Pitch, 7).pedalPgm (kSmoothed, kToLfoRate),
            Maker ("Monster Growl").osc1 (k16, kSaw, 9).osc2 (k16, 0.2, kPulse25, 8).osc3Lfo (k1, 3, kSaw)
                .filter (5.2, 6, 0, 0).spacing (1).volumeEnv (3, 6, 10, 4.6).glide (5).pedal (kOsc3, kFilter, 5.6),
            Maker ("Meow").osc1 (k4, kSaw, 7).osc2 (k4, 0.05, kPulse25, 5).filter (4.8, 7, 5, 1.4).filterEnv (6, 6.4, 0, 5)
                .volumeEnv (4, 7, 6, 5).retrigger().pedal (kPgm, kPitch, 3).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Underwater").noise (6).osc1 (k8, kTriangle, 3).filter (4, 7.4, 0, 0).volumeEnv (5, 6, 10, 6).lfo (5)
                .pedal (kPgm, kFilter, 4).pedalPgm (kSmoothed, kToLfoRate),
            Maker ("Endless Drone").osc1 (k8, kSaw, 8).osc2 (k8, 7, kSaw, 6).osc3 (k16, 0, kSquare, 6).filter (5.2, 4, 0, 0)
                .spacing (0.7).volumeEnv (6.6, 6, 10, 7.4).lfo (0.6).pedal (kTri, kPgmDest, 6).pedalPgm (kNoise, kToSpacing),
            Maker ("Teleport").osc1 (k2, kTriangle, 8).osc2 (k1, 0, kSquare, 3).filter (4, 5, 0, 3).filterEnv (7.4, 5, 10, 5)
                .volumeEnv (0, 7.6, 0, 5).retrigger().lfo (9.6).pedal (kSampleHold, kPitch, 7),
            Maker ("Bee Swarm").osc1 (k4, kSaw, 8).osc2 (k4, 0.4, kSaw, 8).osc3 (k4, -0.5, kSaw, 8).filter (6.6, 3, 4, 0)
                .highLow (1).volumeEnv (4, 6, 10, 5).lfo (8).pedal (kPgm, kPitch, 1.8).pedalPgm (kSmoothed, kToLfoRate),
        };
    }
}
