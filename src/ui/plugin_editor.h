// Wanderer: the window. A strip of three tabs over everything: SYNTH (the front panel), ARP (arp_page.h) and
// PRESETS (preset_page.h). The front panel is one still picture, with the moving parts as small opaque components
// over it; a timer (15 times a second) only compares values and repaints what changed.
// The panel's look is the built-in one (art.cpp) or a skin: a folder of pictures (skin.h).
#pragma once

#include "arp_page.h"
#include "controls.h"
#include "menu.h"
#include "preset_page.h"
#include "skin.h"
#include "plugin/plugin_processor.h"

namespace wanderer
{
    class WandererEditor : public juce::AudioProcessorEditor,
                           private ui::Panel,
                           private ui::Menu::Files,
                           private juce::Timer
    {
    public:
        explicit WandererEditor (WandererProcessor&);
        ~WandererEditor() override;

        void paint (juce::Graphics&) override;
        void resized() override;
        void mouseDown (const juce::MouseEvent&) override;

        // The tabs (ui::Tab): the strip over the panel switches them
        void showTab (int tab);
        int shownTab() const { return tabShown; }
        juce::Rectangle<float> tabArea (int tab) const;         // a tab's place on the strip, in the window's pixels
        ui::ArpPage& arpPage() { return arp; }
        ui::PresetPage& presetPage() { return presets; }

        // For the checks: press a button under the display, read the display, put a skin on
        void pressButton (int button);
        ui::DisplayText displayText() const { return menu.text(); }
        void refresh() { timerCallback(); }
        void chooseSkin (const juce::String& name) override;
        bool exportSkinTemplate (juce::String& writtenTo) override;
        bool hasSkin() const { return skin != nullptr; }

        // The list a click on the display opens: every memory place, bank by bank; an item's number is
        // its place counted from 1
        juce::PopupMenu presetList() const;
        void showPresetList();

        // The menu a right click on the display opens (context_menu.cpp): everything the buttons under the
        // display reach, by name. The buttons stay and do the same.
        juce::PopupMenu contextMenu();
        void showContextMenu();
        void startRename();                 // the preset's name is typed over the display

    private:
        // ui::Panel
        void paintBehind (juce::Graphics&, juce::Component&) override;
        const ui::Art& art() const override { return panelArt; }
        ui::Light light() const override { return lightNow; }
        void touched (int param) override { menu.controlTouched (param); }

        // ui::Menu::Files
        void chooseFile (bool toSave, const juce::String& title, const juce::String& extension,
                         std::function<void (const juce::File&)> chosen) override;
        juce::StringArray skinNames() override { return ui::Skin::available(); }

        void timerCallback() override;
        void makeBackdrop();
        ui::Light readLight() const;
        juce::Rectangle<int> place (ui::Place where) const;
        float designWidth() const  { return skin != nullptr ? skin->width : (float) ui::kWidth; }
        float designHeight() const { return skin != nullptr ? skin->height : (float) ui::kHeight; }
        void fitWindow (float keepScale);

        WandererProcessor& processor;
        ui::Art panelArt;
        std::unique_ptr<ui::Skin> skin;
        juce::int64 skinStamp = 0;
        int skinTicks = 0;
        ui::Menu menu;

        juce::Image backdrop;
        float backdropScale = 0.0f;         // picture pixels to a panel unit
        ui::Light backdropLight, lightNow;
        float scale = 1.0f;                 // window pixels to a panel unit
        juce::Point<int> origin;            // where the panel starts in the window

        juce::OwnedArray<ui::Knob> knobs;
        juce::OwnedArray<ui::Lever> levers;
        juce::OwnedArray<ui::PushButton> buttons;
        juce::OwnedArray<ui::LampLight> lamps;
        ui::Display display;
        juce::TextEditor nameEditor;        // shown over the display while a preset is renamed
        int midiTicks = 0;

        // the other two tabs, each over the whole panel while it is shown
        ui::ArpPage arp;
        ui::PresetPage presets;
        int tabShown = ui::kTabSynth;
        juce::Rectangle<float> strip;       // the tab strip, in the window's pixels

        juce::PopupMenu choiceMenu (int param);
        juce::PopupMenu placesMenu (std::function<void (int)> chosen, int ticked) const;

        std::unique_ptr<juce::FileChooser> chooser;
    };
}
