// Wanderer: the host's parameters, made from the engine's list (src/engine/param_list.h) in its order.
#pragma once

#include "engine/params.h"
#include "vital/synth_parameters.h"

#include <juce_audio_processors/juce_audio_processors.h>

namespace wanderer
{
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    inline const vital::ValueDetails& details (int param)     { return *vital::Parameters::getDetails (param); }
    inline juce::String paramId (int param)                   { return details (param).name; }

    // A switch or a list (its value is a whole number), not a knob
    inline bool isStepped (int param)                         { return details (param).value_scale == vital::ValueDetails::kIndexed; }

    // The value as the display shows it: a position's name, or the knob's meaning (Hz, ms, octaves) where it has one
    juce::String valueText (int param, float value);

    // Not part of a preset: the tuning, the room controls and the global settings stay where they are when one loads
    bool storedInPreset (int param);

    // Reads every parameter at once for the engine (no locks: the host's atomics)
    class ParamReader
    {
    public:
        explicit ParamReader (juce::AudioProcessorValueTreeState& state);
        Patch read() const;
        float get (int param) const       { return values[(size_t) param]->load (std::memory_order_relaxed); }

    private:
        std::array<std::atomic<float>*, kNumParams> values {};
    };

    // Sets a parameter to a plain value and tells the host; nothing happens when it is already there
    void setParam (juce::AudioProcessorValueTreeState& state, int param, float value);
}
