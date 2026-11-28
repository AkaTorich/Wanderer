// WandererTest: what the checks share: a failure counter, rendering the engine, simple measurements.
#pragma once

#include "engine/calibration.h"
#include "engine/engine.h"

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_core/juce_core.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <cmath>
#include <cstdio>
#include <vector>

namespace wanderer::test
{
    inline int& failures() { static int count = 0; return count; }

    inline bool check (bool passed, const juce::String& what)
    {
        std::printf ("%s  %s\n", passed ? "ok  " : "FAIL", what.toRawUTF8());
        if (! passed)
            ++failures();
        return passed;
    }

    // What one pass over a row of factory sounds found (bank_report.cpp)
    struct BankAudit
    {
        int sounds = 0, silent = 0, loud = 0, sick = 0, close = 0;
        float loudest = 0.0f;
        juce::String names;
    };

    struct Sound
    {
        std::vector<float> left, right;
        double sampleRate = 48000.0;

        int size() const { return (int) left.size(); }
    };

    // Renders more of the engine's output onto the end of a sound
    inline void render (Engine& engine, Sound& sound, double seconds, const float* external = nullptr, int block = 256)
    {
        const int total = (int) std::lround (seconds * sound.sampleRate);
        const size_t start = sound.left.size();
        sound.left.resize (start + (size_t) total);
        sound.right.resize (start + (size_t) total);
        for (int done = 0; done < total; done += block)
        {
            const int count = std::min (block, total - done);
            engine.render (sound.left.data() + start + (size_t) done, sound.right.data() + start + (size_t) done,
                           external != nullptr ? external + done : nullptr, count);
        }
    }

    inline float peak (const std::vector<float>& x, int from = 0, int to = -1)
    {
        if (to < 0) to = (int) x.size();
        float p = 0.0f;
        for (int i = from; i < to; ++i)
            p = std::max (p, std::abs (x[(size_t) i]));
        return p;
    }

    inline float rms (const std::vector<float>& x, int from = 0, int to = -1)
    {
        if (to < 0) to = (int) x.size();
        double sum = 0.0;
        for (int i = from; i < to; ++i)
            sum += (double) x[(size_t) i] * x[(size_t) i];
        return to > from ? (float) std::sqrt (sum / (to - from)) : 0.0f;
    }

    inline float db (float gain) { return 20.0f * std::log10 (std::max (gain, 1.0e-12f)); }

    inline bool healthy (const std::vector<float>& x)
    {
        for (float v : x)
            if (! std::isfinite (v))
                return false;
        return true;
    }

    // The pitch of a steady tone, from its upward zero crossings
    inline double frequency (const std::vector<float>& x, double sampleRate, int from, int to)
    {
        double first = -1.0, last = -1.0;
        int crossings = 0;
        for (int i = from + 1; i < to; ++i)
        {
            const float a = x[(size_t) i - 1], b = x[(size_t) i];
            if (a < 0.0f && b >= 0.0f)
            {
                const double at = (i - 1) + (double) (-a) / (double) (b - a);
                if (first < 0.0) first = at;
                last = at;
                ++crossings;
            }
        }
        if (crossings < 2)
            return 0.0;
        return (crossings - 1) * sampleRate / (last - first);
    }

    inline double centsBetween (double a, double b) { return 1200.0 * std::log2 (a / b); }

    // The level of one frequency in a stretch of sound (Goertzel), as an amplitude
    inline float levelAt (const std::vector<float>& x, double sampleRate, double hz, int from, int to)
    {
        const double w = 2.0 * 3.14159265358979323846 * hz / sampleRate;
        const double coefficient = 2.0 * std::cos (w);
        double s1 = 0.0, s2 = 0.0;
        const int n = to - from;
        for (int i = 0; i < n; ++i)
        {
            // a Hann window keeps a neighbour's skirt out of the reading
            const double window = 0.5 - 0.5 * std::cos (2.0 * 3.14159265358979323846 * i / (n - 1));
            const double s = x[(size_t) (from + i)] * window + coefficient * s1 - s2;
            s2 = s1;
            s1 = s;
        }
        const double power = s1 * s1 + s2 * s2 - coefficient * s1 * s2;
        return (float) (std::sqrt (std::max (0.0, power)) * 4.0 / n);
    }

    // The largest jump between neighbouring samples above 3 kHz: a click shows as a spike here
    inline float clickLevel (const std::vector<float>& x, int from, int to)
    {
        float worst = 0.0f;
        for (int i = from + 2; i < to; ++i)
        {
            const float second = x[(size_t) i] - 2.0f * x[(size_t) i - 1] + x[(size_t) i - 2];
            worst = std::max (worst, std::abs (second));
        }
        return worst;
    }

    inline void writeWav (const juce::File& file, const Sound& sound)
    {
        file.deleteFile();
        juce::WavAudioFormat format;
        std::unique_ptr<juce::FileOutputStream> stream (file.createOutputStream());
        if (stream == nullptr)
            return;
        std::unique_ptr<juce::AudioFormatWriter> writer (format.createWriterFor (stream.get(), sound.sampleRate, 2, 24, {}, 0));
        if (writer == nullptr)
            return;
        stream.release();
        const float* channels[2] = { sound.left.data(), sound.right.data() };
        writer->writeFromFloatArrays (channels, 2, sound.size());
    }

    // A fresh panel with one oscillator sounding plainly: the start of most checks
    inline Patch plainPatch()
    {
        Patch patch = defaultPatch();
        patch[kCutoff] = 10.0f;
        patch[kKbAmount] = 0.0f;
        patch[kOsc1Octave] = 3.0f;      // 4': the MIDI pitch
        patch[kVolumeSustain] = 10.0f;
        patch[kVolumeRelease] = 2.0f;
        patch[kFilterEnvAmount] = 0.0f;
        return patch;
    }
}
