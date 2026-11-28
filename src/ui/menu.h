// Wanderer: what the display shows and what the seven buttons under it do, as on the instrument:
//   PANEL   the preset's number and name; -1/+1 step through the memory; PANEL again opens the PANEL menu
//   EDIT    the list of what a preset holds beyond the panel's knobs; -1/+1 move, ENTER opens an item
//   MASTER  the list of global things: transpose, banks and presets as files, the notices
// Inside an item -1/+1 change the value, CURSOR goes to its next field, ENTER leaves (or confirms).
#pragma once

#include "controls.h"
#include "plugin/plugin_processor.h"

#include <juce_data_structures/juce_data_structures.h>

namespace wanderer::ui
{
    class Menu
    {
    public:
        // The window opens file dialogs for the menu
        class Files
        {
        public:
            virtual ~Files() = default;
            virtual void chooseFile (bool toSave, const juce::String& title, const juce::String& extension,
                                     std::function<void (const juce::File&)> chosen) = 0;

            // The look: "" is the built-in one, else a folder of Documents\Wanderer\Skins (skin.h)
            virtual juce::StringArray skinNames() = 0;
            virtual void chooseSkin (const juce::String& name) = 0;
            virtual bool exportSkinTemplate (juce::String& writtenTo) = 0;
        };

        Menu (WandererProcessor& processor, Files& files);
        ~Menu();

        void press (int button);
        void showPreset();                      // back to the preset's number and name, from wherever the menu is
        void controlTouched (int param);        // a knob or switch was moved by hand: the Parameter Display
        void tick();                            // fifteen times a second

        DisplayText text() const;
        int mode() const { return (int) currentMode; }      // 0 PANEL, 1 EDIT, 2 MASTER: which lamp is lit

        // The skin chosen the last time ("" for the built-in look)
        juce::String savedSkin() const;
        void rememberSkin (const juce::String& name);

        // ---- for the menu a right click on the display opens (context_menu.cpp): the same things, by name
        bool quickMode() const;
        void setQuickMode (bool on);
        int parameterDisplay() const;           // 0 yes, 1 three seconds, 2 no
        void setParameterDisplay (int choice);
        void say (const juce::String& line);    // a line on the display for two seconds
        enum class Action { LoadBank, SaveBank, LoadPreset, SavePresetFile, ExportSkin };
        // As if the action's MASTER item were entered. Save Bank writes `bank`, or the bank in use when none is given.
        void run (Action action, int bank = -1);

    private:
        enum class Mode { Panel, Edit, Master };
        enum class Level { Top, List, Item, Confirm };
        enum Type
        {
            kChoice, kShaping, kPotMap, kCompare, kRecall, kInit, kName, kSave,
            kQuickMode, kParameterDisplay, kLoadBank, kSaveBank, kLoadPreset, kSavePresetFile, kFactory,
            kSkin, kExportSkin, kCopyright, kVersion
        };
        struct Item
        {
            const char* title;
            Type type;
            int param;
        };

        const std::vector<Item>& items() const;
        const Item& item() const { return items()[(size_t) index]; }
        void enterItem();
        void leaveItem();
        void confirmed();
        void step (int by);
        void stepParam (int param, int by);
        int fieldCount() const;
        int fieldParam() const;
        DisplayText listText() const;
        DisplayText itemText() const;
        DisplayText presetText() const;

        WandererProcessor& processor;
        Files& files;
        std::unique_ptr<juce::PropertiesFile> settings;

        Mode currentMode = Mode::Panel;
        Level level = Level::Top;
        int index = 0;                          // the item in the list
        int field = 0;                          // the field inside an item
        int map = 0;                            // Pot Mapping: which of the four
        bool yes = false;                       // Confirm: the answer under the cursor
        int place = 0;                          // Compare / Save: a memory place; Name: the character
        int page = 0;                           // the notices
        int pending = -1;                       // PANEL without Quick Mode: the place waiting for ENTER
        int fileBank = -1;                      // Save Bank: the bank asked for (-1: the one in use)

        Preset comparePanel;                    // Compare: the panel's own sound, to go back to
        bool hearingPreset = false;

        int touchedParam = -1;                  // Parameter Display
        float touchedStored = 0.0f;
        int touchedTicks = 0;
        juce::String message;
        int messageTicks = 0;
    };
}
