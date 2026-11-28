// Wanderer: the factory banks, every sound written out as its own recipe (factory_bass.cpp, factory_rolling.cpp,
// factory_lead.cpp, factory_hard_lead.cpp, factory_pluck.cpp, factory_pad.cpp, factory_effects.cpp,
// factory_percussion.cpp, factory_psy_leads_*.cpp, factory_psy_effects_*.cpp). factory_presets.cpp names the banks
// and puts them in order. The octave switches follow the instrument: 4' sounds at the MIDI pitch, 8' an octave
// under it.
#pragma once

#include "preset_maker.h"

namespace wanderer
{
    std::vector<Preset> bassSounds();
    std::vector<Preset> rollingBassSounds();
    std::vector<Preset> leadSounds();
    std::vector<Preset> hardLeadSounds();
    std::vector<Preset> pluckSounds();
    std::vector<Preset> padSounds();
    std::vector<Preset> effectSounds();
    std::vector<Preset> percussionSounds();

    // the bank of 128 leads, in two files of sixty-four
    std::vector<Preset> psyLeadSoundsOne();
    std::vector<Preset> psyLeadSoundsTwo();
    inline std::vector<Preset> psyLeadSounds()
    {
        auto sounds = psyLeadSoundsOne();
        const auto more = psyLeadSoundsTwo();
        sounds.insert (sounds.end(), more.begin(), more.end());
        return sounds;
    }

    // the bank of 128 effects, in two files of sixty-four
    std::vector<Preset> psyEffectSoundsOne();
    std::vector<Preset> psyEffectSoundsTwo();
    inline std::vector<Preset> psyEffectSounds()
    {
        auto sounds = psyEffectSoundsOne();
        const auto more = psyEffectSoundsTwo();
        sounds.insert (sounds.end(), more.begin(), more.end());
        return sounds;
    }
}
