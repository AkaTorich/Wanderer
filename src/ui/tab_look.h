// Wanderer: the colours of the window's tabs beside the panel (ARP, PRESETS) and of the strip that switches them:
// the instrument's dark plate, white lettering, blue for what is on.
#pragma once

#include <juce_graphics/juce_graphics.h>

namespace wanderer::ui::tab
{
    const juce::Colour kStrip (0xff141518), kPlate (0xff25272b), kCell (0xff131518), kText (0xffe9ebef),
                       kValue (0xffc9ced6), kActive (0xff2f6dff);
}
