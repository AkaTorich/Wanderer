// Wanderer: the panel's moving parts. Each one is opaque: it paints its own piece of the panel's still picture and
// its moving part over it, and repaints only when what it shows changed. A control follows its parameter when the
// window's timer asks (sync, 15 times a second), so an automated knob does not wake the window more often than that.
#pragma once

#include "art.h"

#include <juce_audio_processors/juce_audio_processors.h>

namespace wanderer::ui
{
    // What the controls need from the window
    class Panel
    {
    public:
        virtual ~Panel() = default;
        virtual void paintBehind (juce::Graphics&, juce::Component&) = 0;   // the still picture under a component
        virtual const Art& art() const = 0;
        virtual Light light() const = 0;
        virtual void touched (int param) = 0;                               // the hand moved this control
    };

    // A knob, or a rotary switch when its parameter is a list
    class Knob : public juce::Component
    {
    public:
        Knob (Panel& panel, juce::AudioProcessorValueTreeState& state, const Control& control);

        void sync();
        const Control& control() const { return info; }
        // How far the knob turns end to end, when a skin says so (0: the built-in 300 degrees, or 30 a step)
        void setSweep (float degrees) { sweep = degrees; repaint(); }

        void paint (juce::Graphics&) override;
        void mouseDown (const juce::MouseEvent&) override;
        void mouseDrag (const juce::MouseEvent&) override;
        void mouseUp (const juce::MouseEvent&) override;
        void mouseDoubleClick (const juce::MouseEvent&) override;
        void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

    private:
        void moveTo (float normalised);

        Panel& panel;
        Control info;
        juce::RangedAudioParameter* param = nullptr;
        int steps = 0;                      // positions of a switch, 0 for a knob
        float shown = -1.0f;                // the value on screen, 0..1
        float dragStart = 0.0f;
        float sweep = 0.0f;
        bool held = false;
    };

    // A two-position switch: a click flips it
    class Lever : public juce::Component
    {
    public:
        Lever (Panel& panel, juce::AudioProcessorValueTreeState& state, const Control& control);

        void sync();
        const Control& control() const { return info; }
        void paint (juce::Graphics&) override;
        void mouseDown (const juce::MouseEvent&) override;

    private:
        Panel& panel;
        Control info;
        juce::RangedAudioParameter* param = nullptr;
        int shown = -1;
    };

    // One of the seven buttons under the display; -1 and +1 repeat while held
    class PushButton : public juce::Button
    {
    public:
        PushButton (Panel& panel, int button);
        void paintButton (juce::Graphics&, bool highlighted, bool down) override;

    private:
        Panel& panel;
    };

    class LampLight : public juce::Component
    {
    public:
        explicit LampLight (Panel& p) : panel (p) { setOpaque (true); setInterceptsMouseClicks (false, false); }
        void setLevel (float newLevel);
        void paint (juce::Graphics&) override;

    private:
        Panel& panel;
        float level = 0.0f;
    };

    // What the display shows
    struct DisplayText
    {
        juce::StringArray lines;
        int highlight = -1;                 // the line shown inverted
        int cursor = -1;                    // a single character place on that line, or -1 for the whole line

        bool operator== (const DisplayText& other) const
        {
            return lines == other.lines && highlight == other.highlight && cursor == other.cursor;
        }
    };

    class Display : public juce::Component
    {
    public:
        explicit Display (Panel& p) : panel (p) { setOpaque (true); setMouseCursor (juce::MouseCursor::PointingHandCursor); }
        void show (const DisplayText& text);
        void paint (juce::Graphics&) override;

        // A click on the display opens the list of presets, a right click the menu of everything else
        std::function<void()> onClick, onRightClick;
        void mouseDown (const juce::MouseEvent& e) override
        {
            if (e.mods.isPopupMenu())
            {
                if (onRightClick)
                    onRightClick();
            }
            else if (onClick)
                onClick();
        }

    private:
        Panel& panel;
        DisplayText text;
    };
}
