// Wanderer: factory sounds 449-512, percussion. Written to be played around C2-C3; the key tunes the drum.
// Most drums take their pitch drop from the filter's envelope (the pedal's bus at PGM: Filter Env to PITCH).
#include "factory_sounds.h"

namespace wanderer
{
    using namespace at;

    namespace
    {
        // The filter's envelope bends the pitch up by `amount` of the pedal's bus (10 is three octaves)
        Maker& drop (Maker& maker, double amount)
        {
            return maker.pedal (kPgm, kPitch, amount).pedalPgm (kFilterEnvSource, kToLfoRate);
        }
        // The filter's envelope opens a source's level through the wheel's bus (which the key's velocity lifts)
        Maker& burst (Maker& maker, int destination, double amount)
        {
            return maker.wheelByVelocity().wheel (kPgm, kPgmDest, amount).wheelPgm (kFilterEnvSource, destination);
        }
    }

    std::vector<Preset> percussionSounds()
    {
        std::vector<Preset> sounds;
        auto add = [&sounds] (Maker& maker) { sounds.push_back (maker); };

        // ---- kicks
        add (drop (Maker ("Full On Kick").osc1 (k8, kTriangle, 10).filter (5, 0, 0, 2.4).filterEnv (0, 3.8, 0, 3)
                       .volumeEnv (0, 5.6, 0, 3.6).retrigger(), 9));
        add (drop (Maker ("Dark Kick").osc1 (k8, kTriangle, 10).filter (4, 0, 0, 2).filterEnv (0, 4.4, 0, 3.4)
                       .volumeEnv (0, 6.2, 0, 4).retrigger(), 7.4));
        add (drop (Maker ("Hi Tech Kick").osc1 (k8, kTriangle, 10).noise (3).filter (6, 0, 0, 3).poles (2, 2)
                       .filterEnv (0, 3.2, 0, 3).volumeEnv (0, 5, 0, 3.2).retrigger(), 10));
        add (drop (Maker ("Progressive Kick").osc1 (k8, kTriangle, 10).filter (4.4, 0, 0, 1.4).filterEnv (0, 4.6, 0, 3.6)
                       .volumeEnv (0, 6.4, 0, 4.2).retrigger(), 6.5));
        add (drop (Maker ("Hard Kick").osc1 (k8, kTriangle, 10).osc2 (k8, 0, kTriangle, 10).osc3 (k8, 0, 1.2, 10)
                       .filter (5.6, 0, 0, 2.4).poles (2, 2).filterEnv (0, 3.9, 0, 3).volumeEnv (0, 5.6, 0, 3.6).retrigger(), 8.6));
        add (burst (drop (Maker ("Click Kick").osc1 (k8, kTriangle, 10).filter (6.4, 0, 0, 2.6).poles (2, 2)
                              .filterEnv (0, 3.4, 0, 3).volumeEnv (0, 5.5, 0, 3.6).retrigger(), 8.4), kToNoiseLevel, 9));
        add (drop (Maker ("Square Kick").osc1 (k8, kSquare, 9).filter (4.6, 1, 0, 2.6).filterEnv (0, 3.8, 0, 3)
                       .volumeEnv (0, 5.4, 0, 3.6).retrigger(), 8.6));
        add (drop (Maker ("Long Boom Kick").osc1 (k8, kTriangle, 10).filter (4.6, 0, 0, 1.6).filterEnv (0, 4.4, 0, 4)
                       .volumeEnv (0, 7.6, 0, 5.6).retrigger(), 7.6));
        add (drop (Maker ("Metal Kick").osc1 (k8, kTriangle, 10).osc3Silent (k2, 6.4, kSquare).fm().filter (6.4, 0, 0, 2.4)
                       .poles (2, 2).filterEnv (0, 4.2, 0, 3).volumeEnv (0, 5.6, 0, 3.6).retrigger(), 8.4));
        add (drop (Maker ("Laser Kick").osc1 (k8, kTriangle, 10).osc2 (k8, 0, kSaw, 3).filter (6, 3, 0, 2).filterEnv (0, 5, 0, 4)
                       .volumeEnv (0, 6, 0, 4).retrigger(), 10));
        add (drop (Maker ("Kick With Sub Tail").osc1 (k8, kTriangle, 10).filter (4.8, 0, 0, 2.4).filterEnv (0, 3.8, 0, 3)
                       .volumeEnv (0, 5.4, 5, 3.4).retrigger(), 9));
        add (drop (Maker ("Impact").osc1 (k16, kTriangle, 10).noise (8).filter (6, 0, 0, 2).poles (2, 2).filterEnv (0, 5.6, 0, 5)
                       .volumeEnv (0, 7.6, 0, 6.4).retrigger(), 7));

        // ---- snares and claps
        add (drop (Maker ("Noise Snare").osc1 (k4, kTriangle, 6).noise (8).filter (7.2, 2, 0, 1).filterEnv (0, 4, 0, 3.5)
                       .volumeEnv (0, 5, 0, 3.8).retrigger(), 4));
        add (Maker ("Tight Snare").osc1 (k4, kTriangle, 4).noise (9).filter (8, 3, 0, 0.6).highLow (0.6).filterEnv (0, 3.4, 0, 3)
                 .volumeEnv (0, 4.2, 0, 3.2).retrigger());
        add (drop (Maker ("Fat Snare").osc1 (k8, kTriangle, 9).osc2 (k4, 5, kTriangle, 5).noise (7).filter (6.4, 1, 0, 1.4)
                       .poles (2, 2).filterEnv (0, 4.4, 0, 3.8).volumeEnv (0, 5.6, 0, 4.2).retrigger(), 5));
        add (Maker ("Rim Shot").osc1 (k2, kSquare, 8).noise (6).filter (7.4, 5, 0, 0.8).highLow (1.8).filterEnv (0, 2.8, 0, 2.6)
                 .volumeEnv (0, 3.8, 0, 3).retrigger());
        add (Maker ("Snare Swell").osc1 (k4, kTriangle, 3).noise (9).filter (6, 2, 0, 1.4).filterEnv (6.6, 2.4, 0, 2.4)
                 .volumeEnv (6.6, 2.4, 0, 2.4).retrigger());
        add (Maker ("Snare Roll").osc1 (k4, kTriangle, 8).filter (2.6, 1, 0, 3.4).filterEnv (0, 3.8, 0, 3).volumeEnv (0, 6, 10, 3)
                 .filterGate (kGateSampleHold).lfo (8.4, kToKey).pedal (kPgm, kPgmDest, 10)
                 .pedalPgm (kFilterEnvSource, kToNoiseLevel));
        add (Maker ("Clap").noise (9).filter (6.6, 5, 0, 0.5).highLow (1.6).filterEnv (0, 4, 0, 4).volumeEnv (0, 4.8, 0, 4)
                 .retrigger().lfo (9.3, kToKey).pedal (kSq, kPgmDest, 6).pedalPgm (kNoise, kToNoiseLevel));
        add (Maker ("Tight Clap").noise (9).filter (7.2, 6, 0, 0).highLow (2.2).poles (2, 2).volumeEnv (0, 4, 0, 3.4)
                 .retrigger().lfo (9.6, kToKey).pedal (kSq, kPgmDest, 5).pedalPgm (kNoise, kToNoiseLevel));
        add (Maker ("Wide Clap").noise (9).filter (6.2, 5.5, 0, 0.6).spacing (1.2).filterEnv (0, 4.4, 0, 4)
                 .volumeEnv (0, 5.4, 0, 4.4).retrigger().lfo (9, kToKey).pedal (kSq, kPgmDest, 6).pedalPgm (kNoise, kToNoiseLevel));

        // ---- hats, shakers and cymbals
        add (Maker ("Closed Hat").noise (9).filter (9.4, 2, 0, 0).highLow (2.6).volumeEnv (0, 3.4, 0, 3).retrigger());
        add (Maker ("Tick Hat").noise (9).filter (9.8, 0, 0, 0).highLow (3).poles (1, 1).volumeEnv (0, 2.6, 0, 2.6).retrigger());
        add (Maker ("Open Hat").noise (9).filter (9.4, 3, 0, 0).highLow (2.4).volumeEnv (0, 6.2, 0, 5).retrigger());
        add (Maker ("Half Open Hat").noise (9).filter (9, 4.5, 0, 0).highLow (2.8).volumeEnv (0, 4.8, 0, 4).retrigger());
        add (Maker ("Metal Hat").osc1 (k1, kSquare, 8).osc2 (k1, 6.3, kSquare, 8).osc3Silent (k1, 3.7, kSquare).fm()
                 .filter (9.4, 3, 0, 0).highLow (2.4).volumeEnv (0, 3.8, 0, 3.4).retrigger());
        add (Maker ("Sizzle Hat").noise (9).filter (8.8, 6.5, 0, 0).highLow (3).volumeEnv (0, 5.4, 0, 4.4).retrigger());
        add (Maker ("Reverse Hat").noise (9).filter (9.4, 2, 0, 0).highLow (2.6).volumeEnv (6.4, 3, 0, 2.6).retrigger());
        add (Maker ("Auto Hats Sixteenths").filter (9.4, 2, 0, 0).highLow (2.6).filterEnv (0, 3.4, 0, 3).volumeEnv (0, 6, 10, 2.6)
                 .filterGate (kGateClock).clock (12).pedal (kPgm, kPgmDest, 10).pedalPgm (kFilterEnvSource, kToNoiseLevel));
        add (Maker ("Shaker").noise (9).filter (8.4, 3, 0, 0).highLow (2.2).volumeEnv (3.4, 4.4, 0, 3.6).retrigger());
        add (Maker ("Tambourine").noise (7).osc1 (k1, kSquare, 4).osc2 (k1, 6.8, kSquare, 4).filter (9.4, 2, 0, 0).highLow (2.6)
                 .volumeEnv (0, 5.4, 0, 4.4).retrigger().lfo (8.8, kToKey).pedal (kTri, kPgmDest, 6).pedalPgm (kNoise, kToNoiseLevel));
        add (Maker ("Ride").osc1 (k1, kSquare, 7).osc2 (k1, 6.3, kSquare, 7).osc3Silent (k1, 2.3, kSquare).fm().noise (3)
                 .filter (9.2, 2, 0, 0).highLow (2).volumeEnv (0, 7.4, 0, 6).retrigger());
        add (Maker ("Crash").noise (9).osc1 (k1, kSquare, 4).osc2 (k1, 5.3, kSquare, 4).filter (9.6, 1, 0, -0.5).highLow (1.5)
                 .filterEnv (0, 8, 0, 7).volumeEnv (0, 8, 0, 7).retrigger());

        // ---- toms
        add (drop (Maker ("Tom").osc1 (k4, kTriangle, 10).filter (5.6, 1, 0, 1.5).filterEnv (0, 4.6, 0, 3.6)
                       .volumeEnv (0, 5.8, 0, 4).retrigger(), 4.6));
        add (drop (Maker ("Noise Tom").osc1 (k4, kTriangle, 9).noise (4).filter (5, 3, 0, 2).filterEnv (0, 4.8, 0, 3.8)
                       .volumeEnv (0, 5.8, 0, 4).retrigger(), 5.4));
        add (drop (Maker ("Metal Tom").osc1 (k4, kTriangle, 9).osc3Silent (k4, 5.5, kTriangle).fm().filter (6.4, 1, 0, 1)
                       .filterEnv (0, 4.6, 0, 3.6).volumeEnv (0, 5.8, 0, 4).retrigger(), 4));
        add (drop (Maker ("Square Tom").osc1 (k4, kSquare, 8).filter (5.4, 2, 0, 1.6).poles (2, 2).filterEnv (0, 4.4, 0, 3.6)
                       .volumeEnv (0, 5.4, 0, 3.8).retrigger(), 5));
        add (drop (Maker ("Rising Tom").osc1 (k4, kTriangle, 10).filter (6, 1, 0, 0).filterEnv (0, 5, 0, 3.6)
                       .volumeEnv (0, 5.6, 0, 4).retrigger().upsideDown(), 4));
        add (Maker ("Conga").osc1 (k4, kTriangle, 7).filter (kCutoffAtKey, 9.4, 10, 0.6).filterEnv (0, 3.4, 0, 3)
                 .volumeEnv (0, 5, 0, 3.6).retrigger());

        // ---- trance percussion: zaps, ticks and pings
        add (drop (Maker ("Zap Perc").osc1 (k4, kSaw, 8).filter (7, 5, 0, 1).filterEnv (0, 4, 0, 3).volumeEnv (0, 4.6, 0, 3)
                       .retrigger(), 10));
        add (drop (Maker ("Laser Tick").osc1 (k1, kSaw, 8).filter (7.6, 6.5, 0, 0).filterEnv (0, 2.8, 0, 2.6)
                       .volumeEnv (0, 3.4, 0, 2.8).retrigger(), 10));
        add (Maker ("Wood Block").osc1 (k2, kTriangle, 9).osc2 (k1, 5, kTriangle, 4).filter (6.6, 3, 6, 1.2).highLow (1)
                 .filterEnv (0, 3, 0, 3).volumeEnv (0, 4.2, 0, 3).retrigger());
        add (Maker ("Clave").osc1 (k1, kTriangle, 3).filter (kCutoffTwoOctavesUp, 8.5, 10, 0).volumeEnv (0, 4, 0, 3).retrigger());
        add (Maker ("Cowbell").osc1 (k2, kSquare, 8).osc2 (k2, 6.8, kSquare, 8).filter (6.8, 4, 5, 0).highLow (2.2)
                 .volumeEnv (0, 5.2, 0, 4).retrigger());
        add (Maker ("Rim Click").noise (6).osc1 (k1, kSquare, 7).filter (7, 7, 0, 0).highLow (3).volumeEnv (0, 2.4, 0, 2)
                 .retrigger());
        add (Maker ("Bubble Perc").osc1 (k4, kTriangle, 6).filter (4.6, 9.6, 5, 1.6).filterEnv (3.8, 3, 0, 3)
                 .volumeEnv (0, 4.6, 0, 3.4).retrigger());
        add (Maker ("Metal Ping").osc1 (k2, kTriangle, 8).osc3Silent (k1, 6.6, kTriangle).fm().filter (9, 0, 5, 0)
                 .volumeEnv (0, 5.6, 0, 4.6).retrigger());
        add (Maker ("Random Blip Perc").osc1 (k2, kSquare, 8).filter (7, 5, 0, 1).filterEnv (0, 3.4, 0, 3).volumeEnv (0, 4.2, 0, 3)
                 .retrigger().lfo (9).pedal (kSampleHold, kPitch, 5.4));
        add (Maker ("Scratch").noise (8).osc1 (k4, kSaw, 3).filter (4, 7.4, 0, 2.6).filterEnv (4.2, 4.4, 0, 3.6)
                 .volumeEnv (0, 5.4, 0, 3.6).retrigger());
        add (Maker ("Squelch Perc").noise (9).filter (4.4, 8, 0, 2.6).filterEnv (0, 3.8, 0, 3).volumeEnv (0, 4.6, 0, 3.4)
                 .retrigger());
        add (Maker ("Thud").noise (10).filter (3.2, 0, 0, 1.6).filterEnv (0, 3.6, 0, 3).volumeEnv (0, 5, 0, 3.6).retrigger());
        add (Maker ("Snap").osc1 (k1, kPulse10, 9).filter (9, 7.4, 0, 0).poles (2, 2).volumeEnv (0, 2.4, 0, 2.4).retrigger());
        add (Maker ("Sync Zap Perc").osc1 (k8, kSaw, 2).osc2 (k8, 7, kSaw, 9).sync().filter (8.6, 4, 0, 0).filterEnv (0, 5, 0, 3)
                 .volumeEnv (0, 5.6, 0, 3.4).retrigger().pedal (kPgm, kOsc2Pitch, 9).pedalPgm (kFilterEnvSource, kToLfoRate));
        add (Maker ("Noise Zap").noise (9).filter (3.4, 8.2, 0, 3).filterEnv (0, 4.4, 0, 3).volumeEnv (0, 5, 0, 3.4).retrigger());
        add (Maker ("Glass Tick").osc1 (k1, kTriangle, 8).osc3Silent (k1, 2, kTriangle).fm().filter (9.4, 0, 0, 0)
                 .volumeEnv (0, 3.2, 0, 3).retrigger());

        // ---- drops, swells and hits
        add (drop (Maker ("Sub Drop").osc1 (k4, kTriangle, 10).filter (5, 0, 0, 0).filterEnv (0, 8, 0, 6).volumeEnv (0, 8.4, 0, 6)
                       .retrigger(), 8.2));
        add (drop (Maker ("Reverse Kick").osc1 (k8, kTriangle, 10).filter (5.4, 0, 0, 1).filterEnv (6.6, 2, 0, 2)
                       .volumeEnv (6.6, 2, 0, 2).retrigger(), 8));
        add (drop (Maker ("Flam Kick").osc1 (k8, kTriangle, 10).filter (1.5, 0, 0, 4).filterEnv (0, 3.6, 0, 3)
                       .volumeEnv (0, 5.6, 0, 3.6).retrigger().filterGate (kGateSampleHold).lfo (8.6, kToKey), 8));
        add (Maker ("Tuned Noise Hit").noise (10).filter (kCutoffTwoOctavesUp, 8.3, 10, 0.4).filterEnv (0, 3.6, 0, 3)
                 .volumeEnv (0, 5.6, 0, 4).retrigger());

        // ---- playing by themselves under a held key, in time with the clock or the LFO
        add (burst (drop (Maker ("Kick Roll Sixteenths").osc1 (k8, kTriangle, 0).filter (5, 0, 0, 2).filterEnv (0, 3.8, 0, 3)
                              .volumeEnv (0, 6, 10, 3).filterGate (kGateClock).clock (12), 8.6), kToLevel1, 10));
        add (burst (drop (Maker ("Auto Zap Sixteenths").osc1 (k4, kSaw, 0).filter (7, 5, 0, 1).filterEnv (0, 3.8, 0, 3)
                              .volumeEnv (0, 6, 10, 3).filterGate (kGateClock).clock (12), 10), kToLevel1, 10));
        add (Maker ("Auto Bubble Eighths").osc1 (k4, kTriangle, 0).filter (4.6, 7.9, 5, 1.6).filterEnv (3.8, 3.4, 0, 3)
                 .volumeEnv (0, 6, 10, 3).filterGate (kGateClock).clock (24).pedal (kPgm, kPgmDest, 10)
                 .pedalPgm (kFilterEnvSource, kToLevel1));
        add (Maker ("Random Perc Machine").osc1 (k2, kSquare, 0).filter (7, 5, 0, 0).filterEnv (0, 3.6, 0, 3)
                 .volumeEnv (0, 6, 10, 3).filterGate (kGateSampleHold).lfo (7.6).pedal (kPgm, kPgmDest, 10)
                 .pedalPgm (kFilterEnvSource, kToLevel1).wheelByVelocity().wheel (kSampleHold, kPitch, 6));
        add (Maker ("Auto Shaker Sixteenths").filter (8.4, 3, 0, 0).highLow (2.2).filterEnv (3.6, 3.6, 0, 3).volumeEnv (0, 6, 10, 2.6)
                 .filterGate (kGateClock).clock (12).pedal (kPgm, kPgmDest, 10).pedalPgm (kFilterEnvSource, kToNoiseLevel));

        return sounds;
    }
}
