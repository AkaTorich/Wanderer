#include "preset_page.h"

#include "tab_look.h"

namespace wanderer::ui
{
    namespace
    {
        constexpr int kColumns = 4, kRows = PresetPage::kPageSize / kColumns;
        constexpr int kBankRows = 12;                   // banks seen at once; the wheel brings the others
        constexpr float kBankShare = 0.17f;             // of the width: the column of banks
        constexpr float kPagerShare = 0.04f;            // of the height: the row of pages under the places
        constexpr float kActionShare = 0.075f;          // of the height: the row of buttons at the bottom
        const char* const kActionNames[] = { "NEW BANK", "LOAD BANK", "SAVE BANK", "LOAD PRESET FILE", "SAVE PRESET FILE",
                                             "STORE AS NEW", "INIT PRESET", "FACTORY PRESETS" };

        juce::String number (int place) { return juce::String (place + 1).paddedLeft ('0', 3); }
    }

    PresetPage::PresetPage (WandererProcessor& p, Panel& owner, Menu& theMenu)
        : processor (p), panel (owner), menu (theMenu)
    {
        setOpaque (true);

        nameEditor.setColour (juce::TextEditor::backgroundColourId, tab::kCell);
        nameEditor.setColour (juce::TextEditor::textColourId, tab::kText);
        nameEditor.setColour (juce::TextEditor::highlightColourId, tab::kActive);
        nameEditor.setColour (juce::TextEditor::highlightedTextColourId, tab::kText);
        nameEditor.setColour (juce::TextEditor::outlineColourId, tab::kActive);
        nameEditor.setColour (juce::TextEditor::focusedOutlineColourId, tab::kActive);
        nameEditor.setJustification (juce::Justification::centred);
        nameEditor.setInputRestrictions (40);
        nameEditor.onReturnKey = [this] { endRename (true); };
        nameEditor.onEscapeKey = [this] { endRename (false); };
        nameEditor.onFocusLost = [this] { endRename (true); };
        addChildComponent (nameEditor);

        showPlaceInUse();
    }

    int PresetPage::pageCount() const
    {
        return juce::jmax (1, (processor.bank().bankSize (bank) + kPageSize - 1) / kPageSize);
    }

    void PresetPage::showBank (int index)
    {
        endRename (true);
        bank = juce::jlimit (0, processor.bank().numBanks() - 1, index);
        page = 0;
        // the list is moved so that the bank is seen
        if (bank < firstBankRow)
            firstBankRow = bank;
        if (bank >= firstBankRow + kBankRows)
            firstBankRow = bank - kBankRows + 1;
        repaint();
    }

    void PresetPage::showPage (int index)
    {
        page = juce::jlimit (0, pageCount() - 1, index);
        repaint();
    }

    void PresetPage::showPlaceInUse()
    {
        const auto place = processor.bank().where (processor.presetNumber());
        showBank (place.bank);
        showPage (place.place / kPageSize);
    }

    juce::Rectangle<float> PresetPage::contentArea() const
    {
        const float padding = std::max (6.0f, (float) getHeight() * 0.016f);
        return getLocalBounds().toFloat().reduced (padding * 2.0f, padding);
    }

    juce::Rectangle<float> PresetPage::bankBounds (int row) const
    {
        const auto content = contentArea();
        const float height = content.getHeight() * (1.0f - kActionShare) / (float) kBankRows;
        return juce::Rectangle<float> (content.getX(), content.getY() + height * (float) row,
                                       content.getWidth() * kBankShare, height).reduced (3.0f, 2.0f);
    }

    juce::Rectangle<float> PresetPage::placeBounds (int placeOnPage) const
    {
        const auto content = contentArea();
        const float left = content.getX() + content.getWidth() * kBankShare;
        const float width = (content.getRight() - left) / (float) kColumns;
        const float height = content.getHeight() * (1.0f - kActionShare - kPagerShare) / (float) kRows;
        const int column = placeOnPage / kRows, row = placeOnPage % kRows;
        return juce::Rectangle<float> (left + width * (float) column, content.getY() + height * (float) row, width, height)
                   .reduced (3.0f, 1.5f);
    }

    juce::Rectangle<float> PresetPage::pageBounds (int index, int pages) const
    {
        const auto content = contentArea();
        const float left = content.getX() + content.getWidth() * kBankShare;
        const float top = content.getY() + content.getHeight() * (1.0f - kActionShare - kPagerShare);
        const float width = (content.getRight() - left) / (float) juce::jmax (1, pages);
        return juce::Rectangle<float> (left + width * (float) index, top, width, content.getHeight() * kPagerShare)
                   .reduced (3.0f, 2.0f);
    }

    juce::Rectangle<float> PresetPage::actionBounds (int action) const
    {
        const auto content = contentArea();
        const float top = content.getBottom() - content.getHeight() * kActionShare;
        const float width = content.getWidth() / (float) kNumActions;
        return juce::Rectangle<float> (content.getX() + width * (float) action, top, width, content.getBottom() - top)
                   .reduced (3.0f, 4.0f);
    }

    void PresetPage::resized()
    {
        if (renaming >= 0)
            nameEditor.setBounds (bankBounds (renaming - firstBankRow).toNearestInt());
    }

    void PresetPage::refresh()
    {
        if (onLoaded)
            onLoaded();
        repaint();
    }

    void PresetPage::load (int index)
    {
        processor.loadPreset (index);
        refresh();
    }

    void PresetPage::storeAsNew()
    {
        const int index = processor.saveNewPreset (bank);
        const auto place = processor.bank().where (index);
        showPage (place.place / kPageSize);
        menu.say ("Saved to # " + number (place.place));
        refresh();
    }

    // A right click on a place: the panel's sound can be stored there (it replaces what the place holds), and a
    // place that is not a factory one can be taken out of its bank
    void PresetPage::offerPlace (int index, juce::Rectangle<float> cell)
    {
        auto& memory = processor.bank();
        const juce::String label = number (memory.where (index).place) + "  " + memory.get (index).name;

        juce::PopupMenu offer;
        offer.addItem (1, "Load " + label);
        offer.addSeparator();
        offer.addItem (2, "Store the panel's sound here (replaces " + memory.get (index).name + ")");
        juce::PopupMenu sure;
        sure.addItem (3, "Take " + label + " out of the bank");
        offer.addSubMenu ("Delete", sure, memory.canRemove (index));

        juce::Component::SafePointer<PresetPage> safe (this);
        offer.showMenuAsync (juce::PopupMenu::Options().withTargetScreenArea (localAreaToGlobal (cell.toNearestInt()))
                                                       .withParentComponent (getParentComponent()),
                             [safe, index] (int chosen)
                             {
                                 if (safe == nullptr)
                                     return;
                                 auto& bankMemory = safe->processor.bank();
                                 if (chosen == 1)
                                     safe->load (index);
                                 else if (chosen == 2)
                                 {
                                     safe->processor.savePreset (index);
                                     safe->menu.say ("Saved to # " + number (bankMemory.where (index).place));
                                     safe->refresh();
                                 }
                                 else if (chosen == 3 && bankMemory.remove (index))
                                 {
                                     safe->menu.say ("Deleted");
                                     safe->showPage (safe->page);
                                     safe->refresh();
                                 }
                             });
    }

    // A right click on a bank of the player's own
    void PresetPage::offerBank (int bankNumber, juce::Rectangle<float> row)
    {
        auto& memory = processor.bank();
        juce::PopupMenu offer;
        offer.addItem (1, "Rename " + memory.bankName (bankNumber));
        juce::PopupMenu sure;
        sure.addItem (2, "Move " + memory.bankName (bankNumber) + " (" + juce::String (memory.bankSize (bankNumber))
                         + " presets) to the Recycle Bin");
        offer.addSubMenu ("Delete", sure);

        juce::Component::SafePointer<PresetPage> safe (this);
        offer.showMenuAsync (juce::PopupMenu::Options().withTargetScreenArea (localAreaToGlobal (row.toNearestInt()))
                                                       .withParentComponent (getParentComponent()),
                             [safe, bankNumber] (int chosen)
                             {
                                 if (safe == nullptr)
                                     return;
                                 if (chosen == 1)
                                 {
                                     safe->showBank (bankNumber);
                                     safe->startRename (bankNumber);
                                 }
                                 else if (chosen == 2)
                                 {
                                     if (safe->processor.bank().removeBank (bankNumber))
                                     {
                                         safe->menu.say ("Bank deleted");
                                         safe->showPlaceInUse();
                                         safe->refresh();
                                     }
                                     else
                                         safe->menu.say ("Cannot delete it");
                                 }
                             });
    }

    void PresetPage::startRename (int bankNumber)
    {
        if (processor.bank().isFactory (bankNumber))
            return;
        renaming = bankNumber;
        nameEditor.applyFontToAllText (panel.art().panelFont (std::max (10.0f, contentArea().getHeight() * 0.026f)));
        nameEditor.setBounds (bankBounds (bankNumber - firstBankRow).toNearestInt());
        nameEditor.setText (processor.bank().bankName (bankNumber), false);
        nameEditor.setVisible (true);
        nameEditor.grabKeyboardFocus();
        nameEditor.selectAll();
    }

    void PresetPage::endRename (bool keep)
    {
        if (renaming < 0)
            return;
        const int bankNumber = renaming;
        renaming = -1;                          // first: hiding the editor takes its focus, which calls this again
        const juce::String typed = nameEditor.getText().trim();
        nameEditor.setVisible (false);
        if (keep && typed.isNotEmpty() && typed != processor.bank().bankName (bankNumber))
            processor.bank().renameBank (bankNumber, typed);
        repaint();
    }

    void PresetPage::run (int action)
    {
        switch (action)
        {
            case kNewBank:
            {
                const int made = processor.bank().addBank ("New Bank");
                showBank (made);
                startRename (made);
                break;
            }
            case kLoadBank:    menu.run (Menu::Action::LoadBank); break;
            case kSaveBank:    menu.run (Menu::Action::SaveBank, bank); break;
            case kLoadPreset:  menu.run (Menu::Action::LoadPreset); break;
            case kSavePreset:  menu.run (Menu::Action::SavePresetFile); break;
            case kStoreNew:    storeAsNew(); break;
            case kInit:
                // the plain sound a new one is started from, put on the panel; the memory is not touched, and
                // Recall Last Sound brings back what was there
                processor.initParameters();
                menu.say ("Init preset");
                refresh();
                break;
            case kFactory:
            {
                // the factory places are replaced: asked once more before it is done
                juce::PopupMenu ask;
                ask.addItem (1, "Put the factory presets back in their places");
                ask.addItem (2, "Leave the memory as it is");
                juce::Component::SafePointer<PresetPage> safe (this);
                ask.showMenuAsync (juce::PopupMenu::Options().withTargetScreenArea (localAreaToGlobal (actionBounds (kFactory).toNearestInt()))
                                                             .withParentComponent (getParentComponent()),
                                   [safe] (int chosen)
                                   {
                                       if (safe == nullptr || chosen != 1)
                                           return;
                                       const int current = safe->processor.presetNumber();
                                       safe->processor.bank().restoreFactory();
                                       safe->processor.loadPreset (current);
                                       safe->menu.say ("Factory presets");
                                       safe->refresh();
                                   });
                break;
            }
            default: break;
        }
    }

    void PresetPage::mouseDown (const juce::MouseEvent& e)
    {
        auto& memory = processor.bank();
        endRename (true);

        for (int row = 0; row < kBankRows && firstBankRow + row < memory.numBanks(); ++row)
        {
            const auto bounds = bankBounds (row);
            if (bounds.contains (e.position))
            {
                const int clicked = firstBankRow + row;
                if (e.mods.isPopupMenu() && ! memory.isFactory (clicked))
                    offerBank (clicked, bounds);
                else
                    showBank (clicked);
                return;
            }
        }

        const int size = memory.bankSize (bank);
        for (int i = 0; i < kPageSize && page * kPageSize + i < size; ++i)
        {
            const auto cell = placeBounds (i);
            if (cell.contains (e.position))
            {
                const int index = memory.indexOf (bank, page * kPageSize + i);
                if (e.mods.isPopupMenu())
                    offerPlace (index, cell);
                else
                    load (index);
                return;
            }
        }

        const int pages = pageCount();
        for (int i = 0; pages > 1 && i < pages; ++i)
        {
            if (pageBounds (i, pages).contains (e.position))
            {
                showPage (i);
                return;
            }
        }

        for (int action = 0; action < kNumActions; ++action)
        {
            if (actionBounds (action).contains (e.position))
            {
                run (action);
                return;
            }
        }
    }

    // Over the banks the wheel moves their list; over the places it turns the pages
    void PresetPage::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel)
    {
        if (std::abs (wheel.deltaY) < 1.0e-4f)
            return;
        const int by = wheel.deltaY > 0.0f ? -1 : 1;
        const auto content = contentArea();
        if (e.position.x < content.getX() + content.getWidth() * kBankShare)
        {
            endRename (true);
            firstBankRow = juce::jlimit (0, juce::jmax (0, processor.bank().numBanks() - kBankRows), firstBankRow + by);
            repaint();
        }
        else
            showPage (page + by);
    }

    void PresetPage::visibilityChanged()
    {
        if (isShowing())
        {
            showPlaceInUse();
            startTimerHz (4);
        }
        else
        {
            endRename (true);
            stopTimer();
        }
    }

    // The memory or the place in use changed elsewhere (the display's buttons, the host, another copy of the plugin)
    void PresetPage::timerCallback()
    {
        auto& memory = processor.bank();
        const int preset = processor.presetNumber(), changes = memory.changes(), banks = memory.numBanks();
        const juce::String name = processor.presetName();
        if (preset == shownPreset && changes == shownChanges && banks == shownBanks && name == shownName)
            return;
        // a bank that has just come (loaded from a file) is shown
        if (shownBanks >= 0 && banks > shownBanks && renaming < 0)
            showBank (banks - 1);
        shownPreset = preset;
        shownChanges = changes;
        shownBanks = banks;
        shownName = name;
        bank = juce::jlimit (0, banks - 1, bank);
        page = juce::jlimit (0, pageCount() - 1, page);
        firstBankRow = juce::jlimit (0, juce::jmax (0, banks - kBankRows), firstBankRow);
        repaint();
    }

    void PresetPage::paint (juce::Graphics& g)
    {
        g.fillAll (tab::kPlate);

        auto& memory = processor.bank();
        const auto& art = panel.art();
        const float fontHeight = std::max (10.0f, contentArea().getHeight() * 0.026f);
        const float rounding = std::max (2.0f, fontHeight * 0.25f);
        const int current = processor.presetNumber();
        const auto inUseAt = memory.where (current);
        const int banks = memory.numBanks();
        const int shown = juce::jlimit (0, banks - 1, bank);

        // the banks
        for (int row = 0; row < kBankRows && firstBankRow + row < banks; ++row)
        {
            const int bankNumber = firstBankRow + row;
            const auto bounds = bankBounds (row);
            const bool isShown = bankNumber == shown;
            g.setColour (isShown ? tab::kActive : tab::kCell);
            g.fillRoundedRectangle (bounds, rounding);
            auto text = bounds.reduced (fontHeight * 0.6f, 0.0f);
            g.setColour (isShown ? tab::kText : tab::kValue);
            g.setFont (art.panelFont (fontHeight));
            g.drawFittedText (memory.bankName (bankNumber).toUpperCase(), text.removeFromTop (text.getHeight() * 0.6f).toNearestInt(),
                              juce::Justification::centredBottom, 1, 0.6f);
            g.setFont (art.panelFont (fontHeight * 0.8f));
            g.setColour ((isShown ? tab::kText : tab::kValue).withMultipliedAlpha (0.7f));
            g.drawFittedText (juce::String (memory.bankSize (bankNumber)), text.toNearestInt(), juce::Justification::centredTop, 1, 0.7f);
            // the bank the place in use belongs to keeps a mark while another one is looked at
            if (! isShown && inUseAt.bank == bankNumber)
            {
                g.setColour (tab::kActive);
                g.fillRoundedRectangle (bounds.withWidth (std::max (3.0f, fontHeight * 0.25f)), 1.5f);
            }
        }
        // more banks than rows: a thin bar beside them shows where the list stands
        if (banks > kBankRows)
        {
            const auto first = bankBounds (0), last = bankBounds (kBankRows - 1);
            const float top = first.getY(), height = last.getBottom() - top;
            const float width = std::max (2.0f, fontHeight * 0.16f);
            g.setColour (tab::kActive.withAlpha (0.8f));
            g.fillRoundedRectangle (first.getRight() + 0.5f, top + height * (float) firstBankRow / (float) banks,
                                    width, height * (float) kBankRows / (float) banks, width * 0.5f);
        }

        // the shown page of the bank's places
        const int size = memory.bankSize (shown);
        const int first = size > 0 ? memory.indexOf (shown, 0) : 0;
        for (int i = 0; i < kPageSize && page * kPageSize + i < size; ++i)
        {
            const int place = page * kPageSize + i;
            const auto bounds = placeBounds (i);
            const bool inUse = first + place == current;
            g.setColour (inUse ? tab::kActive : tab::kCell);
            g.fillRoundedRectangle (bounds, rounding);
            auto text = bounds.reduced (fontHeight * 0.5f, 0.0f);
            g.setFont (art.panelFont (fontHeight * 0.85f));
            g.setColour ((inUse ? tab::kText : tab::kValue).withMultipliedAlpha (inUse ? 1.0f : 0.6f));
            g.drawText (number (place), text.removeFromLeft (fontHeight * 2.4f), juce::Justification::centredLeft, false);
            g.setFont (art.panelFont (fontHeight));
            g.setColour (inUse ? tab::kText : tab::kValue);
            g.drawFittedText (inUse ? processor.presetName() : memory.get (first + place).name, text.toNearestInt(),
                              juce::Justification::centredLeft, 1, 0.6f);
        }

        // the pages, when the bank has more places than one page holds
        const int pages = pageCount();
        for (int i = 0; pages > 1 && i < pages; ++i)
        {
            const auto bounds = pageBounds (i, pages);
            const bool isShown = i == page;
            g.setColour (isShown ? tab::kActive : tab::kCell);
            g.fillRoundedRectangle (bounds, rounding);
            g.setColour (isShown ? tab::kText : tab::kValue);
            g.setFont (art.panelFont (fontHeight * 0.8f));
            g.drawFittedText (number (i * kPageSize) + " - " + number (juce::jmin (size, (i + 1) * kPageSize) - 1),
                              bounds.toNearestInt(), juce::Justification::centred, 1, 0.6f);
            if (! isShown && inUseAt.bank == shown && inUseAt.place / kPageSize == i)
            {
                g.setColour (tab::kActive);
                g.fillRoundedRectangle (bounds.withHeight (std::max (2.0f, fontHeight * 0.16f)), 1.0f);
            }
        }

        // banks, files, factory
        for (int action = 0; action < kNumActions; ++action)
        {
            const auto bounds = actionBounds (action);
            g.setColour (tab::kCell);
            g.fillRoundedRectangle (bounds, rounding);
            g.setColour (tab::kValue);
            g.setFont (art.panelFont (fontHeight));
            g.drawFittedText (kActionNames[action], bounds.toNearestInt(), juce::Justification::centred, 1, 0.6f);
        }
    }
}
