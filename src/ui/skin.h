// Wanderer: a look made of pictures. A skin is a folder in Documents\Wanderer\Skins with a skin.xml and PNG
// files: one picture of the whole panel, pictures of a knob, of the switches, a button and a lamp, and the place
// of every control on the panel. Draw the pictures in any program (or have them drawn), put them in the folder,
// choose the skin in MASTER > Skin. "MASTER > Export Skin" writes the built-in look as such a folder to start from.
//
// skin.xml:
//   <skin name="My skin" width="1598" height="654">        the panel's size in the skin's own units; every
//                                                           place below is in these units, pictures may be larger
//     <panel image="panel.png" off="panel_off.png"/>        the panel without its moving parts; off: POWER off
//     <knob image="knob.png" frames="1"/>                   frames="1": one picture, pointing straight up, turned
//                                                           by the program; more: a strip of frames, top to bottom,
//                                                           from the knob's left end to its right end
//     <bigknob image="knob_big.png"/>                       CUTOFF and MASTER VOLUME (without it: <knob>)
//     <selector image="selector.png"/>                      the rotary switches (without it: <knob>)
//     <switch kind="blue" on="..." off="..."/>              the mixer's switches; kind="red": the others;
//                                                           kind="power": POWER. on: its upper end pressed
//     <button up="button_up.png" down="button_down.png"/>
//     <lamp on="lamp_on.png" off="lamp_off.png"/>
//     <display x= y= w= h= ground="#1a43dd" ink="#eef5ff" off="#8c948a"/>
//     <control id="cutoff" x= y= w= h= sweep="300" image="" frames=""/>   one for each knob and switch: its
//                                                           centre and size; image: a picture of its own
//     <press id="PANEL" x= y= w= h=/>                       the seven buttons (PANEL EDIT MASTER ENTER CURSOR -1 +1)
//     <light id="midi" x= y= w= h=/>                        the lamps (panel edit master midi lfo external)
//   </skin>
// Anything left out keeps the built-in look's place or drawing.
// This form is Wanderer's own (the first of the line); reading the pictures, the folder of skins, noticing a file
// written again and writing a template's pictures are Code\Libraries\SkinLibrary's, the same for every synth.
#pragma once

#include "layout.h"

#include "skinlib/skin_file.h"

#include <map>

namespace wanderer::ui
{
    class Art;

    // A rectangle on the panel, in the skin's units
    using Place = juce::Rectangle<float>;

    using Picture = skinlib::Picture;

    struct Skin
    {
        juce::String name;
        juce::File folder;
        float width = (float) kWidth, height = (float) kHeight;

        juce::Image panel, panelOff;
        Picture knob, bigKnob, selector;
        juce::Image switchOn[3], switchOff[3];          // 0 blue, 1 red, 2 power
        juce::Image buttonUp, buttonDown, lampOn, lampOff;
        juce::Colour displayGround { 0xff1a43dd }, displayInk { 0xffeef5ff }, displayOff { 0xff8c948a };

        std::map<int, Place> controlPlaces;             // by parameter
        std::map<int, Picture> controlPictures;
        std::map<int, float> controlSweeps;
        Place buttonPlaces[kNumButtons], lampPlaces[kNumLamps], displayPlace;

        // The picture a knob or rotary switch is drawn with (null: the built-in drawing)
        const Picture* pictureFor (const Control& control) const;

        // Reads a skin folder; null when it has no readable skin.xml
        static std::unique_ptr<Skin> load (const juce::File& folder);

        static juce::File skinsFolder();                // Documents\Wanderer\Skins
        static juce::StringArray available();           // the folders there that hold a skin.xml
        // Changes when a file of the skin is written again: the window then reads the skin anew
        static juce::int64 stampOf (const juce::File& folder)   { return skinlib::stampOf (folder); }
    };

    // The built-in look's places, in window units (the rack ear included)
    Place defaultPlace (const Control& control);
    Place defaultButtonPlace (int button);
    Place defaultLampPlace (int lamp);
    Place defaultDisplayPlace();

    // Writes the built-in look as a skin folder: every picture and a skin.xml with every place
    bool exportSkin (const Art& art, const juce::File& folder);
}
