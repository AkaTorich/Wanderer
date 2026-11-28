// Wanderer: the Psy Effects bank, sounds 1-64: risers, falls, sweeps, zaps, liquids, alien voices, alarms and
// glitches. Hold a key; most of them unfold by themselves.
#include "factory_sounds.h"

namespace wanderer
{
    using namespace at;

    std::vector<Preset> psyEffectSoundsOne()
    {
        return {
            // ---- risers
            Maker ("Long Noise Riser").noise (9).filter (1.5, 6.5, 0, 5).filterEnv (9.2, 5, 10, 5).volumeEnv (8.4, 5, 10, 5)
                .lfo (6).pedal (kTri, kPgmDest, 6).pedalPgm (kNoise, kToPan),
            // the wobble speeds up as the filter's envelope rises
            Maker ("Wobble Riser").osc1 (k8, kSaw, 8).osc2 (k8, 0.12, kSaw, 8).filter (3.6, 6, 0, 3.6)
                .filterEnv (8.8, 5, 10, 5).volumeEnv (6, 5, 10, 5).lfo (3).pedal (kTri, kFilter, 4.4).wheelByVelocity()
                .wheel (kPgm, kPgmDest, 9).wheelPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Three Octave Riser").osc1 (k8, kSquare, 8).filter (7, 2, 4, 0.8).filterEnv (9, 5, 10, 5)
                .volumeEnv (5, 5, 10, 5).pedal (kPgm, kPitch, 10).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("FM Riser").osc1 (k8, kTriangle, 9).osc3Silent (k8, 0, kTriangle).fm().filter (7.6, 1, 0, 0.6)
                .filterEnv (8.8, 5, 10, 5).volumeEnv (6.4, 5, 10, 5).pedal (kPgm, kOsc3Pitch, 9)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Stutter Riser").noise (8).osc1 (k4, kSaw, 7).filter (3, 4, 0, 4.4).filterEnv (8.6, 5, 10, 5)
                .volumeEnv (5, 5, 10, 4).lfo (7.6, kToKey).pedal (kSq, kFilter, 8),
            Maker ("Twin Whistle Riser").noise (0.5).filter (3.5, 10, 0, 3.2).spacing (1).filterEnv (9, 5, 10, 5)
                .volumeEnv (6, 5, 10, 5).lfo (7).pedal (kTri, kFilter, 1.5, kFilterEnv).volume (8),
            Maker ("Vowel Riser").osc1 (k8, kSaw, 9).osc2 (k8, 0.1, kPulse25, 7).filter (5, 7, 0, 1).spacing (-2.5)
                .filterEnv (8.6, 5, 10, 5).volumeEnv (5.6, 5, 10, 5).pedal (kPgm, kPgmDest, 9)
                .pedalPgm (kFilterEnvSource, kToSpacing),
            Maker ("Stacked Octave Riser").osc1 (k16, kSaw, 8).osc2 (k8, 0, kSaw, 8).osc3 (k4, 0, kSaw, 8)
                .filter (6, 5, 0, 0).highLow (1).filterEnv (9, 5, 10, 5).volumeEnv (5, 5, 10, 5).pedal (kPgm, kPitch, 5.77)
                .pedalPgm (kFilterEnvSource, kToLfoRate),

            // ---- falls
            Maker ("Long Tone Fall").osc1 (k2, kSaw, 8).osc2 (k2, 0.15, kSaw, 7).filter (8, 2, 3, -1).filterEnv (9, 5, 10, 6)
                .volumeEnv (0, 9, 0, 6).upsideDown().pedal (kPgm, kPitch, 10).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Falling Sub").osc1 (k8, kTriangle, 10).filter (5, 0, 0, 0).filterEnv (0, 7, 0, 5).volumeEnv (0, 7.6, 0, 5)
                .retrigger().pedal (kPgm, kPitch, 7).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Whistle Fall").noise (0.5).filter (4, 10, 0, 4.4).filterEnv (0, 7.8, 0, 5).volumeEnv (0, 8, 0, 5)
                .retrigger().volume (8),
            Maker ("Noise Downlifter").noise (9).filter (4, 6, 0, 4.6).highLow (1.2).filterEnv (0, 8.4, 0, 6)
                .volumeEnv (0, 8.6, 0, 6).retrigger(),
            Maker ("Pulse Collapse").osc1 (k8, kPulse10, 9).filter (8.4, 1, 0, -2).filterEnv (8, 5, 10, 5)
                .volumeEnv (0, 8.4, 0, 5).upsideDown().pedal (kPgm, kWave, 9).pedalPgm (kFilterEnvSource, kToLfoRate),
            // the envelope climbs in a third of a second and the bus works upside down: three octaves down, then silence
            Maker ("Tape Stop").osc1 (k4, kSaw, 8).osc2 (k4, 0.1, kSaw, 8).osc3 (k8, 0, kSquare, 6).filter (7, 1, 3, 0.8)
                .filterEnv (6.2, 5, 10, 4).volumeEnv (0, 6.6, 0, 4).upsideDown().pedal (kPgm, kPitch, 10)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Bass Dive").osc1 (k16, kSaw, 9).osc2 (k16, 0.2, kSquare, 8).filter (6, 4, 0, 2.5).filterEnv (0, 7.2, 0, 5)
                .volumeEnv (0, 7.6, 0, 5).retrigger().pedal (kPgm, kPitch, 5.77).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Shimmer Fall").osc1 (k1, kTriangle, 8).osc3Silent (k1, 5, kTriangle).fm().filter (9, 0, 0, 0)
                .filterEnv (8.4, 5, 10, 5).volumeEnv (0, 8.6, 0, 5).upsideDown().pedal (kPgm, kPitch, 7)
                .pedalPgm (kFilterEnvSource, kToLfoRate).lfo (8).wheelByVelocity().wheel (kSampleHold, kPgmDest, 9)
                .wheelPgm (kNoise, kToPan),

            // ---- sweeps
            Maker ("High Pass Sweep").noise (8).osc1 (k4, kSaw, 6).filter (6, 5, 0, 0).highLow (2.6).volumeEnv (3, 6, 10, 5)
                .lfo (1.2, kToKey).pedal (kTri, kFilter, 6),
            // the two peaks move against each other
            Maker ("Phaser Sweep").osc1 (k8, kSaw, 9).osc2 (k8, 0.1, kSaw, 9).filter (6, 7, 0, 0).volumeEnv (3, 6, 10, 5)
                .lfo (1.6, kToKey).pedal (kTri, kPgmDest, 10).pedalPgm (kNoise, kToSpacing),
            Maker ("Jet Flyby").noise (10).filter (5.2, 7.6, 0, 2.4).spacing (0.3).filterEnv (6.8, 7, 0, 5)
                .volumeEnv (6.4, 6.8, 0, 5).retrigger(),
            Maker ("Auto Wah Saw").osc1 (k8, kSaw, 9).filter (3.8, 7, 0, 2.6).poles (2, 2).filterEnv (3.6, 4.6, 0, 3)
                .volumeEnv (0, 6, 10, 3.6).filterGate (kGateClock).clock (24),
            Maker ("Stereo Sweep").osc1 (k4, kSaw, 8).osc2 (k8, 0.1, kSquare, 8).filter (5.6, 6, 0, 0).spacing (1.5)
                .volumeEnv (3, 6, 10, 5).lfo (2.2, kToKey).pedal (kTri, kFilter, 5),
            Maker ("Sea Shell").noise (9).filter (6, 7, 0, 0).highLow (0.3).volumeEnv (5, 6, 10, 6).lfo (2.4)
                .pedal (kPgm, kFilter, 5).pedalPgm (kSmoothed, kToLfoRate),
            Maker ("Sweep Down Saw").osc1 (k8, kSaw, 9).osc2 (k4, 0.08, kSaw, 6).filter (3, 7.6, 0, 4.6)
                .filterEnv (0, 8.4, 0, 6).volumeEnv (0, 8.6, 2, 6).retrigger(),
            Maker ("Sweep Up Square").osc1 (k8, kSquare, 9).osc2 (k8, 7, kSquare, 6).filter (2.6, 7.4, 0, 4.4).poles (3, 3)
                .filterEnv (8, 5, 10, 5).volumeEnv (2, 6, 10, 5),

            // ---- zaps and lasers
            Maker ("Short Zap").osc1 (k4, kSquare, 8).filter (8, 1, 0, 0).filterEnv (0, 3.4, 0, 2.6).volumeEnv (0, 4, 0, 3)
                .retrigger().pedal (kPgm, kPitch, 10).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Zap Up").osc1 (k4, kSaw, 8).filter (8, 3, 0, 0).filterEnv (0, 4.4, 0, 3).volumeEnv (0, 4.8, 0, 3)
                .retrigger().upsideDown().pedal (kPgm, kPitch, 9).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Resonant Zap").noise (0.5).filter (3, 10, 0, 5).filterEnv (0, 4.2, 0, 3).volumeEnv (0, 4.6, 0, 3.2)
                .retrigger().volume (8),
            Maker ("Double Laser").osc1 (k2, kSaw, 7).osc2 (k1, 0, kSquare, 6).filter (8.4, 2, 0, 0).filterEnv (0, 5, 0, 3.4)
                .volumeEnv (0, 5.4, 0, 3.4).retrigger().pedal (kPgm, kOsc2Pitch, 9).pedalPgm (kFilterEnvSource, kToLfoRate)
                .wheelByVelocity().wheel (kPgm, kPitch, 6).wheelPgm (kFilterEnvSource, kToLfoRate),
            Maker ("FM Zap").osc1 (k4, kTriangle, 9).osc3Silent (k2, 0, kSaw).fm().filter (8, 1, 0, 0).filterEnv (0, 4.6, 0, 3)
                .volumeEnv (0, 5, 0, 3).retrigger().pedal (kPgm, kOsc3Pitch, 10).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Laser Burst").osc1 (k2, kSquare, 8).filter (7.6, 4, 0, 0).filterEnv (0, 3.8, 0, 2.6)
                .volumeEnv (0, 6, 10, 2.6).filterGate (kGateClock).clock (8).pedal (kPgm, kPitch, 8)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Hiss Zap").noise (9).filter (4, 7, 0, 5).filterEnv (0, 4.4, 0, 3).volumeEnv (0, 4.8, 0, 3).retrigger(),
            Maker ("Sync Zap").osc1 (k4, kSaw, 3).osc2 (k4, 0, kSaw, 9).sync().filter (8.4, 1, 0, 0).filterEnv (0, 4.8, 0, 3)
                .volumeEnv (0, 5.2, 0, 3).retrigger().pedal (kPgm, kOsc2Pitch, 10).pedalPgm (kFilterEnvSource, kToLfoRate),

            // ---- liquids
            Maker ("Boiling").osc1 (k4, kTriangle, 9).filter (2.4, 8, 0, 4.6).filterEnv (0, 3.6, 0, 2.6)
                .volumeEnv (0, 6, 10, 3).filterGate (kGateSampleHold).lfo (8.8).pedal (kSampleHold, kPitch, 5),
            Maker ("Liquid Squelch").osc1 (k8, kSaw, 7).filter (5, 8.2, 0, 0).volumeEnv (0, 6, 10, 3.6).lfo (8.2)
                .pedal (kPgm, kFilter, 6).pedalPgm (kSmoothed, kToLfoRate),
            Maker ("Slow Drips").noise (0.4).filter (3.4, 10, 0, 3.6).filterEnv (0, 4.2, 0, 3).volumeEnv (0, 6, 10, 3.4)
                .filterGate (kGateSampleHold).lfo (4.4).pedal (kSampleHold, kFilter, 4).volume (8),
            Maker ("Gargle").osc1 (k8, kPulse25, 9).filter (5.6, 7.6, 0, 0).spacing (-1.4).volumeEnv (1, 6, 10, 3.6)
                .lfo (8.6).pedal (kTri, kFilter, 4.6),
            Maker ("Stream").noise (9).filter (6.6, 8, 0, 0).spacing (0.8).volumeEnv (4, 6, 10, 5).lfo (8.4)
                .pedal (kSampleHold, kFilter, 3.6),
            Maker ("Slime").osc1 (k16, kSaw, 9).osc2 (k8, 0.1, kSquare, 6).filter (4.6, 7.8, 0, 0).volumeEnv (2, 6, 10, 4.4)
                .lfo (4.8).pedal (kPgm, kFilter, 5.6).pedalPgm (kSmoothed, kToLfoRate).wheelByVelocity()
                .wheel (kTri, kPitch, 1.6),
            Maker ("Plop").osc1 (k8, kTriangle, 9).filter (4, 8.6, 0, 3).filterEnv (3.6, 3.6, 0, 3)
                .volumeEnv (0, 4.8, 0, 3.4).retrigger().upsideDown().pedal (kPgm, kPitch, 5)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Fizz").noise (8).osc1 (k1, kSaw, 4).filter (8.2, 7, 0, 0).highLow (1.6).volumeEnv (0, 6, 10, 3)
                .lfo (9.2).pedal (kSampleHold, kFilter, 5),

            // ---- alien voices: the two peaks of the filters speak
            Maker ("Alien Yes").osc1 (k8, kSaw, 9).filter (5.6, 7, 0, 1).spacing (-2.4).filterEnv (5, 5, 0, 4)
                .volumeEnv (2, 6.4, 0, 4).retrigger().pedal (kPgm, kPgmDest, 8).pedalPgm (kFilterEnvSource, kToSpacing)
                .wheelByVelocity().wheel (kPgm, kPitch, 2.4).wheelPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Alien No").osc1 (k8, kPulse25, 9).filter (6.4, 7, 0, -1).spacing (-0.6).filterEnv (0, 6.4, 0, 4)
                .volumeEnv (1, 6.6, 0, 4).retrigger().upsideDown().pedal (kPgm, kPgmDest, 8)
                .pedalPgm (kFilterEnvSource, kToSpacing),
            Maker ("Babble").osc1 (k8, kSaw, 9).osc2 (k8, 0.06, kPulse35, 5).filter (6, 7, 0, 0.8).spacing (-1.6)
                .filterEnv (0, 4.6, 0, 3).volumeEnv (0, 6, 10, 3).filterGate (kGateSampleHold).lfo (6.4)
                .pedal (kSampleHold, kPgmDest, 8).pedalPgm (kNoise, kToSpacing).wheelByVelocity()
                .wheel (kSampleHold, kPitch, 2.6),
            Maker ("Whisper Voice").noise (10).filter (6.2, 7.6, 0, 0).spacing (-1.2).volumeEnv (2, 6, 10, 4).lfo (5.6)
                .pedal (kPgm, kPgmDest, 8).pedalPgm (kSmoothed, kToSpacing).wheelByVelocity().wheel (kPgm, kFilter, 3)
                .wheelPgm (kSmoothed, kToLfoRate),
            // ha, ha, ha: the square cuts the voice into bursts and the envelope lets it sink
            Maker ("Laughing Alien").osc1 (k4, kPulse35, 9).filter (6.4, 6.8, 0, 0).spacing (-1).filterEnv (0, 7.4, 0, 5)
                .volumeEnv (0, 7.6, 0, 5).retrigger().lfo (7.3, kToKey).pedal (kSq, kPgmDest, 10)
                .pedalPgm (kNoise, kToLevel1).wheelByVelocity().wheel (kPgm, kPitch, 4)
                .wheelPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Deep Voice").osc1 (k16, kSaw, 10).filter (5.2, 7.2, 0, 0).spacing (-1.8).volumeEnv (2, 6, 10, 4.4)
                .lfo (4.6).pedal (kPgm, kPgmDest, 7).pedalPgm (kSmoothed, kToSpacing),
            Maker ("Scream Voice").osc1 (k2, kSaw, 8).noise (3).filter (7, 7.6, 0, 0.6).spacing (-0.8)
                .filterEnv (2, 7, 4, 5).volumeEnv (1, 7.4, 3, 5).lfo (7.4).pedal (kTri, kPitch, 1.6, kFilterEnv),
            Maker ("Chant").osc1 (k8, kSaw, 9).osc2 (k8, 7, kSaw, 6).filter (5.8, 6.8, 0, 1).spacing (-2)
                .filterEnv (2.6, 5, 0, 3).volumeEnv (0, 6, 10, 3.6).filterGate (kGateClock).clock (24)
                .pedal (kPgm, kPgmDest, 7).pedalPgm (kFilterEnvSource, kToSpacing),

            // ---- sirens and alarms
            Maker ("Fast Alarm").osc1 (k2, kPulse25, 8).filter (8, 2, 0, 0).volumeEnv (0, 6, 10, 3).lfo (7.6, kToKey)
                .pedal (kSq, kPitch, 2.9),
            // climbs an octave in a couple of seconds, stays, and sinks when the key is let go
            Maker ("Air Raid").osc1 (k4, kSaw, 8).osc2 (k4, 0.3, kSaw, 8).osc3 (k8, 0, kSquare, 6).filter (6.4, 4, 3, 0)
                .filterEnv (8.4, 5, 10, 7).volumeEnv (4, 6, 10, 7).pedal (kPgm, kPitch, 5.77)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Sweep Alarm").osc1 (k2, kPulse35, 8).osc3Lfo (k1, 2, kSaw).filter (7.6, 3, 0, 0).poles (2, 2)
                .volumeEnv (0, 6, 10, 3).pedal (kOsc3, kPitch, 4.4),
            Maker ("Emergency").osc1 (k4, kPulse10, 8.5).filter (7.4, 4, 0, 0).highLow (1).volumeEnv (0, 6, 10, 3.4)
                .lfo (5.6, kToKey).pedal (kSq, kPitch, 3.12).wheelByVelocity().wheel (kSq, kWave, 6),
            Maker ("Wail").osc1 (k4, kSaw, 8).osc2 (k4, 0.1, kSaw, 6).filter (6.8, 4, 4, 0).volumeEnv (2, 6, 10, 5).lfo (4.6)
                .pedal (kPgm, kPitch, 5).pedalPgm (kSmoothed, kToLfoRate),
            // the oscillator is silent until the envelope, started by the clock every beat, lets it through
            Maker ("Beat Sonar").osc1 (k2, kTriangle, 0).filter (8, 2, 0, 0).filterEnv (0, 6.4, 0, 5).volumeEnv (0, 6, 10, 4)
                .filterGate (kGateClock).clock (48).pedal (kPgm, kPgmDest, 10).pedalPgm (kFilterEnvSource, kToLevel1),
            Maker ("Car Alarm").osc1 (k2, kSaw, 8).osc3Lfo (k2, 2, kSaw).filter (8, 2, 0, 0).highLow (0.6)
                .volumeEnv (0, 6, 10, 3).pedal (kOsc3, kPitch, 6.5),
            Maker ("Buzzer Alarm").osc1 (k8, kPulse10, 10).osc2 (k8, 6, kPulse15, 9).filter (8, 1, 0, 0).poles (2, 2)
                .volumeEnv (0, 6, 10, 2.6).lfo (4.8, kToKey).pedal (kSq, kPgmDest, 10).pedalPgm (kNoise, kToLevel1)
                .wheelByVelocity().wheel (kSq, kPgmDest, 10).wheelPgm (kNoise, kToLevel2),

            // ---- glitches and machines that think
            Maker ("Data Stream").osc1 (k1, kSquare, 8).filter (8.6, 2, 0, 0).highLow (1.4).volumeEnv (0, 6, 10, 2.4)
                .lfo (9.6).pedal (kSampleHold, kPitch, 7),
            Maker ("Bit Crunch").osc1 (k4, kSaw, 9).osc3Silent (k2, 5, kSquare).osc3Free().filter (8, 1, 0, 0).poles (1, 1)
                .volumeEnv (0, 6, 10, 2.6).pedal (kOsc3, kPgmDest, 10).pedalPgm (kNoise, kToLevel1),
            Maker ("Glitch Gate").osc1 (k4, kSquare, 8).noise (6).filter (3, 5, 0, 4.4).filterEnv (0, 3, 0, 2.6)
                .volumeEnv (0, 6, 10, 2.6).filterGate (kGateClock).clock (6).lfo (8.6).pedal (kSampleHold, kFilter, 5),
            Maker ("Error Tone").osc1 (k2, kSquare, 8).osc2 (k2, 1, kSquare, 8).filter (8, 0, 0, 0).volumeEnv (0, 6, 10, 2.4)
                .lfo (6.4, kToKey).pedal (kSq, kPgmDest, 10).pedalPgm (kNoise, kToLevel2),
            Maker ("Dial Up").osc1 (k2, kTriangle, 8).osc3Silent (k4, 3, kSaw).osc3Free().fm().noise (2)
                .filter (7.6, 2, 0, 0).highLow (0.8).volumeEnv (0, 6, 10, 2.4).lfo (8.8).pedal (kSampleHold, kOsc3Pitch, 8),
            Maker ("Scanner").osc1 (k2, kTriangle, 9).osc3Lfo (k1, 3, kSaw).filter (8.4, 1, 0, 0).volumeEnv (0, 6, 10, 2.6)
                .pedal (kOsc3, kPitch, 7),
            Maker ("Robot Sneeze").osc1 (k4, kPulse35, 9).filter (6, 4, 0, 2).filterEnv (0, 4, 0, 3).volumeEnv (0, 6, 10, 2.6)
                .filterGate (kGateSampleHold).lfo (7.6).pedal (kPgm, kWave, 9).pedalPgm (kFilterEnvSource, kToLfoRate)
                .wheelByVelocity().wheel (kSampleHold, kPitch, 4),
            Maker ("Morse").osc1 (k2, kTriangle, 9).filter (8, 1, 0, 0).volumeEnv (0, 6, 10, 2.4).lfo (7.2)
                .pedal (kSampleHold, kPgmDest, 10).pedalPgm (kNoise, kToLevel1),
        };
    }
}
