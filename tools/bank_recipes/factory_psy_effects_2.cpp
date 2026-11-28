// Wanderer: the Psy Effects bank, sounds 65-128: rhythms run by the clock, drones, impacts, wobbles, chaos from
// frequency modulation, winds, creatures and transitions. Hold a key; most of them unfold by themselves.
#include "factory_sounds.h"

namespace wanderer
{
    using namespace at;

    std::vector<Preset> psyEffectSoundsTwo()
    {
        return {
            // ---- rhythms run by the clock. A source set to level 0 is silent until the filter's envelope, started
            // again on every tick, lets it through.
            Maker ("Sixteenth Hats").noise (0).filter (9, 2, 0, 2).highLow (2.4).poles (2, 2).filterEnv (0, 3.6, 0, 2.6)
                .volumeEnv (0, 6, 10, 2.6).filterGate (kGateClock).clock (12).pedal (kPgm, kPgmDest, 10)
                .pedalPgm (kFilterEnvSource, kToNoiseLevel),
            // swells into every beat and is cut off
            Maker ("Offbeat Noise").noise (0).filter (7, 3, 0, 1.5).highLow (1.2).filterEnv (5.4, 3, 0, 3)
                .volumeEnv (0, 6, 10, 3).filterGate (kGateClock).clock (48).pedal (kPgm, kPgmDest, 10)
                .pedalPgm (kFilterEnvSource, kToNoiseLevel),
            Maker ("Trance Gate Saw").osc1 (k4, kSaw, 0).osc2 (k4, 7, kSaw, 0).filter (7, 2, 3, 0).filterEnv (0, 4, 6, 3)
                .volumeEnv (0, 6, 10, 3.4).filterGate (kGateClock).clock (12).pedal (kPgm, kPgmDest, 10)
                .pedalPgm (kFilterEnvSource, kToLevel1).wheelByVelocity().wheel (kPgm, kPgmDest, 10)
                .wheelPgm (kFilterEnvSource, kToLevel2),
            Maker ("Triplet Blips").osc1 (k1, kTriangle, 0).filter (9, 0, 0, 0).filterEnv (0, 3.6, 0, 2.6)
                .volumeEnv (0, 6, 10, 3).filterGate (kGateClock).clock (16).pedal (kPgm, kPgmDest, 10)
                .pedalPgm (kFilterEnvSource, kToLevel1).wheelByVelocity().wheel (kPgm, kPitch, 3)
                .wheelPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Clock Squelch Run").osc1 (k8, kSaw, 8).filter (3.4, 7.8, 0, 3.6).filterEnv (0, 4.2, 0, 3)
                .volumeEnv (0, 6, 10, 3.2).filterGate (kGateClock).clock (12).lfo (7.2, kToClock)
                .pedal (kSampleHold, kPitch, 3.5),
            Maker ("Gated Noise Sweep").noise (9).filter (5, 6, 0, 3).filterEnv (0, 3.8, 0, 2.6).volumeEnv (0, 6, 10, 3)
                .filterGate (kGateClock).clock (12).lfo (1).pedal (kTri, kFilter, 5),
            Maker ("Dotted Echo Blip").osc1 (k2, kSquare, 0).filter (7.6, 3, 0, 1).filterEnv (0, 4.6, 0, 3)
                .volumeEnv (0, 6, 10, 3.6).filterGate (kGateClock).clock (36).pedal (kPgm, kPgmDest, 10)
                .pedalPgm (kFilterEnvSource, kToLevel1).lfo (4, kToClock).wheelByVelocity().wheel (kSq, kPgmDest, 9)
                .wheelPgm (kNoise, kToPan),
            Maker ("Machine Loop").osc1 (k16, kSaw, 4).osc2 (k8, 5, kSaw, 9).sync().filter (4, 5, 0, 3.4)
                .filterEnv (0, 5, 0, 3).volumeEnv (0, 6, 10, 3.4).filterGate (kGateClock).clock (24)
                .pedal (kPgm, kOsc2Pitch, 6).pedalPgm (kFilterEnvSource, kToLfoRate),

            // ---- drones
            Maker ("Dark Matter").osc1 (k32, kSaw, 9).osc2 (k16, 0.08, kSaw, 8).osc3 (k16, 7, kSquare, 5)
                .filter (4, 5.5, 0, 0).volumeEnv (6.6, 6, 10, 7.4).lfo (0.4).pedal (kTri, kFilter, 3),
            Maker ("Shimmer Drone").osc1 (k2, kTriangle, 7).osc2 (k1, 0.06, kTriangle, 6).osc3 (k2, 7, kTriangle, 5)
                .filter (8.6, 0, 0, 0).volumeEnv (6.8, 6, 10, 7.4).lfo (5.2).pedal (kPgm, kPgmDest, 6)
                .pedalPgm (kSmoothed, kToPan),
            Maker ("Organ Drone").osc1 (k16, kPulse35, 8).osc2 (k8, 7, kPulse25, 6).osc3 (k4, 0, kPulse35, 5)
                .filter (6.4, 1, 0, 0).poles (2, 2).volumeEnv (6, 6, 10, 7).lfo (1.4).pedal (kTri, kWave, 3.4),
            Maker ("Chanting Drone").osc1 (k16, kSaw, 10).osc2 (k16, 0.05, kPulse25, 7).filter (5.6, 7.2, 0, 0).spacing (-1.6)
                .volumeEnv (6, 6, 10, 7).lfo (0.8).pedal (kTri, kPgmDest, 5).pedalPgm (kNoise, kToSpacing),
            Maker ("Wind Tunnel").noise (8).osc1 (k32, kSaw, 8).filter (4.6, 6.6, 0, 0).highLow (0.6)
                .volumeEnv (6.4, 6, 10, 7).lfo (2).pedal (kPgm, kFilter, 3.4).pedalPgm (kSmoothed, kToLfoRate),
            Maker ("Beating Drone").osc1 (k8, kTriangle, 9).osc2 (k8, 0.35, kTriangle, 9).osc3 (k16, 0, kTriangle, 8)
                .filter (7, 0, 0, 0).volumeEnv (6, 6, 10, 7),
            Maker ("FM Drone").osc1 (k8, kTriangle, 9).osc2 (k16, 0, kSaw, 5).osc3Silent (k8, 6.5, kTriangle).osc3Free().fm()
                .filter (6, 3, 0, 0).volumeEnv (6.4, 6, 10, 7.2).lfo (0.5).pedal (kTri, kOsc3Pitch, 1.5),
            // the two filters sing a fifth apart and wander
            Maker ("Singing Drone").noise (1).filter (4.6, 10, 0, 0).spacing (0.583).volumeEnv (6.6, 6, 10, 7).lfo (4.4)
                .pedal (kPgm, kFilter, 1.4).pedalPgm (kSmoothed, kToLfoRate).volume (8),

            // ---- impacts
            Maker ("Deep Impact").osc1 (k16, kTriangle, 10).noise (8).filter (5, 2, 0, 3).filterEnv (0, 6.4, 0, 6.6)
                .volumeEnv (0, 8.4, 0, 7).retrigger().pedal (kPgm, kPitch, 6.5).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Metal Hit").osc1 (k4, kTriangle, 9).osc2 (k2, 3.3, kSquare, 5).osc3Silent (k4, 5.3, kSquare).osc3Free()
                .fm().filter (8, 2, 0, 1).poles (2, 2).filterEnv (0, 6.6, 0, 6).volumeEnv (0, 7.8, 0, 6.4).retrigger(),
            Maker ("Sub Boom").osc1 (k16, kTriangle, 10).filter (4, 0, 0, 2).filterEnv (0, 5, 0, 5)
                .volumeEnv (0, 8, 0, 6.6).retrigger().pedal (kPgm, kPitch, 4.6).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Reverse Impact").noise (9).osc1 (k16, kSaw, 8).filter (3, 3, 0, 4.6).filterEnv (7.6, 3, 0, 3)
                .volumeEnv (7.6, 3.4, 0, 3.4).retrigger(),
            Maker ("Door Slam").noise (10).osc1 (k16, kSquare, 9).filter (5.6, 1, 0, 1.6).filterEnv (0, 4, 0, 4)
                .volumeEnv (0, 5.4, 0, 4.4).retrigger(),
            Maker ("Glass Break").osc1 (k1, kTriangle, 8).osc3Silent (k1, 6.2, kTriangle).osc3Free().fm().noise (6)
                .filter (9.4, 2, 0, 0).highLow (2).filterEnv (0, 5, 0, 5).volumeEnv (0, 6.6, 0, 5.4).retrigger()
                .lfo (9.4).pedal (kSampleHold, kPitch, 5),
            Maker ("Cannon").osc1 (k32, kSaw, 10).osc2 (k16, 0.3, kSaw, 9).noise (7).filter (4.4, 3, 0, 3.4)
                .filterEnv (0, 6, 0, 6).volumeEnv (0, 7.4, 0, 6.4).retrigger().pedal (kPgm, kPitch, 5.77)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Electric Shock").osc1 (k4, kSaw, 3).osc2 (k2, 3, kSaw, 9).sync().noise (6).filter (8.4, 3, 0, 0)
                .filterEnv (0, 5.6, 0, 4).volumeEnv (0, 6, 0, 4).retrigger().lfo (9.6).pedal (kSampleHold, kOsc2Pitch, 7)
                .wheelByVelocity().wheel (kSq, kPgmDest, 8).wheelPgm (kNoise, kToNoiseLevel),

            // ---- wobbles
            Maker ("Eighth Wobble").osc1 (k16, kSaw, 9).osc2 (k16, 0.1, kSquare, 8).filter (4.2, 6, 0, 0)
                .volumeEnv (0, 6, 10, 3.6).lfo (5.9, kToClock).clock (24).pedal (kTri, kFilter, 5),
            Maker ("Speeding Wobble").osc1 (k16, kSaw, 9).osc2 (k8, 0.07, kSaw, 6).filter (4.6, 6.6, 0, 0)
                .filterEnv (8.4, 5, 10, 5).volumeEnv (0, 6, 10, 4).lfo (3.6).pedal (kTri, kFilter, 5).wheelByVelocity()
                .wheel (kPgm, kPgmDest, 9).wheelPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Slowing Wobble").osc1 (k8, kSquare, 9).filter (5, 7, 0, 0).poles (3, 3).filterEnv (8, 5, 10, 5)
                .volumeEnv (0, 6, 10, 4).lfo (8.2).pedal (kTri, kFilter, 4.6).upsideDown().wheelByVelocity()
                .wheel (kPgm, kPgmDest, 9).wheelPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Square Wobble").osc1 (k16, kSaw, 9).osc2 (k8, 7, kSaw, 5).filter (4.8, 7.2, 0, 0)
                .volumeEnv (0, 6, 10, 3.6).lfo (5.2, kToKey).pedal (kSq, kFilter, 3.6),
            Maker ("Vowel Wobble").osc1 (k16, kSaw, 10).filter (5.6, 7, 0, 0).spacing (-1.2).volumeEnv (0, 6, 10, 3.6)
                .lfo (6, kToKey).pedal (kTri, kPgmDest, 8).pedalPgm (kNoise, kToSpacing),
            Maker ("Pitch Wobble").osc1 (k16, kSquare, 9).osc2 (k16, 0.08, kSaw, 7).filter (5.6, 3, 0, 0)
                .volumeEnv (0, 6, 10, 3.6).lfo (6.4, kToKey).pedal (kTri, kPitch, 3.4),
            // chance changes the speed of the wobble
            Maker ("Random Wobble").osc1 (k16, kSaw, 9).filter (4.6, 7, 0, 0).volumeEnv (0, 6, 10, 3.6).lfo (6.6)
                .pedal (kTri, kFilter, 5).wheelByVelocity().wheel (kSampleHold, kPgmDest, 8).wheelPgm (kNoise, kToLfoRate),
            Maker ("Side To Side").osc1 (k8, kSaw, 9).osc2 (k8, 0.12, kSaw, 9).filter (6.4, 2, 0, 0)
                .volumeEnv (0, 6, 10, 3.6).lfo (7, kToKey).pedal (kTri, kPgmDest, 9).pedalPgm (kNoise, kToPan),

            // ---- chaos from frequency modulation
            Maker ("Metal Scrape").osc1 (k4, kSaw, 9).osc3Silent (k2, 6.6, kSaw).osc3Free().fm().filter (7.6, 4, 0, 0)
                .highLow (1).volumeEnv (2, 6, 10, 4).lfo (2.6).pedal (kTri, kOsc3Pitch, 6),
            Maker ("Ring Chaos").osc1 (k4, kSquare, 9).osc3Silent (k4, 4, kTriangle).osc3Free().filter (8, 1, 0, 0)
                .volumeEnv (0, 6, 10, 3).lfo (7.4).pedal (kOsc3, kPgmDest, 10).pedalPgm (kNoise, kToLevel1)
                .wheelByVelocity().wheel (kSampleHold, kOsc3Pitch, 8),
            Maker ("Feedback Howl").osc1 (k8, kSaw, 6).filter (5.6, 9.4, 0, 0).volumeEnv (2, 6, 10, 4)
                .pedal (kPgm, kFilter, 7).pedalPgm (kOsc1Source, kToLfoRate),
            Maker ("Broken Radio").osc1 (k4, kSquare, 8).noise (3).filter (7, 6, 0, 0).highLow (0.6)
                .volumeEnv (0, 6, 10, 3).lfo (8).pedal (kPgm, kPitch, 5).pedalPgm (kNoise, kToLfoRate).wheelByVelocity()
                .wheel (kSampleHold, kFilter, 5),
            Maker ("Cross Chaos").osc1 (k4, kSaw, 8).osc2 (k8, 3.7, kSaw, 8).filter (7.4, 2, 0, 0).volumeEnv (0, 6, 10, 3.4)
                .pedal (kPgm, kPitch, 6.5).pedalPgm (kOsc2Source, kToLfoRate),
            // every hit of the clock rings with another colour
            Maker ("Bell Chaos").osc1 (k2, kTriangle, 9).osc3Silent (k2, 4.4, kTriangle).fm().filter (3, 2, 0, 4.6)
                .filterEnv (0, 5.4, 0, 4.6).volumeEnv (0, 6, 10, 5).filterGate (kGateClock).clock (16).lfo (7)
                .pedal (kSampleHold, kOsc3Pitch, 8),
            Maker ("Engine Trouble").osc1 (k16, kSaw, 5).osc2 (k16, 4, kSaw, 9).sync().filter (5.6, 3, 0, 0)
                .volumeEnv (1, 6, 10, 4).pedal (kPgm, kOsc2Pitch, 6).pedalPgm (kNoise, kToLfoRate),
            Maker ("Locust Cloud").osc1 (k2, kPulse10, 8).osc2 (k2, 0.5, kPulse15, 8).filter (8.4, 3, 0, 0).highLow (1.8)
                .volumeEnv (4, 6, 10, 5).lfo (9).pedal (kPgm, kWave, 8).pedalPgm (kNoise, kToLfoRate).wheelByVelocity()
                .wheel (kPgm, kPitch, 1.6).wheelPgm (kSmoothed, kToLfoRate),

            // ---- winds and weather
            Maker ("Storm").noise (10).osc1 (k32, kSaw, 5).filter (4.4, 4, 0, 0).volumeEnv (5, 6, 10, 6.6).lfo (4.6)
                .pedal (kPgm, kFilter, 5.4).pedalPgm (kSmoothed, kToLfoRate).wheelByVelocity().wheel (kPgm, kPgmDest, 8)
                .wheelPgm (kSmoothed, kToNoiseLevel),
            Maker ("Rain").noise (0).filter (8.8, 3, 0, 0).highLow (1.8).filterEnv (0, 3, 0, 2.6).volumeEnv (2, 6, 10, 5)
                .filterGate (kGateSampleHold).lfo (9.6).pedal (kPgm, kPgmDest, 10)
                .pedalPgm (kFilterEnvSource, kToNoiseLevel),
            Maker ("Ocean Waves").noise (9).filter (5.4, 2, 0, 0).poles (2, 2).volumeEnv (5, 6, 10, 6.6).lfo (0.3)
                .pedal (kTri, kFilter, 4.6).wheelByVelocity().wheel (kTri, kPgmDest, 7).wheelPgm (kNoise, kToNoiseLevel),
            Maker ("Breathing").noise (9).filter (6, 6, 0, 0).spacing (-1).volumeEnv (4, 6, 10, 5).lfo (2.2, kToKey)
                .pedal (kTri, kPgmDest, 7).pedalPgm (kNoise, kToNoiseLevel).wheelByVelocity().wheel (kTri, kFilter, 3),
            Maker ("Sand Storm").noise (10).filter (7.4, 6.5, 0, 0).highLow (0.8).volumeEnv (4, 6, 10, 5.4).lfo (8)
                .pedal (kPgm, kFilter, 4).pedalPgm (kSmoothed, kToLfoRate),
            Maker ("Fire Crackle").noise (3).osc1 (k32, kSaw, 4).filter (6.6, 2, 0, 0).poles (1, 1)
                .volumeEnv (2, 6, 10, 4).lfo (9).pedal (kSampleHold, kPgmDest, 10).pedalPgm (kNoise, kToNoiseLevel)
                .wheelByVelocity().wheel (kSampleHold, kFilter, 5),
            Maker ("Tornado").noise (9).osc1 (k16, kSaw, 5).filter (5.4, 7.8, 0, 0).volumeEnv (5, 6, 10, 6).lfo (5.6)
                .pedal (kTri, kFilter, 4).wheelByVelocity().wheel (kTri, kPgmDest, 9).wheelPgm (kNoise, kToPan),
            Maker ("Vacuum").noise (9).osc1 (k8, kPulse10, 5).filter (5, 5, 0, 2).highLow (1).filterEnv (7, 6, 8, 5)
                .volumeEnv (5, 6, 10, 4.4),

            // ---- creatures
            Maker ("Cicada").osc1 (k1, kPulse15, 8).osc2 (k1, 0.4, kPulse10, 7).filter (9, 4, 0, 0).highLow (2.2)
                .filterEnv (8, 5, 10, 4).volumeEnv (3, 6, 10, 4).lfo (8.4).pedal (kSq, kPgmDest, 10)
                .pedalPgm (kNoise, kToLevel1).wheelByVelocity().wheel (kPgm, kPgmDest, 5)
                .wheelPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Owl").osc1 (k4, kTriangle, 9).filter (5.4, 2, 6, 0).volumeEnv (3, 6, 10, 4).lfo (3.9, kToKey)
                .pedal (kSq, kPgmDest, 10).pedalPgm (kNoise, kToLevel1).wheelByVelocity().wheel (kTri, kPitch, 1.2),
            Maker ("Wolf Howl").osc1 (k4, kSaw, 8).osc2 (k4, 0.04, kTriangle, 6).filter (5.6, 6.4, 4, 0.6).spacing (-1)
                .filterEnv (7, 7.4, 6, 6).volumeEnv (5, 6.6, 8, 6).retrigger().pedal (kPgm, kPitch, 3.4)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Dolphin").noise (0.4).filter (6.6, 10, 0, 2.4).filterEnv (3.4, 3.6, 0, 3).volumeEnv (0, 6, 10, 3)
                .filterGate (kGateSampleHold).lfo (7.6).pedal (kSampleHold, kFilter, 3).volume (8),
            Maker ("Snake Hiss").noise (9).filter (8.6, 3, 0, 0).highLow (1.4).poles (2, 2).volumeEnv (4, 7.4, 0, 5)
                .retrigger().lfo (8.8).pedal (kTri, kPgmDest, 4).pedalPgm (kNoise, kToNoiseLevel),
            Maker ("Elephant").osc1 (k8, kSaw, 9).osc2 (k8, 0.12, kPulse25, 8).noise (3).filter (5.4, 5, 0, 2)
                .filterEnv (5, 6.4, 5, 5).volumeEnv (3, 6.8, 0, 5).retrigger().pedal (kPgm, kPitch, 3)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Mosquito").osc1 (k1, kSaw, 7).filter (8.6, 3, 0, 0).highLow (1).volumeEnv (4, 6, 10, 4.4).lfo (6.4)
                .pedal (kPgm, kPitch, 1.6).pedalPgm (kSmoothed, kToLfoRate).wheelByVelocity().wheel (kPgm, kPgmDest, 9)
                .wheelPgm (kSmoothed, kToPan),
            // bursts of knocks: oscillator 3 knocks, the LFO's square opens and shuts the filter over it
            Maker ("Woodpecker").osc1 (k4, kTriangle, 9).osc3Lfo (k1, 4, kSquare).filter (6.6, 5, 0, 1)
                .volumeEnv (0, 6, 10, 3).pedal (kOsc3, kPgmDest, 10).pedalPgm (kNoise, kToLevel1).lfo (4.2, kToKey)
                .wheelByVelocity().wheel (kSq, kFilter, 8),

            // ---- transitions
            Maker ("Reverse Saw Swell").osc1 (k4, kSaw, 8).osc2 (k4, 0.12, kSaw, 8).osc3 (k8, 0, kSaw, 6)
                .filter (3, 3, 3, 4).filterEnv (8, 3, 0, 3).volumeEnv (8, 3, 0, 3).retrigger(),
            Maker ("Spin Up").osc1 (k16, kSquare, 9).osc2 (k16, 7, kSaw, 6).filter (5, 4, 6, 2).filterEnv (7, 5, 10, 4)
                .volumeEnv (0, 6, 10, 3.6).pedal (kPgm, kPitch, 10).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Spin Down").osc1 (k4, kSquare, 9).osc2 (k4, 7, kSaw, 6).filter (8, 4, 6, -2).filterEnv (7.4, 5, 10, 4)
                .volumeEnv (0, 7.8, 0, 4).upsideDown().pedal (kPgm, kPitch, 10).pedalPgm (kFilterEnvSource, kToLfoRate)
                .lfo (6).wheelByVelocity().wheel (kTri, kFilter, 4),
            Maker ("White Out").noise (10).filter (2, 2, 0, 5).poles (1, 1).filterEnv (8.4, 5, 10, 5)
                .volumeEnv (8, 5, 10, 3).lfo (8.6).pedal (kSampleHold, kPgmDest, 6).pedalPgm (kNoise, kToPan),
            Maker ("Suck Back").noise (8).osc1 (k8, kSaw, 8).filter (4, 5, 0, 4).highLow (1).filterEnv (6.4, 2.6, 0, 2.6)
                .volumeEnv (6.4, 2.6, 0, 2.6).retrigger(),
            Maker ("Glitch Fill").osc1 (k4, kSaw, 8).osc2 (k2, 0, kSquare, 6).filter (6, 6, 0, 0).volumeEnv (0, 6, 10, 2.6)
                .lfo (8.9, kToKey).pedal (kSampleHold, kFilter, 7).wheelByVelocity().wheel (kSampleHold, kPitch, 5.77),
            // the envelope climbs and pulls the filter shut
            Maker ("Filter Drop").osc1 (k8, kSaw, 9).osc2 (k8, 0.1, kSaw, 9).osc3 (k4, 7, kSaw, 6).noise (3)
                .filter (9, 5, 0, -5).filterEnv (8.2, 5, 10, 5).volumeEnv (0, 6, 10, 5),
            // the roll gets faster as the volume's envelope climbs
            Maker ("Snare Roll Build").noise (0).filter (7.4, 2, 0, 1).highLow (0.6).filterEnv (0, 3.4, 0, 2.6)
                .volumeEnv (8.6, 5, 10, 3).filterGate (kGateSampleHold).lfo (5.4).pedal (kPgm, kPgmDest, 10)
                .pedalPgm (kFilterEnvSource, kToNoiseLevel).wheelByVelocity().wheel (kPgm, kPgmDest, 8)
                .wheelPgm (kAmpEnvSource, kToLfoRate),
        };
    }
}
