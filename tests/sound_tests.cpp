// WandererTest: checks of the sound engine and of the plugin's state.
#include "test_tools.h"

#include "plugin/plugin_processor.h"

#include <chrono>

namespace wanderer::test
{
    BankAudit auditFactory (const juce::File& folder);      // bank_report.cpp

    namespace
    {
        constexpr double kRate = 48000.0;
        const double kPi = 3.14159265358979323846;

        int at (double seconds) { return (int) std::lround (seconds * kRate); }

        // A mellow sound (a triangle through a half-closed filter): against it any click stands out
        Patch mellowPatch()
        {
            Patch patch = plainPatch();
            patch[kOsc1Wave] = 0.0f;
            patch[kCutoff] = 6.0f;
            // unhurried edges: a 1 ms attack is itself as sharp as a click, and would hide what is looked for
            patch[kVolumeAttack] = 3.0f;
            patch[kVolumeRelease] = 3.0f;
            return patch;
        }

        struct Player
        {
            Engine engine;
            Sound sound;

            explicit Player (const Patch& patch, double rate = kRate)
            {
                sound.sampleRate = rate;
                engine.prepare (rate);
                engine.setPatch (patch);
            }

            void play (double seconds, const float* external = nullptr) { render (engine, sound, seconds, external); }
        };

        // How much rougher the stretch round `moment` is than the steady sound before and after it (1: no rougher)
        float roughness (const Sound& sound, double moment, double before = 0.08, double after = 0.25)
        {
            const float event = clickLevel (sound.left, at (moment - 0.004), at (moment + 0.03));
            const float steadyBefore = clickLevel (sound.left, at (moment - before), at (moment - 0.006));
            const float steadyAfter = clickLevel (sound.left, at (moment + after - 0.06), at (moment + after));
            return event / (std::max (steadyBefore, steadyAfter) + 1.0e-5f);
        }

        std::vector<float> sine (double hz, double seconds, float level)
        {
            std::vector<float> x ((size_t) at (seconds));
            for (size_t i = 0; i < x.size(); ++i)
                x[i] = level * (float) std::sin (2.0 * kPi * hz * (double) i / kRate);
            return x;
        }

        // The filters alone on the input signal: no oscillators, the envelopes held open
        Patch throughFilters (float cutoff)
        {
            Patch patch = plainPatch();
            patch[kOsc1On] = 0.0f;
            patch[kExternalOn] = 1.0f;
            patch[kExternalLevel] = 5.0f;       // the middle: the channel fully open, the preamplifier near a gain of one
            patch[kEnvGate] = 1.0f;
            patch[kCutoff] = cutoff;
            patch[kMasterVolume] = 10.0f;
            return patch;
        }

        // The level of a quiet sine after the filters, on the right output (filter A) and the left (filter B)
        void gainThrough (const Patch& patch, double hz, float& left, float& right)
        {
            Player player (patch);
            const auto in = sine (hz, 1.0, 0.02f);
            player.play (1.0, in.data());
            left = levelAt (player.sound.left, kRate, hz, at (0.5), at (1.0));
            right = levelAt (player.sound.right, kRate, hz, at (0.5), at (1.0));
        }

        int lfoCycles (Engine& engine, double seconds)
        {
            std::vector<float> l (16), r (16);
            int rises = 0;
            bool last = engine.lfoLamp() > 0.5f;
            for (int done = 0; done < at (seconds); done += 16)
            {
                engine.render (l.data(), r.data(), nullptr, 16);
                const bool now = engine.lfoLamp() > 0.5f;
                rises += (now && ! last) ? 1 : 0;
                last = now;
            }
            return rises;
        }

        float difference (const Sound& a, const Sound& b, int from)
        {
            double sum = 0.0;
            const int n = std::min (a.size(), b.size());
            for (int i = from; i < n; ++i)
            {
                const double d = (double) a.left[(size_t) i] - b.left[(size_t) i];
                const double e = (double) a.right[(size_t) i] - b.right[(size_t) i];
                sum += d * d + e * e;
            }
            return (float) std::sqrt (sum / std::max (1, n - from));
        }

        // A factory sound played as it is meant to be heard: a held key (long enough for a slow attack), then
        // the release. Returns the highest peak of the two outputs.
        Sound held (const Patch& patch, float velocity = 1.0f, float pressure = 0.0f, float wheel = 1.0f, double seconds = 0.6)
        {
            Player player (patch);
            player.engine.setModWheel (wheel);
            player.engine.setPressure (pressure);
            player.engine.noteOn (57, velocity);
            player.play (seconds);
            return player.sound;
        }
    }

    int soundChecks (const juce::File& folder)
    {
        // ---- silence
        {
            Player player (plainPatch());
            player.play (0.5);
            check (peak (player.sound.left) == 0.0f && peak (player.sound.right) == 0.0f && player.engine.idle(),
                   "no key: exact silence, nothing computed");

            player.engine.noteOn (57, 1.0f);
            player.play (0.3);
            player.engine.noteOff (57, 0.0f);
            player.play (1.0);
            check (peak (player.sound.left, at (0.3), at (0.6)) > 0.01f, "a key sounds");
            check (peak (player.sound.left, at (1.3)) == 0.0f && player.engine.idle(), "after the release: exact silence again");
        }

        // ---- tuning
        {
            bool octavesFine = true;
            for (int octave = 0; octave < 6; ++octave)
            {
                Patch patch = plainPatch();
                patch[kOsc1Octave] = (float) octave;
                Player player (patch);
                player.engine.noteOn (69, 1.0f);
                player.play (1.5);
                const double expected = 440.0 * std::pow (2.0, octave - 3);
                octavesFine = octavesFine && std::abs (centsBetween (frequency (player.sound.left, kRate, at (0.5), at (1.5)), expected)) < 1.0;
            }
            check (octavesFine, "the OCTAVE switch: 4' is the MIDI pitch, each step an octave, within 1 cent");

            for (double rate : { 44100.0, 96000.0, 192000.0 })
            {
                Player player (plainPatch(), rate);
                player.engine.noteOn (69, 1.0f);
                player.play (1.0);
                const double f = frequency (player.sound.left, rate, (int) (rate * 0.4), (int) rate);
                check (std::abs (centsBetween (f, 440.0)) < 1.0, "in tune at " + juce::String (rate, 0) + " Hz: " + juce::String (f, 3));
            }

            Patch patch = plainPatch();
            patch[kOsc1On] = 0.0f;
            patch[kOsc2On] = 1.0f;
            patch[kOsc2Octave] = 3.0f;
            patch[kOsc2Frequency] = 7.0f;
            Player player (patch);
            player.engine.noteOn (57, 1.0f);
            player.play (1.0);
            check (std::abs (centsBetween (frequency (player.sound.left, kRate, at (0.4), at (1.0)), 220.0 * std::pow (2.0, 7.0 / 12.0))) < 1.0,
                   "oscillator 2 FREQUENCY at +7: a fifth up");
        }

        // ---- oscillators
        {
            // no stray tones between the harmonics of a high sawtooth
            Patch patch = plainPatch();
            Player player (patch);
            player.engine.noteOn (96, 1.0f);                // 2093 Hz
            player.play (1.5);
            const double f0 = 2093.0045;
            const float fundamental = levelAt (player.sound.left, kRate, f0, at (0.4), at (1.4));
            float stray = 0.0f;
            for (int k = 0; k < 9; ++k)
                stray = std::max (stray, levelAt (player.sound.left, kRate, f0 * (k + 0.5), at (0.4), at (1.4)));
            check (db (stray / fundamental) < -70.0f, "a high sawtooth is clean: stray tones at " + juce::String (db (stray / fundamental), 1) + " dB");

            // sync: oscillator 2 keeps oscillator 1's pitch whatever its own knob says
            patch = plainPatch();
            patch[kOsc1On] = 0.0f;
            patch[kOsc2On] = 1.0f;
            patch[kOsc2Octave] = 4.0f;
            patch[kOsc2Frequency] = 5.0f;
            patch[kOscSync] = 1.0f;
            Player synced (patch);
            synced.engine.noteOn (57, 1.0f);
            synced.play (1.0);
            const float atMaster = levelAt (synced.sound.left, kRate, 220.0, at (0.4), at (1.0));
            const float between = levelAt (synced.sound.left, kRate, 330.0, at (0.4), at (1.0));
            check (atMaster > 0.01f && db (between / atMaster) < -50.0f, "1-2 SYNC: oscillator 2 repeats at oscillator 1's pitch");

            // FM: oscillator 3 puts side tones round oscillator 1
            patch = plainPatch();
            patch[kOsc1Wave] = 0.0f;
            patch[kOsc3Octave] = 3.0f;
            patch[kOsc3Frequency] = 4.0f;
            Sound plain = held (patch);
            patch[kOscFm] = 1.0f;
            Sound modulated = held (patch);
            check (difference (plain, modulated, at (0.2)) > 0.02f, "3-1 FM changes oscillator 1's tone");

            // the four pure waves: the triangle and the sawtooth have the same strength, the square is fuller,
            // the narrow pulse thin
            float strength[4];
            const float waves[4] = { 0.0f, cal::kWaveSaw, cal::kWaveSquare, 10.0f };
            for (int i = 0; i < 4; ++i)
            {
                patch = plainPatch();
                patch[kOsc1Wave] = waves[i];
                const Sound s = held (patch);
                strength[i] = rms (s.left, at (0.3));
            }
            check (std::abs (db (strength[0] / strength[1])) < 1.0f && db (strength[2] / strength[1]) > 3.0f
                   && db (strength[3] / strength[2]) < -6.0f, "WAVE: triangle, sawtooth, square, narrow pulse");
        }

        // ---- filters
        {
            // poles: two octaves over the cutoff each pole takes about 12 dB more
            bool slopes = true;
            juce::String slopeText;
            const double cutoff = cal::cutoffHz (5.0f);
            for (int poles = 1; poles <= 4; ++poles)
            {
                Patch patch = throughFilters (5.0f);
                patch[kFilterAPoles] = (float) (poles - 1);
                float l, passed, stopped;
                gainThrough (patch, cutoff / 8.0, l, passed);
                gainThrough (patch, cutoff * 4.0, l, stopped);
                const float fall = db (stopped / passed);
                slopeText << juce::String (fall, 1) << " ";
                slopes = slopes && std::abs (fall + 12.0f * (float) poles) < 4.5f;
            }
            check (slopes, "filter poles 1..4: two octaves up falls by " + slopeText + "dB");

            // Dual LP: SPACING moves the left filter only
            Patch patch = throughFilters (5.0f);
            patch[kSpacing] = 2.0f;
            float left, right;
            gainThrough (patch, cutoff * 2.0, left, right);
            check (db (left / right) > 15.0f, "Dual LP: SPACING +2 opens the left filter, the right stays: "
                                              + juce::String (db (left / right), 1) + " dB apart");

            // HP/LP: a band; lows and highs both fall. The highpass is made as the instrument makes it, by taking
            // filter B's output away from its input, so the low side falls gently (6 dB an octave).
            patch = throughFilters (6.0f);
            patch[kFilterMode] = 1.0f;
            patch[kSpacing] = 3.0f;
            const double centre = cal::cutoffHz (6.0f) * 0.7;
            float l, middle, low, high;
            gainThrough (patch, centre, l, middle);
            gainThrough (patch, centre / 32.0, l, low);
            gainThrough (patch, centre * 8.0, l, high);
            check (db (low / middle) < -10.0f && db (high / middle) < -12.0f,
                   "HP/LP: a band (lows " + juce::String (db (low / middle), 1) + " dB, highs " + juce::String (db (high / middle), 1) + " dB)");
            float bothLeft, bothRight;
            gainThrough (patch, centre, bothLeft, bothRight);
            check (std::abs (db (bothLeft / bothRight)) < 0.1f, "HP/LP: the same on both outputs");

            // resonance: quiet under 8, singing past it, and the singing follows the keys
            auto alone = [] (float resonance, int note)
            {
                Patch p = plainPatch();
                p[kOsc1On] = 0.0f;
                p[kCutoff] = 5.0f;
                p[kResonance] = resonance;
                p[kKbAmount] = 10.0f;
                p[kMasterVolume] = 10.0f;
                Player player (p);
                player.engine.noteOn (note, 1.0f);
                player.play (3.0);
                return player.sound;
            };
            check (rms (alone (7.5f, 60).right, at (2.0)) < 1.0e-4f, "RESONANCE 7.5: the filter does not sing");
            check (rms (alone (8.5f, 60).right, at (2.0)) > 1.0e-3f, "RESONANCE 8.5: the filter sings");
            const double low1 = frequency (alone (9.0f, 48).right, kRate, at (2.0), at (3.0));
            const double mid1 = frequency (alone (9.0f, 60).right, kRate, at (2.0), at (3.0));
            const double high1 = frequency (alone (9.0f, 84).right, kRate, at (2.0), at (3.0));
            check (std::abs (centsBetween (mid1, low1) - 1200.0) < 8.0 && std::abs (centsBetween (high1, mid1) - 2400.0) < 12.0,
                   "the singing filter follows the keys: " + juce::String (centsBetween (mid1, low1) - 1200.0, 1) + " and "
                   + juce::String (centsBetween (high1, mid1) - 2400.0, 1) + " cents off over an octave and two");
            check (std::abs (centsBetween (mid1, cal::cutoffHz (5.0f))) < 6.0, "and sings at the pitch CUTOFF shows: "
                                                                                 + juce::String (centsBetween (mid1, cal::cutoffHz (5.0f)), 1) + " cents");
        }

        // ---- envelopes
        {
            Patch patch = plainPatch();
            patch[kOsc1Wave] = cal::kWaveSquare;
            patch[kVolumeAttack] = 6.0f;        // 251 ms
            patch[kVolumeDecay] = 6.0f;
            patch[kVolumeSustain] = 0.0f;
            patch[kVolumeRelease] = 6.0f;
            Player player (patch);
            player.engine.noteOn (57, 1.0f);
            player.play (1.2);
            const float top = peak (player.sound.left, at (0.24), at (0.27));
            const float halfway = peak (player.sound.left, at (0.11), at (0.13));
            const float decayed = peak (player.sound.left, at (0.251 + 0.251), at (0.251 + 0.26));
            check (halfway > 0.35f * top && halfway < 0.95f * top, "attack 251 ms: on the way at half time");
            check (decayed < 0.03f * top, "decay 251 ms: gone by its end (" + juce::String (db (decayed / top), 1) + " dB)");
            // the instrument's envelopes move in straight lines: half of the height is left at half of the time
            const float middle = peak (player.sound.left, at (0.251 + 0.1235), at (0.251 + 0.1275));
            check (middle > 0.44f * top && middle < 0.56f * top,
                   "decay is a straight line: " + juce::String (middle / top, 2) + " of the height at half time");

            for (float knob : { 0.0f, 10.0f })
            {
                Patch p = plainPatch();
                p[kOsc1Wave] = cal::kWaveSquare;
                p[kVolumeAttack] = knob;
                Player edge (p);
                edge.engine.noteOn (57, 1.0f);
                edge.play (knob == 0.0f ? 0.1 : 10.5);
                if (knob == 0.0f)
                    check (peak (edge.sound.left, 0, at (0.004)) > 0.5f * peak (edge.sound.left, at (0.05)), "attack at 0: about 1 ms");
                else
                    check (peak (edge.sound.left, at (4.8), at (5.0)) < 0.97f * peak (edge.sound.left, at (10.2))
                           && peak (edge.sound.left, at (9.9), at (10.0)) > 0.97f * peak (edge.sound.left, at (10.2)), "attack at 10: 10 seconds");
            }

            // Release off: the release is cut short
            Patch p = plainPatch();
            p[kVolumeRelease] = 8.0f;           // 1.6 s
            p[kReleaseOn] = 0.0f;
            Player cut (p);
            cut.engine.noteOn (57, 1.0f);
            cut.play (0.2);
            cut.engine.noteOff (57, 0.0f);
            cut.play (0.3);
            check (peak (cut.sound.left, at (0.3)) < 0.01f * peak (cut.sound.left, 0, at (0.2)), "Release Function off: the note ends short");
        }

        // ---- the noise's colour, as the instrument's noise section makes it
        {
            constexpr double rate = 192000.0;
            NoiseSource noise;
            noise.prepare ((float) rate);
            noise.seed (12345u);
            std::vector<float> x ((size_t) (4.0 * rate));
            for (auto& sample : x)
                sample = noise.next();
            // the average power round a frequency, from narrow readings side by side
            auto around = [&] (double hz)
            {
                double sum = 0.0;
                int count = 0;
                for (double f = hz * 0.8; f <= hz * 1.25; f *= 1.03)
                    for (int from = (int) rate; from + 8192 <= (int) x.size(); from += 16384, ++count)
                    {
                        const double level = levelAt (x, rate, f, from, from + 8192);
                        sum += level * level;
                    }
                return 10.0 * std::log10 (sum / std::max (1, count));
            };
            const double low = around (200.0), mid = around (2000.0), high = around (8000.0);
            check (mid - low > -14.0 && mid - low < -6.0 && high - low > -21.0 && high - low < -12.0,
                   "noise: against 200 Hz, 2 kHz is " + juce::String (mid - low, 1) + " dB and 8 kHz "
                   + juce::String (high - low, 1) + " dB (the circuit: about -10 and -16)");
        }

        // ---- the oscillators leave through capacitors: a low square's flat tops sag
        {
            auto crest = [] (int note)
            {
                Patch patch = plainPatch();
                patch[kOsc1Wave] = cal::kWaveSquare;
                Player player (patch);
                player.engine.noteOn (note, 1.0f);
                player.play (1.0);
                const float top = peak (player.sound.left, at (0.5), at (1.0));
                return 2.0f * top / (2.0f * rms (player.sound.left, at (0.5), at (1.0)));
            };
            const float lowNote = crest (36), highNote = crest (72);
            check (lowNote > 1.15f && lowNote < 1.7f && highNote < lowNote - 0.08f,
                   "a square at 65 Hz sags between its edges (peak to RMS " + juce::String (lowNote, 2) + "; "
                   + juce::String (highNote, 2) + " at 523 Hz)");
        }

        // ---- LFO
        {
            // the middle as the factory trims it (one cycle in 350 msec), four doublings to either side
            const struct { float knob; double seconds; double hz; } rates[] = { { 0.0f, 22.0, 0.1786 }, { 5.0f, 10.0, 2.857 }, { 10.0f, 4.0, 45.71 } };
            for (const auto& r : rates)
            {
                Patch patch = plainPatch();
                patch[kLfoRate] = r.knob;
                Player player (patch);
                const double measured = lfoCycles (player.engine, r.seconds) / r.seconds;
                check (std::abs (measured - r.hz) < r.hz * 0.06 + 0.06, "LFO RATE " + juce::String (r.knob, 0) + ": "
                                                                       + juce::String (measured, 2) + " Hz");
            }
        }

        // ---- modulation busses
        {
            Patch base = plainPatch();
            base[kOsc2On] = 1.0f;
            base[kOsc2Octave] = 3.0f;
            base[kOsc3On] = 1.0f;
            base[kOsc3Octave] = 3.0f;
            base[kCutoff] = 6.0f;
            base[kLfoRate] = 8.0f;
            const Sound dry = held (base);

            juce::String dead;
            for (int bus = 0; bus < 2; ++bus)
            {
                const int first = bus == 0 ? kMwSource : kPedalSource;
                for (int source = 0; source < 6; ++source)
                    for (int destination = 0; destination < 5; ++destination)
                    {
                        Patch patch = base;
                        patch[(size_t) first] = (float) source;
                        patch[(size_t) first + 1] = (float) destination;
                        patch[(size_t) first + 2] = 3.0f;
                        patch[(size_t) first + 3] = 10.0f;
                        if (difference (dry, held (patch), at (0.1)) < 1.0e-3f)
                            dead << (bus == 0 ? "MW " : "P ") << source << ">" << destination << "  ";
                    }
            }
            check (dead.isEmpty(), "every SOURCE reaches every DESTINATION on both busses " + dead);

            // the programmable destinations
            dead.clear();
            for (int destination = 1; destination < 8; ++destination)
            {
                Patch patch = base;
                patch[kNoiseOn] = 1.0f;
                patch[kMwSource] = 0.0f;
                patch[kMwDestination] = 5.0f;
                patch[kPgmMwDestination] = (float) destination;
                patch[kMwAmount] = 10.0f;
                Patch still = base;
                still[kNoiseOn] = 1.0f;
                if (difference (held (still), held (patch), at (0.1)) < 1.0e-3f)
                    dead << destination << " ";
            }
            check (dead.isEmpty(), "the programmable destinations (resonance, spacing, pan, levels) " + dead);

            // LFO/PGM at its default: the bus moves the LFO's own rate
            {
                Patch patch = plainPatch();
                patch[kLfoRate] = 5.0f;
                patch[kPedalSource] = 4.0f;         // ON/MOD2: a steady push
                patch[kPedalDestination] = 5.0f;
                patch[kPedalAmount] = 5.0f;
                Player player (patch);
                player.engine.noteOn (57, 1.0f);
                const double measured = lfoCycles (player.engine, 4.0) / 4.0;
                check (measured > 4.5, "destination LFO/PGM: the LFO runs faster (" + juce::String (measured, 1) + " Hz from 3.2)");
            }

            // the programmable sources
            dead.clear();
            for (int source = 0; source < 6; ++source)
            {
                Patch patch = base;
                patch[kMwSource] = 5.0f;
                patch[kPgmMwSource] = (float) source;
                patch[kMwDestination] = 3.0f;
                patch[kMwAmount] = 8.0f;
                if (difference (dry, held (patch), at (0.1)) < 1.0e-3f)
                    dead << source << " ";
            }
            check (dead.isEmpty(), "the programmable sources (noise, envelopes, smoothed S&H, oscillators 1 and 2) " + dead);

            // shaping: velocity and pressure scale the bus; the wheel at rest closes the MOD WHEEL bus
            Patch patch = base;
            patch[kMwSource] = 0.0f;
            patch[kMwDestination] = 3.0f;
            patch[kMwAmount] = 10.0f;
            patch[kMwShaping] = 1.0f;
            check (difference (held (patch, 1.0f), held (patch, 0.2f), at (0.1)) > 1.0e-3f, "SHAPING VELOCITY: a harder key, more modulation");
            patch[kMwShaping] = 2.0f;
            check (difference (dry, held (patch, 1.0f, 0.0f), at (0.1)) < 1.0e-4f
                   && difference (dry, held (patch, 1.0f, 1.0f), at (0.1)) > 1.0e-3f, "SHAPING PRESSURE: nothing without pressure, modulation with it");
            patch[kMwShaping] = 0.0f;
            check (difference (dry, held (patch), at (0.1)) > 1.0e-3f, "SHAPING FILT. ENV.");
            patch[kMwShaping] = 3.0f;
            check (difference (dry, held (patch, 1.0f, 0.0f, 0.0f), at (0.1)) < 1.0e-4f, "the wheel at rest: the MOD WHEEL bus is closed");
        }

        // ---- Pot Mapping, glide, keys
        {
            Patch patch = plainPatch();
            patch[kPotMap1Amount] = 3.0f;       // velocity to the master volume, 100 %
            patch[kMasterVolume] = 0.0f;
            const float soft = rms (held (patch, 0.3f).left, at (0.3));
            const float hard = rms (held (patch, 1.0f).left, at (0.3));
            check (hard > soft * 4.0f && soft > 0.0f, "Pot Mapping: velocity to the master volume");

            patch = plainPatch();
            patch[kGlideOn] = 1.0f;
            patch[kGlideRate] = 7.0f;
            patch[kKeyboardMode] = 2.0f;        // Last Key: the second key sounds while the first is still down
            Player glide (patch);
            glide.engine.noteOn (57, 1.0f);
            glide.play (1.5);
            glide.engine.noteOn (69, 1.0f);
            glide.play (1.5);
            const double early = frequency (glide.sound.left, kRate, at (1.55), at (1.65));
            const double late = frequency (glide.sound.left, kRate, at (2.7), at (3.0));
            check (early > 225.0 && early < 420.0 && std::abs (centsBetween (late, 440.0)) < 5.0,
                   "GLIDE: the pitch slides (" + juce::String (early, 1) + " Hz on the way) and arrives (" + juce::String (late, 2) + " Hz)");

            // the instrument's glide moves at a steady rate: half of the interval is done at half of the time,
            // and a fifth takes about seven twelfths of the time an octave takes
            const double octaveSeconds = cal::glideSecondsPerOctave (7.0f);
            const double half = frequency (glide.sound.left, kRate, at (1.5 + 0.5 * octaveSeconds - 0.02), at (1.5 + 0.5 * octaveSeconds + 0.02));
            check (std::abs (centsBetween (half, 220.0) - 600.0) < 60.0,
                   "GLIDE at a steady rate: " + juce::String (centsBetween (half, 220.0), 0) + " cents of 1200 done at half time");
            auto arrival = [&] (int toNote)
            {
                Player player (patch);
                player.engine.noteOn (57, 1.0f);
                player.play (0.5);
                player.engine.noteOn (toNote, 1.0f);
                player.play (1.5);
                const double target = 440.0 * std::pow (2.0, (toNote - 69) / 12.0);
                // the first moment the pitch is within 30 cents of the key
                for (double t = 0.52; t < 1.9; t += 0.01)
                    if (std::abs (centsBetween (frequency (player.sound.left, kRate, at (t - 0.02), at (t + 0.02)), target)) < 30.0)
                        return t - 0.5;
                return 9.0;
            };
            const double octave = arrival (69), fifth = arrival (64);
            check (fifth > 0.45 * octave && fifth < 0.72 * octave,
                   "GLIDE: a fifth takes " + juce::String (fifth, 2) + " s, an octave " + juce::String (octave, 2) + " s");

            const struct { int mode; const char* name; double afterSecond, afterRelease; } modes[] = {
                { 0, "Lower Key", 220.0, 261.63 }, { 1, "Higher Key", 261.63, 220.0 },
                { 2, "Last Key", 261.63, 220.0 }, { 3, "1 Key Only", 220.0, 261.63 } };
            for (const auto& m : modes)
            {
                // the first key (A, 220 Hz) is held, a second (C above) is added, then the one that sounds is let go
                Patch p = plainPatch();
                p[kKeyboardMode] = (float) m.mode;
                Player player (p);
                player.engine.noteOn (57, 1.0f);
                player.play (0.4);
                player.engine.noteOn (60, 1.0f);
                player.play (0.6);
                const double second = frequency (player.sound.left, kRate, at (0.6), at (1.0));
                player.engine.noteOff (m.afterSecond < 250.0 ? 57 : 60, 0.0f);
                player.play (0.6);
                const double released = frequency (player.sound.left, kRate, at (1.2), at (1.6));
                check (std::abs (centsBetween (second, m.afterSecond)) < 3.0 && std::abs (centsBetween (released, m.afterRelease)) < 3.0,
                       juce::String ("Keyboard Mode ") + m.name);
            }

            for (int multi = 0; multi < 2; ++multi)
            {
                Patch p = plainPatch();
                p[kKeyboardMode] = 2.0f;
                p[kTriggerMode] = (float) multi;
                p[kVolumeDecay] = 6.0f;
                p[kVolumeSustain] = 0.0f;
                Player player (p);
                player.engine.noteOn (57, 1.0f);
                player.play (0.4);
                player.engine.noteOn (60, 1.0f);
                player.play (0.1);
                const float after = peak (player.sound.left, at (0.42), at (0.5));
                const float first = peak (player.sound.left, 0, at (0.05));
                check (multi == 1 ? after > 0.5f * first : after < 0.1f * first,
                       multi == 1 ? "Multi Trigger: a new key starts the envelopes again" : "Single Trigger: a new key under a held one does not");
            }
        }

        // ---- the input signal and POWER
        {
            Patch patch = throughFilters (10.0f);
            Player player (patch);
            const auto in = sine (440.0, 1.0, 0.1f);
            player.play (1.0, in.data());
            check (levelAt (player.sound.left, kRate, 440.0, at (0.5), at (1.0)) > 0.01f, "EXTERNAL: the input comes through the filters");
            patch[kExternalOn] = 0.0f;
            patch[kEnvGate] = 0.0f;
            Player off (patch);
            off.play (0.5, in.data());
            check (peak (off.sound.left) == 0.0f, "EXTERNAL off: silence");

            Player power (plainPatch());
            power.engine.noteOn (57, 1.0f);
            power.play (0.3);
            Patch dark = plainPatch();
            dark[kPower] = 0.0f;
            power.engine.setPatch (dark);
            power.play (0.5);
            check (peak (power.sound.left, at (0.5)) == 0.0f && roughness (power.sound, 0.3) < 2.5f, "POWER off: silence, without a click");
        }

        // ---- clicks
        {
            // the same key struck again and again
            Player repeat (mellowPatch());
            float worst = 0.0f;
            repeat.engine.noteOn (57, 1.0f);
            repeat.play (0.5);
            for (int i = 0; i < 6; ++i)
            {
                repeat.engine.noteOff (57, 0.0f);
                repeat.play (i % 2 == 0 ? 0.004 : 0.03);
                repeat.engine.noteOn (57, 1.0f);
                const double moment = repeat.sound.size() / kRate;
                repeat.play (0.4);
                worst = std::max (worst, roughness (repeat.sound, moment, 0.08, 0.39));
            }
            // (a real click, two copies of a note meeting out of step, reads 10 and more; the bend where the
            // envelope turns from falling to rising reads between 2 and 3, as overlapping keys do below)
            check (worst < 3.0f, "the same key struck again: no click (" + juce::String (worst, 2) + " of the steady sound)");

            // keys overlapping, in both trigger modes
            for (int multi = 0; multi < 2; ++multi)
            {
                Patch patch = mellowPatch();
                patch[kKeyboardMode] = 2.0f;
                patch[kTriggerMode] = (float) multi;
                Player player (patch);
                player.engine.noteOn (57, 1.0f);
                player.play (0.4);
                player.engine.noteOn (64, 1.0f);
                player.play (0.4);
                player.engine.noteOff (64, 0.0f);
                player.play (0.4);
                const float a = roughness (player.sound, 0.4), b = roughness (player.sound, 0.8);
                check (a < 3.0f && b < 3.0f, juce::String (multi == 1 ? "Multi" : "Single") + " Trigger, keys overlapping: no click ("
                                             + juce::String (std::max (a, b), 2) + ")");
            }

            // every knob thrown from one end to the other under a held note, every switch flipped
            juce::String clicking;
            float worstKnob = 0.0f;
            for (int param = 0; param < kNumParams; ++param)
            {
                if (param == kPower || param == kHeadphoneVolume || param == kPanelBrightness)
                    continue;
                Patch patch = mellowPatch();
                patch[kOsc2On] = 1.0f;
                patch[kOsc3On] = 1.0f;
                patch[kOsc2Wave] = 0.0f;
                patch[kOsc3Wave] = 0.0f;
                patch[kMwAmount] = 3.0f;
                // three oscillators at the usual volume reach the output's ceiling, and its bending would be
                // measured instead of the knob's move: the check plays under it
                patch[kMasterVolume] = 5.0f;
                Player player (patch);
                player.engine.setModWheel (1.0f);
                player.engine.noteOn (57, 1.0f);
                player.play (0.4);
                Patch moved = patch;
                moved[(size_t) param] = patch[(size_t) param] > 0.5f * (paramMin (param) + paramMax (param)) ? paramMin (param)
                                                                                                              : paramMax (param);
                player.engine.setPatch (moved);
                player.play (0.5);
                const float r = roughness (player.sound, 0.4, 0.08, 0.5);
                worstKnob = std::max (worstKnob, r);
                // WAVE thrown from the triangle to the narrow pulse runs through the square on its way: that
                // passing brightness is the knob's own sound, so it is allowed more
                const bool wave = param == kOsc1Wave || param == kOsc2Wave || param == kOsc3Wave;
                if (r > (wave ? 8.0f : 4.0f))
                    clicking << vital::Parameters::getDetails (param)->name << " (" << juce::String (r, 1) << ")  ";
            }
            check (clicking.isEmpty(), "every knob thrown end to end and every switch flipped under a note: no click (worst "
                                       + juce::String (worstKnob, 2) + ") " + clicking);

            // a whole other sound put on the panel under a held note
            Player change (mellowPatch());
            change.engine.noteOn (57, 1.0f);
            change.play (0.4);
            Patch other = mellowPatch();
            other[kOsc1Octave] = 2.0f;
            other[kCutoff] = 5.0f;
            other[kResonance] = 4.0f;
            other[kOsc2On] = 1.0f;
            other[kOsc2Wave] = 0.0f;
            change.engine.setPatch (other);
            change.play (0.5);
            check (rms (change.sound.left, at (0.6)) > 0.005f && roughness (change.sound, 0.4, 0.08, 0.5) < 4.0f,
                   "a preset change under a held note: the note goes on, no click");
        }

        // ---- loudness: the loudest the panel can be set, and every factory preset
        {
            Patch patch = plainPatch();
            for (int p : { kOsc1On, kOsc2On, kOsc3On, kNoiseOn })
                patch[(size_t) p] = 1.0f;
            for (int p : { kOsc1Level, kOsc2Level, kOsc3Level, kNoiseLevel, kMasterVolume, kResonance })
                patch[(size_t) p] = 10.0f;
            bool bounded = true;
            for (float cutoff : { 2.0f, 6.0f, 10.0f })
                for (int mode = 0; mode < 2; ++mode)
                {
                    patch[kCutoff] = cutoff;
                    patch[kFilterMode] = (float) mode;
                    const Sound s = held (patch, 1.0f, 0.0f, 1.0f, 1.0);
                    bounded = bounded && healthy (s.left) && healthy (s.right) && peak (s.left) < 1.0f && peak (s.right) < 1.0f;
                }
            check (bounded, "everything at 10: the output stays under full scale");

            // every factory sound is played once here: its health, its peak and the report of sounds that
            // measure alike (bank_report.txt in the folder) all come from that one pass
            const auto& bank = factoryBank();
            const BankAudit audit = auditFactory (folder);
            const int silent = audit.silent, loud = audit.loud, sick = audit.sick;
            const float loudest = audit.loudest;
            const juce::String names = audit.names;
            {
                // the banks lie one after another and fill the row; the two long ones have their 128 each
                int counted = 0, leads = 0, effects = 0;
                bool inOrder = true;
                for (const auto& made : factoryBanks())
                {
                    inOrder = inOrder && made.first == counted && made.count > 0;
                    counted += made.count;
                    if (made.name == "Psy Leads")   leads = made.count;
                    if (made.name == "Psy Effects") effects = made.count;
                }
                check (inOrder && counted == (int) bank.size() && leads == 128 && effects == 128,
                       "the factory banks: " + juce::String ((int) factoryBanks().size()) + " banks, " + juce::String (counted)
                       + " presets; Psy Leads " + juce::String (leads) + ", Psy Effects " + juce::String (effects));
            }
            check (sick == 0 && loud == 0 && silent == 0, "every factory preset sounds and stays under 0 dB (loudest "
                                                          + juce::String (db (loudest), 1) + " dB) " + names.substring (0, 300));
        }

        // ---- the plugin: its state and the bank's file
        {
            WandererProcessor processor;
            processor.prepareToPlay (kRate, 512);
            setParam (processor.state(), kCutoff, 3.3f);
            setParam (processor.state(), kFilterMode, 1.0f);
            setParam (processor.state(), kPotMap2Amount, 2.0f);
            processor.setPresetName ("State Check");
            juce::MemoryBlock block;
            processor.getStateInformation (block);

            WandererProcessor other;
            other.setStateInformation (block.getData(), (int) block.getSize());
            check (std::abs (other.params().get (kCutoff) - 3.3f) < 1.0e-4f && other.params().get (kFilterMode) == 1.0f
                   && other.params().get (kPotMap2Amount) == 2.0f && other.presetName() == "State Check",
                   "the project's state comes back as it was saved");

            Preset preset = processor.panelSound();
            const auto file = juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("wanderer_check.wanderer");
            Preset read;
            check (savePresetFile (file, preset) && loadPresetFile (file, read) && read.name == preset.name
                   && std::abs (read.values[kCutoff] - preset.values[kCutoff]) < 1.0e-4f, "a preset file writes and reads back");
            file.deleteFile();

            // the plugin's own block: a key in, sound out, the input bus there
            juce::AudioBuffer<float> buffer (processor.getTotalNumInputChannels() + 2, 512);
            buffer.clear();
            juce::MidiBuffer midi;
            midi.addEvent (juce::MidiMessage::noteOn (1, 57, 0.9f), 10);
            float heard = 0.0f;
            for (int i = 0; i < 20; ++i)
            {
                processor.processBlock (buffer, midi);
                heard = std::max (heard, buffer.getMagnitude (0, 0, 512));
                buffer.clear();
            }
            check (heard > 0.01f, "the plugin plays a key from the host");
        }

        // ---- the memory: banks and places without a fixed count
        {
            WandererProcessor processor;
            auto& memory = processor.bank();
            const int placesBefore = memory.size(), banksBefore = memory.numBanks();
            const int firstBank = factoryBanks()[0].count;

            const int made = memory.addBank ("Check Bank");
            processor.setPresetName ("Check Sound");
            int last = -1;
            for (int i = 0; i < 300; ++i)
                last = processor.saveNewPreset (made);
            check (memory.numBanks() == banksBefore + 1 && memory.bankSize (made) == 300 && memory.size() == placesBefore + 300
                   && processor.presetNumber() == last && processor.getNumPrograms() == placesBefore + 300,
                   "a new bank takes 300 presets: the memory holds " + juce::String (memory.size()) + " places in "
                   + juce::String (memory.numBanks()) + " banks");

            // a place added to an earlier bank moves the row: the place in use stays on its preset
            Preset extra = processor.panelSound();
            extra.name = "Check Extra";
            extra.values[kCutoff] = 2.2f;
            const int added = memory.add (0, extra);
            check (added == firstBank && processor.presetNumber() == last + 1
                   && memory.where (processor.presetNumber()).bank == made && memory.where (processor.presetNumber()).place == 299,
                   "a preset added to the first bank: the place in use stays on its preset");

            Preset changed = memory.get (3);
            changed.name = "Check Changed";
            memory.set (3, changed);
            {
                // read again from the files, as the next start of the plugin does
                BankMemory again;
                check (again.size() == memory.size() && again.numBanks() == memory.numBanks()
                       && again.bankSize (0) == firstBank + 1 && again.get (added).name == "Check Extra"
                       && std::abs (again.get (added).values[kCutoff] - 2.2f) < 1.0e-4f && again.get (3).name == "Check Changed"
                       && again.get (4).name == factoryBank()[4].name && again.bankSize (again.findBank ("Check Bank")) == 300,
                       "the banks come back from their files: changed places, added presets, the new bank");
            }

            memory.restoreFactory();
            check (memory.get (3).name == factoryBank()[3].name && memory.bankSize (0) == firstBank + 1,
                   "Factory Presets puts the factory sounds back and leaves the added presets");
            check (! memory.canRemove (3) && ! memory.remove (3) && memory.canRemove (added) && memory.remove (added)
                   && memory.bankSize (0) == firstBank && memory.where (processor.presetNumber()).place == 299,
                   "a factory place cannot be taken out; an added one can");

            const auto file = juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("wanderer_check.wandererbank");
            const bool written = memory.exportBank (made, file);
            const int imported = memory.importBank (file);
            file.deleteFile();
            check (written && imported == made + 1 && memory.bankSize (imported) == 300 && memory.bankName (imported) == "Check Bank 2"
                   && memory.get (memory.indexOf (imported, 299)).name == "Check Sound",
                   "a bank goes out as a file and comes in as one more bank");
            check (memory.renameBank (imported, "Check Renamed") && memory.findBank ("Check Renamed") == imported
                   && ! memory.renameBank (0, "No"), "a player's bank takes a new name; a factory bank keeps its own");

            // the bank in use goes: the place in use moves to a preset that is there
            check (! memory.removeBank (0) && memory.removeBank (made) && memory.removeBank (memory.findBank ("Check Renamed"))
                   && memory.numBanks() == banksBefore && memory.size() == placesBefore
                   && juce::isPositiveAndBelow (processor.presetNumber(), memory.size()),
                   "a player's bank can be removed, a factory bank cannot");
            BankMemory clean;
            check (clean.size() == placesBefore && clean.numBanks() == banksBefore, "nothing of the removed banks is left in the files");
        }

        if (folder != juce::File())
        {
            // a short phrase to listen to: the first presets of the bank
            Sound demo;
            demo.sampleRate = kRate;
            const auto& bank = factoryBank();
            for (int i = 0; i < 8 && i < (int) bank.size(); ++i)
            {
                Engine engine;
                engine.prepare (kRate);
                engine.setPatch (patchOf (bank[(size_t) i]));
                for (int note : { 45, 57, 52, 60 })
                {
                    engine.noteOn (note, 0.9f);
                    render (engine, demo, 0.22);
                    engine.noteOff (note, 0.0f);
                    render (engine, demo, 0.08);
                }
                render (engine, demo, 0.4);
            }
            writeWav (folder.getChildFile ("first_presets.wav"), demo);
        }
        return failures();
    }

    void profile()
    {
        const int block = 128;
        Engine engine;
        engine.prepare (kRate);
        Patch patch = plainPatch();
        for (int p : { kOsc1On, kOsc2On, kOsc3On, kNoiseOn })
            patch[(size_t) p] = 1.0f;
        patch[kResonance] = 6.0f;
        patch[kMwAmount] = 5.0f;
        engine.setPatch (patch);
        engine.setModWheel (0.5f);

        std::vector<float> left ((size_t) block), right ((size_t) block);
        auto measure = [&] (const char* name, double seconds)
        {
            const int blocks = (int) (seconds * kRate / block);
            const auto start = std::chrono::steady_clock::now();
            for (int i = 0; i < blocks; ++i)
                engine.render (left.data(), right.data(), nullptr, block);
            const double took = std::chrono::duration<double> (std::chrono::steady_clock::now() - start).count();
            std::printf ("%-8s %.3f %% of real time\n", name, 100.0 * took / seconds);
        };

        measure ("silent", 20.0);
        engine.noteOn (45, 1.0f);
        measure ("playing", 20.0);
        engine.noteOff (45, 0.0f);
        measure ("release", 3.0);
        measure ("silent", 20.0);
    }
}
