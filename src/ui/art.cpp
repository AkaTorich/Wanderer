#include "art.h"

#if __has_include (<WandererFonts.h>)
 #include <WandererFonts.h>
 #define WANDERER_HAS_FONTS 1
#endif

namespace wanderer::ui
{
    namespace
    {
        const juce::Colour kGlow (0xff1f6fff);
        const juce::Colour kPrint (0xfff1f1ee);         // the lettering with the light out: white print
        const juce::Colour kLitBright (0xffbfe0ff);     // and lit from behind: blue-white
        const juce::Colour kInk (0xff17181c);           // the words on the white plates
        constexpr float kPlateOpacity = 0.62f;          // how much of a plate is its own milky white
        const juce::Colour kDisplayBlue (0xff1a43dd);
        const juce::Colour kDisplayOff (0xff8c948a);    // the display's glass with the light out: grey-green
        const juce::Colour kDisplayInk (0xffeef5ff);

        constexpr float kLabelHeight = 9.5f, kSmallHeight = 7.6f, kTitleHeight = 12.5f;
        constexpr float kPi = juce::MathConstants<float>::pi;
        constexpr float kW = (float) kPanelWidth, kH = (float) kPanelHeight;

        // A point `radius` from the centre, `degrees` clockwise from twelve o'clock
        juce::Point<float> polar (juce::Point<float> centre, float radius, float degrees)
        {
            const float a = degrees * kPi / 180.0f;
            return { centre.x + radius * std::sin (a), centre.y - radius * std::cos (a) };
        }

        // A white plate with a word on it. `rightEnd`: the plate ends at x and runs left (the row's own tab);
        // otherwise it starts at x.
        struct Tab { const char* text; float x, y, w, h; bool rightEnd; };

        const std::vector<Tab>& tabs()
        {
            const float top = 8.0f, tall = 22.0f, low = 13.0f;
            const float envelopeMiddle = (kColEnvFilter + kColEnvVolume) * 0.5f;
            static const std::vector<Tab> all = {
                // the four right sections: a bar over each
                { "MIXER",        kSectionEdges[2] + 3.0f, top, kSectionEdges[3] - kSectionEdges[2] - 6.0f, tall, false },
                { "FILTERS",      kSectionEdges[3] + 3.0f, top, kSectionEdges[4] - kSectionEdges[3] - 6.0f, tall, false },
                { "ENVELOPES",    kSectionEdges[4] + 3.0f, top, kSectionEdges[5] - kSectionEdges[4] - 6.0f, tall, false },
                { "OUTPUT",       kSectionEdges[5] + 3.0f, top, kW - kSectionEdges[5] - 22.0f, tall, false },
                // the mixer's five sources, each at the right end of its row
                { "EXTERNAL",     kSectionEdges[3] - 2.0f, kRow1 - 64.0f, 78.0f, low, true },
                { "OSCILLATOR 1", kSectionEdges[3] - 2.0f, kRow2 - 64.0f, 100.0f, low, true },
                { "OSCILLATOR 2", kSectionEdges[3] - 2.0f, kRow3 - 64.0f, 100.0f, low, true },
                { "OSCILLATOR 3", kSectionEdges[3] - 2.0f, kRow4 - 64.0f, 100.0f, low, true },
                { "NOISE",        kSectionEdges[3] - 2.0f, kRow5 - 64.0f, 56.0f, low, true },
                // the two envelopes, the switches under the filters and the envelopes
                { "FILTER",       envelopeMiddle - 2.0f, 36.0f, 60.0f, low, true },
                { "VOLUME",       kSectionEdges[5] - 2.0f, 36.0f, 64.0f, low, true },
                { "MODE",         kSectionEdges[4] - 2.0f, 506.0f, 50.0f, low, true },
                { "ENV. GATE",    kSectionEdges[5] - 2.0f, 506.0f, 74.0f, low, true },
                // the two busses and the three oscillators
                { "MW",           kColBus1 - 90.0f, 172.0f, 26.0f, low, false },
                { "P",            kColBus2 - 90.0f, 172.0f, 15.0f, low, false },
                { "1",            kColOsc1 - 58.0f, 288.0f, 14.0f, 14.0f, false },
                { "2",            kColOsc2 - 58.0f, 172.0f, 14.0f, 14.0f, false },
                { "3",            kColOsc3 - 58.0f, 172.0f, 14.0f, 14.0f, false },
            };
            return all;
        }

        juce::Rectangle<float> tabArea (const Tab& tab)
        {
            return { tab.rightEnd ? tab.x - tab.w : tab.x, tab.y, tab.w, tab.h };
        }

        // A small wave picture for the WAVE scale: 0 triangle, 1 sawtooth, 2 square, 3 narrow pulse
        void waveIcon (juce::Graphics& g, int shape, juce::Point<float> at)
        {
            juce::Path p;
            const float w = 9.0f, h = 5.0f, x = at.x - w * 0.5f, top = at.y - h * 0.5f, bottom = at.y + h * 0.5f;
            switch (shape)
            {
                case 0:  p.startNewSubPath (x, bottom); p.lineTo (x + w * 0.25f, top); p.lineTo (x + w * 0.5f, bottom);
                         p.lineTo (x + w * 0.75f, top); p.lineTo (x + w, bottom); break;
                case 1:  p.startNewSubPath (x, bottom); p.lineTo (x + w * 0.5f, top); p.lineTo (x + w * 0.5f, bottom);
                         p.lineTo (x + w, top); p.lineTo (x + w, bottom); break;
                case 2:  p.startNewSubPath (x, bottom); p.lineTo (x, top); p.lineTo (x + w * 0.5f, top);
                         p.lineTo (x + w * 0.5f, bottom); p.lineTo (x + w, bottom); p.lineTo (x + w, top); break;
                default: p.startNewSubPath (x, bottom); p.lineTo (x, top); p.lineTo (x + w * 0.2f, top);
                         p.lineTo (x + w * 0.2f, bottom); p.lineTo (x + w, bottom); break;
            }
            g.strokePath (p, juce::PathStrokeType (1.1f));
        }

        // A disc of turned metal: the lathe's fine rings make the light fall across it as two bright fans
        // (towards the lamp and away from it) with darker quarters between.
        void turnedDisc (juce::Graphics& g, juce::Point<float> c, float radius, juce::Colour dark, juce::Colour bright,
                         float lampDegrees = -38.0f)
        {
            constexpr int slices = 96;
            for (int i = 0; i < slices; ++i)
            {
                const float from = (float) i * 360.0f / slices, to = (float) (i + 1) * 360.0f / slices + 0.6f;
                const float middle = (from + to) * 0.5f - lampDegrees;
                const float fan = std::pow (std::abs (std::cos (middle * kPi / 180.0f)), 4.0f);
                juce::Path slice;
                slice.startNewSubPath (c);
                slice.lineTo (polar (c, radius, from));
                slice.lineTo (polar (c, radius, to));
                slice.closeSubPath();
                g.setColour (dark.interpolatedWith (bright, fan));
                g.fillPath (slice);
            }
        }

        // A knob without its line: a black fluted skirt and a large cap of turned aluminium
        // `onPlate`: with the shadow the knob throws on the plate. The shadow reaches half a radius past the
        // knob and lies still, so it belongs to the panel's picture; a knob drawn as a picture of its own (one
        // that turns, cut to the knob's square) goes without it, or the square would show as a dark patch.
        void knobBody (juce::Graphics& g, juce::Point<float> c, float r, bool onPlate = true)
        {
            if (onPlate)
            {
                // the shadow it throws on the plate, down and to the right
                juce::ColourGradient shadow (juce::Colours::black.withAlpha (0.8f), c.x + 3.0f, c.y + 5.0f,
                                             juce::Colours::transparentBlack, c.x + 3.0f, c.y + 5.0f + r * 1.5f, true);
                g.setGradientFill (shadow);
                g.fillEllipse (c.x + 3.0f - r * 1.5f, c.y + 5.0f - r * 1.5f, r * 3.0f, r * 3.0f);
            }

            // the skirt: black, glossy, with shallow finger flutes round it
            juce::ColourGradient skirt (juce::Colour (0xff3c3e43), c.x - r * 0.45f, c.y - r * 0.6f,
                                        juce::Colour (0xff060607), c.x + r * 0.4f, c.y + r * 0.7f, true);
            g.setGradientFill (skirt);
            g.fillEllipse (c.x - r, c.y - r, r * 2.0f, r * 2.0f);
            for (int i = 0; i < 12; ++i)
            {
                const float a = (float) i * 30.0f + 15.0f;
                juce::Path flute;
                flute.startNewSubPath (polar (c, r * 0.72f, a));
                flute.lineTo (polar (c, r * 1.0f, a - 7.0f));
                flute.lineTo (polar (c, r * 1.0f, a + 7.0f));
                flute.closeSubPath();
                g.setColour (juce::Colours::black.withAlpha (0.55f));
                g.fillPath (flute);
                g.setColour (juce::Colours::white.withAlpha (0.10f));
                g.drawLine ({ polar (c, r * 0.74f, a + 9.0f), polar (c, r * 0.98f, a + 9.0f) }, 0.8f);
            }
            g.setColour (juce::Colours::black);
            g.drawEllipse (c.x - r, c.y - r, r * 2.0f, r * 2.0f, 1.2f);

            // the cap: aluminium turned on a lathe
            const float cap = r * 0.68f;
            turnedDisc (g, c, cap, juce::Colour (0xffa9adb3), juce::Colour (0xffffffff));
            g.setColour (juce::Colour (0xff101113));
            g.drawEllipse (c.x - cap, c.y - cap, cap * 2.0f, cap * 2.0f, 1.3f);
            g.setColour (juce::Colours::white.withAlpha (0.45f));
            g.drawEllipse (c.x - cap + 1.3f, c.y - cap + 1.3f, cap * 2.0f - 2.6f, cap * 2.0f - 2.6f, 0.6f);
        }

        // Painted sheet metal with a fine grain: `tone` is its grey, the same seed gives the same grain
        void paintedMetal (juce::Image& picture, juce::Rectangle<int> area, float tone, int seed, bool wood = false)
        {
            area = area.getIntersection (picture.getBounds());
            if (area.isEmpty())
                return;
            juce::Image::BitmapData pixels (picture, juce::Image::BitmapData::readWrite);
            juce::Random random (seed);
            const float h = (float) area.getHeight(), w = (float) area.getWidth();
            for (int y = area.getY(); y < area.getBottom(); ++y)
            {
                const float fromTop = (float) (y - area.getY()) / h;
                // a soft band of light across the upper part, as from a lamp over the rack
                const float sheen = std::exp (-std::pow ((fromTop - 0.2f) / 0.35f, 2.0f));
                const float rowTone = (random.nextFloat() - 0.5f) * (wood ? 26.0f : 2.0f);
                for (int x = area.getX(); x < area.getRight(); ++x)
                {
                    const float across = (float) (x - area.getX()) / w;
                    const float grain = (random.nextFloat() - 0.5f) * (wood ? 10.0f : 7.0f);
                    const float level = tone + sheen * 9.0f + rowTone + grain + 2.0f * std::sin (across * 7.0f + fromTop * 2.0f);
                    const int v = juce::jlimit (0, 255, (int) level);
                    if (wood)
                        pixels.setPixelColour (x, y, juce::Colour ((juce::uint8) juce::jmin (255, v + 58), (juce::uint8) (v * 0.66f), (juce::uint8) (v * 0.3f)));
                    else
                        pixels.setPixelColour (x, y, juce::Colour ((juce::uint8) v, (juce::uint8) juce::jmin (255, v + 3), (juce::uint8) juce::jmin (255, v + 9)));
                }
            }
        }

        // A plate of bright steel with a soft roll of light down it (a button's cap, a frame)
        void steel (juce::Graphics& g, juce::Rectangle<float> area, float corner, bool raised)
        {
            juce::ColourGradient metal (juce::Colour (raised ? 0xffe9edf2 : 0xff4b5058), area.getX(), area.getY(),
                                        juce::Colour (raised ? 0xff6f7680 : 0xff1c1e22), area.getX(), area.getBottom(), false);
            metal.addColour (0.35, juce::Colour (raised ? 0xffb9c0c9 : 0xff34373d));
            metal.addColour (0.55, juce::Colour (raised ? 0xfff5f8fb : 0xff2a2d32));
            g.setGradientFill (metal);
            g.fillRoundedRectangle (area, corner);
            g.setColour (juce::Colours::black.withAlpha (0.75f));
            g.drawRoundedRectangle (area, corner, 1.0f);
        }

        juce::Rectangle<float> leverArea (const Control& c)
        {
            return { c.x - kLeverWidth * 0.5f, c.y - kLeverHeight * 0.5f, kLeverWidth, kLeverHeight };
        }
    }

    Art::Art()
    {
       #if WANDERER_HAS_FONTS
        panelFace = juce::Typeface::createSystemTypefaceFor (wandererfonts::WandererPanel_ttf,
                                                             (size_t) wandererfonts::WandererPanel_ttfSize);
        displayFace = juce::Typeface::createSystemTypefaceFor (wandererfonts::WandererDisplay_ttf,
                                                               (size_t) wandererfonts::WandererDisplay_ttfSize);
       #endif
    }

    juce::Font Art::panelFont (float height) const
    {
        if (panelFace != nullptr)
            return juce::Font (juce::FontOptions (panelFace).withHeight (height));
        return juce::Font (juce::FontOptions (height, juce::Font::bold));
    }

    juce::Font Art::displayFont (float height) const
    {
        if (displayFace != nullptr)
            return juce::Font (juce::FontOptions (displayFace).withHeight (height));
        return juce::Font (juce::FontOptions (juce::Font::getDefaultMonospacedFontName(), height, juce::Font::bold));
    }

    juce::Colour Art::lit (const Light& light)
    {
        if (! light.power)
            return kPrint;
        return kPrint.interpolatedWith (kLitBright, light.brightness);
    }

    void Art::label (juce::Graphics& g, const juce::String& text, float x, float y, float height,
                     juce::Justification justification) const
    {
        g.setFont (panelFont (height));
        const float w = 170.0f;
        const float left = justification.testFlags (juce::Justification::left) ? x
                         : (justification.testFlags (juce::Justification::right) ? x - w : x - w * 0.5f);
        g.drawText (text, juce::Rectangle<float> (left, y - height * 0.6f, w, height * 1.2f), justification, false);
    }

    // The marks and words round one control
    void Art::drawScale (juce::Graphics& g, const Control& c) const
    {
        const juce::Point<float> centre (c.x, c.y);
        const float r = capRadius (c.kind);

        if (c.kind == Kind::Lever)
        {
            // the switch's name over it (MODE and ENV. GATE have a plate instead), its two positions beside it
            const auto words = juce::StringArray::fromTokens (c.places, "|", "");
            const juce::String name (c.label);
            if (name.isNotEmpty() && name != "MODE" && name != "ENV. GATE")
                label (g, name, c.x, c.y - kLeverHeight * 0.5f - 13.0f, kLabelHeight);
            if (c.param == kPower)
                return;
            const float beside = c.x + kLeverWidth * 0.5f + 7.0f;
            if (words.size() > 0 && words[0].isNotEmpty())
                label (g, words[0], beside, c.y - kLeverHeight * 0.5f + 7.0f, kSmallHeight, juce::Justification::centredLeft);
            if (words.size() > 1 && words[1].isNotEmpty())
                label (g, words[1], beside, c.y + kLeverHeight * 0.5f - 7.0f, kSmallHeight, juce::Justification::centredLeft);
            return;
        }

        const float tickIn = r + 4.0f, tickOut = r + kScaleGap, textAt = r + kScaleGap + 8.0f;
        auto tick = [&] (float place, float sweep, bool longer = false)
        {
            const float degrees = (place - 0.5f) * sweep;
            g.drawLine ({ polar (centre, tickIn, degrees), polar (centre, tickOut + (longer ? 1.5f : 0.0f), degrees) }, 1.1f);
        };
        auto number = [&] (float place, float sweep, const juce::String& text, float extra = 0.0f)
        {
            const float degrees = (place - 0.5f) * sweep;
            const auto at = polar (centre, textAt + extra, degrees);
            const auto justification = degrees < -12.0f ? juce::Justification::centredRight
                                     : (degrees > 12.0f ? juce::Justification::centredLeft : juce::Justification::centred);
            const float nudge = justification == juce::Justification::centredRight ? 4.0f
                              : (justification == juce::Justification::centredLeft ? -4.0f : 0.0f);
            label (g, text, at.x + nudge, at.y, kSmallHeight, justification);
        };

        if (juce::String (c.label).isNotEmpty())
            label (g, c.label, c.x, c.y - r - kScaleGap - 22.0f, kLabelHeight);

        switch (c.scale)
        {
            case Scale::Places:
            {
                const auto words = juce::StringArray::fromTokens (c.places, "|", "");
                const float sweep = 30.0f * (float) (words.size() - 1);
                for (int i = 0; i < words.size(); ++i)
                {
                    const float place = words.size() > 1 ? (float) i / (float) (words.size() - 1) : 0.5f;
                    tick (place, sweep);
                    number (place, sweep, words[i], -1.0f);
                }
                break;
            }
            case Scale::ZeroToTen:
            case Scale::Wave:
                for (int i = 0; i <= 10; ++i)
                {
                    tick ((float) i * 0.1f, 300.0f, i % 2 == 0);
                    if (i % 2 == 0)
                        number ((float) i * 0.1f, 300.0f, juce::String (i));
                }
                if (c.scale == Scale::Wave)
                {
                    // the four pure shapes at their places: the triangle and the narrow pulse beside the end
                    // numbers (not under them: the switches' line runs there), the other two outside the marks
                    static const float at[4] = { 0.0f, 1.0f / 3.0f, 2.0f / 3.0f, 1.0f };
                    for (int i = 0; i < 4; ++i)
                    {
                        auto where = polar (centre, textAt + 13.0f, (at[i] - 0.5f) * 300.0f);
                        if (i == 0 || i == 3)
                            where = polar (centre, textAt, (at[i] - 0.5f) * 300.0f).translated (i == 0 ? -17.0f : 19.0f, 0.0f);
                        waveIcon (g, i, where);
                    }
                }
                break;
            case Scale::Ticks:
                for (int i = 0; i <= 10; ++i)
                    tick ((float) i * 0.1f, 300.0f, i == 5);
                break;
            case Scale::LfoRate:
            {
                static const char* const marks[] = { ".2", ".4", ".8", "1.5", "3", "6", "12", "25", "50" };
                static const float hz[] = { 0.2f, 0.4f, 0.8f, 1.5f, 3.0f, 6.0f, 12.0f, 25.0f, 50.0f };
                for (int i = 0; i < 9; ++i)
                {
                    const float place = std::log (hz[i] / 0.2f) / std::log (250.0f);
                    tick (place, 300.0f);
                    number (place, 300.0f, marks[i]);
                }
                break;
            }
            case Scale::Frequency:
                for (int i = -7; i <= 7; ++i)
                {
                    const float place = (float) (i + 7) / 14.0f;
                    tick (place, 300.0f, i == 0);
                    if (std::abs (i) % 2 == 1)
                        number (place, 300.0f, (i > 0 ? "+" : "") + juce::String (i));
                }
                break;
            case Scale::Cutoff:
            {
                static const char* const marks[] = { "20", "60", "250", "1K", "4K", "12K" };
                for (int i = 0; i <= 10; ++i)
                    tick ((float) i * 0.1f, 300.0f, i % 2 == 0);
                for (int i = 0; i < 6; ++i)
                    number ((float) i * 0.2f, 300.0f, marks[i]);
                break;
            }
            case Scale::Spacing:
                for (int i = -3; i <= 3; ++i)
                {
                    const float place = (float) (i + 3) / 6.0f;
                    tick (place, 300.0f, i == 0);
                    if (i != 0)
                        number (place, 300.0f, (i > 0 ? "+" : "") + juce::String (i));
                }
                break;
            case Scale::Time:
            {
                static const char* const marks[] = { "1", "10", ".1", "1", "10" };
                for (int i = 0; i <= 8; ++i)
                    tick ((float) i / 8.0f, 300.0f, i % 2 == 0);
                for (int i = 0; i < 5; ++i)
                    number ((float) i * 0.25f, 300.0f, marks[i]);
                label (g, "MSEC", c.x - r - 6.0f, c.y + r + 9.0f, 6.4f, juce::Justification::centredRight);
                label (g, "SEC", c.x + r + 6.0f, c.y + r + 9.0f, 6.4f, juce::Justification::centredLeft);
                break;
            }
            case Scale::Bipolar5:
                for (int i = -5; i <= 5; ++i)
                {
                    const float place = (float) (i + 5) / 10.0f;
                    tick (place, 300.0f, i == 0);
                    if (i == -5 || i == 5 || i == 0)
                        number (place, 300.0f, (i > 0 ? "+" : "") + juce::String (i));
                }
                break;
        }
    }

    // Everything printed white on the plate, which the light behind shines through: drawn white here, coloured
    // and given its glow by backdrop()
    void Art::drawLettering (juce::Graphics& g) const
    {
        g.setColour (juce::Colours::white);

        // the lines between the sections
        for (int i = 0; i < 6; ++i)
        {
            const float x = kSectionEdges[i];
            const float top = i < 2 ? kLeftTop + 6.0f : 6.0f;
            g.fillRect (x - 0.8f, top, 1.6f, kH - top - 6.0f);
        }
        g.fillRect (6.0f, kLeftTop + 5.2f, kSectionEdges[2] - 6.0f, 1.6f);                    // under the display
        for (float y : { kRow2 - 58.0f, kRow3 - 58.0f, kRow4 - 58.0f, kRow5 - 58.0f })         // the mixer's rows
            g.fillRect (kSectionEdges[2], y - 0.8f, kSectionEdges[3] - kSectionEdges[2], 1.6f);
        g.fillRect (kSectionEdges[3], 512.0f - 0.8f, kSectionEdges[5] - kSectionEdges[3], 1.6f); // over MODE, AMOUNT, ENV. GATE
        g.fillRect (kSectionEdges[1], 520.0f - 0.8f, kSectionEdges[2] - kSectionEdges[1], 1.6f); // over the oscillators' switches
        g.fillRect (6.0f, 405.0f - 0.8f, kSectionEdges[0] - 6.0f, 1.6f);                      // between the LFO and the tuning
        g.fillRect (kSectionEdges[5], 290.0f - 0.8f, kW - 6.0f - kSectionEdges[5], 1.6f);
        g.fillRect (kSectionEdges[5], 400.0f - 0.8f, kW - 6.0f - kSectionEdges[5], 1.6f);
        g.fillRect ((kColEnvFilter + kColEnvVolume) * 0.5f - 0.8f, 36.0f, 1.6f, 476.0f);      // between the two envelopes

        // the plates: the name's bar, the buttons' plate, the titles (their words are printed dark later). They
        // are milky windows, not paint: half see-through, so the blue light behind them shows through
        g.setColour (juce::Colours::white.withAlpha (kPlateOpacity));
        g.fillRoundedRectangle (kHeader.x, kHeader.y, kHeader.w, kHeader.h, 8.0f);
        g.fillRoundedRectangle (kButtonPlate.x, kButtonPlate.y, kButtonPlate.w, kButtonPlate.h, 3.0f);
        for (const auto& tab : tabs())
            g.fillRoundedRectangle (tabArea (tab), tab.h > 15.0f ? 6.0f : 2.5f);
        g.setColour (juce::Colours::white);

        // the titles of the three left sections
        label (g, "LFO", 16.0f, 158.0f, kTitleHeight, juce::Justification::centredLeft);
        label (g, "MODULATION BUSSES", (kSectionEdges[0] + kSectionEdges[1]) * 0.5f, 158.0f, kTitleHeight);
        label (g, "OSCILLATORS", (kSectionEdges[1] + kSectionEdges[2]) * 0.5f, 158.0f, kTitleHeight);

        for (const auto& c : controls())
            drawScale (g, c);

        label (g, "MIDI", kLampAt[kLampMidi].x - 10.0f, kLampAt[kLampMidi].y, kSmallHeight, juce::Justification::centredRight);
        label (g, "HEADPHONES", kColOutput, 312.0f, kLabelHeight);

        // the maker's mark where oscillator 1 has no FREQUENCY knob: a wandering star on its orbit, in a white disc
        const juce::Point<float> mark (kColOsc1, kRow2 + 2.0f);
        g.fillEllipse (mark.x - 30.0f, mark.y - 30.0f, 60.0f, 60.0f);
    }

    // What is printed dark on the white plates
    void Art::drawTabText (juce::Graphics& g) const
    {
        g.setColour (kInk);
        for (const auto& tab : tabs())
        {
            g.setFont (panelFont (tab.h > 15.0f ? 13.5f : 8.6f));
            g.drawText (tab.text, tabArea (tab), juce::Justification::centred, false);
        }

        // the name on its bar
        g.setFont (panelFont (19.0f).withExtraKerningFactor (0.32f));
        g.drawText ("WANDERER", juce::Rectangle<float> (kHeader.x + 96.0f, kHeader.y, 340.0f, kHeader.h),
                    juce::Justification::centredLeft, false);
        g.setFont (panelFont (8.6f).withExtraKerningFactor (0.2f));
        g.drawText ("MONOPHONIC  SYNTHESIZER", juce::Rectangle<float> (kHeader.x + kHeader.w - 260.0f, kHeader.y, 244.0f, kHeader.h),
                    juce::Justification::centredRight, false);

        // the buttons' names, and the strokes that part the three groups
        for (int i = 0; i < kNumButtons; ++i)
        {
            g.setFont (panelFont (kSmallHeight));
            g.drawText (buttonName (i), juce::Rectangle<float> (kButtonX[i] - 40.0f, kButtonPlate.y + kButtonPlate.h - 14.0f, 80.0f, 10.0f),
                        juce::Justification::centred, false);
        }
        for (float x : { (kButtonX[2] + kButtonX[3]) * 0.5f, (kButtonX[4] + kButtonX[5]) * 0.5f })
            g.fillRect (x - 0.5f, kButtonPlate.y + 8.0f, 1.0f, kButtonPlate.h - 14.0f);

        // the mark: an orbit and its star, dark on the white disc
        const juce::Point<float> mark (kColOsc1, kRow2 + 2.0f);
        g.fillEllipse (mark.x - 9.0f, mark.y - 9.0f, 18.0f, 18.0f);
        juce::Path orbit;
        orbit.addEllipse (-23.0f, -9.0f, 46.0f, 18.0f);
        g.strokePath (orbit, juce::PathStrokeType (3.0f), juce::AffineTransform::rotation (-0.5f).translated (mark.x, mark.y));
        const auto star = polar (mark, 21.5f, 64.0f);
        g.fillEllipse (star.x - 4.0f, star.y - 4.0f, 8.0f, 8.0f);
    }

    // The parts with a body: knobs, the seats of switches and buttons, the display's frame, the socket
    void Art::drawHardware (juce::Graphics& g, const Light& light, bool bare) const
    {
        juce::ignoreUnused (light);

        for (const auto& c : controls())
        {
            if (c.kind != Kind::Lever && bare)
                continue;
            if (c.kind == Kind::Lever)
            {
                // the switch's black collar, set into the plate
                const auto area = leverArea (c).expanded (3.5f);
                g.setColour (juce::Colours::black.withAlpha (0.5f));
                g.fillRoundedRectangle (area.translated (1.5f, 2.5f), 3.0f);
                g.setColour (juce::Colour (0xff08080a));
                g.fillRoundedRectangle (area, 3.0f);
                g.setColour (juce::Colour (0xff3a3c42));
                g.drawRoundedRectangle (area, 3.0f, 1.0f);
            }
            else
                knobBody (g, { c.x, c.y }, capRadius (c.kind));
        }

        for (int i = 0; i < kNumButtons; ++i)
        {
            const juce::Rectangle<float> seat (kButtonX[i] - kButtonW * 0.5f - 2.5f, kButtonY - kButtonH * 0.5f - 2.5f,
                                               kButtonW + 5.0f, kButtonH + 5.0f);
            g.setColour (juce::Colour (0xff060607));
            g.fillRoundedRectangle (seat, 3.0f);
        }

        // the lamps' dark seats
        for (int i = 0; i < kNumLamps; ++i)
        {
            const float r = kLampRadius + 2.0f;
            g.setColour (juce::Colour (0xff050506));
            g.fillEllipse (kLampAt[i].x - r, kLampAt[i].y - r, r * 2.0f, r * 2.0f);
        }

        // the display's window: a dark surround, the glass set a little back in it
        const juce::Rectangle<float> frame (kLcd.x - 6.0f, kLcd.y - 6.0f, kLcd.w + 12.0f, kLcd.h + 12.0f);
        g.setColour (juce::Colour (0xff0b0c0e));
        g.fillRoundedRectangle (frame, 3.0f);
        g.setColour (juce::Colours::white.withAlpha (0.18f));
        g.drawRoundedRectangle (frame, 3.0f, 1.0f);

        // the headphone socket: a steel nut round a dark hole
        const juce::Point<float> socket (kColOutput, kRow3);
        juce::Path nut;
        nut.addPolygon (socket, 6, 16.0f, 0.0f);
        g.setColour (juce::Colours::black.withAlpha (0.6f));
        g.fillPath (nut, juce::AffineTransform::translation (2.0f, 3.0f));
        juce::ColourGradient metal (juce::Colour (0xffe3e7ec), socket.x - 8.0f, socket.y - 10.0f,
                                    juce::Colour (0xff596069), socket.x + 8.0f, socket.y + 12.0f, false);
        g.setGradientFill (metal);
        g.fillPath (nut);
        turnedDisc (g, socket, 10.5f, juce::Colour (0xff8d939b), juce::Colour (0xfff4f6f8));
        g.setColour (juce::Colours::black);
        g.fillEllipse (socket.x - 6.5f, socket.y - 6.5f, 13.0f, 13.0f);
    }

    juce::Image Art::backdrop (float scale, const Light& light, bool bare) const
    {
        if (skin != nullptr && skin->panel.isValid())
        {
            // a skin: its picture of the panel, brought to the window's size once
            const auto& source = (! light.power && skin->panelOff.isValid()) ? skin->panelOff : skin->panel;
            const int sw = juce::jmax (1, juce::roundToInt (skin->width * scale));
            const int sh = juce::jmax (1, juce::roundToInt (skin->height * scale));
            juce::Image picture (juce::Image::RGB, sw, sh, true, juce::SoftwareImageType());
            juce::Graphics sg (picture);
            sg.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
            sg.drawImage (source, juce::Rectangle<float> (0.0f, 0.0f, (float) sw, (float) sh));
            if (! light.power && ! skin->panelOff.isValid())
                sg.fillAll (juce::Colours::black.withAlpha (0.45f));
            return picture;
        }

        const int w = juce::jmax (1, juce::roundToInt ((float) kWidth * scale));
        const int h = juce::jmax (1, juce::roundToInt ((float) kHeight * scale));
        // panel units to the picture's pixels: the plate begins after the left ear
        const auto transform = juce::AffineTransform::translation ((float) kEar, 0.0f).scaled (scale);
        const auto whole = juce::AffineTransform::scale (scale);
        juce::Image picture (juce::Image::RGB, w, h, true, juce::SoftwareImageType());
        juce::Image lettering (juce::Image::ARGB, w, h, true, juce::SoftwareImageType());

        {
            juce::Graphics lg (lettering);
            lg.addTransform (transform);
            drawLettering (lg);
        }

        // the metal: the ears a shade darker than the plate, the wooden strip under them
        const int ear = juce::roundToInt ((float) kEar * scale), plateBottom = juce::roundToInt (kH * scale);
        paintedMetal (picture, { 0, 0, w, plateBottom }, 44.0f, 0x57414e44);
        paintedMetal (picture, { ear, 0, w - 2 * ear, plateBottom }, 58.0f, 0x57414e45);
        paintedMetal (picture, { ear - 2, plateBottom, w - 2 * ear + 4, h - plateBottom }, 128.0f, 0x57414e46, true);

        juce::Graphics g (picture);
        {
            juce::Graphics::ScopedSaveState state (g);
            g.addTransform (whole);
            const float W = (float) kWidth, e = (float) kEar;
            // under the ears' level there is nothing: the wall behind the rack
            g.setColour (juce::Colours::black);
            g.fillRect (0.0f, kH, e - 2.0f, (float) kWood);
            g.fillRect (W - e + 2.0f, kH, e - 2.0f, (float) kWood);

            // the plate stands a little proud of the ears: light on its left and top edges, shade to the right
            g.setColour (juce::Colours::white.withAlpha (0.22f));
            g.fillRect (e, 0.0f, kW, 1.2f);
            g.fillRect (e, 0.0f, 1.2f, kH);
            g.fillRect (0.0f, 0.0f, W, 1.0f);
            g.setColour (juce::Colours::black.withAlpha (0.65f));
            g.fillRect (e + kW - 1.6f, 0.0f, 1.6f, kH);
            g.fillRect (e - 2.0f, 0.0f, 2.0f, kH);
            g.fillRect (W - e, 0.0f, 2.5f, kH);
            g.fillRect (0.0f, kH - 1.5f, W, 1.5f);

            // each ear: two slots for the rack screws
            for (float x : { e * 0.5f, W - e * 0.5f })
                for (float y : { 92.0f, kH - 92.0f })
                {
                    g.setColour (juce::Colours::black.withAlpha (0.55f));
                    g.fillRoundedRectangle (x - 12.5f, y - 8.0f, 25.0f, 16.0f, 8.0f);
                    g.setColour (juce::Colour (0xff010102));
                    g.fillRoundedRectangle (x - 11.0f, y - 6.5f, 22.0f, 13.0f, 6.5f);
                    g.setColour (juce::Colours::white.withAlpha (0.2f));
                    g.drawRoundedRectangle (x - 11.5f, y - 7.0f, 23.0f, 14.0f, 7.0f, 0.8f);
                }
        }

        if (light.power && light.brightness > 0.01f)
        {
            // the glow: the lettering made soft and laid under itself
            auto soft = lettering.rescaled (juce::jmax (1, w / 3), juce::jmax (1, h / 3), juce::Graphics::mediumResamplingQuality);
            juce::ImageConvolutionKernel blur (7);
            blur.createGaussianBlur (2.2f);
            blur.applyToImage (soft, soft, soft.getBounds());
            g.setColour (kGlow.withAlpha (juce::jlimit (0.0f, 1.0f, light.brightness)));
            for (int pass = 0; pass < 2; ++pass)
                g.drawImage (soft, juce::Rectangle<float> (0.0f, 0.0f, (float) w, (float) h), juce::RectanglePlacement::stretchToFit, true);
        }
        g.setColour (lit (light));
        g.drawImageAt (lettering, 0, 0, true);

        g.addTransform (transform);
        drawTabText (g);
        drawHardware (g, light, bare);
        return picture;
    }

    void Art::drawKnobBody (juce::Graphics& g, juce::Point<float> centre, float radius) const
    {
        // the knob alone, for a picture of its own: no shadow on a plate that is not there
        knobBody (g, centre, radius, false);
    }

    void Art::drawKnob (juce::Graphics& g, juce::Rectangle<float> area, const Control& control, float degrees, float place) const
    {
        const Picture* picture = skin != nullptr ? skin->pictureFor (control) : nullptr;
        if (picture == nullptr)
        {
            // built-in: the body is part of the panel's still picture, only the line turns
            if (skin != nullptr)
                knobBody (g, area.getCentre(), area.getWidth() * 0.5f, false);
            drawPointer (g, area.getCentre(), area.getWidth() * 0.5f, degrees);
            return;
        }

        g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
        const auto& image = picture->image;
        if (picture->frames > 1)
        {
            // a strip of frames, top to bottom
            const int frameHeight = image.getHeight() / picture->frames;
            const int frame = juce::jlimit (0, picture->frames - 1, juce::roundToInt (place * (float) (picture->frames - 1)));
            g.drawImage (image, juce::roundToInt (area.getX()), juce::roundToInt (area.getY()),
                         juce::roundToInt (area.getWidth()), juce::roundToInt (area.getHeight()),
                         0, frame * frameHeight, image.getWidth(), frameHeight);
            return;
        }
        // one picture pointing straight up, turned about its middle
        const auto fit = juce::AffineTransform::scale (area.getWidth() / (float) image.getWidth(), area.getHeight() / (float) image.getHeight())
                             .translated (area.getX(), area.getY())
                             .rotated (degrees * kPi / 180.0f, area.getCentreX(), area.getCentreY());
        g.drawImageTransformed (image, fit);
    }

    void Art::drawPointer (juce::Graphics& g, juce::Point<float> centre, float radius, float degrees) const
    {
        // the white line on the black skirt, and its fine continuation scribed across the cap
        g.setColour (juce::Colour (0xfff7f8f9));
        g.drawLine ({ polar (centre, radius * 0.70f, degrees), polar (centre, radius * 0.99f, degrees) }, juce::jmax (1.6f, radius * 0.13f));
        g.setColour (juce::Colour (0xff2b2d31).withAlpha (0.55f));
        g.drawLine ({ polar (centre, radius * 0.30f, degrees), polar (centre, radius * 0.66f, degrees) }, juce::jmax (1.0f, radius * 0.06f));
    }

    void Art::drawLever (juce::Graphics& g, juce::Rectangle<float> area, bool upper, int tint, const Light& light) const
    {
        juce::ignoreUnused (light);
        if (skin != nullptr && skin->switchOn[tint].isValid() && skin->switchOff[tint].isValid())
        {
            g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
            g.drawImage (upper ? skin->switchOn[tint] : skin->switchOff[tint], area);
            return;
        }
        const juce::Colour base = tint == 0 ? juce::Colour (0xff1d63c8) : (tint == 1 ? juce::Colour (0xffcf2a22) : juce::Colour (0xff1a1b1e));
        const float corner = area.getWidth() * 0.08f;
        const auto top = area.withHeight (area.getHeight() * 0.5f);
        const auto bottom = area.withTrimmedTop (area.getHeight() * 0.5f);

        // a rocker: the end that is pressed in lies in shade, the end that stands out catches the light
        auto half = [&] (juce::Rectangle<float> r, bool out, bool upperHalf)
        {
            const juce::Colour lightEnd = out ? base.brighter (0.55f) : base.darker (0.55f);
            const juce::Colour darkEnd = out ? base.darker (0.1f) : base.darker (0.8f);
            // each half slopes away from the middle ridge
            juce::ColourGradient slope (upperHalf ? lightEnd : darkEnd, r.getX(), r.getY(),
                                        upperHalf ? darkEnd : lightEnd, r.getX(), r.getBottom(), false);
            g.setGradientFill (slope);
            g.fillRoundedRectangle (r, corner);
            if (out)
            {
                g.setColour (juce::Colours::white.withAlpha (tint == 2 ? 0.25f : 0.5f));
                g.fillRect (r.reduced (3.0f, 0.0f).withHeight (1.2f).withY (upperHalf ? r.getY() + 2.0f : r.getBottom() - 3.2f));
            }
        };
        half (top.reduced (1.0f, 0.5f), upper, true);
        half (bottom.reduced (1.0f, 0.5f), ! upper, false);
        g.setColour (juce::Colours::black.withAlpha (0.55f));
        g.fillRect (area.getX() + 1.0f, area.getCentreY() - 0.8f, area.getWidth() - 2.0f, 1.6f);
        g.setColour (juce::Colours::white.withAlpha (0.12f));
        g.fillRect (area.getX() + 1.0f, area.getY() + 1.0f, 1.0f, area.getHeight() - 2.0f);

        if (tint == 2)
        {
            // POWER: the line and the ring moulded into the rocker
            g.setColour (juce::Colour (0xffe9eaec));
            const float cx = area.getCentreX(), s = area.getWidth() * 0.16f;
            g.fillRect (cx - s * 0.22f, top.getCentreY() - s, s * 0.44f, s * 2.0f);
            g.drawEllipse (cx - s, bottom.getCentreY() - s, s * 2.0f, s * 2.0f, juce::jmax (1.0f, s * 0.35f));
        }
    }

    void Art::drawButton (juce::Graphics& g, juce::Rectangle<float> area, bool down) const
    {
        if (skin != nullptr && skin->buttonUp.isValid() && skin->buttonDown.isValid())
        {
            g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
            g.drawImage (down ? skin->buttonDown : skin->buttonUp, area);
            return;
        }
        // a black cap: pressed, it sinks and loses its shine
        const float corner = area.getHeight() * 0.12f;
        const auto cap = area.reduced (down ? 1.8f : 0.6f);
        juce::ColourGradient face (juce::Colour (down ? 0xff1b1c1f : 0xff4a4c52), cap.getX(), cap.getY(),
                                   juce::Colour (down ? 0xff0c0c0e : 0xff131416), cap.getX(), cap.getBottom(), false);
        g.setGradientFill (face);
        g.fillRoundedRectangle (cap, corner);
        if (! down)
        {
            g.setColour (juce::Colours::white.withAlpha (0.3f));
            g.fillRect (cap.reduced (4.0f, 0.0f).withHeight (1.0f).translated (0.0f, 2.0f));
        }
    }

    void Art::drawLamp (juce::Graphics& g, juce::Rectangle<float> area, float level, const Light& light) const
    {
        level = light.power ? juce::jlimit (0.0f, 1.0f, level) : 0.0f;
        if (skin != nullptr && skin->lampOn.isValid() && skin->lampOff.isValid())
        {
            g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
            g.drawImage (skin->lampOff, area);
            if (level > 0.0f)
            {
                g.setOpacity (level);
                g.drawImage (skin->lampOn, area);
                g.setOpacity (1.0f);
            }
            return;
        }
        // a red lamp behind a round lens
        const auto centre = area.getCentre();
        const float r = area.getWidth() * 0.2f;
        if (level > 0.0f)
        {
            juce::ColourGradient halo (juce::Colour (0xffff3a2a).withAlpha (0.75f * level), centre.x, centre.y,
                                       juce::Colours::transparentBlack, centre.x, centre.y + area.getWidth() * 0.5f, true);
            g.setGradientFill (halo);
            g.fillEllipse (area);
        }
        juce::ColourGradient lens (juce::Colour (0xff5a1512).interpolatedWith (juce::Colour (0xffffb8a8), level), centre.x - r * 0.3f, centre.y - r * 0.4f,
                                   juce::Colour (0xff2c0706).interpolatedWith (juce::Colour (0xffff2a1c), level), centre.x + r * 0.5f, centre.y + r * 0.8f, true);
        g.setGradientFill (lens);
        g.fillEllipse (centre.x - r, centre.y - r, r * 2.0f, r * 2.0f);
        g.setColour (juce::Colours::white.withAlpha (0.35f));
        g.fillEllipse (centre.x - r * 0.5f, centre.y - r * 0.6f, r * 0.5f, r * 0.4f);
    }

    void Art::drawDisplay (juce::Graphics& g, juce::Rectangle<float> area, const juce::StringArray& lines,
                           int highlight, int cursor, const Light& light) const
    {
        const juce::Colour blue = skin != nullptr ? skin->displayGround : kDisplayBlue;
        const juce::Colour ink = skin != nullptr ? skin->displayInk : kDisplayInk;
        const juce::Colour ground = light.power ? blue.darker (0.6f).interpolatedWith (blue, 0.3f + 0.7f * light.brightness)
                                                : (skin != nullptr ? skin->displayOff : kDisplayOff);
        g.setColour (ground);
        g.fillRect (area);
        // the glass: a faint reflection across its top
        g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.14f), area.getX(), area.getY(),
                                                 juce::Colours::transparentWhite, area.getX(), area.getY() + area.getHeight() * 0.45f, false));
        g.fillRect (area);
        if (! light.power)
            return;

        const float margin = area.getHeight() * 0.07f;
        const auto inner = area.reduced (margin * 1.4f, margin);
        const float rowHeight = inner.getHeight() / 4.0f;
        const float cell = inner.getWidth() / 20.0f;
        // A dot letter with its own gap is 0.722 of the font's height wide (tools/FontMaker/DotMatrix.cs).
        // It is set smaller than its cell, so a clear strip of the ground stays between neighbours.
        g.setFont (displayFont (juce::jmin (rowHeight * 0.92f, cell * 0.86f / 0.722f)));

        for (int row = 0; row < 4 && row < lines.size(); ++row)
        {
            const float y = inner.getY() + rowHeight * (float) row;
            const bool wholeRow = row == highlight && cursor < 0;
            if (wholeRow)
            {
                g.setColour (ink);
                g.fillRect (inner.getX() - 1.0f, y, inner.getWidth() + 2.0f, rowHeight);
            }
            const juce::String text = lines[row].substring (0, 20);
            for (int i = 0; i < text.length(); ++i)
            {
                const juce::Rectangle<float> box (inner.getX() + cell * (float) i, y, cell, rowHeight);
                const bool inverted = wholeRow || (row == highlight && i == cursor);
                if (inverted && ! wholeRow)
                {
                    g.setColour (ink);
                    g.fillRect (box);
                }
                g.setColour (inverted ? ground : ink);
                // a wider box than the cell: drawText drops a letter that does not fit its box
                g.drawText (text.substring (i, i + 1), box.expanded (cell, 0.0f), juce::Justification::centred, false);
            }
        }
    }
}
