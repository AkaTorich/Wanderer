// Wanderer: the menu a right click on the display opens. Everything the seven buttons under the display reach
// (the PANEL, EDIT and MASTER menus of menu.cpp) is here by name, each setting with its choices listed and the
// current one ticked. The buttons stay and do the same things.
#include "plugin_editor.h"

#ifndef WANDERER_VERSION
 #define WANDERER_VERSION "0.1.0"
#endif

namespace wanderer
{
    using namespace ui;

    namespace
    {
        juce::String number3 (int place) { return juce::String (place + 1).paddedLeft ('0', 3); }
    }

    // Every value of a switch-like parameter, the current one ticked
    juce::PopupMenu WandererEditor::choiceMenu (int param)
    {
        juce::PopupMenu choices;
        const int low = (int) std::lround (details (param).min), high = (int) std::lround (details (param).max);
        const int now = (int) std::lround (processor.params().get (param));
        // long lists go in columns that fit the window
        const int perColumn = (high - low + 1) > 60 ? 26 : 20;
        for (int value = low; value <= high; ++value)
        {
            if (value > low && (value - low) % perColumn == 0)
                choices.addColumnBreak();
            choices.addItem (valueText (param, (float) value), true, value == now,
                             [this, param, value] { setParam (processor.state(), param, (float) value); });
        }
        return choices;
    }

    // The memory places by bank; `chosen` gets the place picked (its number in the row of all banks)
    juce::PopupMenu WandererEditor::placesMenu (std::function<void (int)> chosen, int ticked) const
    {
        auto& memory = processor.bank();
        juce::PopupMenu list;
        for (int bank = 0; bank < memory.numBanks(); ++bank)
        {
            const int size = memory.bankSize (bank), first = memory.indexOf (bank, 0);
            // long banks go in more columns, so the list still fits the window
            const int perColumn = juce::jmax (16, (size + 7) / 8);
            juce::PopupMenu group;
            for (int place = 0; place < size; ++place)
            {
                if (place > 0 && place % perColumn == 0)
                    group.addColumnBreak();
                const int index = first + place;
                group.addItem (number3 (place) + "  " + memory.get (index).name, true, index == ticked,
                               [chosen, index] { chosen (index); });
            }
            list.addSubMenu (memory.bankName (bank) + "   " + juce::String (size), group, size > 0, nullptr,
                             size > 0 && ticked >= first && ticked < first + size);
        }
        return list;
    }

    juce::PopupMenu WandererEditor::contextMenu()
    {
        auto& memory = processor.bank();
        const int current = processor.presetNumber();
        const auto here = memory.where (current);
        juce::PopupMenu m;

        // ---- the preset
        m.addSectionHeader ("PRESET " + number3 (here.place) + "  " + processor.presetName() + "   (" + memory.bankName (here.bank) + ")");
        m.addSubMenu ("Load Preset", placesMenu ([this] (int place)
        {
            processor.loadPreset (place);
            menu.showPreset();
        }, current));
        m.addItem ("Save Preset  (place " + number3 (here.place) + ")", true, false, [this, current, here]
        {
            processor.savePreset (current);
            menu.say ("Saved to # " + number3 (here.place));
        });
        m.addSubMenu ("Save Preset To", placesMenu ([this] (int place)
        {
            processor.savePreset (place);
            menu.showPreset();
            menu.say ("Saved to # " + number3 (processor.bank().where (place).place));
        }, -1));
        // a new place at the end of a bank: the banks have no fixed length
        juce::PopupMenu asNew;
        for (int bank = 0; bank < memory.numBanks(); ++bank)
            asNew.addItem (memory.bankName (bank) + "   " + juce::String (memory.bankSize (bank)), true, bank == here.bank, [this, bank]
            {
                const int place = processor.saveNewPreset (bank);
                menu.showPreset();
                menu.say ("Saved to # " + number3 (processor.bank().where (place).place));
            });
        m.addSubMenu ("Save As New Preset In", asNew);
        m.addItem ("Rename Preset...", true, false, [this] { startRename(); });
        m.addItem ("Reload Stored Sound", processor.panelEdited(), false, [this, current] { processor.loadPreset (current); });
        m.addItem ("Recall Last Sound", processor.canRecall(), false, [this]
        {
            processor.recallLastSound();
            menu.say ("Recalled");
        });
        m.addItem ("Init. Parameters", true, false, [this]
        {
            processor.initParameters();
            menu.say ("Init. Parameters");
        });

        // ---- what a preset holds beyond the panel's knobs
        m.addSeparator();
        m.addSectionHeader ("SOUND");
        m.addSubMenu ("Glide", choiceMenu (kGlideOn));
        m.addSubMenu ("Release", choiceMenu (kReleaseOn));
        m.addSubMenu ("Pitch Bend Amount", choiceMenu (kPitchBendAmount));
        m.addSubMenu ("Keyboard Mode", choiceMenu (kKeyboardMode));
        m.addSubMenu ("Trigger Mode", choiceMenu (kTriggerMode));
        m.addSubMenu ("Filter A Poles", choiceMenu (kFilterAPoles));
        m.addSubMenu ("Filter B Poles", choiceMenu (kFilterBPoles));
        m.addSubMenu ("Filter Envelope Gate Source", choiceMenu (kFilterEnvGateSource));
        m.addSubMenu ("Volume Envelope Gate Source", choiceMenu (kAmpEnvGateSource));
        m.addSubMenu ("LFO Clock Divider", choiceMenu (kLfoClockDivider));

        juce::PopupMenu busses;
        busses.addSubMenu ("Mod Wheel: NOISE/PGM Source", choiceMenu (kPgmMwSource));
        busses.addSubMenu ("Mod Wheel: LFO/PGM Destination", choiceMenu (kPgmMwDestination));
        busses.addSubMenu ("Pedal: NOISE/PGM Source", choiceMenu (kPgmPedalSource));
        busses.addSubMenu ("Pedal: LFO/PGM Destination", choiceMenu (kPgmPedalDestination));
        for (int shaper = 0; shaper < 2; ++shaper)
        {
            const int first = shaper == 0 ? kShaping1Source : kShaping2Source;
            juce::PopupMenu shaping;
            shaping.addSubMenu ("Source", choiceMenu (first));
            shaping.addSubMenu ("Fixed Value: High", choiceMenu (first + 1));
            shaping.addSubMenu ("Fixed Value: Low", choiceMenu (first + 2));
            busses.addSubMenu ("ON/PGM Shaping " + juce::String (shaper + 1), shaping);
        }
        m.addSubMenu ("Modulation Busses: Programmable", busses);

        juce::PopupMenu maps;
        for (int map = 0; map < 4; ++map)
        {
            const int first = kPotMap1Source + map * 4;
            juce::PopupMenu one;
            one.addSubMenu ("Source", choiceMenu (first));
            one.addSubMenu ("Destination", choiceMenu (first + 1));
            one.addSubMenu ("Direction", choiceMenu (first + 2));
            one.addSubMenu ("Amount", choiceMenu (first + 3));
            maps.addSubMenu ("Map " + juce::String (map + 1) + ":  " + valueText (first, processor.params().get (first)) + "  >  "
                             + valueText (first + 1, processor.params().get (first + 1)) + "  ("
                             + valueText (first + 3, processor.params().get (first + 3)) + ")", one);
        }
        m.addSubMenu ("Pot Mapping", maps);

        // ---- global things
        m.addSeparator();
        m.addSectionHeader ("INSTRUMENT");
        m.addSubMenu ("Key Transpose", choiceMenu (kKeyTranspose));
        m.addItem ("Load Bank...", true, false, [this] { menu.run (Menu::Action::LoadBank); });
        m.addItem ("Save Bank...", true, false, [this] { menu.run (Menu::Action::SaveBank); });
        m.addItem ("Load Preset File...", true, false, [this] { menu.run (Menu::Action::LoadPreset); });
        m.addItem ("Save Preset File...", true, false, [this] { menu.run (Menu::Action::SavePresetFile); });
        juce::PopupMenu factory;
        factory.addItem ("Put the factory presets back in their places", true, false, [this, current]
        {
            processor.bank().restoreFactory();
            processor.loadPreset (current);
            menu.say ("Factory presets");
        });
        m.addSubMenu ("Factory Presets", factory);

        // ---- the window
        m.addSeparator();
        m.addSectionHeader ("WINDOW");
        juce::PopupMenu skins;
        juce::StringArray names = Skin::available();
        names.insert (0, juce::String());
        for (const auto& name : names)
            skins.addItem (name.isEmpty() ? juce::String ("Built-in") : name, true, name == menu.savedSkin(), [this, name]
            {
                menu.rememberSkin (name);
                chooseSkin (name);
            });
        m.addSubMenu ("Skin", skins);
        m.addItem ("Export Skin Template", true, false, [this] { menu.run (Menu::Action::ExportSkin); });

        juce::PopupMenu quick;
        quick.addItem ("On: -1/+1 load the preset at once", true, menu.quickMode(), [this] { menu.setQuickMode (true); });
        quick.addItem ("Off: -1/+1 choose, ENTER loads", true, ! menu.quickMode(), [this] { menu.setQuickMode (false); });
        m.addSubMenu ("Quick Mode", quick);
        juce::PopupMenu shows;
        static const char* const showNames[] = { "Yes: a turned knob stays on the display", "3 sec.: then the preset's name again", "No" };
        for (int choice = 0; choice < 3; ++choice)
            shows.addItem (showNames[choice], true, menu.parameterDisplay() == choice, [this, choice] { menu.setParameterDisplay (choice); });
        m.addSubMenu ("Parameter Display", shows);

        m.addSeparator();
        m.addItem ("Wanderer " WANDERER_VERSION "  -  free software, GNU GPL v3", false, false, [] {});
        return m;
    }

    void WandererEditor::showContextMenu()
    {
        juce::Component::SafePointer<WandererEditor> safe (this);
        contextMenu().showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&display).withParentComponent (this),
                                     [safe] (int)
                                     {
                                         if (safe != nullptr)
                                             safe->display.show (safe->menu.text());
                                     });
    }

    void WandererEditor::startRename()
    {
        menu.showPreset();
        nameEditor.setText (processor.presetName(), false);
        nameEditor.setVisible (true);
        nameEditor.grabKeyboardFocus();
        nameEditor.selectAll();
    }
}
