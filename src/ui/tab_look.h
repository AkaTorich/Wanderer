// Wanderer: the colours of the window's tabs beside the panel (ARP, PRESETS) and of the strip that switches them:
// the instrument's dark plate, white lettering, blue for what is on.
#pragma once

#include "arpeggiator/arp_host.h"
#include "presetmenu/preset_host.h"

namespace wanderer::ui::tab
{
    const juce::Colour kStrip (0xff141518), kPlate (0xff25272b), kCell (0xff131518), kText (0xffe9ebef),
                       kValue (0xffc9ced6), kActive (0xff2f6dff);

    // the same colours as the libraries' tabs take them
    inline arpeggiator::TabColours arpColours()     { return { kStrip, kPlate, kCell, kText, kValue, kActive }; }
    inline presetmenu::TabColours presetColours()   { return { kStrip, kPlate, kCell, kText, kValue, kActive }; }
}
