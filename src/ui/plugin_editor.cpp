#include "plugin_editor.h"

#include "tab_look.h"

namespace wanderer
{
    using namespace ui;

    namespace
    {
        constexpr float kMinScale = 0.6f, kMaxScale = 1.6f;
        constexpr int kMessageTicks = 30;   // how long the strip shows a message of the PRESETS tab: 2 s

        // The ARP tab: the processor's sequencer, its patterns in Documents\Wanderer\Arps, the panel's lettering
        arpeggiator::Host arpHostFor (WandererProcessor& p, const Art& art)
        {
            arpeggiator::Host host;
            host.sequencer = &p.arp();
            host.dataFolder = dataFolder();
            host.extension = ".wandererarp";
            host.colours = tab::arpColours();
            host.font = [&art] (float height) { return art.panelFont (height); };
            return host;
        }
    }

    WandererEditor::WandererEditor (WandererProcessor& p)
        : AudioProcessorEditor (p), processor (p), menu (p, *this), display (*this),
          arp (arpHostFor (p, panelArt)),
          presets (p, presetmenu::Look { tab::presetColours(), [this] (float height) { return panelArt.panelFont (height); } })
    {
        seenMessages = processor.messages;
        setOpaque (true);
        lightNow = readLight();

        for (const auto& control : controls())
        {
            if (control.kind == Kind::Lever)
                addAndMakeVisible (levers.add (new Lever (*this, processor.state(), control)));
            else
                addAndMakeVisible (knobs.add (new Knob (*this, processor.state(), control)));
        }
        for (int i = 0; i < kNumButtons; ++i)
        {
            auto* button = buttons.add (new PushButton (*this, i));
            button->onClick = [this, i] { pressButton (i); };
            addAndMakeVisible (button);
        }
        for (int i = 0; i < kNumLamps; ++i)
            addAndMakeVisible (lamps.add (new LampLight (*this)));
        addAndMakeVisible (display);
        display.onClick = [this] { showPresetList(); };
        display.onRightClick = [this] { showContextMenu(); };

        // the name's editor: hidden until Rename Preset is chosen
        addChildComponent (nameEditor);
        nameEditor.setInputRestrictions (kNameLength);
        nameEditor.setJustification (juce::Justification::centred);
        nameEditor.setColour (juce::TextEditor::backgroundColourId, juce::Colour (0xff10286f));
        nameEditor.setColour (juce::TextEditor::textColourId, juce::Colour (0xffeef5ff));
        nameEditor.setColour (juce::TextEditor::highlightColourId, juce::Colour (0xff3a6cff));
        nameEditor.setColour (juce::TextEditor::outlineColourId, juce::Colours::transparentBlack);
        nameEditor.setColour (juce::TextEditor::focusedOutlineColourId, juce::Colour (0xffeef5ff));
        auto finish = [this] (bool keep)
        {
            if (keep && nameEditor.isVisible())
                processor.setPresetName (nameEditor.getText().trim());
            nameEditor.setVisible (false);
            display.show (menu.text());
        };
        nameEditor.onReturnKey = [finish] { finish (true); };
        nameEditor.onEscapeKey = [finish] { finish (false); };
        nameEditor.onFocusLost = [finish] { finish (true); };

        // the other tabs lie over the panel and are shown one at a time
        addChildComponent (arp);
        addChildComponent (presets);
        presets.onLoaded = [this]
        {
            menu.showPreset();
            display.show (menu.text());
        };

        setResizable (true, true);
        setSize (kWidth, kHeight + kTabStrip);
        chooseSkin (menu.savedSkin());      // the look chosen the last time; sets the window's shape too
        showTab (processor.shownTab());

        timerCallback();
        startTimerHz (15);
    }

    WandererEditor::~WandererEditor()
    {
        stopTimer();
        panelArt.setSkin (nullptr);
    }

    // The window takes the look's shape (with the tab strip over it), at the scale it has now
    void WandererEditor::fitWindow (float keepScale)
    {
        const float w = designWidth(), h = designHeight() + (float) kTabStrip;
        if (auto* limits = getConstrainer())
        {
            limits->setFixedAspectRatio ((double) w / (double) h);
            limits->setSizeLimits (juce::roundToInt (w * kMinScale), juce::roundToInt (h * kMinScale),
                                   juce::roundToInt (w * kMaxScale), juce::roundToInt (h * kMaxScale));
        }
        keepScale = juce::jlimit (kMinScale, kMaxScale, keepScale);
        setSize (juce::roundToInt (w * keepScale), juce::roundToInt (h * keepScale));
        backdropScale = 0.0f;
        resized();
        repaint();
    }

    void WandererEditor::chooseSkin (const juce::String& name)
    {
        const float before = scale;
        std::unique_ptr<Skin> loaded;
        if (name.isNotEmpty())
            loaded = Skin::load (Skin::skinsFolder().getChildFile (name));

        panelArt.setSkin (nullptr);
        skin = std::move (loaded);
        panelArt.setSkin (skin.get());
        skinStamp = skin != nullptr ? Skin::stampOf (skin->folder) : 0;

        for (auto* knob : knobs)
        {
            float sweep = 0.0f;
            if (skin != nullptr)
            {
                const auto found = skin->controlSweeps.find ((int) knob->control().param);
                if (found != skin->controlSweeps.end())
                    sweep = found->second;
            }
            knob->setSweep (sweep);
        }
        fitWindow (before);
    }

    bool WandererEditor::exportSkinTemplate (juce::String& writtenTo)
    {
        // a new folder each time: a template never overwrites pictures already redrawn
        const auto folder = skinlib::newTemplateFolder (dataFolder());
        writtenTo = folder.getFileName();
        return exportSkin (panelArt, folder);
    }

    Light WandererEditor::readLight() const
    {
        Light light;
        light.brightness = processor.params().get (kPanelBrightness) * 0.1f;
        light.power = processor.params().get (kPower) > 0.5f;
        return light;
    }

    juce::Rectangle<int> WandererEditor::place (Place where) const
    {
        return (where * scale).toNearestInt() + origin;
    }

    void WandererEditor::resized()
    {
        // the panel keeps its shape: with the tab strip over it, it fills the window as far as it can and sits
        // in the middle
        const float fullHeight = designHeight() + (float) kTabStrip;
        scale = juce::jmin ((float) getWidth() / designWidth(), (float) getHeight() / fullHeight);
        const float left = ((float) getWidth() - designWidth() * scale) * 0.5f;
        const float top = ((float) getHeight() - fullHeight * scale) * 0.5f;
        strip = { left, top, designWidth() * scale, (float) kTabStrip * scale };
        origin = { juce::roundToInt (left), juce::roundToInt (strip.getBottom()) };

        const juce::Rectangle<int> page (origin.x, origin.y, juce::roundToInt (designWidth() * scale),
                                         juce::roundToInt (designHeight() * scale));
        arp.setBounds (page);
        presets.setBounds (page);

        auto controlPlace = [this] (const Control& control)
        {
            if (skin != nullptr)
            {
                const auto found = skin->controlPlaces.find ((int) control.param);
                if (found != skin->controlPlaces.end())
                    return found->second;
            }
            return defaultPlace (control);
        };

        for (auto* knob : knobs)
            knob->setBounds (place (controlPlace (knob->control())));
        for (auto* lever : levers)
            lever->setBounds (place (controlPlace (lever->control())));
        for (int i = 0; i < kNumButtons; ++i)
            buttons[i]->setBounds (place (skin != nullptr ? skin->buttonPlaces[i] : defaultButtonPlace (i)));
        for (int i = 0; i < kNumLamps; ++i)
            lamps[i]->setBounds (place (skin != nullptr ? skin->lampPlaces[i] : defaultLampPlace (i)));
        display.setBounds (place (skin != nullptr ? skin->displayPlace : defaultDisplayPlace()));
        nameEditor.setBounds (display.getBounds().reduced (juce::roundToInt (8.0f * scale), juce::roundToInt (26.0f * scale)));
        nameEditor.applyFontToAllText (panelArt.displayFont (15.0f * scale));

        backdropScale = 0.0f;       // the picture is made again at the new size when it is next needed
    }

    void WandererEditor::makeBackdrop()
    {
        // drawn in the screen's own pixels, so it stays sharp on a scaled display
        const float pixels = scale * (float) juce::Component::getApproximateScaleFactorForComponent (this);
        if (backdrop.isValid() && pixels == backdropScale && backdropLight == lightNow)
            return;
        backdropScale = pixels;
        backdropLight = lightNow;
        backdrop = panelArt.backdrop (pixels, lightNow);
    }

    juce::Rectangle<float> WandererEditor::tabArea (int tab) const
    {
        const float width = kTabWidth * scale, gap = kTabGap * scale;
        return { strip.getX() + gap + (width + gap) * (float) tab, strip.getY() + 2.0f * scale, width,
                 strip.getHeight() - 2.0f * scale };
    }

    juce::Rectangle<float> WandererEditor::messageArea() const
    {
        const float left = tabArea (kNumTabs - 1).getRight() + 20.0f * scale;
        return { left, strip.getY(), juce::jmax (0.0f, strip.getRight() - 14.0f * scale - left), strip.getHeight() };
    }

    void WandererEditor::showTab (int tab)
    {
        tabShown = juce::jlimit (0, (int) kNumTabs - 1, tab);
        processor.setShownTab (tabShown);

        const bool synthShown = tabShown == kTabSynth;
        for (auto* knob : knobs)
            knob->setVisible (synthShown);
        for (auto* lever : levers)
            lever->setVisible (synthShown);
        for (auto* button : buttons)
            button->setVisible (synthShown);
        for (auto* lamp : lamps)
            lamp->setVisible (synthShown);
        display.setVisible (synthShown);
        if (! synthShown)
            nameEditor.setVisible (false);

        arp.setVisible (tabShown == kTabArp);
        presets.setVisible (tabShown == kTabPresets);
        repaint();
    }

    void WandererEditor::mouseDown (const juce::MouseEvent& e)
    {
        for (int tab = 0; tab < kNumTabs; ++tab)
            if (tabArea (tab).contains (e.position))
                showTab (tab);
    }

    void WandererEditor::paint (juce::Graphics& g)
    {
        g.fillAll (juce::Colours::black);

        // the strip of tabs: the one shown stands out as a piece of the plate, lettered in the lit colour
        g.setColour (tab::kStrip);
        g.fillRect (strip);
        for (int index = 0; index < kNumTabs; ++index)
        {
            const auto area = tabArea (index);
            const bool shown = index == tabShown;
            g.setColour (shown ? tab::kPlate : tab::kCell);
            g.fillRoundedRectangle (area.withBottom (area.getBottom() + 4.0f * scale), 3.0f * scale);
            if (shown)
            {
                g.setColour (tab::kActive);
                g.fillRect (area.withHeight (2.0f * scale));
            }
            g.setColour (shown ? tab::kText : tab::kValue.withMultipliedAlpha (0.7f));
            g.setFont (panelArt.panelFont (11.5f * scale).withExtraKerningFactor (0.12f));
            g.drawText (tabName (index), area, juce::Justification::centred, false);
        }
        if (messageTicks > 0)
        {
            g.setColour (tab::kActive);
            g.drawText (processor.message.toUpperCase(), messageArea(), juce::Justification::centredRight, true);
        }

        if (tabShown != kTabSynth)
            return;
        makeBackdrop();
        // a picture is drawn with the opacity of the colour set last; the tabs' lettering above leaves a faint
        // one, which would darken the whole panel and leave the controls' own backgrounds lighter squares
        g.setOpacity (1.0f);
        g.drawImage (backdrop, juce::Rectangle<float> ((float) origin.x, (float) origin.y,
                                                       designWidth() * scale, designHeight() * scale));
    }

    void WandererEditor::paintBehind (juce::Graphics& g, juce::Component& component)
    {
        makeBackdrop();
        const auto area = component.getBounds() - origin;
        const float ratio = backdropScale / scale;
        g.drawImage (backdrop, 0, 0, component.getWidth(), component.getHeight(),
                     juce::roundToInt ((float) area.getX() * ratio), juce::roundToInt ((float) area.getY() * ratio),
                     juce::roundToInt ((float) area.getWidth() * ratio), juce::roundToInt ((float) area.getHeight() * ratio));
    }

    juce::PopupMenu WandererEditor::presetList() const
    {
        // the banks, each with its places; an item's number is the place in the row of all banks, plus one
        auto& memory = processor.bank();
        const int current = processor.presetNumber();
        auto number = [] (int place) { return juce::String (place + 1).paddedLeft ('0', 3); };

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
                group.addItem (first + place + 1, number (place) + "  " + memory.get (first + place).name, true,
                               first + place == current);
            }
            list.addSubMenu (memory.bankName (bank) + "   " + juce::String (size), group, size > 0, nullptr,
                             size > 0 && current >= first && current < first + size);
        }
        return list;
    }

    void WandererEditor::showPresetList()
    {
        // shown inside the plugin's own window, under the display
        juce::Component::SafePointer<WandererEditor> safe (this);
        presetList().showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&display).withParentComponent (this),
                                    [safe] (int chosen)
                                    {
                                        if (safe == nullptr || chosen <= 0)
                                            return;
                                        safe->processor.loadPreset (chosen - 1);
                                        safe->menu.showPreset();
                                        safe->display.show (safe->menu.text());
                                    });
    }

    void WandererEditor::pressButton (int button)
    {
        menu.press (button);
        display.show (menu.text());
    }

    void WandererEditor::timerCallback()
    {
        // PANEL BRIGHTNESS or POWER moved: the whole picture is lit anew
        const Light light = readLight();
        if (light != lightNow)
        {
            lightNow = light;
            repaint();
        }

        // a skin's pictures were written again (a new drawing dropped in the folder): read them anew
        if (skin != nullptr && ++skinTicks >= 30)
        {
            skinTicks = 0;
            if (Skin::stampOf (skin->folder) != skinStamp)
                chooseSkin (skin->folder.getFileName());
        }

        for (auto* knob : knobs)
            knob->sync();
        for (auto* lever : levers)
            lever->sync();

        // a preset brought the ARP tab's pattern: the tab shows it
        if (const int loads = processor.arpLoads.load(); loads != seenArpLoads)
        {
            seenArpLoads = loads;
            arp.loadFromSequencer();
        }

        // a message of the PRESETS tab: on the display (as the instrument says it) and on the strip's right end,
        // which is in sight on every tab, for two seconds
        if (processor.messages != seenMessages)
        {
            seenMessages = processor.messages;
            messageTicks = kMessageTicks;
            menu.say (processor.message);
            repaint (messageArea().getSmallestIntegerContainer());
        }
        else if (messageTicks > 0 && --messageTicks == 0)
            repaint (messageArea().getSmallestIntegerContainer());

        menu.tick();
        display.show (menu.text());

        if (processor.takeMidiActivity())
            midiTicks = 2;
        else if (midiTicks > 0)
            --midiTicks;

        lamps[kLampPanel]->setLevel (menu.mode() == 0 ? 1.0f : 0.0f);
        lamps[kLampEdit]->setLevel (menu.mode() == 1 ? 1.0f : 0.0f);
        lamps[kLampMaster]->setLevel (menu.mode() == 2 ? 1.0f : 0.0f);
        lamps[kLampMidi]->setLevel (midiTicks > 0 ? 1.0f : 0.0f);
        lamps[kLampLfo]->setLevel (processor.engine().lfoLamp());
        // the EXTERNAL lamp: faint as the input nears the point where its preamplifier clips, bright at it
        lamps[kLampExternal]->setLevel (juce::jlimit (0.0f, 1.0f, (processor.engine().externalLamp() - 0.7f) / 0.3f));
    }

    void WandererEditor::chooseFile (bool toSave, const juce::String& title, const juce::String& extension,
                                     std::function<void (const juce::File&)> chosen)
    {
        const auto folder = dataFolder();
        folder.createDirectory();
        chooser = std::make_unique<juce::FileChooser> (title, folder, "*" + extension);
        const int flags = toSave ? juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles
                                       | juce::FileBrowserComponent::warnAboutOverwriting
                                 : juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;
        chooser->launchAsync (flags, [chosen] (const juce::FileChooser& dialog)
        {
            const auto file = dialog.getResult();
            if (file != juce::File())
                chosen (file);
        });
    }
}
