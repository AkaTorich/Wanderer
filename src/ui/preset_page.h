// Wanderer: the PRESETS tab. The banks down the left (as many as there are; the wheel scrolls them), the shown
// bank's places in four columns, sixty-four to a page, the pages under them. A click on a place loads it; a right
// click offers to store the panel's sound there or to take the place out. A right click on a bank of the
// player's own renames or removes it. Under them: new banks, banks and single presets as files, the panel stored
// as a new place of the shown bank, and the factory presets.
#pragma once

#include "controls.h"
#include "menu.h"
#include "plugin/plugin_processor.h"

namespace wanderer::ui
{
    class PresetPage : public juce::Component,
                       private juce::Timer
    {
    public:
        PresetPage (WandererProcessor&, Panel&, Menu&);

        void paint (juce::Graphics&) override;
        void resized() override;
        void visibilityChanged() override;
        void mouseDown (const juce::MouseEvent&) override;
        void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

        // A place was loaded from here: the window shows its name on the display again
        std::function<void()> onLoaded;

        // For the checks
        static constexpr int kPageSize = 64;                // places shown at once
        void choosePlace (int index) { load (index); }      // a place in the row of all banks
        void showBank (int bank);
        int shownBank() const { return bank; }
        void showPage (int index);
        int shownPage() const { return page; }
        int pageCount() const;
        void storeAsNew();                                  // the STORE AS NEW button
        juce::Rectangle<float> placeBounds (int placeOnPage) const;

    private:
        enum Action { kNewBank, kLoadBank, kSaveBank, kLoadPreset, kSavePreset, kStoreNew, kInit, kFactory, kNumActions };

        void timerCallback() override;
        juce::Rectangle<float> contentArea() const;
        juce::Rectangle<float> bankBounds (int row) const;
        juce::Rectangle<float> pageBounds (int index, int pages) const;
        juce::Rectangle<float> actionBounds (int action) const;
        void load (int index);
        void showPlaceInUse();
        void offerPlace (int index, juce::Rectangle<float> cell);
        void offerBank (int bankNumber, juce::Rectangle<float> row);
        void startRename (int bankNumber);
        void endRename (bool keep);
        void run (int action);
        void refresh();

        WandererProcessor& processor;
        Panel& panel;
        Menu& menu;
        int bank = 0;                           // the bank shown
        int page = 0;                           // which sixty-four of its places
        int firstBankRow = 0;                   // the bank at the top of the list

        juce::TextEditor nameEditor;            // a bank's name, typed over its row
        int renaming = -1;

        // what the page showed last, to repaint only when it changed
        int shownPreset = -1, shownChanges = -1, shownBanks = -1;
        juce::String shownName;
    };
}
