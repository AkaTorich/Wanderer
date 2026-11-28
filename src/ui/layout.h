// Wanderer: where everything sits on the front panel. Units are pixels of the panel at 100 % (1310 x 640); the
// window scales them. The arrangement follows the rack instrument's panel, section by section, left to right:
// LFO | MODULATION BUSSES | OSCILLATORS (the display and its buttons above these three) | MIXER | FILTERS |
// ENVELOPES | OUTPUT.
#pragma once

#include "engine/params.h"

#include <vector>

namespace wanderer::ui
{
    // The plate with the controls; everything below is placed on it. Round it the window shows the rack ears
    // left and right and the wooden strip under it.
    constexpr int kPanelWidth = 1506;
    constexpr int kPanelHeight = 640;
    constexpr int kEar = 46;
    constexpr int kWood = 14;
    constexpr int kWidth = kPanelWidth + 2 * kEar;
    constexpr int kHeight = kPanelHeight + kWood;

    // Over the panel the window has a strip that switches its tabs: the synth's panel, the ARP tab (the sequencer
    // and the melody generators) and the PRESETS tab (the memory's places). The strip is the window's own: a skin
    // draws the panel, not the strip.
    constexpr int kTabStrip = 24;
    enum Tab { kTabSynth, kTabArp, kTabPresets, kNumTabs };
    constexpr float kTabWidth = 104.0f, kTabGap = 4.0f;
    inline const char* tabName (int tab)
    {
        static const char* const names[kNumTabs] = { "SYNTH", "ARP", "PRESETS" };
        return names[tab];
    }

    // The columns of controls (their centres) and the lines between the sections. The columns of the rotary
    // switches stand wide apart: every position's name is printed in one line beside the switch and must not
    // reach a neighbour or a line.
    constexpr float kColLfo = 78.0f;
    constexpr float kColBus1 = 254.0f, kColBus2 = 438.0f;                        // MOD WHEEL, PEDAL/ON
    constexpr float kColOsc1 = 602.0f, kColOsc2 = 706.0f, kColOsc3 = 810.0f;
    constexpr float kColMixKnob = 922.0f, kColMixLever = 1012.0f;
    constexpr float kColFilter = 1118.0f;
    constexpr float kColEnvFilter = 1232.0f, kColEnvVolume = 1338.0f;
    constexpr float kColOutput = 1449.0f;
    constexpr float kSectionEdges[] = { 164.0f, 536.0f, 868.0f, 1054.0f, 1182.0f, 1392.0f };
    constexpr float kLeftTop = 142.0f;              // where the three left sections begin, under the display

    // The rows: five down the right sections, four under the display in the left ones (they share the lower four)
    constexpr float kRow1 = 118.0f, kRow2 = 232.0f, kRow3 = 348.0f, kRow4 = 464.0f, kRow5 = 580.0f;

    enum class Kind { Knob, BigKnob, Selector, Lever };

    // What is printed round a control
    enum class Scale
    {
        ZeroToTen,          // 0 2 4 6 8 10
        Ticks,              // marks only (FINE TUNE)
        LfoRate,            // .2 .4 .8 1.5 3 6 12 25 50
        Frequency,          // -7 -5 -3 -1 +1 +3 +5 +7
        Wave,               // 0..10 with the four wave shapes
        Cutoff,             // 20 60 250 1K 4K 12K
        Spacing,            // -3 .. +3
        Time,               // 1 msec .. 10 sec
        Bipolar5,           // -5 .. +5
        Places              // a switch: the names of its positions
    };

    struct Control
    {
        Param param;
        Kind kind;
        float x, y;                         // the centre
        const char* label;                  // printed over it ("" for none)
        Scale scale;
        const char* places;                 // Places: the position names, '|' between them; a lever: "upper|lower"
    };

    const std::vector<Control>& controls();

    // Sizes
    constexpr float kKnobRadius = 23.0f;            // the cap
    constexpr float kBigKnobRadius = 29.0f;
    constexpr float kScaleGap = 9.0f;               // from the cap to the marks
    constexpr float kLeverWidth = 28.0f, kLeverHeight = 62.0f;

    inline float capRadius (Kind kind) { return kind == Kind::BigKnob ? kBigKnobRadius : kKnobRadius; }

    // How far a control turns: a knob 300 degrees, a switch 30 degrees a step
    inline float sweepDegrees (const Control& c, int steps)
    {
        return c.kind == Kind::Selector ? 30.0f * (float) (steps - 1) : 300.0f;
    }

    // The display and the seven buttons under the name
    struct Box { float x, y, w, h; };
    constexpr Box kLcd = { 478.0f, 44.0f, 370.0f, 90.0f };
    constexpr Box kHeader = { 18.0f, 8.0f, 844.0f, 22.0f };          // the white bar with the name
    constexpr Box kButtonPlate = { 18.0f, 58.0f, 432.0f, 74.0f };    // the white plate the buttons sit in
    constexpr int kNumButtons = 7;
    enum Button { kButtonPanel, kButtonEdit, kButtonMaster, kButtonEnter, kButtonCursor, kButtonMinus, kButtonPlus };
    constexpr float kButtonX[kNumButtons] = { 60.0f, 118.0f, 176.0f, 234.0f, 292.0f, 360.0f, 408.0f };
    constexpr float kButtonY = 88.0f, kButtonW = 36.0f, kButtonH = 30.0f;
    inline const char* buttonName (int button)
    {
        static const char* const names[kNumButtons] = { "PANEL", "EDIT", "MASTER", "ENTER", "CURSOR", "-1", "+1" };
        return names[button];
    }

    // Lamps
    enum Lamp { kLampPanel, kLampEdit, kLampMaster, kLampMidi, kLampLfo, kLampExternal, kNumLamps };
    struct Point { float x, y; };
    constexpr Point kLampAt[kNumLamps] = {
        { 60.0f, 44.0f }, { 118.0f, 44.0f }, { 176.0f, 44.0f }, { 408.0f, 44.0f },
        { kColLfo + 46.0f, 186.0f }, { kSectionEdges[2] + 20.0f, 60.0f }
    };
    constexpr float kLampRadius = 4.5f;
}
