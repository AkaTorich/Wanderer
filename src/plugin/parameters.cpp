#include "parameters.h"

#include "engine/calibration.h"

namespace wanderer
{
    namespace
    {
        int stringCount (const vital::ValueDetails& d) { return (int) std::lround (d.max - d.min) + 1; }

        juce::String timeText (float seconds)
        {
            if (seconds < 1.0f)
                return juce::String (seconds * 1000.0f, seconds < 0.01f ? 1 : 0) + " ms";
            return juce::String (seconds, 2) + " s";
        }

        juce::String hertzText (float hz)
        {
            if (hz >= 1000.0f)
                return juce::String (hz / 1000.0f, 2) + " kHz";
            return juce::String (hz, hz < 10.0f ? 2 : (hz < 100.0f ? 1 : 0)) + " Hz";
        }
    }

    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
    {
        juce::AudioProcessorValueTreeState::ParameterLayout layout;
        for (int i = 0; i < kNumParams; ++i)
        {
            const auto& d = details (i);
            const juce::ParameterID id (d.name, 1);

            if (d.value_scale != vital::ValueDetails::kIndexed)
            {
                layout.add (std::make_unique<juce::AudioParameterFloat> (
                    id, d.display_name, juce::NormalisableRange<float> (d.min, d.max), d.default_value,
                    juce::AudioParameterFloatAttributes().withStringFromValueFunction (
                        [i] (float value, int) { return valueText (i, value); })));
            }
            else if (d.string_lookup != nullptr)
            {
                juce::StringArray names;
                for (int k = 0; k < stringCount (d); ++k)
                    names.add (d.string_lookup[k]);
                layout.add (std::make_unique<juce::AudioParameterChoice> (id, d.display_name, names,
                                                                          (int) std::lround (d.default_value)));
            }
            else
            {
                layout.add (std::make_unique<juce::AudioParameterInt> (id, d.display_name, (int) std::lround (d.min),
                                                                       (int) std::lround (d.max),
                                                                       (int) std::lround (d.default_value)));
            }
        }
        return layout;
    }

    juce::String valueText (int param, float value)
    {
        const auto& d = details (param);
        if (d.value_scale == vital::ValueDetails::kIndexed)
        {
            const int index = (int) std::lround (value);
            if (d.string_lookup != nullptr)
                return d.string_lookup[juce::jlimit (0, stringCount (d) - 1, index - (int) std::lround (d.min))];
            return juce::String (index);
        }

        switch (param)
        {
            case kLfoRate:          return hertzText (cal::lfoHz (value));
            case kCutoff:           return hertzText (cal::cutoffHz (value));
            case kFilterAttack: case kFilterDecay: case kFilterRelease:
            case kVolumeAttack: case kVolumeDecay: case kVolumeRelease:
                                    return timeText (cal::envelopeSeconds (value));
            // the time it takes to move an octave
            case kGlideRate:        return value <= 0.0f ? juce::String ("Off")
                                                         : timeText (cal::glideSecondsPerOctave (value)) + "/oct";
            case kSpacing:          return juce::String (value, 2) + " oct";
            case kFineTune: case kOsc2Frequency: case kOsc3Frequency:
                                    return (value > 0.0f ? "+" : "") + juce::String (value, 2) + " st";
            default: break;
        }
        return juce::String (value, 2);
    }

    bool storedInPreset (int param)
    {
        // a preset keeps what makes the sound and what is played (FINE TUNE and KEY TRANSPOSE too, so a preset handed
        // on plays in the same key); the headphones' level, the panel's light and POWER are the room's, not the sound's
        switch (param)
        {
            case kHeadphoneVolume: case kPanelBrightness: case kPower:
                return false;
            default:
                return true;
        }
    }

    ParamReader::ParamReader (juce::AudioProcessorValueTreeState& state)
    {
        for (int i = 0; i < kNumParams; ++i)
            values[(size_t) i] = state.getRawParameterValue (paramId (i));
    }

    Patch ParamReader::read() const
    {
        Patch patch;
        for (int i = 0; i < kNumParams; ++i)
            patch[(size_t) i] = values[(size_t) i]->load (std::memory_order_relaxed);
        return patch;
    }

    void setParam (juce::AudioProcessorValueTreeState& state, int param, float value)
    {
        if (auto* parameter = state.getParameter (paramId (param)))
        {
            const float normalised = parameter->convertTo0to1 (juce::jlimit (details (param).min, details (param).max, value));
            if (std::abs (parameter->getValue() - normalised) > 1.0e-7f)
            {
                parameter->beginChangeGesture();
                parameter->setValueNotifyingHost (normalised);
                parameter->endChangeGesture();
            }
        }
    }
}
