// Wanderer: the Psy Leads bank, sounds 65-128: whistles of the singing filter, moving pulse widths, leads made
// of noise, the dark forest, hi-tech leads shaken at audio rate, goa classics, stabs, and leads for the hands.
// Written to be played around C3-C6.
#include "factory_sounds.h"

namespace wanderer
{
    using namespace at;

    std::vector<Preset> psyLeadSoundsTwo()
    {
        return {
            // ---- whistles: the filter sings by itself and follows the keys
            Maker ("Sine Whistle Lead").noise (0.5).filter (kCutoffOctaveUp, 10, 10, 0).volumeEnv (3, 6, 10, 4).glide (3)
                .lfo (6.2).pedal (kTri, kFilter, 0.5).volume (8),
            // the two filters sing a fifth apart
            Maker ("Duo Whistle Lead").noise (0.5).filter (kCutoffOctaveUp, 10, 10, 0).spacing (0.583)
                .volumeEnv (2, 6, 10, 4).glide (3.2).volume (8),
            Maker ("Whistle Over Square").osc1 (k8, kSquare, 5).filter (kCutoffTwoOctavesUp, 9.2, 10, 0)
                .volumeEnv (0.5, 6, 9.5, 4).glide (3.4),
            Maker ("Chirp Whistle Lead").noise (0.5).filter (kCutoffOctaveUp, 10, 10, 2).filterEnv (0, 4.4, 0, 3.6)
                .volumeEnv (0, 6, 9.5, 3.8).retrigger().volume (8),
            Maker ("Octave Duo Whistle").noise (0.6).osc1 (k4, kTriangle, 2).filter (kCutoffAtKey, 10, 10, 0).spacing (1)
                .volumeEnv (1.5, 6, 10, 4).glide (3).volume (8),
            // the cutoff sits a semitone and a half above the octave and the square moves it as far each way:
            // the key's octave and a minor third over it
            Maker ("Trill Whistle Lead").noise (0.5).filter (5.238, 10, 10, 0).volumeEnv (0, 6, 10, 3.6)
                .lfo (7, kToKey).pedal (kSq, kFilter, 1.58).volume (8),
            Maker ("Whistle And Sub").osc2 (k8, 0, kTriangle, 6).noise (0.4).filter (kCutoffTwoOctavesUp, 9.8, 10, 0)
                .volumeEnv (1, 6, 10, 4).glide (3.6),
            Maker ("Screech Lead").osc1 (k4, kPulse10, 4).filter (kCutoffTwoOctavesUp, 9.6, 10, 1.2)
                .filterEnv (2, 6, 6, 4).volumeEnv (0, 6, 9.5, 4).glide (3).lfo (6.6).vibrato (1.2),

            // ---- the wave itself moves
            Maker ("Slow PWM Lead").osc1 (k4, kPulse25, 8).osc2 (k8, 0.04, kPulse35, 6).filter (6.8, 1.5, 5, 0.6)
                .filterEnv (0, 6, 6, 4).volumeEnv (0.5, 6, 9.5, 4.2).lfo (3.2).pedal (kTri, kWave, 4.4),
            Maker ("Wave Sweep Lead").osc1 (k4, kTriangle, 9).filter (7.6, 1, 5, 0).poles (2, 2).filterEnv (6.4, 6, 10, 4)
                .volumeEnv (0, 6, 10, 4).retrigger().pedal (kPgm, kWave, 9).pedalPgm (kFilterEnvSource, kToLfoRate),
            // a triangle that harder keys push through the sawtooth towards the square
            Maker ("Velocity Wave Lead").osc1 (k4, kTriangle, 9).filter (7.6, 1, 5, 0).poles (2, 2)
                .volumeEnv (0, 6, 9.5, 4).pedal (kMod2, kWave, 9, kVelocity),
            Maker ("Audio Rate PWM Lead").osc1 (k4, kSquare, 8).osc3Silent (k4, 0.1, kTriangle).filter (7, 2, 5, 0.4)
                .volumeEnv (0, 6, 9.5, 4).pedal (kOsc3, kWave, 6),
            Maker ("Three Pulse Lead").osc1 (k4, kPulse10, 7).osc2 (k4, 0.1, kPulse25, 7).osc3 (k4, -0.12, kPulse35, 7)
                .filter (7, 1, 5, 0.5).filterEnv (0.5, 6, 7, 4.2).volumeEnv (0.5, 6, 9.5, 4.2).lfo (5.2)
                .pedal (kTri, kWave, 2.6),
            Maker ("Random PWM Lead").osc1 (k4, kPulse35, 8).osc2 (k4, 7, kPulse35, 4).filter (7, 1.5, 5, 0.6)
                .volumeEnv (0.5, 6, 9.5, 4).lfo (6.6).pedal (kPgm, kWave, 6).pedalPgm (kSmoothed, kToLfoRate),
            Maker ("Fast PWM Lead").osc1 (k4, kSaw, 8.5).filter (7.4, 1, 5, 0).poles (3, 3).volumeEnv (0, 6, 9.5, 3.8)
                .lfo (9.4).pedal (kTri, kWave, 5),
            Maker ("Square To Needle Lead").osc1 (k4, kPulse25, 8.5).filter (7.4, 1.5, 5, 0).volumeEnv (0, 6, 9.5, 3.8)
                .lfo (6.3, kToKey).pedal (kSq, kWave, 3.4),

            // ---- noise with a pitch
            Maker ("Flute Noise Lead").noise (9).osc1 (k4, kTriangle, 4).filter (kCutoffOctaveUp, 7.6, 10, 0)
                .volumeEnv (3, 6, 10, 4.2).glide (3).lfo (6).wheel (kTri, kFilter, 0.8),
            Maker ("Pan Pipe Lead").osc1 (k4, kTriangle, 8).noise (6).filter (6.6, 5.5, 9, 1).filterEnv (0, 4.4, 2, 4)
                .volumeEnv (1.5, 6, 9, 4.2).lfo (5.6).vibrato (0.8),
            Maker ("Steam Lead").noise (9).osc1 (k4, kPulse10, 3).filter (6.8, 6.5, 8, 0).highLow (0.5)
                .volumeEnv (0.5, 6, 10, 3.8),
            Maker ("Noise Pluck Lead").noise (9).osc1 (k4, kSaw, 5).filter (5.8, 7.2, 8, 2).filterEnv (0, 4.6, 0, 3.6)
                .volumeEnv (0, 5.4, 0, 3.6).retrigger(),
            Maker ("Shaker Lead").osc1 (k4, kSaw, 8).noise (2).filter (7, 2.5, 6, 0.4).volumeEnv (0, 6, 9.5, 4).lfo (7)
                .pedal (kTri, kPgmDest, 6).pedalPgm (kNoise, kToNoiseLevel),
            Maker ("Radio Lead").osc2 (k4, 0, kSquare, 8).noise (3).filter (7, 3, 6, 0).highLow (0.4)
                .volumeEnv (0, 6, 9.5, 3.8).pedal (kPgm, kOsc2Pitch, 5).pedalPgm (kNoise, kToLfoRate),
            Maker ("Ghost Lead").noise (8).osc1 (k2, kTriangle, 2).filter (7, 8, 8, 0).spacing (0.583)
                .volumeEnv (4.4, 6, 10, 5).glide (4.4),
            Maker ("Crackle Lead").osc1 (k4, kSquare, 7).noise (5).filter (7.4, 2, 5, 0).poles (2, 2)
                .volumeEnv (0, 6, 9.5, 3.6).lfo (9.2).pedal (kSampleHold, kPgmDest, 9).pedalPgm (kNoise, kToNoiseLevel),

            // ---- the dark forest: low, growling, restless
            Maker ("Forest Growl Lead").osc1 (k8, kSaw, 9).osc2 (k8, 0.14, kPulse25, 7).osc3Lfo (k1, 4, kSaw)
                .filter (5.4, 6.4, 4, 0.8).spacing (0.9).filterEnv (0, 5.6, 3, 3.8).volumeEnv (0, 6, 9.5, 3.6)
                .pedal (kOsc3, kFilter, 5),
            Maker ("Swamp Lead").osc1 (k8, kSquare, 9).filter (4.6, 7.4, 4, 1.6).spacing (0.5).filterEnv (0, 5, 0, 3.4)
                .volumeEnv (0, 6, 9.5, 3.4).filterGate (kGateSampleHold).lfo (8.2).pedal (kSampleHold, kPgmDest, 6)
                .pedalPgm (kNoise, kToSpacing),
            Maker ("Night Insect Lead").osc1 (k2, kPulse10, 8.5).filter (8.2, 4, 4, 0).highLow (1.6).volumeEnv (0, 6, 10, 3)
                .lfo (9).pedal (kSq, kPgmDest, 10).pedalPgm (kNoise, kToLevel1),
            Maker ("Bat Lead").osc1 (k1, kSaw, 8).filter (8.6, 3, 3, 0).highLow (2).filterEnv (0, 3.6, 0, 3)
                .volumeEnv (0, 6, 10, 3).filterGate (kGateSampleHold).lfo (8.4).pedal (kPgm, kPitch, 5)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Dark Gurgle Lead").osc1 (k8, kSaw, 8.5).osc2 (k4, 0.06, kSquare, 4).filter (4.6, 5, 4, 0)
                .volumeEnv (0, 6, 10, 3.8).lfo (8.8).pedal (kTri, kPgmDest, 7).pedalPgm (kNoise, kToResonance),
            Maker ("Creeper Lead").osc1 (k8, kTriangle, 9).osc3Silent (k8, 0.2, kSaw).fm().filter (5.6, 4, 5, 1)
                .filterEnv (2, 6.4, 5, 4.2).volumeEnv (1.5, 6, 9.5, 4.2).glide (5.6),
            // the rattle slows down as the filter's envelope falls
            Maker ("Rattlesnake Lead").osc1 (k4, kPulse25, 8.5).osc3Lfo (k1, 3, kSquare).filter (7.6, 3, 4, 0).highLow (0.8)
                .filterEnv (0, 6.6, 0, 4).volumeEnv (0, 6, 9.5, 3.6).retrigger().pedal (kPgm, kOsc3Pitch, 6)
                .pedalPgm (kFilterEnvSource, kToLfoRate).wheelByVelocity().wheel (kOsc3, kPgmDest, 9)
                .wheelPgm (kNoise, kToLevel1),
            Maker ("Toad Lead").osc1 (k16, kPulse15, 9).osc2 (k8, 7, kSaw, 4).filter (5.8, 7, 3, 0.8).spacing (1.3)
                .filterEnv (0, 5, 2, 3.6).volumeEnv (0, 6, 9.5, 3.4).retrigger().lfo (8.8, kToKey).pedal (kTri, kWave, 7),

            // ---- hi-tech: an oscillator shakes the sound at the speed of sound itself
            Maker ("Hi Tech Buzz Lead").osc1 (k4, kSaw, 8.5).osc3Silent (k8, 0, kSquare).filter (6.4, 5.5, 5, 0.6)
                .filterEnv (0, 6, 5, 4).volumeEnv (0, 6, 9.5, 3.8).pedal (kOsc3, kFilter, 6.4),
            Maker ("Ring Lead").osc1 (k4, kTriangle, 9).osc3Silent (k4, 7, kTriangle).filter (8, 0.5, 5, 0)
                .volumeEnv (0, 6, 9.5, 4).pedal (kOsc3, kPgmDest, 10).pedalPgm (kNoise, kToLevel1),
            Maker ("Cross Mod Lead").osc1 (k4, kTriangle, 8).osc2 (k4, 7, kSquare, 3).filter (7, 2, 5, 0.4)
                .volumeEnv (0, 6, 9.5, 4).pedal (kPgm, kPitch, 5).pedalPgm (kOsc2Source, kToLfoRate),
            Maker ("Filter FM Lead").osc1 (k4, kSquare, 8).filter (6.2, 6, 7, 0.5).filterEnv (0, 6, 5, 4)
                .volumeEnv (0, 6, 9.5, 4).pedal (kPgm, kFilter, 5.5).pedalPgm (kOsc1Source, kToLfoRate),
            Maker ("Resonance FM Lead").osc1 (k4, kSaw, 8).osc3Silent (k2, 0, kSaw).filter (6, 6, 6, 1).filterEnv (0, 6, 4, 4)
                .volumeEnv (0, 6, 9.5, 4).pedal (kOsc3, kPgmDest, 8).pedalPgm (kNoise, kToResonance),
            Maker ("Spacing FM Lead").osc1 (k4, kPulse25, 8).osc3Silent (k8, 0, kTriangle).filter (6.4, 6.5, 5, 0).spacing (0.6)
                .volumeEnv (0, 6, 9.5, 4).pedal (kOsc3, kPgmDest, 7).pedalPgm (kNoise, kToSpacing),
            Maker ("Pan FM Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.1, kSaw, 7).osc3Lfo (k1, 6, kTriangle).filter (7, 2, 5, 0.6)
                .filterEnv (0, 6, 6, 4).volumeEnv (0, 6, 9.5, 4).pedal (kOsc3, kPgmDest, 9).pedalPgm (kNoise, kToPan),
            Maker ("Glitch Tech Lead").osc1 (k4, kPulse35, 8.5).osc3Silent (k2, 7, kSquare).filter (7.6, 2, 5, 0).poles (2, 2)
                .volumeEnv (0, 6, 9.5, 3.6).pedal (kOsc3, kPitch, 3.6),

            // ---- goa classics
            Maker ("Goa Acid Saw Lead").osc1 (k4, kSaw, 8).filter (5, 6.2, 5, 2.4).poles (3, 3).filterEnv (0, 5.6, 3, 4)
                .volumeEnv (0, 6.4, 7, 4).retrigger().lfo (6.3).vibrato(),
            Maker ("Goa Pulse Octaves").osc1 (k4, kPulse25, 7.5).osc2 (k2, 0.05, kPulse35, 5).filter (5.6, 4.5, 5, 1.8)
                .filterEnv (0, 6, 3, 4.2).volumeEnv (0, 6.4, 7, 4.2).retrigger(),
            Maker ("Goa Spiral Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.1, kSaw, 6).filter (5.4, 5.5, 5, 1.2).poles (3, 3)
                .filterEnv (0, 6.4, 4, 4.2).volumeEnv (0, 6, 9, 4).lfo (6.8, kToKey).pedal (kTri, kFilter, 3.4, kFilterEnv),
            Maker ("Goa Long Tail Lead").osc1 (k4, kSaw, 7.5).osc2 (k4, 7, kSquare, 4).filter (5.8, 4, 5, 1.6)
                .filterEnv (0, 6.8, 2, 6).volumeEnv (0, 7, 5, 6.2).retrigger(),
            Maker ("Goa Brass Stab").osc1 (k4, kSaw, 8).osc2 (k4, 0.12, kSaw, 8).osc3 (k8, 0, kSaw, 6).filter (4.4, 2, 5, 2.6)
                .filterEnv (2.6, 5.4, 3, 4).volumeEnv (0.5, 6, 8, 4).retrigger(),
            Maker ("Goa Bell Tone").osc1 (k4, kTriangle, 8).osc2 (k1, 7, kTriangle, 3).filter (8, 1, 5, 0.6)
                .filterEnv (0, 5.6, 0, 4.6).volumeEnv (0, 6.8, 2, 5).retrigger(),
            Maker ("Goa Twin Peak Lead").osc1 (k4, kSaw, 8).filter (5, 6.6, 5, 2).spacing (0.75).poles (3, 3)
                .filterEnv (0, 5.8, 2, 4).volumeEnv (0, 6.2, 7, 4).retrigger().glide (2.6),
            Maker ("Goa Flute Lead").osc1 (k4, kTriangle, 8.5).osc2 (k2, 0, kTriangle, 2.5).noise (1.5).filter (7, 2, 7, 0.6)
                .filterEnv (3, 6, 5, 4).volumeEnv (2.8, 6, 9.5, 4.4).lfo (6).pedal (kTri, kPitch, 0.8, kFilterEnv),

            // ---- stabs: short chords and hits
            Maker ("Major Pulse Stab").osc1 (k4, kPulse35, 9).osc2 (k4, 4, kPulse35, 9).osc3 (k4, 7, kPulse25, 9)
                .filter (7, 3, 5, 1.4).highLow (0.8).filterEnv (0, 4.4, 0, 3.6).volumeEnv (0, 5, 0, 3.6).retrigger(),
            Maker ("Fourth Stab").osc1 (k4, kSaw, 9).osc2 (k4, 5, kSaw, 8).osc3 (k2, 0, kSquare, 5).filter (5, 5, 5, 2.8)
                .filterEnv (0, 4.8, 0, 3.6).volumeEnv (0, 5.6, 0, 3.8).retrigger(),
            Maker ("Three Octave Stab").osc1 (k8, kSaw, 9).osc2 (k4, 0.08, kSaw, 9).osc3 (k2, -0.06, kSaw, 7)
                .filter (5.4, 1, 5, 2.4).poles (2, 2).filterEnv (0, 5, 0, 3.8).volumeEnv (0, 5.4, 0, 3.8).retrigger(),
            Maker ("Hoover Stab").osc1 (k8, kPulse35, 9).osc2 (k4, 0.14, kSaw, 9).osc3 (k4, 7, kSaw, 7).filter (6.6, 2, 4, 1.2)
                .filterEnv (0, 5.2, 0, 4).volumeEnv (0, 5.6, 3, 3.8).retrigger().pedal (kPgm, kPitch, 2.4)
                .pedalPgm (kFilterEnvSource, kToLfoRate),
            Maker ("Tiny Stab").osc1 (k2, kSquare, 8).filter (7.6, 2, 5, 1).filterEnv (0, 3.6, 0, 3)
                .volumeEnv (0, 4.2, 0, 3.2).retrigger(),
            Maker ("Reverse Stab").osc1 (k4, kSaw, 8.5).osc2 (k4, 0.1, kSquare, 7).filter (4, 3, 5, 3)
                .filterEnv (5.6, 3, 0, 3).volumeEnv (5.4, 3, 0, 3).retrigger(),
            Maker ("Diminished Stab").osc1 (k4, kSaw, 9).osc2 (k4, 3, kSaw, 9).osc3 (k4, 6, kSaw, 9).noise (2)
                .filter (6.2, 4, 5, 1.6).poles (3, 3).filterEnv (0, 5, 0, 3.6).volumeEnv (0, 5.6, 0, 3.8).retrigger(),
            Maker ("FM Stab").osc1 (k4, kTriangle, 9).osc3Silent (k4, 7, kSquare).fm().filter (6.4, 2, 5, 2)
                .filterEnv (0, 4.4, 0, 3.6).volumeEnv (0, 5, 0, 3.6).retrigger(),

            // ---- for the hands: glide, key velocity, the wheel
            Maker ("Legato Glide Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.07, kSaw, 6.5).filter (6.2, 3.5, 6, 1.4)
                .filterEnv (0, 6.2, 5, 4).volumeEnv (0, 6, 9.5, 4).keys (kLast, false).glide (5.2).lfo (6.3).vibrato(),
            Maker ("Slow Portamento Lead").osc1 (k4, kSquare, 8).osc2 (k8, 0, kTriangle, 6).filter (6.4, 2, 6, 0.6)
                .volumeEnv (1, 6, 9.5, 4.2).glide (8).lfo (5.9).vibrato (0.9),
            Maker ("Velocity Scream Lead").osc1 (k4, kSaw, 8).filter (4.8, 7, 5, 1).filterEnv (0, 5.6, 2, 4)
                .volumeEnv (0, 6, 9, 4).map (2, kPointVelocityAttack, pointOf (kFilterEnvAmount), 3).velocityToVolume (2),
            Maker ("Velocity Glide Lead").osc1 (k4, kPulse25, 8).osc2 (k4, 0.08, kSaw, 6).filter (6.6, 2.5, 6, 1)
                .filterEnv (0, 6, 6, 4).volumeEnv (0, 6, 9.5, 4).glide (2)
                .map (2, kPointVelocityAttack, pointOf (kGlideRate), 3),
            Maker ("Lower Key Lead").osc1 (k4, kPulse15, 8).osc2 (k8, 0.06, kSaw, 6).filter (6.4, 4, 6, 1.4).poles (3, 3)
                .filterEnv (0, 5.8, 5, 4).volumeEnv (0, 6, 9.5, 4).keys (kLower, true).glide (2.4),
            // a fourth under the key and a deep triangle; the bend wheel goes an octave
            Maker ("Wide Bend Lead").osc1 (k4, kPulse25, 8).osc2 (k4, -5, kSaw, 6).osc3 (k16, 0, kTriangle, 7)
                .filter (6.2, 4, 5, 1.6).poles (3, 3).filterEnv (0, 6, 6, 4).volumeEnv (0, 6, 9.5, 4).bend (6).lfo (6.4)
                .vibrato (1.4),
            // the wheel opens the filter; a slight vibrato is always there
            Maker ("Wheel Filter Lead").osc1 (k4, kSaw, 8).osc2 (k4, 0.1, kPulse35, 7).filter (4.6, 5.5, 5, 0.8)
                .filterEnv (0, 6, 5, 4).volumeEnv (0, 6, 9.5, 4).lfo (6.2).wheel (kMod2, kFilter, 6).pedal (kTri, kPitch, 0.6),
            Maker ("Solo Finale Lead").osc1 (k4, kSaw, 9).osc2 (k4, 0.16, kSaw, 9).osc3 (k2, -0.12, kSaw, 6).noise (1.5)
                .filter (7.2, 3, 6, 1.2).poles (3, 3).filterEnv (0.5, 6.4, 6, 4.6).volumeEnv (0.5, 6, 9.5, 4.6).glide (3)
                .lfo (6.5).vibrato (1.3).velocityToVolume (1).velocityToCutoff (1),
        };
    }
}
