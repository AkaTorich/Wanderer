// Wanderer: factory sounds 065-128, rolling and acid bass. The rolling ones are short notes for sixteenths; the
// "Auto" ones roll by themselves under a held key, in time with the host's clock.
#include "factory_sounds.h"

namespace wanderer
{
    using namespace at;

    std::vector<Preset> rollingBassSounds()
    {
        return {
            // ---- rolling: the plain ones
            Maker ("Full On Roller").osc1 (k4, kSaw, 8.5).filter (5, 1, 3, 1.8).filterEnv (0, 4.4, 0, 2)
                .volumeEnv (0, 5.2, 0, 1.6).retrigger(),
            Maker ("Square Roller").osc1 (k4, kSquare, 8).filter (4.8, 0.5, 3, 1.2).filterEnv (0, 4.4, 0, 2)
                .volumeEnv (0, 5.3, 0, 2).retrigger(),
            Maker ("Click Roller").osc1 (k4, kSaw, 8).noise (5).filter (3.6, 2, 3, 3).filterEnv (0, 3, 0, 2)
                .volumeEnv (0, 5, 0, 1.6).retrigger(),
            Maker ("Sub Roller").osc1 (k4, kTriangle, 10).filter (4, 0, 5, 0.9).filterEnv (0, 3.8, 0, 2)
                .volumeEnv (0, 5.4, 0, 2.4).retrigger(),
            Maker ("Dark Forest Roller").osc1 (k4, kSaw, 7.5).osc2 (k8, 0, kSquare, 6).filter (3.6, 3.2, 3, 1.6)
                .filterEnv (0, 4.6, 0, 2.4).volumeEnv (0, 5.5, 0, 2).retrigger(),
            Maker ("Goa Roller").osc1 (k4, kSaw, 8).filter (4.2, 4.2, 3, 2).poles (2, 2).filterEnv (0, 4.5, 0, 2.4)
                .volumeEnv (0, 5.2, 0, 2).retrigger(),
            Maker ("Kick Tail Roller").osc1 (k4, 1.7, 9).filter (5.8, 0, 3, 0.8).poles (2, 2).filterEnv (0, 4, 0, 2)
                .volumeEnv (0, 5, 0, 1.6).retrigger().pedal (kPgm, kPitch, 7.4).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("FM Knock Roller").osc1 (k4, kTriangle, 9).osc3Silent (k1, 7, kSaw).fm().filter (5.4, 0.5, 3, 1.6).poles (2, 2)
                .filterEnv (0, 3.6, 0, 2).volumeEnv (0, 5.1, 0, 1.8).retrigger(),

            // ---- rolling: more oscillators, other filters
            Maker ("Twin Saw Roller").osc1 (k4, kSaw, 8).osc2 (k4, 0.16, kSaw, 8).filter (6.2, 0, 3, 1).poles (3, 3)
                .filterEnv (0, 4.3, 0, 2).volumeEnv (0, 5.2, 0, 1.8).retrigger(),
            Maker ("Thin Pulse Roller").osc1 (k4, kPulse15, 9).filter (6.4, 2, 3, 1).filterEnv (0, 4.6, 0, 2)
                .volumeEnv (0, 4.8, 0, 1.6).retrigger(),
            Maker ("Zap Roller").osc1 (k4, kSaw, 9).filter (4, 5.6, 2, 3.2).filterEnv (0, 4.2, 0, 2)
                .volumeEnv (0, 4.8, 0, 1.4).retrigger(),
            Maker ("Offbeat Bass").osc1 (k4, kSaw, 8).osc2 (k4, 0.05, kSquare, 4).filter (5, 3.5, 3, 1.6)
                .filterEnv (0, 5, 2.5, 3).volumeEnv (0, 5.8, 6.5, 2.6).retrigger(),
            Maker ("Octave Roller").osc1 (k8, kSaw, 9).osc2 (k4, 0, kSquare, 5).filter (5.6, 2.5, 3, 1.2)
                .filterEnv (0, 5, 0, 2).volumeEnv (0, 5.6, 0, 1.8).retrigger(),
            Maker ("Sync Roller").osc1 (k4, kSaw, 6).osc2 (k4, 7, kSquare, 9).sync().filter (6.6, 3, 3, 0.4).poles (2, 2)
                .filterEnv (0, 5, 0, 2).volumeEnv (0, 5.4, 0, 1.6).retrigger().pedal (kPgm, kOsc2Pitch, 8.4)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Mid Roller").osc1 (k4, kSaw, 9).filter (6, 4, 3, 1.4).highLow (1.8).filterEnv (0, 4.2, 0, 2)
                .volumeEnv (0, 5, 0, 1.6).retrigger(),
            Maker ("Fuzz Roller").osc1 (k4, kSaw, 10).osc2 (k4, 0, kSquare, 10).osc3 (k8, 0, kSquare, 10)
                .filter (6, 0, 3, 1).poles (1, 1).filterEnv (0, 5, 0, 2).volumeEnv (0, 5.4, 0, 1.6).retrigger(),

            // ---- rolling: with a character of their own
            Maker ("Legato Roller").osc1 (k4, kPulse15, 9).filter (5.6, 5.5, 3, 1.4).poles (2, 2).filterEnv (0, 5, 3, 3)
                .volumeEnv (0, 5.6, 8, 2.4).glide (3.6),
            Maker ("Accent Roller").osc1 (k4, kSaw, 8).osc2 (k8, 0, kTriangle, 8).filter (3.6, 2, 3, 1.4).poles (3, 3).filterEnv (0, 4.2, 0, 2)
                .volumeEnv (0, 5.1, 0, 1.8).retrigger().velocityToCutoff (2).velocityToVolume (2),
            Maker ("Morph Roller").osc1 (k4, kSaw, 9).filter (6.6, 0.5, 3, 0.2).poles (2, 2).filterEnv (0, 4.8, 0, 2)
                .volumeEnv (0, 5.4, 0, 1.8).retrigger().pedal (kPgm, kWave, 9).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Stereo Roller").osc1 (k4, kSaw, 8).osc2 (k4, 0.1, kSquare, 6).filter (4.2, 3.6, 3, 1.8).spacing (1.2)
                .filterEnv (0, 4.4, 0, 2).volumeEnv (0, 5.2, 0, 1.8).retrigger(),
            Maker ("Ping Roller").osc1 (k4, kSaw, 6).filter (3.6, 8.2, 6, 1.6).filterEnv (0, 3.9, 0, 2)
                .volumeEnv (0, 5, 0, 1.8).retrigger(),
            Maker ("Reverse Roller").osc1 (k4, kSaw, 8).osc2 (k4, 0.06, kSaw, 6).filter (6.4, 2, 3, -2)
                .filterEnv (0, 4.6, 0, 2).volumeEnv (0, 5.3, 0, 1.8).retrigger(),
            Maker ("Sucking Roller").osc1 (k4, kSaw, 8).filter (3.2, 4, 3, 2.4).filterEnv (4.3, 3.6, 0, 2)
                .volumeEnv (0, 5.3, 0, 1.8).retrigger(),
            Maker ("Random Accent Roller").osc1 (k4, kPulse35, 8).filter (4.6, 4.5, 3, 1).filterEnv (0, 4.6, 0, 2)
                .volumeEnv (0, 5.1, 0, 1.8).retrigger().lfo (8.4).pedal (kSampleHold, kFilter, 6.4),

            // ---- rolling: longer, softer, stranger
            Maker ("Night Roller").osc1 (k4, 5, 8).osc2 (k4, 7, kTriangle, 3).filter (3.9, 2.4, 3, 1.5).poles (3, 3)
                .filterEnv (0, 4.8, 0, 2.4).volumeEnv (0, 5.6, 0, 2.2).retrigger(),
            Maker ("Wood Roller").osc1 (k4, kTriangle, 10).osc2 (k2, 0, kTriangle, 4).filter (6.4, 0, 4, 1.6).poles (2, 2)
                .filterEnv (0, 3.2, 0, 2).volumeEnv (0, 4.6, 0, 2).retrigger(),
            Maker ("Tube Roller").osc1 (k4, kSquare, 9).filter (5.2, 6, 5, 0.6).highLow (2.4).filterEnv (0, 4.2, 0, 2)
                .volumeEnv (0, 5.2, 0, 2).retrigger(),
            Maker ("Grinding Roller").osc1 (k4, kSquare, 8).osc3Silent (k2, 7, kSaw).filter (5, 4, 3, 1)
                .filterEnv (0, 4.4, 0, 2).volumeEnv (0, 5.2, 0, 1.8).retrigger().pedal (kOsc3, kFilter, 8.4),
            Maker ("Hissing Roller").osc1 (k4, kSaw, 7).noise (3).filter (5.4, 1, 3, 1).poles (2, 2).filterEnv (0, 4.4, 0, 2)
                .volumeEnv (0, 5.4, 0, 2).retrigger(),
            Maker ("Long Tail Roller").osc1 (k4, kSaw, 8).osc2 (k8, 0.04, kSaw, 5).filter (3.9, 1.5, 3, 2)
                .filterEnv (0, 5.2, 0, 3.6).volumeEnv (0, 6.2, 0, 3.6).retrigger(),
            Maker ("Stab Roller").osc1 (k4, kSaw, 9).osc2 (k4, 0.08, kSaw, 9).osc3 (k2, 0, kSquare, 5).filter (4.6, 1, 3, 2.2)
                .filterEnv (0, 3.6, 0, 2).volumeEnv (0, 4.4, 0, 1.6).retrigger(),
            Maker ("Fifth Roller").osc1 (k4, kSquare, 8).osc2 (k4, 7, kSaw, 7).filter (5.2, 3.5, 3, 1.8).poles (3, 3)
                .filterEnv (0, 5, 0, 2).volumeEnv (0, 5.4, 0, 1.8).retrigger(),

            // ---- rolling by itself: hold a key, the clock restarts the filter's envelope
            Maker ("Auto Roller Sixteenths").osc1 (k4, kSaw, 9).filter (2.4, 1.5, 3, 3.4).filterEnv (0, 4.3, 0, 2)
                .volumeEnv (0, 6, 10, 2.4).filterGate (kGateClock).clock (12),
            Maker ("Auto Roller Eighths").osc1 (k4, kSquare, 8).osc2 (k8, 0, kSaw, 6).filter (2.6, 2.5, 3, 3.2)
                .filterEnv (0, 5, 0, 2.4).volumeEnv (0, 6, 10, 2.6).filterGate (kGateClock).clock (24),
            Maker ("Auto Acid Sixteenths").osc1 (k4, kSaw, 7).filter (3, 7.2, 3, 2.6).filterEnv (0, 4.4, 0, 2)
                .volumeEnv (0, 6, 10, 2.4).filterGate (kGateClock).clock (12).glide (3.4),
            Maker ("Auto Triplet Pulse").osc1 (k4, kPulse25, 8).osc2 (k4, 0.07, kPulse35, 6).filter (2.8, 3, 3, 3)
                .filterEnv (0, 4.6, 0, 2).volumeEnv (0, 6, 10, 2.4).filterGate (kGateClock).clock (16),
            Maker ("Auto Quarter Pump").osc1 (k4, kSaw, 8).osc2 (k4, 0.12, kSaw, 8).filter (6.4, 1, 3, -2.4)
                .filterEnv (0, 5.6, 0, 3).volumeEnv (0, 6, 10, 3).filterGate (kGateClock).clock (48),
            Maker ("Free Running Pulser").osc1 (k4, kSaw, 8).filter (2.6, 4, 3, 3.2).filterEnv (0, 4, 0, 2)
                .volumeEnv (0, 6, 10, 2.4).filterGate (kGateSampleHold).lfo (7.2),
            Maker ("Random Step Pulser").osc1 (k4, kSquare, 8).filter (2.8, 5, 3, 2.6).filterEnv (0, 4.2, 0, 2)
                .volumeEnv (0, 6, 10, 2.4).filterGate (kGateSampleHold).lfo (6.8).pedal (kSampleHold, kPitch, 5.8),
            Maker ("Auto Zap Thirty Seconds").osc1 (k4, kSaw, 8).filter (3, 6, 2, 2.8).filterEnv (0, 3.4, 0, 2)
                .volumeEnv (0, 6, 10, 2).filterGate (kGateClock).clock (6),

            // ---- acid: the classics
            Maker ("Acid Saw").osc1 (k4, kSaw, 6.5).filter (3.6, 7, 3, 2.4).filterEnv (0, 4.8, 0.5, 3)
                .volumeEnv (0, 6, 6, 2.5).glide (3.6),
            Maker ("Acid Square").osc1 (k4, kSquare, 6.5).filter (3.9, 7.3, 3, 2.2).filterEnv (0, 5, 0.5, 3)
                .volumeEnv (0, 6, 6, 2.5).glide (3.6),
            Maker ("Acid Three Pole").osc1 (k4, kSaw, 7).filter (4.2, 7.6, 3, 2.2).poles (3, 3).filterEnv (0, 4.6, 0, 3)
                .volumeEnv (0, 6, 6, 2.5).glide (3.4),
            Maker ("Screaming Acid").osc1 (k4, kSaw, 6).filter (5.2, 7.9, 5, 2).filterEnv (0, 5.6, 2, 3.4)
                .volumeEnv (0, 6, 8, 3).glide (3.8),
            Maker ("Low Slow Acid").osc1 (k4, kSaw, 7).filter (2.8, 6.8, 2, 2.2).filterEnv (0, 6.4, 0, 4)
                .volumeEnv (0, 6.6, 7, 3.4).glide (4.6),
            Maker ("Long Slide Acid").osc1 (k4, kSquare, 6.5).filter (4.4, 7, 4, 1.4).filterEnv (0, 5.4, 3, 3.4)
                .volumeEnv (0, 6, 9, 3).glide (6.6),
            Maker ("Accent Acid").osc1 (k4, kSaw, 6.5).filter (3, 7.2, 3, 1.6).filterEnv (0, 4.4, 0, 3)
                .volumeEnv (0, 5.8, 5, 2.5).glide (3.4).velocityToCutoff (2).velocityToVolume (2),
            Maker ("Overdriven Acid").osc1 (k4, kSaw, 10).osc2 (k4, 0, kSquare, 10).filter (3.9, 6.6, 3, 2.4)
                .filterEnv (0, 4.9, 0.5, 3).volumeEnv (0, 6, 6.5, 2.5).glide (3.6),

            // ---- acid: other filters
            Maker ("Wet Two Pole Acid").osc1 (k4, kSaw, 7).filter (3.6, 7.8, 3, 2.6).poles (2, 2).filterEnv (0, 5, 0, 3)
                .volumeEnv (0, 6, 6, 2.6).glide (3.4),
            Maker ("Stereo Acid").osc1 (k4, kSaw, 7).filter (3.6, 7.2, 3, 2.3).spacing (0.9).filterEnv (0, 5, 0.5, 3)
                .volumeEnv (0, 6, 6.5, 2.6).glide (3.6),
            Maker ("Band Acid").osc1 (k4, kSaw, 9).filter (4.6, 7.2, 3, 2).highLow (1.4).filterEnv (0, 5, 0.5, 3)
                .volumeEnv (0, 6, 6.5, 2.6).glide (3.6),
            Maker ("Whistling Acid").osc1 (k4, kSquare, 5).filter (4.4, 8.6, 6, 1.8).filterEnv (0, 5.2, 1, 3.2)
                .volumeEnv (0, 6, 7, 2.8).glide (3.8),
            Maker ("Inverse Acid").osc1 (k4, kSaw, 7).filter (6.6, 7, 3, -2.2).filterEnv (0, 5, 0, 3)
                .volumeEnv (0, 6, 7, 2.6).glide (3.6),
            Maker ("Meow Acid").osc1 (k4, kSaw, 7).filter (3.2, 7.4, 3, 2.2).filterEnv (5, 5.2, 0, 3)
                .volumeEnv (0, 6, 8, 2.8).glide (3.8),
            Maker ("One Pole Acid").osc1 (k4, kSquare, 8).filter (3.4, 9.4, 3, 2.6).poles (1, 1).filterEnv (0, 5, 0.5, 3)
                .volumeEnv (0, 6, 6.5, 2.6).glide (3.4),
            Maker ("Vowel Acid").osc1 (k4, kSaw, 7).filter (3.9, 7.4, 3, 1.4).spacing (1.6).poles (4, 2)
                .filterEnv (0, 5.6, 2, 3.2).volumeEnv (0, 6, 7.5, 2.8).glide (3.8),

            // ---- acid: other oscillators and movement
            Maker ("Acid With Sub").osc1 (k4, kSaw, 6).osc2 (k8, 0, kTriangle, 8).filter (3.8, 7, 3, 2.4)
                .filterEnv (0, 4.8, 0.5, 3).volumeEnv (0, 6, 6.5, 2.6).glide (3.6),
            Maker ("Fifth Acid").osc1 (k4, kSaw, 6).osc2 (k4, 7, kSquare, 5).filter (3.8, 6.8, 3, 2.3)
                .filterEnv (0, 5, 0.5, 3).volumeEnv (0, 6, 6.5, 2.6).glide (3.6),
            Maker ("Sync Acid").osc1 (k4, kSaw, 1).osc2 (k4, 6, kSaw, 9).sync().filter (4.4, 6.6, 3, 2)
                .filterEnv (0, 5, 0.5, 3).volumeEnv (0, 6, 6.5, 2.6).glide (3.6).pedal (kPgm, kOsc2Pitch, 6.4)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Metal Acid").osc1 (k4, 1.7, 10).osc3Silent (k4, 5, kSaw).fm().filter (4.8, 7, 3, 2.2)
                .filterEnv (0, 5, 0.5, 3).volumeEnv (0, 6, 6.5, 2.6).glide (3.6),
            Maker ("Pulse Width Acid").osc1 (k4, kPulse25, 7).filter (3.9, 6.8, 3, 2.2).filterEnv (0, 5, 0.5, 3)
                .volumeEnv (0, 6, 6.5, 2.6).glide (3.6).lfo (5.2).pedal (kTri, kWave, 5.4),
            Maker ("Wobbling Acid").osc1 (k4, kSaw, 7).filter (4.4, 7.4, 3, 0.6).volumeEnv (0, 6, 10, 2.8).glide (3.8)
                .lfo (5.6, kToKey).pedal (kTri, kFilter, 4.6),
            Maker ("Bubbling Acid").osc1 (k4, kSquare, 7).filter (4.4, 7.6, 3, 0.4).volumeEnv (0, 6, 10, 2.8).glide (3.4)
                .lfo (7.6).pedal (kSampleHold, kFilter, 4.8),
            Maker ("Gritty Acid").osc1 (k4, kSaw, 7).noise (3.4).osc3Silent (k4, 0.3, kSaw).filter (3.8, 6.6, 3, 2.2)
                .filterEnv (0, 5, 0.5, 3).volumeEnv (0, 6, 6.5, 2.6).glide (3.6).pedal (kOsc3, kFilter, 4.6),
        };
    }
}
