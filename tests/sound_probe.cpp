// WandererTest --probe: raw measurements of the engine, printed. The numbers in src/engine/calibration.h that are
// "measured" come from here.
#include "test_tools.h"

namespace wanderer::test
{
    namespace
    {
        // The filter alone: no sources, the envelopes held open, so only its own resonance can sound
        Patch filterAlone (float cutoff, float resonance)
        {
            Patch patch = plainPatch();
            patch[kOsc1On] = 0.0f;
            patch[kEnvGate] = 1.0f;         // ON/EXT, gate source "on": a drone
            patch[kCutoff] = cutoff;
            patch[kResonance] = resonance;
            patch[kMasterVolume] = 10.0f;
            return patch;
        }
    }

    void probe()
    {
        const double rate = 48000.0;

        std::printf ("--- oscillator pitch (osc 1, 4', sawtooth), expected 440 Hz at note 69\n");
        for (int note : { 33, 45, 57, 69, 81, 93 })
        {
            Engine engine;
            engine.prepare (rate);
            engine.setPatch (plainPatch());
            engine.noteOn (note, 1.0f);
            Sound sound;
            render (engine, sound, 2.0);
            const double f = frequency (sound.left, rate, 24000, sound.size());
            const double expected = 440.0 * std::pow (2.0, (note - 69) / 12.0);
            std::printf ("note %3d: %10.4f Hz, %+7.3f cents, peak %.3f\n", note, f, centsBetween (f, expected),
                         peak (sound.left, 24000));
        }

        std::printf ("--- wave shapes (note 45), rms and peak\n");
        for (float wave : { 0.0f, 3.333f, 6.667f, 10.0f })
        {
            Engine engine;
            engine.prepare (rate);
            Patch patch = plainPatch();
            patch[kOsc1Wave] = wave;
            engine.setPatch (patch);
            engine.noteOn (45, 1.0f);
            Sound sound;
            render (engine, sound, 1.0);
            std::printf ("wave %5.2f: rms %.4f peak %.4f\n", wave, rms (sound.left, 24000), peak (sound.left, 24000));
        }

        std::printf ("--- resonance: level of the filter singing by itself (cutoff knob 6)\n");
        for (float resonance = 6.0f; resonance <= 10.01f; resonance += 0.25f)
        {
            Engine engine;
            engine.prepare (rate);
            engine.setPatch (filterAlone (6.0f, resonance));
            Sound sound;
            render (engine, sound, 3.0);
            std::printf ("resonance %5.2f (feedback %.3f): rms %.6f\n", resonance, cal::resonanceFeedback (resonance),
                         rms (sound.right, 96000));
        }

        std::printf ("--- the singing filter's pitch against the cutoff knob\n");
        for (float cutoff = 1.0f; cutoff <= 9.01f; cutoff += 1.0f)
        {
            Engine engine;
            engine.prepare (rate);
            engine.setPatch (filterAlone (cutoff, 9.0f));
            Sound sound;
            render (engine, sound, 4.0);
            const double f = frequency (sound.right, rate, 144000, sound.size());
            std::printf ("cutoff %4.1f: %9.2f Hz, knob says %9.2f Hz, %+8.2f cents, rms %.4f\n", cutoff, f,
                         cal::cutoffHz (cutoff), f > 0.0 ? centsBetween (f, cal::cutoffHz (cutoff)) : 0.0,
                         rms (sound.right, 144000));
        }

        std::printf ("--- loudest: everything up\n");
        {
            Engine engine;
            engine.prepare (rate);
            Patch patch = plainPatch();
            for (int p : { kOsc1On, kOsc2On, kOsc3On, kNoiseOn })
                patch[(size_t) p] = 1.0f;
            for (int p : { kOsc1Level, kOsc2Level, kOsc3Level, kNoiseLevel, kMasterVolume })
                patch[(size_t) p] = 10.0f;
            patch[kResonance] = 10.0f;
            patch[kCutoff] = 7.0f;
            engine.setPatch (patch);
            engine.noteOn (36, 1.0f);
            Sound sound;
            render (engine, sound, 2.0);
            std::printf ("peak %.4f (%.2f dB), rms %.4f, healthy %d\n", peak (sound.left), db (peak (sound.left)),
                         rms (sound.left), (int) healthy (sound.left));
        }

        std::printf ("--- one sawtooth, level 7, volume 7: the plain patch\n");
        {
            Engine engine;
            engine.prepare (rate);
            Patch patch = plainPatch();
            engine.setPatch (patch);
            engine.noteOn (45, 1.0f);
            Sound sound;
            render (engine, sound, 1.0);
            std::printf ("peak %.4f (%.2f dB)\n", peak (sound.left, 24000), db (peak (sound.left, 24000)));
        }
    }
}
