// Wanderer: factory sounds 129-192, lead: the melodic and the squelching trance leads. Written to be played
// around C3-C6. Where a sound has no vibrato of its own, the mod wheel brings it in.
#include "factory_sounds.h"

namespace wanderer
{
    using namespace at;

    std::vector<Preset> leadSounds()
    {
        return {
            // ---- melodic leads
            Maker ("Classic Saw Lead").osc1 (k4, kSaw, 7.5).osc2 (k4, 0.08, kSaw, 7).filter (6.6, 2, 5, 1)
                .filterEnv (1, 6, 6, 4).volumeEnv (0.5, 6, 9, 4).glide (3.2).lfo (6.3).vibrato(),
            Maker ("Square Lead").osc1 (k4, kSquare, 7.5).filter (6.4, 1.5, 6, 0.6).filterEnv (1, 6, 7, 4)
                .volumeEnv (1, 6, 9.5, 4).glide (3.4).lfo (6.2).vibrato(),
            Maker ("Pure Triangle Lead").osc1 (k4, kTriangle, 8).filter (7.4, 0, 6, 0).volumeEnv (2.5, 6, 10, 4.4)
                .lfo (6).vibrato (1.2),
            Maker ("Pulse Lead").osc1 (k4, kPulse10, 8).filter (7.2, 3, 5, 0.5).highLow (0.4).filterEnv (0, 6, 6, 4)
                .volumeEnv (0.5, 6, 9.5, 4).lfo (6.2).vibrato(),
            Maker ("Fat Three Saw Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.17, kSaw, 8).osc3 (k4, -0.15, kSaw, 8)
                .filter (7, 1, 5, 0.6).filterEnv (1, 6, 7, 4.4).volumeEnv (1, 6, 9.5, 4.4).lfo (6).vibrato(),
            Maker ("Goa Fifth Lead").osc1 (k4, kSaw, 7.5).osc2 (k4, 7, kSaw, 5.5).filter (6.4, 2, 5, 1.1)
                .filterEnv (0.5, 6.2, 5, 4).volumeEnv (0.5, 6, 9, 4).glide (3).lfo (6.3).vibrato(),
            Maker ("Octave Lead").osc1 (k4, kSaw, 7).osc2 (k2, 0.05, kSquare, 5).filter (7, 1.5, 6, 0.8)
                .filterEnv (0, 6, 6, 4).volumeEnv (0.5, 6, 9.5, 4).lfo (6.2).vibrato(),
            Maker ("Pulse Width Lead").osc1 (k4, kPulse35, 7.5).osc2 (k4, 0.06, kPulse25, 6).filter (6.8, 1, 5, 0.6)
                .filterEnv (1, 6, 7, 4).volumeEnv (0.5, 6, 9.5, 4).lfo (4.8).pedal (kTri, kWave, 5.6),

            // ---- squelch: the resonant filter shaped by its envelope
            Maker ("Squelch Lead").osc1 (k4, kSaw, 7).filter (4.6, 6.6, 5, 2.2).filterEnv (0, 5.4, 1.5, 3.6)
                .volumeEnv (0, 6, 8.5, 3.6).retrigger().glide (3),
            Maker ("Slow Squelch Lead").osc1 (k4, kSaw, 7).osc2 (k4, 0.07, kSquare, 5).filter (4.2, 7, 5, 2.2)
                .filterEnv (4.8, 5.8, 2, 4).volumeEnv (0, 6, 9, 3.8).retrigger(),
            Maker ("Quack Lead").osc1 (k4, kPulse35, 8).filter (5.4, 7.2, 5, 1.4).poles (2, 2).filterEnv (3.6, 4.6, 0, 3.6)
                .volumeEnv (0, 6, 9, 3.4).retrigger(),
            Maker ("Wet Square Lead").osc1 (k4, kSquare, 7).filter (4.4, 7.4, 6, 2).poles (3, 3).filterEnv (0, 6, 3, 4)
                .volumeEnv (0, 6, 9, 3.8).glide (3.6),
            Maker ("Chirp Lead").osc1 (k4, kSaw, 7).filter (5, 7.8, 6, 3).filterEnv (0, 3.4, 0, 3).volumeEnv (0, 6, 9, 3.4)
                .retrigger(),
            Maker ("Pinched Lead").osc1 (k4, kSaw, 9).osc2 (k4, 0.06, kSaw, 7).filter (5.6, 6.4, 6, 1.6).highLow (2.4)
                .filterEnv (0, 5.6, 3, 4).volumeEnv (0, 6, 9, 3.8).glide (3),
            Maker ("Liquid Drop Lead").osc1 (k4, kSaw, 5).filter (kCutoffOctaveUp, 8.3, 10, 1).filterEnv (0, 4.4, 0, 3.6)
                .volumeEnv (0, 6, 9, 3.6).retrigger().glide (2.8),
            Maker ("Squelch Fifth Lead").osc1 (k4, kSaw, 7).osc2 (k4, 7, kSquare, 5).filter (4.8, 6.8, 5, 1.8).spacing (0.7)
                .filterEnv (0, 5.6, 2, 3.8).volumeEnv (0, 6, 9, 3.8).retrigger(),

            // ---- vowels: two resonant peaks set apart by SPACING
            Maker ("Vowel Ooh Lead").osc1 (k4, kPulse25, 7).osc2 (k4, 0.05, kSaw, 5).filter (5.9, 6.6, 2, 0).spacing (-1.5)
                .volumeEnv (3.6, 6, 10, 4.6).lfo (5.8).vibrato (0.8),
            Maker ("Vowel Aah Lead").osc1 (k4, kSaw, 7).osc2 (k4, 0.06, kPulse35, 5).filter (6.3, 6.4, 2, 0).spacing (-0.65)
                .volumeEnv (3.4, 6, 10, 4.6).lfo (5.8).vibrato (0.8),
            Maker ("Vowel Eee Lead").osc1 (k4, kPulse15, 7).osc2 (k4, 0.05, kSaw, 6).filter (7.4, 6.8, 2, 0).spacing (-3)
                .volumeEnv (3.4, 6, 10, 4.6).lfo (5.8).vibrato (0.8),
            Maker ("Talking Lead").osc1 (k4, kSaw, 8).filter (6.6, 6.8, 2, 0).spacing (-2.6).filterEnv (0, 5.8, 2, 4)
                .volumeEnv (0, 6, 9.5, 3.8).retrigger().pedal (kPgm, kPgmDest, 7.6).pedalPgm (kFilterEnvSource, kToSpacing),
            Maker ("Yoy Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.07, kPulse25, 5).filter (6.4, 6.6, 2, 0).spacing (-1.4)
                .volumeEnv (0.5, 6, 10, 4).lfo (5, kToKey).pedal (kTri, kPgmDest, 6.6).pedalPgm (kNoise, kToSpacing),
            Maker ("Alien Choir Lead").osc1 (k4, kPulse10, 8).osc2 (k4, 7, kPulse15, 5).filter (6.2, 7, 2, 0).spacing (-1)
                .volumeEnv (2, 6, 10, 4.4).lfo (6.8).pedal (kSampleHold, kPgmDest, 5.6).pedalPgm (kNoise, kToSpacing),
            Maker ("Throat Lead").osc1 (k8, kSaw, 9).osc2 (k8, 0.04, kPulse25, 5).filter (6.6, 7.6, 0, 0).spacing (-2)
                .volumeEnv (2, 6, 10, 4.4).lfo (3).pedal (kTri, kFilter, 4),
            Maker ("Whispering Lead").noise (9).osc1 (k4, kSaw, 3).filter (6.3, 7.4, 6, 0).spacing (-0.65)
                .volumeEnv (2.5, 6, 10, 4.6).glide (3.4),

            // ---- leads that move by themselves
            Maker ("Slow Wah Lead").osc1 (k4, kSaw, 7.5).osc2 (k4, 0.07, kSaw, 6).filter (6, 5, 5, 0)
                .volumeEnv (0.5, 6, 10, 4).lfo (4.2).pedal (kTri, kFilter, 4.2),
            Maker ("Wow Lead").osc1 (k4, kSaw, 7.5).filter (4.8, 6.4, 5, 1.6).filterEnv (5.2, 6, 6, 4)
                .volumeEnv (0.5, 6, 9.5, 4).retrigger().lfo (6.2).vibrato(),
            Maker ("Bubble Lead").osc1 (k4, kSquare, 7.5).filter (6.2, 6.6, 5, 0).volumeEnv (0.5, 6, 10, 4)
                .lfo (7.4).pedal (kSampleHold, kFilter, 4.6),
            Maker ("Swirl Lead").osc1 (k4, kSaw, 7.5).osc2 (k4, 0.08, kPulse35, 6).filter (6.2, 5.6, 5, 0).spacing (0.8)
                .volumeEnv (1, 6, 10, 4.2).lfo (3.4).pedal (kTri, kPgmDest, 6).pedalPgm (kNoise, kToSpacing),
            Maker ("Ping Pong Lead").osc1 (k4, kPulse25, 7.5).filter (7, 1.5, 5, 0.6).filterEnv (0, 5.6, 5, 4)
                .volumeEnv (0, 6, 9.5, 4).lfo (6.4, kToKey).pedal (kSq, kPgmDest, 9).pedalPgm (kNoise, kToPan),
            // oscillator 2 sits a semitone up and the square moves it a semitone each way: the key and a tone above
            Maker ("Trill Lead").osc2 (k4, 1, kSquare, 8).filter (6.8, 1, 6, 0.4).volumeEnv (0.5, 6, 9.5, 4)
                .lfo (7.8, kToKey).pedal (kSq, kOsc2Pitch, 1.67),
            Maker ("Wobbly Lead").osc1 (k4, kSaw, 7).osc2 (k4, 0.1, kTriangle, 7).filter (6.4, 2, 5, 0.6)
                .volumeEnv (1, 6, 9.5, 4.2).glide (4).lfo (5.2).pedal (kTri, kPitch, 1.9),
            Maker ("Soft Sync Lead").osc1 (k4, kTriangle, 4).osc2 (k4, 3, kTriangle, 8).sync().filter (7.4, 0.5, 5, 0)
                .volumeEnv (1, 6, 9.5, 4.2).lfo (3.6).pedal (kTri, kOsc2Pitch, 5),

            // ---- chords and intervals from the three oscillators
            Maker ("Major Chord Lead").osc1 (k4, kSaw, 7).osc2 (k4, 4, kSaw, 6.5).osc3 (k4, 7, kSaw, 6.5)
                .filter (6.6, 1, 5, 0.8).filterEnv (0, 6, 5, 4).volumeEnv (0.5, 6, 9, 4.2),
            Maker ("Minor Chord Lead").osc1 (k4, kSquare, 7).osc2 (k4, 3, kSquare, 6.5).osc3 (k4, 7, kSquare, 6.5)
                .filter (6, 1.5, 5, 0.8).filterEnv (2, 6.4, 6, 4.4).volumeEnv (2, 6, 9.5, 4.6),
            Maker ("Suspended Chord Lead").osc1 (k4, kPulse25, 7).osc2 (k4, 5, kPulse35, 6.5).osc3 (k4, 7, kSaw, 5)
                .filter (7, 0.5, 5, 0.4).poles (2, 2).volumeEnv (1, 6, 9.5, 4.4).lfo (4.6).pedal (kTri, kWave, 4.4),
            Maker ("Power Fifth Lead").osc1 (k4, kSaw, 10).osc2 (k4, 7, kSaw, 10).osc3 (k8, 0, kSquare, 10)
                .filter (7, 1, 5, 0.6).poles (2, 2).filterEnv (0, 5.8, 4, 4).volumeEnv (0, 6, 9, 4),
            Maker ("Fourth Lead").osc1 (k4, kSquare, 7).osc2 (k4, 5, kTriangle, 8).filter (6.8, 1, 6, 0.5)
                .filterEnv (0, 6, 6, 4).volumeEnv (0.5, 6, 9.5, 4).glide (3).lfo (6.2).vibrato(),
            Maker ("Sub Octave Lead").osc1 (k4, kSaw, 7).osc2 (k8, 0, kTriangle, 9).filter (6.4, 2, 5, 1)
                .filterEnv (0, 6, 5, 4).volumeEnv (0.5, 6, 9.5, 4).glide (3.4).lfo (6.2).vibrato(),
            Maker ("Beating Squares Lead").osc1 (k4, kSquare, 7.5).osc2 (k4, 0.11, kSquare, 7.5).filter (6.6, 0.5, 6, 0.4)
                .filterEnv (0, 6, 7, 4).volumeEnv (1, 6, 9.5, 4.2).lfo (6).vibrato(),
            Maker ("Octave Trill Lead").osc1 (k4, kSaw, 7).osc2 (k4, 0, kSquare, 7).filter (6.8, 1.5, 5, 0.6)
                .volumeEnv (0.5, 6, 9.5, 4).lfo (7.6, kToKey).pedal (kSq, kOsc2Pitch, 5.8),

            // ---- pure tones and whistles
            Maker ("Whistler").noise (0.5).filter (kCutoffTwoOctavesUp, 10, 10, 0).volumeEnv (4.2, 6, 10, 4.2).glide (3.6)
                .lfo (5.9).wheel (kTri, kFilter, 0.8).volume (8),
            Maker ("Sine Glide Lead").osc1 (k4, 0.3, 8).filter (6.4, 0, 8, 0).volumeEnv (4.4, 6, 10, 4.6).glide (6.2).lfo (5.9)
                .pedal (kTri, kPitch, 0.9),
            Maker ("Whine Lead").osc1 (k2, 1.4, 8).filter (7.2, 1, 7, 0).volumeEnv (1, 6, 10, 4).glide (6.4)
                .lfo (6).vibrato (1.1),
            Maker ("Chirping Lead").osc1 (k1, kTriangle, 8).filter (8.4, 0, 6, 0).filterEnv (0, 5.6, 2, 4)
                .volumeEnv (2, 6, 10, 3.6).glide (3).lfo (7.2).pedal (kTri, kPitch, 1.2, kFilterEnv),
            Maker ("Glass Lead").osc1 (k4, kTriangle, 8).osc2 (k1, 0.03, kTriangle, 3).filter (8.4, 0, 5, 0)
                .volumeEnv (0, 7.6, 5, 5.6).lfo (5.8).vibrato (0.8),
            Maker ("Soft FM Lead").osc1 (k4, kTriangle, 8).osc3Silent (k4, 0, kTriangle).fm().filter (7.2, 0, 6, 0.5)
                .filterEnv (0, 6.4, 4, 4.4).volumeEnv (0.5, 6.4, 8.5, 4.6).lfo (5.8).vibrato (0.8),
            Maker ("Breath Lead").osc1 (k4, kTriangle, 7).noise (4).filter (6.2, 4.5, 9, 0.4).filterEnv (4, 6, 6, 4.4)
                .volumeEnv (3.6, 6, 9.5, 4.4).lfo (5.8).vibrato(),
            Maker ("Buzz Lead").osc1 (k4, kPulse25, 8).osc3Silent (k4, 0.2, kSaw).filter (6.8, 3.5, 6, 0).highLow (0.6)
                .volumeEnv (2.5, 6, 10, 3.6).pedal (kOsc3, kFilter, 5.6),

            // ---- night forest: croaks, hoots and gurgles
            Maker ("Croak Lead").osc1 (k8, kSaw, 9).filter (5.2, 7.2, 4, 1.2).spacing (1).filterEnv (0, 4.8, 0, 3.4)
                .volumeEnv (0, 5.6, 0, 3.4).retrigger().lfo (8.4, kToKey).pedal (kSq, kPgmDest, 9).pedalPgm (kNoise, kToLevel1),
            Maker ("Hoot Lead").osc1 (k4, kTriangle, 9).filter (5.6, 3, 8, 0.6).filterEnv (0, 5.4, 0, 4)
                .volumeEnv (3.6, 6.4, 4, 4.6).retrigger().pedal (kPgm, kPitch, 2.4).pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Buzzing Lead").osc1 (k4, kPulse15, 9).filter (8, 1, 5, 0).poles (2, 2).volumeEnv (0.5, 6, 9.5, 3.6)
                .lfo (8.8).pedal (kTri, kWave, 6.4),
            Maker ("Bubbling Lead").osc1 (k4, kTriangle, 9).filter (3.4, 7.6, 6, 3).filterEnv (0, 4, 0, 3)
                .volumeEnv (0, 6, 10, 3.4).filterGate (kGateSampleHold).lfo (7.4).pedal (kSampleHold, kPitch, 3.4),
            Maker ("Dripping Lead").osc1 (k2, kTriangle, 6).filter (kCutoffTwoOctavesUp, 9.6, 10, 0.8).filterEnv (0, 4, 0, 3)
                .volumeEnv (0, 5.4, 0, 4).retrigger().upsideDown().pedal (kPgm, kPitch, 2.6)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Gurgle Lead").osc1 (k4, kSaw, 7.5).osc2 (k4, 0.07, kSquare, 5).filter (5.4, 7.4, 5, 0)
                .volumeEnv (0, 6, 10, 3.8).lfo (7.8).pedal (kPgm, kFilter, 5.4).pedalPgm (kSmoothed, kToLfoRate),
            Maker ("Rattle Lead").osc1 (k4, kSquare, 8).osc3Lfo (k1, 2, kSquare).filter (7, 3, 5, 0.4).filterEnv (0, 6, 5, 4)
                .volumeEnv (0, 6, 9.5, 3.6).pedal (kOsc3, kPgmDest, 9).pedalPgm (kNoise, kToLevel1),
            Maker ("Twitter Lead").osc1 (k1, kTriangle, 8).osc2 (k1, 7, kTriangle, 4).filter (8.6, 2, 5, 0).highLow (1)
                .volumeEnv (0, 6, 10, 3.4).lfo (8.6).pedal (kPgm, kPitch, 3.6).pedalPgm (kSmoothed, kToLfoRate),

            // ---- touch, glide and tone
            Maker ("Prog Solo Lead").osc1 (k4, kSaw, 8).osc2 (k8, 0.05, kSquare, 5).osc3 (k2, 0, kSaw, 4)
                .filter (6, 3, 5.5, 1.4).filterEnv (0.5, 6.4, 5, 4).volumeEnv (0.5, 6, 9, 4).glide (4.4).lfo (6.4).vibrato (1.3)
                .velocityToVolume (1),
            Maker ("Brassy Saw Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.1, kSaw, 8).filter (4.8, 1, 5, 1.6)
                .filterEnv (4.4, 5.8, 5, 4.2).volumeEnv (2.5, 6, 9.5, 4.2).lfo (6).vibrato (0.9),
            Maker ("Swell Lead").osc1 (k4, kSaw, 7).osc2 (k4, 0.09, kSquare, 6).filter (4.6, 2, 5, 1.6)
                .filterEnv (7, 6.5, 8, 5).volumeEnv (6.4, 6, 10, 5).lfo (6).vibrato(),
            Maker ("Staccato Lead").osc1 (k4, kSaw, 8).osc2 (k2, 0.04, kSaw, 4).filter (6.2, 2, 5, 1.4)
                .filterEnv (0, 4.6, 1, 3).volumeEnv (0, 5.4, 0, 3).retrigger().velocityToVolume (1),
            Maker ("Touch Lead").osc1 (k4, kSaw, 7.5).osc2 (k4, 0.07, kPulse35, 6).filter (4.4, 3, 5, 0.8)
                .filterEnv (0, 6, 5, 4).volumeEnv (0.5, 6, 9.5, 4).velocityToCutoff (2).velocityToVolume (1).lfo (6.2).vibrato(),
            Maker ("Chiff Lead").osc1 (k4, kSquare, 7).osc2 (k2, 0, kTriangle, 4).filter (7, 1, 6, 0).poles (2, 2)
                .filterEnv (0, 4, 0, 3).volumeEnv (1.5, 6, 9.5, 4).pedal (kPgm, kPgmDest, 7).pedalPgm (kFilterEnvSource, kToNoiseLevel)
                .lfo (6).vibrato(),
            Maker ("Long Glide Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.06, kSaw, 6).filter (6.8, 3.5, 6, 0.6)
                .filterEnv (0, 6.2, 6, 4).volumeEnv (0, 6, 10, 4).glide (7.2).lfo (6.2).vibrato(),
            Maker ("Drone And Lead").osc1 (k4, kPulse25, 8).osc2 (k4, 0.05, kSaw, 5).osc3 (k8, 0, kSaw, 5).osc3Free()
                .filter (6.8, 3, 4, 0.6).filterEnv (0, 6, 6, 4).volumeEnv (0.5, 6, 10, 3.8).glide (3.4),
        };
    }
}
