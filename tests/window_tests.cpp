// WandererTest: checks of the window: snapshots in three sizes, the display's menus, the cost of a live window.
#include "test_tools.h"

#include "plugin/plugin_processor.h"
#include "ui/plugin_editor.h"

#include <chrono>

namespace wanderer::test
{
    void pumpMessagesFor (int milliseconds);

    namespace
    {
        void save (const juce::Image& image, const juce::File& file)
        {
            file.deleteFile();
            juce::FileOutputStream stream (file);
            if (stream.openedOk())
                juce::PNGImageFormat().writeImageToStream (image, stream);
        }

        juce::String shown (WandererEditor& editor)
        {
            return editor.displayText().lines.joinIntoString (" | ");
        }
    }

    // Snapshots of the window, as it opens and with the power off
    void windowShots (const juce::File& folder)
    {
        WandererProcessor processor;
        processor.prepareToPlay (48000.0, 512);
        std::unique_ptr<juce::AudioProcessorEditor> editor (processor.createEditor());

        const struct { float scale; const char* name; } sizes[] = { { 0.8f, "small" }, { 1.0f, "normal" }, { 1.6f, "large" } };
        for (const auto& size : sizes)
        {
            editor->setSize (juce::roundToInt (ui::kWidth * size.scale),
                             juce::roundToInt ((ui::kHeight + ui::kTabStrip) * size.scale));
            const auto image = editor->createComponentSnapshot (editor->getLocalBounds(), false, 1.0f);
            check (image.isValid() && image.getWidth() == editor->getWidth(), juce::String ("window snapshot, ") + size.name);
            if (folder != juce::File())
                save (image, folder.getChildFile (juce::String ("window_") + size.name + ".png"));
        }

        if (folder != juce::File())
        {
            auto* wandererEditor = dynamic_cast<WandererEditor*> (editor.get());
            editor->setSize (ui::kWidth, ui::kHeight + ui::kTabStrip);
            setParam (processor.state(), kPower, 0.0f);
            wandererEditor->refresh();
            save (editor->createComponentSnapshot (editor->getLocalBounds(), false, 1.0f), folder.getChildFile ("window_power_off.png"));
            setParam (processor.state(), kPower, 1.0f);
            setParam (processor.state(), kPanelBrightness, 10.0f);
            wandererEditor->refresh();
            save (editor->createComponentSnapshot (editor->getLocalBounds(), false, 1.0f), folder.getChildFile ("window_bright.png"));
        }
    }

    // The look made of pictures: the built-in look is written out as a skin folder (Documents\Wanderer\Skins\Template,
    // once), read back and put on the window
    // The built-in look written out as a skin's pictures, into a folder of one's choice
    void skinTemplate (const juce::File& folder)
    {
        ui::Art art;
        std::printf ("%s %s\n", ui::exportSkin (art, folder) ? "written" : "cannot write", folder.getFullPathName().toRawUTF8());
    }

    void skinCheck (const juce::File& folder)
    {
        WandererProcessor processor;
        processor.prepareToPlay (48000.0, 512);
        std::unique_ptr<juce::AudioProcessorEditor> made (processor.createEditor());
        auto& editor = *dynamic_cast<WandererEditor*> (made.get());

        juce::String name ("Template");
        const auto skinFolder = ui::Skin::skinsFolder().getChildFile (name);
        if (! skinFolder.getChildFile ("skin.xml").existsAsFile())
            check (editor.exportSkinTemplate (name), "the built-in look is written out as a skin: Skins\\" + name);

        const auto skin = ui::Skin::load (ui::Skin::skinsFolder().getChildFile (name));
        check (skin != nullptr && skin->panel.isValid() && skin->knob.valid() && skin->switchOn[0].isValid()
               && skin->buttonUp.isValid() && skin->lampOn.isValid(), "the skin folder reads back: panel, knob, switches, button, lamp");

        editor.chooseSkin (name);
        check (editor.hasSkin(), "the skin is on the window");
        editor.setSize (ui::kWidth, ui::kHeight + ui::kTabStrip);
        editor.refresh();
        const auto image = editor.createComponentSnapshot (editor.getLocalBounds(), false, 1.0f);
        check (image.isValid(), "the window is drawn from the skin's pictures");
        if (folder != juce::File())
            save (image, folder.getChildFile ("window_skin.png"));
        editor.chooseSkin ({});
        check (! editor.hasSkin(), "and goes back to the built-in look");
    }

    // The buttons under the display walk every menu; what the display shows is printed and checked
    void menuChecks()
    {
        WandererProcessor processor;
        processor.prepareToPlay (48000.0, 512);
        std::unique_ptr<juce::AudioProcessorEditor> made (processor.createEditor());
        auto& editor = *dynamic_cast<WandererEditor*> (made.get());

        check (shown (editor).startsWith ("PRESET 001"), "the display opens on preset 001: " + shown (editor));

        // the list a click on the display opens: every memory place once, in groups
        {
            const auto list = editor.presetList();
            int groups = 0, places = 0;
            for (juce::PopupMenu::MenuItemIterator group (list); group.next();)
            {
                ++groups;
                if (auto* inside = group.getItem().subMenu.get())
                    for (juce::PopupMenu::MenuItemIterator item (*inside); item.next();)
                        places += item.getItem().itemID > 0 ? 1 : 0;
            }
            check (groups == processor.bank().numBanks() && places == processor.bank().size(),
                   "a click on the display lists every preset: " + juce::String (places) + " in " + juce::String (groups) + " banks");
        }

        // the menu a right click on the display opens: its entries are there, and choosing one sets the parameter
        {
            auto context = editor.contextMenu();
            int entries = 0;
            bool lastKeyChosen = false;
            for (juce::PopupMenu::MenuItemIterator item (context); item.next();)
            {
                ++entries;
                if (item.getItem().text == "Keyboard Mode" && item.getItem().subMenu != nullptr)
                    for (juce::PopupMenu::MenuItemIterator choice (*item.getItem().subMenu); choice.next();)
                        if (choice.getItem().text == "Last Key" && choice.getItem().action)
                        {
                            choice.getItem().action();
                            lastKeyChosen = processor.params().get (kKeyboardMode) == 2.0f;
                        }
            }
            check (entries > 25 && lastKeyChosen, "a right click on the display: a menu of " + juce::String (entries)
                                                  + " entries; Keyboard Mode > Last Key sets it");
            setParam (processor.state(), kKeyboardMode, 0.0f);
        }

        editor.pressButton (ui::kButtonPlus);
        check (processor.presetNumber() == 1 && shown (editor).startsWith ("PRESET 002"), "+1 loads the next preset");
        editor.pressButton (ui::kButtonMinus);
        editor.pressButton (ui::kButtonMinus);
        check (processor.presetNumber() == processor.bank().size() - 1 && shown (editor).contains ("Psy Effects"),
               "-1 from the first preset wraps to the last, in the last bank: " + shown (editor));
        editor.pressButton (ui::kButtonPlus);

        for (int mode : { ui::kButtonPanel, ui::kButtonEdit, ui::kButtonMaster })
        {
            editor.pressButton (ui::kButtonPanel);          // back to the preset
            editor.pressButton (mode);
            if (mode == ui::kButtonPanel)
                editor.pressButton (mode);
            const juce::String firstLine = editor.displayText().lines[0];
            std::printf ("     menu: %s\n", shown (editor).toRawUTF8());
            int count = 0;
            do
            {
                editor.pressButton (ui::kButtonPlus);
                ++count;
            } while (editor.displayText().lines[editor.displayText().highlight] != firstLine && count < 64);
            check (count >= 4 && count < 64, "the list goes round: " + juce::String (count) + " items");
        }

        // an EDIT item changes its parameter
        editor.pressButton (ui::kButtonEdit);
        for (int i = 0; i < 9; ++i)
            editor.pressButton (ui::kButtonPlus);
        editor.pressButton (ui::kButtonEnter);
        const float before = processor.params().get (kKeyboardMode);
        editor.pressButton (ui::kButtonPlus);
        check (processor.params().get (kKeyboardMode) == before + 1.0f, "EDIT > Keyboard Modes: +1 changes it: " + shown (editor));
        editor.pressButton (ui::kButtonMinus);
        editor.pressButton (ui::kButtonEnter);
        editor.pressButton (ui::kButtonPanel);
    }

    // A live window on screen: how much of a core its thread takes, at rest and while knobs are automated
    void windowProfile()
    {
        WandererProcessor processor;
        processor.prepareToPlay (48000.0, 512);
        std::unique_ptr<juce::AudioProcessorEditor> editor (processor.createEditor());
        editor->addToDesktop (juce::ComponentPeer::windowHasTitleBar);
        editor->setVisible (true);
        pumpMessagesFor (1500);

        auto threadSeconds = []
        {
            return (double) juce::Time::getMillisecondCounterHiRes() * 0.001;
        };
        juce::ignoreUnused (threadSeconds);

        auto measure = [&] (const char* name, bool automate)
        {
            const auto cpuStart = std::clock();
            const auto start = std::chrono::steady_clock::now();
            for (int i = 0; i < 40; ++i)
            {
                if (automate)
                {
                    setParam (processor.state(), kCutoff, 2.0f + 6.0f * (float) (i % 20) / 20.0f);
                    setParam (processor.state(), kResonance, 8.0f * (float) (i % 13) / 13.0f);
                }
                pumpMessagesFor (100);
            }
            const double cpu = (double) (std::clock() - cpuStart) / CLOCKS_PER_SEC;
            const double wall = std::chrono::duration<double> (std::chrono::steady_clock::now() - start).count();
            std::printf ("window %-10s %.2f %% of a core\n", name, 100.0 * cpu / wall);
        };

        measure ("at rest", false);
        measure ("automated", true);
        editor->removeFromDesktop();
    }
}
