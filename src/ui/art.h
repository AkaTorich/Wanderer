// Wanderer: how the front panel is drawn. A black panel whose lettering is lit from behind in blue; PANEL
// BRIGHTNESS sets how strongly, POWER puts the light out. Everything that never moves (the panel, the lettering,
// the bodies of the knobs) is drawn once into one picture; the moving parts (a knob's line, a lever, a lamp,
// the display's text) are drawn over it when they change.
#pragma once

#include "layout.h"
#include "skin.h"

#include <juce_gui_basics/juce_gui_basics.h>

namespace wanderer::ui
{
    struct Light
    {
        float brightness = 0.7f;        // PANEL BRIGHTNESS, 0..1
        bool power = true;

        bool operator== (const Light& other) const { return brightness == other.brightness && power == other.power; }
        bool operator!= (const Light& other) const { return ! (*this == other); }
    };

    class Art
    {
    public:
        Art();

        // The lettering of the panel (capitals, digits and signs) and the display's dot letters
        juce::Font panelFont (float height) const;
        juce::Font displayFont (float height) const;

        // A look made of pictures (skin.h) to draw with instead of the built-in one; null: the built-in look
        void setSkin (const Skin* newSkin) { skin = newSkin; }

        // The whole panel without its moving parts, `scale` pixels to a panel unit.
        // `bare`: without the knobs' bodies too (they turn with their line in a skin's knob picture).
        juce::Image backdrop (float scale, const Light& light, bool bare = false) const;

        // ---- moving parts; all coordinates are in the component's own pixels
        // A knob or rotary switch turned `degrees` from straight up; `place` is 0..1 along its travel
        void drawKnob (juce::Graphics&, juce::Rectangle<float> area, const Control& control, float degrees, float place) const;
        void drawKnobBody (juce::Graphics&, juce::Point<float> centre, float radius) const;
        void drawPointer (juce::Graphics&, juce::Point<float> centre, float radius, float degrees) const;
        // `tint`: 0 the mixer's blue switches, 1 the red ones, 2 the black POWER rocker
        void drawLever (juce::Graphics&, juce::Rectangle<float> area, bool upper, int tint, const Light& light) const;
        void drawButton (juce::Graphics&, juce::Rectangle<float> area, bool down) const;
        void drawLamp (juce::Graphics&, juce::Rectangle<float> area, float level, const Light& light) const;
        // The display: four lines of twenty characters; `highlight` is the line shown inverted (-1: none),
        // `cursor` a character place on the highlighted line shown inverted alone (-1: the whole line)
        void drawDisplay (juce::Graphics&, juce::Rectangle<float> area, const juce::StringArray& lines,
                          int highlight, int cursor, const Light& light) const;

        // The colour of lit lettering
        static juce::Colour lit (const Light& light);

    private:
        void drawLettering (juce::Graphics&) const;
        void drawTabText (juce::Graphics&) const;
        void drawHardware (juce::Graphics&, const Light& light, bool bare) const;
        void drawScale (juce::Graphics&, const Control&) const;
        void label (juce::Graphics&, const juce::String& text, float x, float y, float height,
                    juce::Justification = juce::Justification::centred) const;

        juce::Typeface::Ptr panelFace, displayFace;
        const Skin* skin = nullptr;
    };
}
