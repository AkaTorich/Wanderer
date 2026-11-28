#include "skin.h"

#include "art.h"
#include "plugin/parameters.h"
#include "plugin/presets.h"

namespace wanderer::ui
{
    namespace
    {
        const char* const kLampIds[kNumLamps] = { "panel", "edit", "master", "midi", "lfo", "external" };
        const char* const kSwitchKinds[3] = { "blue", "red", "power" };

        juce::Image read (const juce::File& folder, const juce::String& name)
        {
            if (name.isEmpty())
                return {};
            const auto file = folder.getChildFile (name);
            if (! file.existsAsFile())
                return {};
            // kept as plain memory pictures: nothing of a skin lives in the graphics card
            auto image = juce::ImageFileFormat::loadFrom (file);
            if (image.isValid())
                image = juce::SoftwareImageType().convert (image);
            return image;
        }

        // A place written as its centre and size
        Place placeFrom (const juce::XmlElement& e, Place fallback)
        {
            const float w = (float) e.getDoubleAttribute ("w", fallback.getWidth());
            const float h = (float) e.getDoubleAttribute ("h", fallback.getHeight());
            const float x = (float) e.getDoubleAttribute ("x", fallback.getCentreX());
            const float y = (float) e.getDoubleAttribute ("y", fallback.getCentreY());
            return { x - w * 0.5f, y - h * 0.5f, w, h };
        }

        void writePlace (juce::XmlElement& e, Place place)
        {
            e.setAttribute ("x", juce::String (place.getCentreX(), 1));
            e.setAttribute ("y", juce::String (place.getCentreY(), 1));
            e.setAttribute ("w", juce::String (place.getWidth(), 1));
            e.setAttribute ("h", juce::String (place.getHeight(), 1));
        }

        bool save (const juce::Image& image, const juce::File& file)
        {
            file.deleteFile();
            juce::FileOutputStream stream (file);
            return stream.openedOk() && juce::PNGImageFormat().writeImageToStream (image, stream);
        }

        // A picture of one moving part, four pixels to a unit, on a clear ground
        template <typename Draw>
        juce::Image drawn (float w, float h, Draw&& draw)
        {
            constexpr float density = 4.0f;
            juce::Image image (juce::Image::ARGB, juce::roundToInt (w * density), juce::roundToInt (h * density), true,
                               juce::SoftwareImageType());
            juce::Graphics g (image);
            g.addTransform (juce::AffineTransform::scale (density));
            draw (g, juce::Rectangle<float> (0.0f, 0.0f, w, h));
            return image;
        }
    }

    Place defaultPlace (const Control& control)
    {
        const float x = control.x + (float) kEar;
        if (control.kind == Kind::Lever)
            return { x - kLeverWidth * 0.5f, control.y - kLeverHeight * 0.5f, kLeverWidth, kLeverHeight };
        const float r = capRadius (control.kind);
        return { x - r, control.y - r, r * 2.0f, r * 2.0f };
    }

    Place defaultButtonPlace (int button)
    {
        return { kButtonX[button] + (float) kEar - kButtonW * 0.5f, kButtonY - kButtonH * 0.5f, kButtonW, kButtonH };
    }

    Place defaultLampPlace (int lamp)
    {
        const float half = kLampRadius * 2.4f;
        return { kLampAt[lamp].x + (float) kEar - half, kLampAt[lamp].y - half, half * 2.0f, half * 2.0f };
    }

    Place defaultDisplayPlace()
    {
        return { kLcd.x + (float) kEar, kLcd.y, kLcd.w, kLcd.h };
    }

    const Picture* Skin::pictureFor (const Control& control) const
    {
        const auto own = controlPictures.find ((int) control.param);
        if (own != controlPictures.end() && own->second.valid())
            return &own->second;
        if (control.kind == Kind::Selector && selector.valid())
            return &selector;
        if (control.kind == Kind::BigKnob && bigKnob.valid())
            return &bigKnob;
        return knob.valid() ? &knob : nullptr;
    }

    juce::File Skin::skinsFolder()
    {
        return dataFolder().getChildFile ("Skins");
    }

    juce::StringArray Skin::available()
    {
        juce::StringArray names;
        for (const auto& folder : skinsFolder().findChildFiles (juce::File::findDirectories, false))
            if (folder.getChildFile ("skin.xml").existsAsFile())
                names.add (folder.getFileName());
        names.sort (true);
        return names;
    }

    juce::int64 Skin::stampOf (const juce::File& folder)
    {
        juce::int64 stamp = 0;
        for (const auto& file : folder.findChildFiles (juce::File::findFiles, false))
            stamp += file.getLastModificationTime().toMilliseconds() + file.getSize();
        return stamp;
    }

    std::unique_ptr<Skin> Skin::load (const juce::File& folder)
    {
        const auto xml = juce::parseXML (folder.getChildFile ("skin.xml"));
        if (xml == nullptr || ! xml->hasTagName ("skin"))
            return nullptr;

        auto skin = std::make_unique<Skin>();
        skin->folder = folder;
        skin->name = xml->getStringAttribute ("name", folder.getFileName());
        skin->width = (float) xml->getDoubleAttribute ("width", kWidth);
        skin->height = (float) xml->getDoubleAttribute ("height", kHeight);

        // what the skin does not name stays where the built-in look has it
        for (const auto& control : controls())
            skin->controlPlaces[(int) control.param] = defaultPlace (control);
        for (int i = 0; i < kNumButtons; ++i)
            skin->buttonPlaces[i] = defaultButtonPlace (i);
        for (int i = 0; i < kNumLamps; ++i)
            skin->lampPlaces[i] = defaultLampPlace (i);
        skin->displayPlace = defaultDisplayPlace();

        auto picture = [&] (const juce::XmlElement& e)
        {
            Picture p;
            p.image = read (folder, e.getStringAttribute ("image"));
            p.frames = juce::jmax (1, e.getIntAttribute ("frames", 1));
            return p;
        };

        for (auto* e : xml->getChildIterator())
        {
            if (e->hasTagName ("panel"))
            {
                skin->panel = read (folder, e->getStringAttribute ("image"));
                skin->panelOff = read (folder, e->getStringAttribute ("off"));
            }
            else if (e->hasTagName ("knob"))       skin->knob = picture (*e);
            else if (e->hasTagName ("bigknob"))    skin->bigKnob = picture (*e);
            else if (e->hasTagName ("selector"))   skin->selector = picture (*e);
            else if (e->hasTagName ("switch"))
            {
                for (int kind = 0; kind < 3; ++kind)
                    if (e->getStringAttribute ("kind") == kSwitchKinds[kind])
                    {
                        skin->switchOn[kind] = read (folder, e->getStringAttribute ("on"));
                        skin->switchOff[kind] = read (folder, e->getStringAttribute ("off"));
                    }
            }
            else if (e->hasTagName ("button"))
            {
                skin->buttonUp = read (folder, e->getStringAttribute ("up"));
                skin->buttonDown = read (folder, e->getStringAttribute ("down"));
            }
            else if (e->hasTagName ("lamp"))
            {
                skin->lampOn = read (folder, e->getStringAttribute ("on"));
                skin->lampOff = read (folder, e->getStringAttribute ("off"));
            }
            else if (e->hasTagName ("display"))
            {
                const Place d = skin->displayPlace;
                // the display is written by its corner, as a rectangle to fill
                skin->displayPlace = { (float) e->getDoubleAttribute ("x", d.getX()), (float) e->getDoubleAttribute ("y", d.getY()),
                                       (float) e->getDoubleAttribute ("w", d.getWidth()), (float) e->getDoubleAttribute ("h", d.getHeight()) };
                skin->displayGround = juce::Colour::fromString ("ff" + e->getStringAttribute ("ground", "#1a43dd").trimCharactersAtStart ("#"));
                skin->displayInk = juce::Colour::fromString ("ff" + e->getStringAttribute ("ink", "#eef5ff").trimCharactersAtStart ("#"));
                skin->displayOff = juce::Colour::fromString ("ff" + e->getStringAttribute ("off", "#8c948a").trimCharactersAtStart ("#"));
            }
            else if (e->hasTagName ("control"))
            {
                const auto id = e->getStringAttribute ("id");
                for (const auto& control : controls())
                    if (paramId (control.param) == id)
                    {
                        const int key = (int) control.param;
                        skin->controlPlaces[key] = placeFrom (*e, skin->controlPlaces[key]);
                        if (e->hasAttribute ("sweep"))
                            skin->controlSweeps[key] = (float) e->getDoubleAttribute ("sweep");
                        if (e->getStringAttribute ("image").isNotEmpty())
                            skin->controlPictures[key] = picture (*e);
                    }
            }
            else if (e->hasTagName ("press"))
            {
                for (int i = 0; i < kNumButtons; ++i)
                    if (e->getStringAttribute ("id") == buttonName (i))
                        skin->buttonPlaces[i] = placeFrom (*e, skin->buttonPlaces[i]);
            }
            else if (e->hasTagName ("light"))
            {
                for (int i = 0; i < kNumLamps; ++i)
                    if (e->getStringAttribute ("id") == kLampIds[i])
                        skin->lampPlaces[i] = placeFrom (*e, skin->lampPlaces[i]);
            }
        }
        return skin;
    }

    bool exportSkin (const Art& art, const juce::File& folder)
    {
        if (! folder.createDirectory())
            return false;

        Light on, off;
        on.brightness = 0.7f;
        off.power = false;

        // the built-in drawing, not a skin that may be on now
        Art plain;
        juce::ignoreUnused (art);

        bool ok = save (plain.backdrop (2.0f, on, true), folder.getChildFile ("panel.png"));
        ok = save (plain.backdrop (2.0f, off, true), folder.getChildFile ("panel_off.png")) && ok;

        auto knob = [&] (float radius)
        {
            return drawn (radius * 2.0f, radius * 2.0f, [&] (juce::Graphics& g, juce::Rectangle<float> area)
            {
                plain.drawKnobBody (g, area.getCentre(), radius);
                plain.drawPointer (g, area.getCentre(), radius, 0.0f);
            });
        };
        ok = save (knob (kKnobRadius), folder.getChildFile ("knob.png")) && ok;
        ok = save (knob (kBigKnobRadius), folder.getChildFile ("knob_big.png")) && ok;

        for (int kind = 0; kind < 3; ++kind)
            for (int upper = 0; upper < 2; ++upper)
                ok = save (drawn (kLeverWidth, kLeverHeight, [&] (juce::Graphics& g, juce::Rectangle<float> area)
                           { plain.drawLever (g, area, upper == 1, kind, on); }),
                           folder.getChildFile (juce::String ("switch_") + kSwitchKinds[kind] + (upper == 1 ? "_on.png" : "_off.png"))) && ok;

        for (int down = 0; down < 2; ++down)
            ok = save (drawn (kButtonW, kButtonH, [&] (juce::Graphics& g, juce::Rectangle<float> area)
                       { plain.drawButton (g, area, down == 1); }),
                       folder.getChildFile (down == 1 ? "button_down.png" : "button_up.png")) && ok;

        const float lampSide = kLampRadius * 4.8f;
        for (int lit = 0; lit < 2; ++lit)
            ok = save (drawn (lampSide, lampSide, [&] (juce::Graphics& g, juce::Rectangle<float> area)
                       { plain.drawLamp (g, area, (float) lit, on); }),
                       folder.getChildFile (lit == 1 ? "lamp_on.png" : "lamp_off.png")) && ok;

        juce::XmlElement xml ("skin");
        xml.setAttribute ("name", folder.getFileName());
        xml.setAttribute ("width", kWidth);
        xml.setAttribute ("height", kHeight);

        auto* panel = xml.createNewChildElement ("panel");
        panel->setAttribute ("image", "panel.png");
        panel->setAttribute ("off", "panel_off.png");
        auto* knobElement = xml.createNewChildElement ("knob");
        knobElement->setAttribute ("image", "knob.png");
        knobElement->setAttribute ("frames", 1);
        xml.createNewChildElement ("bigknob")->setAttribute ("image", "knob_big.png");
        for (int kind = 0; kind < 3; ++kind)
        {
            auto* e = xml.createNewChildElement ("switch");
            e->setAttribute ("kind", kSwitchKinds[kind]);
            e->setAttribute ("on", juce::String ("switch_") + kSwitchKinds[kind] + "_on.png");
            e->setAttribute ("off", juce::String ("switch_") + kSwitchKinds[kind] + "_off.png");
        }
        auto* button = xml.createNewChildElement ("button");
        button->setAttribute ("up", "button_up.png");
        button->setAttribute ("down", "button_down.png");
        auto* lamp = xml.createNewChildElement ("lamp");
        lamp->setAttribute ("on", "lamp_on.png");
        lamp->setAttribute ("off", "lamp_off.png");

        auto* display = xml.createNewChildElement ("display");
        const Place d = defaultDisplayPlace();
        display->setAttribute ("x", juce::String (d.getX(), 1));
        display->setAttribute ("y", juce::String (d.getY(), 1));
        display->setAttribute ("w", juce::String (d.getWidth(), 1));
        display->setAttribute ("h", juce::String (d.getHeight(), 1));
        display->setAttribute ("ground", "#1a43dd");
        display->setAttribute ("ink", "#eef5ff");
        display->setAttribute ("off", "#8c948a");

        for (const auto& control : controls())
        {
            auto* e = xml.createNewChildElement ("control");
            e->setAttribute ("id", paramId (control.param));
            writePlace (*e, defaultPlace (control));
            if (control.kind != Kind::Lever)
                e->setAttribute ("sweep", juce::String (sweepDegrees (control, isStepped (control.param)
                                                                                   ? (int) std::lround (details (control.param).max - details (control.param).min) + 1
                                                                                   : 0), 0));
        }
        for (int i = 0; i < kNumButtons; ++i)
        {
            auto* e = xml.createNewChildElement ("press");
            e->setAttribute ("id", buttonName (i));
            writePlace (*e, defaultButtonPlace (i));
        }
        for (int i = 0; i < kNumLamps; ++i)
        {
            auto* e = xml.createNewChildElement ("light");
            e->setAttribute ("id", kLampIds[i]);
            writePlace (*e, defaultLampPlace (i));
        }
        return xml.writeTo (folder.getChildFile ("skin.xml")) && ok;
    }
}
