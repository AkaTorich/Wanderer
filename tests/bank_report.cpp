// One pass over the factory sounds, used by the plain checks and by "WandererTest --bank <banks> <report>":
// plays every factory sound once and writes what it measured to bank_report.txt:
// how each sound starts, holds and dies, how bright it is, how much it moves, and which other sound of the bank
// it is closest to. Two sounds that measure nearly alike are listed as a pair to look at: the banks are meant to
// hold different sounds, not one sound in many copies.
#include "test_tools.h"

#include "plugin/presets.h"

#include <algorithm>
#include <complex>

namespace wanderer::test
{
    namespace
    {
        constexpr double kRate = 48000.0;
        constexpr int kFrame = 2048;
        constexpr int kBands = 9;
        constexpr double kHold = 2.0, kTail = 1.0;
        // where the sound is looked at, in seconds from the key going down (the last one is in the release);
        // the first two are the attack, where short sounds differ most
        const double kMoments[] = { 0.0, 0.045, 0.12, 0.3, 0.8, 1.7, 2.2 };
        constexpr int kNumMoments = 7;
        const float kBandEdges[kBands + 1] = { 0.0f, 80.0f, 160.0f, 320.0f, 640.0f, 1280.0f, 2560.0f, 5120.0f, 10240.0f, 24000.0f };

        struct Measured
        {
            juce::String name;
            int note = 60;
            bool well = true;
            std::vector<float> features;
            float peak = 0.0f, attackMs = 0.0f, heldDb = 0.0f, tailDb = 0.0f, movement = 0.0f, stereo = 0.0f;
            float centroid[kNumMoments] = {};
            int nearest = -1;
            float distance = 0.0f;
        };

        void transform (std::vector<std::complex<float>>& a)
        {
            const size_t n = a.size();
            for (size_t i = 1, j = 0; i < n; ++i)
            {
                size_t bit = n >> 1;
                for (; j & bit; bit >>= 1)
                    j ^= bit;
                j ^= bit;
                if (i < j)
                    std::swap (a[i], a[j]);
            }
            for (size_t length = 2; length <= n; length <<= 1)
            {
                const float angle = -2.0f * 3.14159265f / (float) length;
                const std::complex<float> step (std::cos (angle), std::sin (angle));
                for (size_t i = 0; i < n; i += length)
                {
                    std::complex<float> w (1.0f, 0.0f);
                    for (size_t k = 0; k < length / 2; ++k)
                    {
                        const auto u = a[i + k], v = a[i + k + length / 2] * w;
                        a[i + k] = u + v;
                        a[i + k + length / 2] = u - v;
                        w *= step;
                    }
                }
            }
        }

        // The key a bank is played on here, by its name: low for basses and drums, higher for leads
        int noteFor (const juce::String& bank)
        {
            if (bank.containsIgnoreCase ("bass"))       return 36;
            if (bank.containsIgnoreCase ("percussion")) return 48;
            if (bank.containsIgnoreCase ("lead"))       return 69;
            if (bank.containsIgnoreCase ("pad"))        return 57;
            return 60;
        }

        Measured measure (const Preset& preset, int note)
        {
            Measured m;
            m.name = preset.name;
            m.note = note;

            Engine engine;
            Sound sound;
            sound.sampleRate = kRate;
            engine.prepare (kRate);
            engine.setPatch (patchOf (preset));
            engine.setTransport (true, 0.0, 145.0);
            engine.noteOn (note, 0.8f);
            render (engine, sound, kHold);
            engine.noteOff (note, 0.0f);
            render (engine, sound, kTail);

            const int total = sound.size();
            std::vector<float> mono ((size_t) total);
            double side = 0.0, all = 0.0;
            for (int i = 0; i < total; ++i)
            {
                const float l = sound.left[(size_t) i], r = sound.right[(size_t) i];
                mono[(size_t) i] = 0.5f * (l + r);
                side += (double) (l - r) * (l - r);
                all += (double) (l + r) * (l + r);
            }
            m.peak = std::max (peak (sound.left), peak (sound.right));
            m.well = healthy (sound.left) && healthy (sound.right);
            m.stereo = all > 0.0 ? (float) std::sqrt (side / all) : 0.0f;

            // a sound that swells for seconds is not at its loudest yet: its peak is taken from a longer hold
            if (preset.values[kVolumeAttack] > 7.0f)
            {
                Engine slow;
                Sound longer;
                longer.sampleRate = kRate;
                slow.prepare (kRate);
                slow.setPatch (patchOf (preset));
                slow.setTransport (true, 0.0, 145.0);
                slow.noteOn (note, 0.8f);
                render (slow, longer, 7.0);
                m.peak = std::max (m.peak, std::max (peak (longer.left), peak (longer.right)));
            }

            // the loudness in steps of 5 ms
            const int step = (int) (0.005 * kRate);
            std::vector<float> loudness;
            for (int from = 0; from + step <= total; from += step)
                loudness.push_back (rms (mono, from, from + step));
            const float top = std::max (1.0e-9f, *std::max_element (loudness.begin(), loudness.end()));
            for (size_t i = 0; i < loudness.size(); ++i)
                if (loudness[i] >= 0.7f * top)
                {
                    m.attackMs = (float) i * 5.0f;
                    break;
                }
            auto levelAround = [&] (double seconds)
            {
                const size_t at = std::min (loudness.size() - 1, (size_t) (seconds / 0.005));
                return db (loudness[at] / top);
            };
            m.heldDb = levelAround (kHold - 0.1);
            m.tailDb = levelAround (kHold + 0.25);

            // how much the loudness moves while the key is held (a tremolo, a gate, repeats), in dB
            {
                double sum = 0.0, squares = 0.0;
                int count = 0;
                for (size_t i = (size_t) (0.5 / 0.005); i < (size_t) (kHold / 0.005) && i < loudness.size(); ++i)
                {
                    const double value = std::max (-50.0f, db (loudness[i] / top));
                    sum += value;
                    squares += value * value;
                    ++count;
                }
                const double mean = sum / std::max (1, count);
                m.movement = (float) std::sqrt (std::max (0.0, squares / std::max (1, count) - mean * mean));
            }

            // how much the pitch moves while the key is held (a trill, a siren, random steps): the spread of the
            // count of zero crossings in stretches of 20 ms, in octaves
            float pitchMovement = 0.0f;
            {
                const int stretch = (int) (0.02 * kRate);
                double sum = 0.0, squares = 0.0;
                int count = 0;
                for (int from = (int) (0.3 * kRate); from + stretch <= (int) (kHold * kRate); from += stretch)
                {
                    if (rms (mono, from, from + stretch) < 0.02f * top)
                        continue;
                    int crossings = 0;
                    for (int i = from + 1; i < from + stretch; ++i)
                        crossings += (mono[(size_t) i - 1] < 0.0f && mono[(size_t) i] >= 0.0f) ? 1 : 0;
                    const double octaves = std::log2 (1.0 + crossings);
                    sum += octaves;
                    squares += octaves * octaves;
                    ++count;
                }
                if (count > 1)
                    pitchMovement = (float) std::sqrt (std::max (0.0, squares / count - (sum / count) * (sum / count)));
            }

            // the spectrum at each moment: nine bands against the moment's own level, and the level itself
            std::vector<float> frameLevel ((size_t) kNumMoments);
            std::vector<std::vector<float>> bands ((size_t) kNumMoments, std::vector<float> ((size_t) kBands, 0.0f));
            for (int k = 0; k < kNumMoments; ++k)
            {
                const int from = (int) (kMoments[k] * kRate);
                std::vector<std::complex<float>> frame ((size_t) kFrame);
                for (int i = 0; i < kFrame; ++i)
                {
                    const float window = 0.5f - 0.5f * std::cos (2.0f * 3.14159265f * (float) i / (float) (kFrame - 1));
                    const int at = from + i;
                    frame[(size_t) i] = at < total ? mono[(size_t) at] * window : 0.0f;
                }
                transform (frame);

                double energy = 0.0, weighted = 0.0;
                std::vector<double> band ((size_t) kBands, 0.0);
                for (int bin = 1; bin < kFrame / 2; ++bin)
                {
                    const float hz = (float) bin * (float) kRate / (float) kFrame;
                    const double power = std::norm (frame[(size_t) bin]);
                    energy += power;
                    weighted += power * hz;
                    for (int b = 0; b < kBands; ++b)
                        if (hz >= kBandEdges[b] && hz < kBandEdges[b + 1])
                        {
                            band[(size_t) b] += power;
                            break;
                        }
                }
                frameLevel[(size_t) k] = (float) std::sqrt (energy);
                m.centroid[k] = energy > 0.0 ? (float) (weighted / energy) : 0.0f;
                for (int b = 0; b < kBands; ++b)
                    bands[(size_t) k][(size_t) b] = energy > 0.0
                        ? std::max (-40.0f, 10.0f * (float) std::log10 (std::max (1.0e-12, band[(size_t) b] / energy))) : -40.0f;
            }

            const float loudest = std::max (1.0e-9f, *std::max_element (frameLevel.begin(), frameLevel.end()));
            for (int k = 0; k < kNumMoments; ++k)
            {
                const float level = std::max (-50.0f, db (frameLevel[(size_t) k] / loudest));
                m.features.push_back (level);
                // a moment that is all but silent has no colour to compare
                for (int b = 0; b < kBands; ++b)
                    m.features.push_back (level > -45.0f ? 0.6f * bands[(size_t) k][(size_t) b] : -24.0f);
            }
            m.features.push_back (std::min (30.0f, 2.0f * m.movement));
            m.features.push_back (std::min (30.0f, 40.0f * pitchMovement));
            m.features.push_back (std::min (20.0f, 40.0f * m.stereo));
            m.features.push_back (std::min (30.0f, 10.0f * std::log10 (1.0f + m.attackMs)));
            return m;
        }

        juce::String whole (float value) { return juce::String ((int) std::lround (value)); }

        float distanceBetween (const Measured& a, const Measured& b)
        {
            double sum = 0.0;
            for (size_t i = 0; i < a.features.size(); ++i)
            {
                const double d = (double) a.features[i] - b.features[i];
                sum += d * d;
            }
            return (float) std::sqrt (sum / (double) a.features.size());
        }
    }

    // One pass over a row of sounds: every sound is played once, and from that one playing come its health, its
    // peak and what the report compares. `folder` (when given) gets bank_report.txt; `peaks` gets every sound's peak.
    BankAudit auditSounds (const std::vector<Preset>& bank, const std::vector<int>& notes, const juce::File& folder,
                           std::vector<float>* peaks)
    {
        BankAudit audit;
        if (bank.empty())
            return audit;
        std::vector<Measured> sounds;
        sounds.reserve (bank.size());
        for (size_t i = 0; i < bank.size(); ++i)
            sounds.push_back (measure (bank[i], notes[i]));

        for (const auto& s : sounds)
        {
            audit.loudest = std::max (audit.loudest, s.peak);
            if (! s.well)
                ++audit.sick;
            if (s.peak >= 0.98f)
            {
                ++audit.loud;
                audit.names << s.name << "; ";
            }
            if (s.peak < 0.003f)
                audit.names << s.name << " (silent); ";
            if (peaks != nullptr)
                peaks->push_back (s.peak);
        }
        audit.sounds = (int) sounds.size();

        // the yardstick: the first sound against a copy of itself with the cutoff and the decays moved a little,
        // which is what a bank of copies is made of
        float yardstick = 0.0f;
        {
            Preset copy = bank[0];
            copy.values[kCutoff] += 0.2f;
            copy.values[kFilterDecay] += 0.2f;
            copy.values[kVolumeDecay] += 0.2f;
            yardstick = distanceBetween (sounds[0], measure (copy, notes[0]));
        }

        struct Pair { int a, b; float distance; };
        std::vector<Pair> pairs;
        for (size_t i = 0; i < sounds.size(); ++i)
        {
            sounds[i].distance = 1.0e9f;
            for (size_t j = 0; j < sounds.size(); ++j)
            {
                if (i == j)
                    continue;
                const float d = distanceBetween (sounds[i], sounds[j]);
                if (d < sounds[i].distance)
                {
                    sounds[i].distance = d;
                    sounds[i].nearest = (int) j;
                }
                if (j > i)
                    pairs.push_back ({ (int) i, (int) j, d });
            }
        }
        std::sort (pairs.begin(), pairs.end(), [] (const Pair& x, const Pair& y) { return x.distance < y.distance; });

        juce::String text;
        text << "Wanderer factory bank, measured. The yardstick (a sound against its own slightly moved copy): "
             << juce::String (yardstick, 2) << "\n\n";

        int silent = 0, unnamed = 0, repeated = 0;
        juce::StringArray names;
        for (size_t i = 0; i < sounds.size(); ++i)
        {
            const auto& s = sounds[i];
            if (s.peak < 0.003f) ++silent;
            if (s.name == initPreset().name) ++unnamed;
            if (names.contains (s.name)) ++repeated;
            names.add (s.name);
        }
        text << "silent: " << silent << "   places left empty: " << unnamed << "   names used twice: " << repeated << "\n\n";

        text << "The closest pairs:\n";
        for (size_t i = 0; i < std::min<size_t> (60, pairs.size()); ++i)
            text << juce::String (pairs[i].distance, 2).paddedLeft (' ', 6) << "  " << juce::String (pairs[i].a + 1).paddedLeft ('0', 3)
                 << " " << sounds[(size_t) pairs[i].a].name << "  /  " << juce::String (pairs[i].b + 1).paddedLeft ('0', 3) << " "
                 << sounds[(size_t) pairs[i].b].name << "\n";

        text << "\nplace name                     | key | peak dB | attack ms | held dB | tail dB | moves | stereo | bright Hz: start, 0.3 s, 1.7 s | nearest (distance)\n";
        for (size_t i = 0; i < sounds.size(); ++i)
        {
            const auto& s = sounds[i];
            text << juce::String ((int) i + 1).paddedLeft ('0', 3) << "   " << s.name.paddedRight (' ', 24) << " | "
                 << juce::String (s.note).paddedLeft (' ', 3) << " | " << juce::String (db (s.peak), 1).paddedLeft (' ', 7) << " | "
                 << whole (s.attackMs).paddedLeft (' ', 9) << " | " << whole (std::max (-99.0f, s.heldDb)).paddedLeft (' ', 7) << " | "
                 << whole (std::max (-99.0f, s.tailDb)).paddedLeft (' ', 7) << " | " << juce::String (s.movement, 1).paddedLeft (' ', 5) << " | "
                 << juce::String (s.stereo, 2).paddedLeft (' ', 6) << " | " << whole (s.centroid[0]).paddedLeft (' ', 6) << ", "
                 << whole (s.centroid[3]).paddedLeft (' ', 6) << ", " << whole (s.centroid[5]).paddedLeft (' ', 6) << " | "
                 << (s.nearest >= 0 ? sounds[(size_t) s.nearest].name : juce::String()) << " (" << juce::String (s.distance, 2) << ")\n";
        }

        if (folder != juce::File())
            folder.getChildFile ("bank_report.txt").replaceWithText (text, false, false, "\n");

        for (const auto& pair : pairs)
            if (pair.distance < 2.0f * yardstick)
                ++audit.close;
        audit.silent = silent;
        std::printf ("     banks: %d sounds, %d silent, %d empty places, %d repeated names; yardstick %.2f, pairs closer than twice the yardstick: %d\n",
                     (int) sounds.size(), silent, unnamed, repeated, yardstick, audit.close);
        return audit;
    }

    // The factory banks the program carries, in one pass
    BankAudit auditFactory (const juce::File& folder)
    {
        std::vector<int> notes;
        for (const auto& bank : factoryBanks())
            notes.insert (notes.end(), (size_t) bank.count, noteFor (bank.name));
        return auditSounds (factoryBank(), notes, folder, nullptr);
    }

    // WandererTest --bank <banks folder> <report folder>: the bank files of a folder (data/banks) in one pass.
    // Every sound is played once; its MASTER VOLUME is set so that its peak comes to -6 dB and the files are
    // written again; the report of sounds that measure alike goes to the report folder.
    void bankFiles (const juce::File& banksFolder, const juce::File& reportFolder)
    {
        auto files = banksFolder.findChildFiles (juce::File::findFiles, false, juce::String ("*") + kBankExtension);
        files.sort();
        std::vector<BankFile> banks;
        std::vector<Preset> row;
        std::vector<int> notes;
        for (const auto& file : files)
        {
            BankFile bank = readBankFile (file);
            if (! bank.read)
                continue;
            row.insert (row.end(), bank.presets.begin(), bank.presets.end());
            notes.insert (notes.end(), bank.presets.size(), noteFor (bank.name));
            banks.push_back (std::move (bank));
        }
        if (row.empty())
        {
            std::printf ("no bank files in %s\n", banksFolder.getFullPathName().toRawUTF8());
            return;
        }

        std::vector<float> peaks;
        const BankAudit audit = auditSounds (row, notes, reportFolder, &peaks);

        constexpr float target = 0.5f;
        size_t place = 0;
        int moved = 0;
        for (size_t b = 0, f = 0; f < (size_t) files.size() && b < banks.size(); ++f)
        {
            if (! readBankFile (files[(int) f]).read)
                continue;
            auto& bank = banks[b++];
            for (auto& preset : bank.presets)
            {
                float p = peaks[place++];
                // above the knee the output is held by the voice's ceiling: undo that to know the real peak
                if (p > cal::kOutputCeilingKnee)
                {
                    const float room = cal::kOutputCeiling - cal::kOutputCeilingKnee;
                    const float s = std::min (0.98f, (p - cal::kOutputCeilingKnee) / room);
                    p = cal::kOutputCeilingKnee + room * s / (1.0f - s);
                }
                // the volume knob works by its square (cal::volumeGain)
                float volume = preset.values[kMasterVolume] * std::sqrt (target / std::max (p, 1.0e-4f));
                volume = std::round (juce::jlimit (1.0f, 10.0f, volume) * 100.0f) / 100.0f;
                if (volume >= 10.0f && p < target * 0.5f)
                    std::printf ("still quiet at volume 10: %s (%.1f dB)\n", preset.name.toRawUTF8(), db (p));
                if (std::abs (volume - preset.values[kMasterVolume]) > 0.02f)
                    ++moved;
                preset.values[kMasterVolume] = volume;
            }
            writeBankFile (files[(int) f], bank.name, bank.presets);
        }
        std::printf ("%d banks, %d sounds: loudest %.1f dB, %d silent, %d unwell; the volume of %d sounds was moved; files written in %s\n",
                     (int) banks.size(), audit.sounds, db (audit.loudest), audit.silent, audit.sick, moved,
                     banksFolder.getFullPathName().toRawUTF8());
    }
}
