// WandererTest: checks of the window's other tabs: ARP (the sequencer, the melody generators, saved arps) and PRESETS.
#include "test_tools.h"

#include "plugin/plugin_processor.h"
#include "ui/plugin_editor.h"

namespace wanderer::test
{
    namespace
    {
        void save (const juce::Image& image, const juce::File& file)
        {
            file.deleteFile();
            juce::FileOutputStream stream (file);
            if (stream.openedOk())
                juce::PNGImageFormat().writeImageToStream (image, stream);
        }

        // Runs the plugin for a while with `midi` given in the first block; returns the loudest sample
        float run (WandererProcessor& processor, juce::MidiBuffer midi, double seconds)
        {
            const int block = 512;
            juce::AudioBuffer<float> buffer (2, block);
            float loudest = 0.0f;
            for (int done = 0; done < (int) (seconds * 48000.0); done += block)
            {
                buffer.clear();
                processor.processBlock (buffer, midi);
                midi.clear();
                loudest = std::max (loudest, buffer.getMagnitude (0, block));
            }
            return loudest;
        }
    }

    void tabChecks (const juce::File& folder)
    {
        WandererProcessor processor;
        processor.prepareToPlay (48000.0, 512);
        std::unique_ptr<juce::AudioProcessorEditor> made (processor.createEditor());
        auto& editor = *dynamic_cast<WandererEditor*> (made.get());
        editor.setSize (ui::kWidth, ui::kHeight + ui::kTabStrip);

        // ---- the strip: three tabs, the panel first
        check (editor.shownTab() == ui::kTabSynth && juce::String (ui::tabName (0)) == "SYNTH",
               "the window opens on the SYNTH tab");
        bool apart = true;
        for (int tab = 0; tab + 1 < ui::kNumTabs; ++tab)
            apart = apart && editor.tabArea (tab).getRight() <= editor.tabArea (tab + 1).getX();
        check (apart && editor.tabArea (ui::kNumTabs - 1).getRight() < (float) editor.getWidth(), "the three tabs stand side by side on the strip");

        // ---- ARP: every mode writes a melody
        editor.showTab (ui::kTabArp);
        auto& arp = editor.arpPage();
        auto& sequencer = processor.arp();
        const char* const modes[] = { "PSY ARP", "ARP", "ARP STYLED", "BASS", "PAD" };
        for (int mode = 0; mode < arpeggiator::ArpPage::kNumModes; ++mode)
        {
            arp.setMode (mode);
            arp.generate();
            const auto notes = sequencer.getNotes();
            bool inRange = ! notes.empty();
            for (const auto& note : notes)
                inRange = inRange && note.midi >= 0 && note.midi <= 127 && note.start >= 0 && note.start < sequencer.getLength()
                          && note.velocity >= 1 && note.velocity <= 127;
            check (inRange && sequencer.getLength() % 16 == 0,
                   juce::String ("GENERATE, ") + modes[mode] + ": " + juce::String ((int) notes.size()) + " notes in "
                   + juce::String (sequencer.getLength() / 16) + " bars");
        }

        // ---- the sequencer plays the synth from a held key, and stops with it
        arp.setMode (arpeggiator::ArpPage::kPsyArp);
        arp.generate();
        {
            check (run (processor, {}, 0.3) == 0.0f, "ARP off, no key: silence");
            sequencer.setEnabled (true);
            check (run (processor, {}, 0.3) == 0.0f, "ARP on, no key: still silence");

            juce::MidiBuffer down;
            down.addEvent (juce::MidiMessage::noteOn (1, 57, 0.8f), 0);
            const float playing = run (processor, down, 1.0);
            check (playing > 0.01f && sequencer.getPlayhead() >= 0.0f, "a held key starts the pattern: the synth sounds");

            juce::MidiBuffer up;
            up.addEvent (juce::MidiMessage::noteOff (1, 57), 0);
            run (processor, up, 3.0);
            check (sequencer.getPlayhead() < 0.0f && run (processor, {}, 0.3) < 1.0e-4f, "the key released: the pattern stops and the sound dies away");

            sequencer.setLatch (true);
            run (processor, down, 0.05);
            run (processor, up, 0.5);
            check (sequencer.getPlayhead() >= 0.0f, "LATCH: the pattern goes on after the key is released");
            sequencer.setLatch (false);
            run (processor, {}, 3.0);
            sequencer.setEnabled (false);
            run (processor, {}, 0.5);
        }

        // ---- the pattern travels with the project
        {
            const auto before = sequencer.getNotes();
            const int length = sequencer.getLength();
            juce::MemoryBlock state;
            processor.getStateInformation (state);

            WandererProcessor other;
            other.setStateInformation (state.getData(), (int) state.getSize());
            const auto after = other.arp().getNotes();
            bool same = after.size() == before.size() && other.arp().getLength() == length;
            for (size_t i = 0; same && i < before.size(); ++i)
                same = before[i].midi == after[i].midi && before[i].start == after[i].start
                       && before[i].length == after[i].length && before[i].velocity == after[i].velocity;
            check (same, "the project's state brings the pattern back note for note");

            // a state written before there was a sequencer still opens
            juce::MemoryBlock again;
            other.getStateInformation (again);
            WandererProcessor third;
            third.setStateInformation (again.getData(), (int) again.getSize());
            check (third.arp().getNotes().size() == before.size(), "and survives being saved a second time");
        }

        // ---- saved arps and MIDI clips, in the checks' own folder
        if (folder != juce::File())
        {
            const auto file = folder.getChildFile ("check.wandererarp");
            const auto saved = sequencer.getNotes();
            check (arp.saveArpTo (file) && file.existsAsFile(), "SAVE writes the arp to a file");
            arp.setMode (arpeggiator::ArpPage::kBass);
            arp.generate();
            arp.loadFile (file);
            check (sequencer.getNotes().size() == saved.size() && arp.roll().getNotes().size() == saved.size(),
                   "a saved arp comes back into the sequencer and the roll");

            const auto midi = folder.getChildFile ("check.mid");
            std::vector<ArpSequencer::Note> read;
            int length = 0;
            const bool wrote = sequencer.writeMidiFile (midi, "check");
            const bool readBack = ArpSequencer::readMidiFile (midi, sequencer.getRate(), read, length);
            check (wrote && readBack && read.size() == saved.size() && length == sequencer.getLength(),
                   "the pattern goes out as a MIDI file and reads back: " + juce::String ((int) read.size()) + " notes");
        }

        // ---- PRESETS: a place chosen there is loaded
        editor.showTab (ui::kTabPresets);
        auto& presets = editor.presetPage();
        auto& memory = processor.bank();
        const int place = memory.indexOf (2, 5);
        presets.showBank (2);
        presets.choosePlace (place);
        check (processor.presetNumber() == place && processor.presetName() == memory.get (place).name,
               "PRESETS: a click on a place loads it (" + processor.presetName() + ")");
        bool cellsApart = true;
        for (int i = 0; i + 1 < presetmenu::PresetPage::kPageSize; ++i)
            cellsApart = cellsApart && ! presets.placeBounds (i).intersects (presets.placeBounds (i + 1));
        check (cellsApart, "PRESETS: the sixty-four places of a page do not overlap");

        // a bank of 128 is two pages; STORE AS NEW makes the shown bank one place longer and shows that place
        const int leads = memory.findBank ("Psy Leads");
        presets.showBank (leads);
        const int pagesBefore = presets.pageCount();
        presets.storeAsNew();
        const auto stored = memory.where (processor.presetNumber());
        check (pagesBefore == 2 && stored.bank == leads && stored.place == 128 && memory.bankSize (leads) == 129
               && presets.pageCount() == 3 && presets.shownPage() == 2,
               "PRESETS: STORE AS NEW adds place " + juce::String (stored.place + 1) + " to " + memory.bankName (leads)
               + ", " + juce::String (presets.pageCount()) + " pages");
        memory.remove (processor.presetNumber());
        check (memory.bankSize (leads) == 128, "PRESETS: the added place is taken out again");
        processor.loadPreset (place);
        presets.showBank (leads);

        // ---- snapshots of the two tabs in three sizes
        const struct { float scale; const char* name; } sizes[] = { { 0.8f, "small" }, { 1.0f, "normal" }, { 1.6f, "large" } };
        for (const auto& size : sizes)
        {
            editor.setSize (juce::roundToInt (ui::kWidth * size.scale), juce::roundToInt ((ui::kHeight + ui::kTabStrip) * size.scale));
            for (int tab : { (int) ui::kTabArp, (int) ui::kTabPresets })
            {
                editor.showTab (tab);
                const auto image = editor.createComponentSnapshot (editor.getLocalBounds(), false, 1.0f);
                check (image.isValid(), juce::String ("snapshot of the ") + ui::tabName (tab) + " tab, " + size.name);
                if (folder != juce::File())
                    save (image, folder.getChildFile (juce::String ("tab_") + juce::String (ui::tabName (tab)).toLowerCase() + "_" + size.name + ".png"));
            }
        }
        editor.showTab (ui::kTabSynth);
    }
}
