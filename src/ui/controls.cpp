#include "controls.h"

#include "plugin/parameters.h"

namespace wanderer::ui
{
    // ---- Knob

    Knob::Knob (Panel& p, juce::AudioProcessorValueTreeState& state, const Control& control)
        : panel (p), info (control)
    {
        setOpaque (true);
        setComponentID (paramId (control.param));
        param = state.getParameter (paramId (control.param));
        jassert (param != nullptr);
        if (isStepped (control.param))
            steps = (int) std::lround (details (control.param).max - details (control.param).min) + 1;
        setRepaintsOnMouseActivity (false);
        sync();
    }

    void Knob::sync()
    {
        if (held)
            return;
        const float value = param->getValue();
        if (value != shown)
        {
            shown = value;
            repaint();
        }
    }

    void Knob::paint (juce::Graphics& g)
    {
        panel.paintBehind (g, *this);
        const float degrees = (shown - 0.5f) * (sweep > 0.0f ? sweep : sweepDegrees (info, steps));
        panel.art().drawKnob (g, getLocalBounds().toFloat(), info, degrees, shown);
    }

    void Knob::moveTo (float normalised)
    {
        normalised = juce::jlimit (0.0f, 1.0f, normalised);
        if (steps > 1)
            normalised = std::round (normalised * (float) (steps - 1)) / (float) (steps - 1);
        if (normalised == shown)
            return;
        shown = normalised;
        param->setValueNotifyingHost (normalised);
        panel.touched (info.param);
        repaint();
    }

    void Knob::mouseDown (const juce::MouseEvent&)
    {
        held = true;
        dragStart = shown;
        param->beginChangeGesture();
    }

    void Knob::mouseDrag (const juce::MouseEvent& e)
    {
        // up or right turns it clockwise; a switch takes a step every few pixels, Shift turns a knob finely
        const float travel = (float) (e.getDistanceFromDragStartX() - e.getDistanceFromDragStartY());
        const float range = steps > 1 ? 22.0f * (float) (steps - 1) : (e.mods.isShiftDown() ? 900.0f : 220.0f);
        moveTo (dragStart + travel / range);
    }

    void Knob::mouseUp (const juce::MouseEvent&)
    {
        if (held)
            param->endChangeGesture();
        held = false;
    }

    void Knob::mouseDoubleClick (const juce::MouseEvent&)
    {
        param->beginChangeGesture();
        moveTo (param->getDefaultValue());
        param->endChangeGesture();
    }

    void Knob::mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails& wheel)
    {
        if (held || wheel.deltaY == 0.0f)
            return;
        const float direction = wheel.deltaY > 0.0f ? 1.0f : -1.0f;
        param->beginChangeGesture();
        moveTo (shown + direction * (steps > 1 ? 1.0f / (float) (steps - 1) : 0.01f));
        param->endChangeGesture();
    }

    // ---- Lever

    Lever::Lever (Panel& p, juce::AudioProcessorValueTreeState& state, const Control& control)
        : panel (p), info (control)
    {
        setOpaque (true);
        setComponentID (paramId (control.param));
        param = state.getParameter (paramId (control.param));
        jassert (param != nullptr);
        sync();
    }

    void Lever::sync()
    {
        const int value = param->getValue() > 0.5f ? 1 : 0;
        if (value != shown)
        {
            shown = value;
            repaint();
        }
    }

    void Lever::paint (juce::Graphics& g)
    {
        panel.paintBehind (g, *this);
        const bool mixer = info.param == kExternalOn || info.param == kOsc1On || info.param == kOsc2On
                        || info.param == kOsc3On || info.param == kNoiseOn;
        panel.art().drawLever (g, getLocalBounds().toFloat(), shown == 1, info.param == kPower ? 2 : (mixer ? 0 : 1),
                               panel.light());
    }

    void Lever::mouseDown (const juce::MouseEvent&)
    {
        param->beginChangeGesture();
        param->setValueNotifyingHost (shown == 1 ? 0.0f : 1.0f);
        param->endChangeGesture();
        panel.touched (info.param);
        sync();
    }

    // ---- PushButton

    PushButton::PushButton (Panel& p, int button) : juce::Button (buttonName (button)), panel (p)
    {
        setOpaque (true);
        setComponentID (juce::String ("button.") + buttonName (button));
        setTriggeredOnMouseDown (true);
        if (button == kButtonMinus || button == kButtonPlus)
            setRepeatSpeed (450, 70);
    }

    void PushButton::paintButton (juce::Graphics& g, bool, bool down)
    {
        panel.paintBehind (g, *this);
        panel.art().drawButton (g, getLocalBounds().toFloat(), down);
    }

    // ---- LampLight

    void LampLight::setLevel (float newLevel)
    {
        // a lamp is on, off or half-lit: finer steps would only cost repaints
        newLevel = std::round (juce::jlimit (0.0f, 1.0f, newLevel) * 4.0f) * 0.25f;
        if (newLevel == level)
            return;
        level = newLevel;
        repaint();
    }

    void LampLight::paint (juce::Graphics& g)
    {
        panel.paintBehind (g, *this);
        panel.art().drawLamp (g, getLocalBounds().toFloat(), level, panel.light());
    }

    // ---- Display

    void Display::show (const DisplayText& newText)
    {
        if (newText == text)
            return;
        text = newText;
        repaint();
    }

    void Display::paint (juce::Graphics& g)
    {
        panel.art().drawDisplay (g, getLocalBounds().toFloat(), text.lines, text.highlight, text.cursor, panel.light());
    }
}
