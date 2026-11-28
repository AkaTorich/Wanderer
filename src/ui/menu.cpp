#include "menu.h"

#ifndef WANDERER_VERSION
 #define WANDERER_VERSION "0.1.0"
#endif

namespace wanderer::ui
{
    namespace
    {
        constexpr int kColumns = 20;
        constexpr int kMessageTicks = 30;       // two seconds
        constexpr int kShowTicks = 45;          // three seconds

        juce::String centre (const juce::String& text)
        {
            const juce::String cut = text.substring (0, kColumns);
            return juce::String::repeatedString (" ", (kColumns - cut.length()) / 2) + cut;
        }

        juce::String number3 (int number)
        {
            return juce::String (number).paddedLeft ('0', 3);
        }

        int wrap (int value, int size)
        {
            return ((value % size) + size) % size;
        }

        // A memory place as the display names it: its number in its bank, then the bank
        juce::String numberOf (WandererProcessor& processor, int index)
        {
            return number3 (processor.bank().where (index).place + 1);
        }

        juce::String bankOf (WandererProcessor& processor, int index)
        {
            return processor.bank().bankName (processor.bank().where (index).bank);
        }

        juce::String padded (const juce::String& name)
        {
            return name.substring (0, kNameLength).paddedRight (' ', kNameLength);
        }

        juce::String yesNo (bool yes)
        {
            return centre (yes ? "[Yes]    No " : " Yes    [No]");
        }

        const char* const kNotice[][4] = {
            { "Wanderer " WANDERER_VERSION, "(C) 2026 AkaTorich", "Free software under", "the GNU GPL v3." },
            { "Built on the engine", "of the Vital", "synthesizer,", "(C) Matt Tytel." },
            { "It comes with", "ABSOLUTELY NO", "WARRANTY. Source and", "licence: see README." }
        };
        constexpr int kNoticePages = 3;
    }

    Menu::Menu (WandererProcessor& p, Files& f) : processor (p), files (f)
    {
        juce::PropertiesFile::Options options;
        options.applicationName = "Wanderer";
        options.folderName = "Wanderer";
        options.filenameSuffix = ".settings";
        options.osxLibrarySubFolder = "Application Support";
        settings = std::make_unique<juce::PropertiesFile> (options);
    }

    Menu::~Menu()
    {
        if (level == Level::Item || level == Level::Confirm)
            leaveItem();
    }

    juce::String Menu::savedSkin() const    { return settings->getValue ("skin"); }
    void Menu::rememberSkin (const juce::String& name)  { settings->setValue ("skin", name); }
    void Menu::setQuickMode (bool on)                   { settings->setValue ("quickMode", on); }
    void Menu::setParameterDisplay (int choice)         { settings->setValue ("parameterDisplay", juce::jlimit (0, 2, choice)); }

    void Menu::run (Action action, int bank)
    {
        fileBank = bank;
        const Type wanted = action == Action::LoadBank ? kLoadBank
                          : action == Action::SaveBank ? kSaveBank
                          : action == Action::LoadPreset ? kLoadPreset
                          : action == Action::SavePresetFile ? kSavePresetFile : kExportSkin;
        if (level == Level::Item || level == Level::Confirm)
            leaveItem();
        currentMode = Mode::Master;
        level = Level::List;
        const auto& list = items();
        for (int i = 0; i < (int) list.size(); ++i)
            if (list[(size_t) i].type == wanted)
            {
                index = i;
                enterItem();
            }
        showPreset();
    }
    bool Menu::quickMode() const            { return settings->getBoolValue ("quickMode", true); }
    int Menu::parameterDisplay() const      { return juce::jlimit (0, 2, settings->getIntValue ("parameterDisplay", 1)); }

    const std::vector<Menu::Item>& Menu::items() const
    {
        static const std::vector<Item> panel = {
            { "Quick Mode", kQuickMode, -1 },               { "Parameter Display", kParameterDisplay, -1 },
            { "Glide Function", kChoice, kGlideOn },        { "Release Function", kChoice, kReleaseOn },
        };
        static const std::vector<Item> edit = {
            { "Compare to Preset", kCompare, -1 },          { "Recall last Sound", kRecall, -1 },
            { "Pitch Bend Amt.", kChoice, kPitchBendAmount }, { "PGM M-Whl. Source", kChoice, kPgmMwSource },
            { "PGM M-Whl. Dest.", kChoice, kPgmMwDestination }, { "PGM Pedal Source", kChoice, kPgmPedalSource },
            { "PGM Pedal Dest.", kChoice, kPgmPedalDestination }, { "PGM Shaping 1 SRC", kShaping, kShaping1Source },
            { "PGM Shaping 2 SRC", kShaping, kShaping2Source }, { "Keyboard Modes", kChoice, kKeyboardMode },
            { "Trigger Modes", kChoice, kTriggerMode },     { "Fil. A Pole Sel.", kChoice, kFilterAPoles },
            { "Fil. B Pole Sel.", kChoice, kFilterBPoles }, { "Fil. ENV Gate SRC", kChoice, kFilterEnvGateSource },
            { "Amp. ENV Gate SRC", kChoice, kAmpEnvGateSource }, { "Pot Mapping S/D", kPotMap, kPotMap1Source },
            { "LFO Clock Divider", kChoice, kLfoClockDivider }, { "Init. Parameters", kInit, -1 },
            { "Preset Name", kName, -1 },                   { "Save Preset", kSave, -1 },
        };
        static const std::vector<Item> master = {
            { "Key Transpose", kChoice, kKeyTranspose },    { "Load Bank", kLoadBank, -1 },
            { "Save Bank", kSaveBank, -1 },                 { "Load Preset", kLoadPreset, -1 },
            { "Save Preset File", kSavePresetFile, -1 },    { "Factory Presets", kFactory, -1 },
            { "Skin", kSkin, -1 },                          { "Export Skin", kExportSkin, -1 },
            { "Copyright Info", kCopyright, -1 },           { "Software Version", kVersion, -1 },
        };
        return currentMode == Mode::Panel ? panel : (currentMode == Mode::Edit ? edit : master);
    }

    void Menu::say (const juce::String& line)
    {
        message = line;
        messageTicks = kMessageTicks;
    }

    void Menu::enterItem()
    {
        field = 0;
        yes = false;
        page = 0;
        level = Level::Item;

        switch (item().type)
        {
            case kCompare:
                comparePanel = processor.panelSound();
                hearingPreset = false;
                place = processor.presetNumber();
                break;
            case kSave:
                place = processor.presetNumber();
                break;
            case kName:
                place = 0;
                break;
            case kRecall:
                if (! processor.canRecall())
                {
                    say ("Nothing to recall");
                    level = Level::List;
                    break;
                }
                level = Level::Confirm;
                break;
            case kInit:
            case kFactory:
                level = Level::Confirm;
                break;
            case kLoadBank:
                level = Level::List;
                files.chooseFile (false, "Load a bank", kBankExtension, [this] (const juce::File& file)
                {
                    // the file becomes one more bank; nothing that is there is replaced
                    say (processor.bank().importBank (file) >= 0 ? "Bank added" : "Not a Wanderer bank");
                });
                break;
            case kSaveBank:
            {
                // the bank asked for (the PRESETS tab names the one it shows), else the one in use
                level = Level::List;
                const int bank = fileBank >= 0 ? fileBank : processor.bank().where (processor.presetNumber()).bank;
                files.chooseFile (true, "Save the bank " + processor.bank().bankName (bank), kBankExtension,
                                  [this, bank] (const juce::File& file)
                {
                    say (processor.bank().exportBank (bank, file.withFileExtension (kBankExtension)) ? "Bank saved"
                                                                                                    : "Cannot write there");
                });
                break;
            }
            case kLoadPreset:
                level = Level::List;
                files.chooseFile (false, "Load a preset", kPresetExtension, [this] (const juce::File& file)
                {
                    Preset preset;
                    if (loadPresetFile (file, preset))
                    {
                        processor.applySound (preset);
                        say ("Preset loaded");
                    }
                    else
                        say ("Not a Wanderer preset");
                });
                break;
            case kExportSkin:
            {
                // the built-in look written out as a folder of pictures to redraw
                level = Level::List;
                juce::String where;
                say (files.exportSkinTemplate (where) ? "Skins\\" + where : juce::String ("Cannot write there"));
                break;
            }
            case kSavePresetFile:
                level = Level::List;
                files.chooseFile (true, "Save the preset", kPresetExtension, [this] (const juce::File& file)
                {
                    say (savePresetFile (file.withFileExtension (kPresetExtension), processor.panelSound())
                             ? "Preset saved" : "Cannot write there");
                });
                break;
            default:
                break;
        }
    }

    void Menu::leaveItem()
    {
        if (item().type == kCompare && hearingPreset)
        {
            processor.applySound (comparePanel);
            hearingPreset = false;
        }
        level = Level::List;
    }

    void Menu::confirmed()
    {
        switch (item().type)
        {
            case kRecall:
                processor.recallLastSound();
                say ("Recalled");
                break;
            case kInit:
                processor.initParameters();
                say ("Init. Parameters");
                break;
            case kFactory:
                processor.bank().restoreFactory();
                processor.loadPreset (processor.presetNumber());
                say ("Factory presets");
                break;
            case kSave:
                processor.savePreset (place);
                say ("Saved to # " + numberOf (processor, place));
                break;
            default:
                break;
        }
    }

    void Menu::stepParam (int param, int by)
    {
        const float value = std::round (processor.params().get (param)) + (float) by;
        setParam (processor.state(), param, juce::jlimit (details (param).min, details (param).max, value));
    }

    int Menu::fieldCount() const
    {
        switch (item().type)
        {
            case kShaping:  return 3;
            case kPotMap:   return 5;
            default:        return 1;
        }
    }

    // The parameter under the cursor of an item with several fields (-1: the Pot Mapping's own number)
    int Menu::fieldParam() const
    {
        if (item().type == kShaping)
            return item().param + field;
        if (item().type == kPotMap)
            return field == 0 ? -1 : kPotMap1Source + map * 4 + field - 1;
        return item().param;
    }

    void Menu::step (int by)
    {
        switch (item().type)
        {
            case kChoice:
            case kShaping:
                stepParam (fieldParam(), by);
                break;
            case kPotMap:
                if (field == 0)
                    map = wrap (map + by, 4);
                else
                    stepParam (fieldParam(), by);
                break;
            case kCompare:
                place = wrap (place + by, processor.bank().size());
                if (hearingPreset)
                    processor.applySound (processor.bank().get (place));
                break;
            case kSave:
                place = wrap (place + by, processor.bank().size());
                break;
            case kName:
            {
                juce::String name = padded (processor.presetName());
                const int letter = 32 + wrap ((int) name[place] - 32 + by, 95);
                name = name.replaceSection (place, 1, juce::String::charToString ((juce::juce_wchar) letter));
                processor.setPresetName (name.trimEnd());
                break;
            }
            case kSkin:
            {
                // "Built-in", then the folders of Documents\Wanderer\Skins; the look changes at once
                juce::StringArray names = files.skinNames();
                names.insert (0, juce::String());
                const int next = wrap (juce::jmax (0, names.indexOf (savedSkin())) + by, names.size());
                settings->setValue ("skin", names[next]);
                files.chooseSkin (names[next]);
                break;
            }
            case kQuickMode:
                settings->setValue ("quickMode", ! quickMode());
                break;
            case kParameterDisplay:
                settings->setValue ("parameterDisplay", wrap (parameterDisplay() + by, 3));
                break;
            case kCopyright:
                page = juce::jlimit (0, kNoticePages - 1, page + by);
                break;
            default:
                break;
        }
    }

    void Menu::press (int button)
    {
        touchedParam = -1;
        messageTicks = 0;

        if (button == kButtonPanel || button == kButtonEdit || button == kButtonMaster)
        {
            if (level == Level::Item || level == Level::Confirm)
                leaveItem();
            const Mode wanted = button == kButtonPanel ? Mode::Panel : (button == kButtonEdit ? Mode::Edit : Mode::Master);
            if (wanted == Mode::Panel)
            {
                // PANEL from elsewhere goes to the preset; PANEL again opens and closes its menu
                level = (currentMode == Mode::Panel && level == Level::Top) ? Level::List : Level::Top;
            }
            else
                level = Level::List;
            currentMode = wanted;
            index = 0;
            pending = -1;
            return;
        }

        const int by = button == kButtonPlus ? 1 : (button == kButtonMinus ? -1 : 0);

        switch (level)
        {
            case Level::Top:
                if (by != 0)
                {
                    // -1/+1 walk the row of all banks, from the last place of one into the first of the next
                    const int places = processor.bank().size();
                    if (quickMode())
                        processor.loadPreset (wrap (processor.presetNumber() + by, places));
                    else
                        pending = wrap ((pending >= 0 ? pending : processor.presetNumber()) + by, places);
                }
                else if (button == kButtonEnter)
                {
                    // ENTER loads the place that waits, or brings the stored sound back over the edits
                    processor.loadPreset (pending >= 0 ? pending : processor.presetNumber());
                    pending = -1;
                }
                break;

            case Level::List:
                if (by != 0)
                    index = wrap (index + by, (int) items().size());
                else if (button == kButtonEnter)
                    enterItem();
                break;

            case Level::Item:
                if (by != 0)
                    step (by);
                else if (button == kButtonCursor)
                {
                    if (item().type == kCompare)
                    {
                        hearingPreset = ! hearingPreset;
                        processor.applySound (hearingPreset ? processor.bank().get (place) : comparePanel);
                    }
                    else if (item().type == kName)
                        place = wrap (place + 1, kNameLength);
                    else
                        field = wrap (field + 1, fieldCount());
                }
                else if (button == kButtonEnter)
                {
                    if (item().type == kSave)
                    {
                        yes = false;
                        level = Level::Confirm;
                    }
                    else
                        leaveItem();
                }
                break;

            case Level::Confirm:
                if (by != 0 || button == kButtonCursor)
                    yes = ! yes;
                else if (button == kButtonEnter)
                {
                    if (yes)
                        confirmed();
                    level = Level::List;
                }
                break;
        }
    }

    void Menu::showPreset()
    {
        if (level == Level::Item || level == Level::Confirm)
            leaveItem();
        currentMode = Mode::Panel;
        level = Level::Top;
        index = 0;
        pending = -1;
        touchedParam = -1;
    }

    void Menu::controlTouched (int param)
    {
        if (parameterDisplay() == 2 || currentMode != Mode::Panel || level != Level::Top)
            return;
        if (param != touchedParam)
        {
            touchedParam = param;
            touchedStored = processor.bank().get (processor.presetNumber()).values[(size_t) param];
        }
        touchedTicks = kShowTicks;
    }

    void Menu::tick()
    {
        if (messageTicks > 0)
            --messageTicks;
        if (touchedParam >= 0 && parameterDisplay() == 1 && --touchedTicks <= 0)
            touchedParam = -1;
    }

    DisplayText Menu::listText() const
    {
        DisplayText text;
        const auto& list = items();
        const int first = (index / 4) * 4;
        for (int row = 0; row < 4; ++row)
        {
            const int i = first + row;
            text.lines.add (i < (int) list.size()
                                ? juce::String (first / 4 + 1) + "." + juce::String (row + 1) + " " + list[(size_t) i].title
                                : juce::String());
        }
        text.highlight = index % 4;
        return text;
    }

    DisplayText Menu::presetText() const
    {
        DisplayText text;
        if (touchedParam >= 0)
        {
            text.lines.add (juce::String (details (touchedParam).display_name).substring (0, kColumns));
            text.lines.add ("Stored: " + valueText (touchedParam, touchedStored));
            text.lines.add ("New:    " + valueText (touchedParam, processor.params().get (touchedParam)));
            text.lines.add ({});
            return text;
        }

        const bool waits = pending >= 0;
        const int number = waits ? pending : processor.presetNumber();
        const juce::String name = waits ? processor.bank().get (pending).name : processor.presetName();
        // the number is the place in its bank; the bank is named under it
        text.lines.add ("PRESET " + numberOf (processor, number)
                        + (waits ? "   ENTER?" : (processor.panelEdited() ? "   edited" : "")));
        text.lines.add (centre (bankOf (processor, number)));
        if (name.length() <= kColumns)
        {
            text.lines.add (centre (name));
            text.lines.add ({});
        }
        else
        {
            text.lines.add (centre (name.substring (0, 12).trim()));
            text.lines.add (centre (name.substring (12).trim()));
        }
        return text;
    }

    DisplayText Menu::itemText() const
    {
        DisplayText text;
        const Item& it = item();

        if (level == Level::Confirm)
        {
            switch (it.type)
            {
                case kRecall:   text.lines = { "RECALL THE LAST", "EDITED SOUND?", "", yesNo (yes) }; break;
                case kInit:     text.lines = { "LOAD THE DEFAULT", "INIT. PARAMETERS?", "", yesNo (yes) }; break;
                case kFactory:  text.lines = { "PUT THE FACTORY", "PRESETS BACK?", "", yesNo (yes) }; break;
                default:        text.lines = { "SAVE TO # " + numberOf (processor, place) + "?",
                                               bankOf (processor, place).substring (0, kColumns), "", yesNo (yes) }; break;
            }
            return text;
        }

        switch (it.type)
        {
            case kChoice:
                text.lines = { it.title, "", centre (valueText (it.param, processor.params().get (it.param))), "" };
                text.highlight = 2;
                break;

            case kShaping:
            case kPotMap:
            {
                static const char* const shapingFields[] = { "Source", "Fixed value: High", "Fixed value: Low" };
                static const char* const mapFields[] = { "Map", "Source", "Destination", "Direction", "Amount" };
                const int param = fieldParam();
                const bool shaping = it.type == kShaping;
                text.lines.add (shaping ? juce::String (it.param == kShaping1Source ? "PGM SHAPING 1" : "PGM SHAPING 2")
                                        : "POT MAPPING " + juce::String (map + 1));
                text.lines.add (shaping ? shapingFields[field] : mapFields[field]);
                text.lines.add (centre (param < 0 ? juce::String (map + 1)
                                                  : valueText (param, processor.params().get (param))));
                text.lines.add ("CURSOR: next field");
                text.highlight = 2;
                break;
            }

            case kCompare:
                text.lines = { "COMPARE TO PRESET", centre (hearingPreset ? " Panel   [Preset]" : "[Panel]   Preset "),
                               ("# " + numberOf (processor, place) + " " + bankOf (processor, place)).substring (0, kColumns),
                               processor.bank().get (place).name.substring (0, kColumns) };
                break;

            case kName:
            {
                const juce::String name = padded (processor.presetName());
                text.lines = { "PRESET NAME", "    " + name.substring (0, 12), "    " + name.substring (12, 24),
                               "CURSOR: next letter" };
                text.highlight = 1 + place / 12;
                text.cursor = 4 + place % 12;
                break;
            }

            case kSave:
                text.lines = { "SAVE PRESET", ("# " + numberOf (processor, place) + " " + bankOf (processor, place)).substring (0, kColumns),
                               processor.bank().get (place).name.substring (0, kColumns), "ENTER saves" };
                text.highlight = 1;
                break;

            case kSkin:
                text.lines = { "SKIN", "", centre (savedSkin().isEmpty() ? juce::String ("Built-in") : savedSkin()), "-1 / +1 change it" };
                text.highlight = 2;
                break;

            case kQuickMode:
                text.lines = { "QUICK MODE", "", centre (quickMode() ? "On" : "Off"), "" };
                text.highlight = 2;
                break;

            case kParameterDisplay:
            {
                static const char* const names[] = { "Yes", "3 sec.", "No" };
                text.lines = { "PARAMETER DISPLAY", "", centre (names[parameterDisplay()]), "" };
                text.highlight = 2;
                break;
            }

            case kCopyright:
                for (int row = 0; row < 4; ++row)
                    text.lines.add (kNotice[page][row]);
                break;

            case kVersion:
                text.lines = { "WANDERER", "Software version", centre (WANDERER_VERSION), "" };
                break;

            default:
                text.lines = { it.title, "", "", "" };
                break;
        }
        return text;
    }

    DisplayText Menu::text() const
    {
        if (messageTicks > 0)
        {
            DisplayText text;
            text.lines = { "", centre (message), "", "" };
            return text;
        }
        if (level == Level::Top)
            return presetText();
        if (level == Level::List)
            return listText();
        return itemText();
    }
}
