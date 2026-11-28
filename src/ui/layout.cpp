#include "layout.h"

namespace wanderer::ui
{
    const std::vector<Control>& controls()
    {
        static const char* const kSources = "TRI|SQ|S+H|OSC 3|ON/MOD2|NOISE/PGM";
        static const char* const kDestinations = "PITCH|OSC 2|OSC 3|FILT.|WAVE|LFO/PGM";
        static const char* const kShapings = "FILT. ENV.|VELOCITY|PRESSURE|ON/PGM";
        static const char* const kOctaves = "32'|16'|8'|4'|2'|1'";
        static const char* const kOnOff = "ON|OFF";

        // the oscillators' four switches stand evenly under the three columns
        const float sw1 = kColOsc1 - 18.0f, sw2 = sw1 + 82.0f, sw3 = sw2 + 82.0f, sw4 = sw3 + 82.0f;

        static const std::vector<Control> all = {
            // ---- LFO
            { kLfoRate,          Kind::Knob,     kColLfo,       kRow2, "RATE",        Scale::LfoRate,   "" },
            { kLfoSync,          Kind::Selector, kColLfo,       kRow3, "LFO SYNC",    Scale::Places,    "OFF/EXT|MIDI|KB|ENV. GATE" },
            { kFineTune,         Kind::Knob,     kColLfo,       kRow4, "FINE TUNE",   Scale::Ticks,     "" },
            { kGlideRate,        Kind::Knob,     kColLfo,       kRow5, "GLIDE RATE",  Scale::ZeroToTen, "" },

            // ---- modulation busses: MOD WHEEL, then PEDAL/ON
            { kMwSource,         Kind::Selector, kColBus1,      kRow2, "SOURCE",      Scale::Places,    kSources },
            { kMwDestination,    Kind::Selector, kColBus1,      kRow3, "DESTINATION", Scale::Places,    kDestinations },
            { kMwShaping,        Kind::Selector, kColBus1,      kRow4, "SHAPING",     Scale::Places,    kShapings },
            { kMwAmount,         Kind::Knob,     kColBus1,      kRow5, "AMOUNT",      Scale::ZeroToTen, "" },
            { kPedalSource,      Kind::Selector, kColBus2,      kRow2, "SOURCE",      Scale::Places,    kSources },
            { kPedalDestination, Kind::Selector, kColBus2,      kRow3, "DESTINATION", Scale::Places,    kDestinations },
            { kPedalShaping,     Kind::Selector, kColBus2,      kRow4, "SHAPING",     Scale::Places,    kShapings },
            { kPedalAmount,      Kind::Knob,     kColBus2,      kRow5, "AMOUNT",      Scale::ZeroToTen, "" },

            // ---- oscillators
            { kOsc1Octave,       Kind::Selector, kColOsc1,      kRow3, "OCTAVE",      Scale::Places,    kOctaves },
            { kOsc1Wave,         Kind::Knob,     kColOsc1,      kRow4, "WAVE",        Scale::Wave,      "" },
            { kOsc2Frequency,    Kind::Knob,     kColOsc2,      kRow2, "FREQUENCY",   Scale::Frequency, "" },
            { kOsc2Octave,       Kind::Selector, kColOsc2,      kRow3, "OCTAVE",      Scale::Places,    kOctaves },
            { kOsc2Wave,         Kind::Knob,     kColOsc2,      kRow4, "WAVE",        Scale::Wave,      "" },
            { kOsc3Frequency,    Kind::Knob,     kColOsc3,      kRow2, "FREQUENCY",   Scale::Frequency, "" },
            { kOsc3Octave,       Kind::Selector, kColOsc3,      kRow3, "OCTAVE",      Scale::Places,    kOctaves },
            { kOsc3Wave,         Kind::Knob,     kColOsc3,      kRow4, "WAVE",        Scale::Wave,      "" },
            { kOscSync,          Kind::Lever,    sw1,           kRow5, "1-2 SYNC",    Scale::Places,    kOnOff },
            { kOscFm,            Kind::Lever,    sw2,           kRow5, "3-1 FM",      Scale::Places,    kOnOff },
            { kOsc3KbControl,    Kind::Lever,    sw3,           kRow5, "3 KB CONT",   Scale::Places,    kOnOff },
            { kOsc3Range,        Kind::Lever,    sw4,           kRow5, "3 FREQ",      Scale::Places,    "HI|LO" },

            // ---- mixer: a level and a switch for each of the five sources
            { kExternalLevel,    Kind::Knob,     kColMixKnob,   kRow1, "",            Scale::ZeroToTen, "" },
            { kExternalOn,       Kind::Lever,    kColMixLever,  kRow1, "",            Scale::Places,    "ON|" },
            { kOsc1Level,        Kind::Knob,     kColMixKnob,   kRow2, "",            Scale::ZeroToTen, "" },
            { kOsc1On,           Kind::Lever,    kColMixLever,  kRow2, "",            Scale::Places,    "ON|" },
            { kOsc2Level,        Kind::Knob,     kColMixKnob,   kRow3, "",            Scale::ZeroToTen, "" },
            { kOsc2On,           Kind::Lever,    kColMixLever,  kRow3, "",            Scale::Places,    "ON|" },
            { kOsc3Level,        Kind::Knob,     kColMixKnob,   kRow4, "",            Scale::ZeroToTen, "" },
            { kOsc3On,           Kind::Lever,    kColMixLever,  kRow4, "",            Scale::Places,    "ON|" },
            { kNoiseLevel,       Kind::Knob,     kColMixKnob,   kRow5, "",            Scale::ZeroToTen, "" },
            { kNoiseOn,          Kind::Lever,    kColMixLever,  kRow5, "",            Scale::Places,    "ON|" },

            // ---- filters
            { kCutoff,           Kind::BigKnob,  kColFilter,    kRow1, "CUTOFF",      Scale::Cutoff,    "" },
            { kSpacing,          Kind::Knob,     kColFilter,    kRow2, "SPACING",     Scale::Spacing,   "" },
            { kResonance,        Kind::Knob,     kColFilter,    kRow3, "RESONANCE",   Scale::ZeroToTen, "" },
            { kKbAmount,         Kind::Knob,     kColFilter,    kRow4, "KB CONT. AMNT", Scale::ZeroToTen, "" },
            { kFilterMode,       Kind::Lever,    kColFilter,    kRow5, "MODE",        Scale::Places,    "HP/LP|DUAL LP" },

            // ---- envelopes: filter, then volume
            { kFilterAttack,     Kind::Knob,     kColEnvFilter, kRow1, "ATTACK",      Scale::Time,      "" },
            { kFilterDecay,      Kind::Knob,     kColEnvFilter, kRow2, "DECAY",       Scale::Time,      "" },
            { kFilterSustain,    Kind::Knob,     kColEnvFilter, kRow3, "SUSTAIN",     Scale::ZeroToTen, "" },
            { kFilterRelease,    Kind::Knob,     kColEnvFilter, kRow4, "RELEASE",     Scale::Time,      "" },
            { kFilterEnvAmount,  Kind::Knob,     kColEnvFilter, kRow5, "AMOUNT TO FILTER", Scale::Bipolar5, "" },
            { kVolumeAttack,     Kind::Knob,     kColEnvVolume, kRow1, "ATTACK",      Scale::Time,      "" },
            { kVolumeDecay,      Kind::Knob,     kColEnvVolume, kRow2, "DECAY",       Scale::Time,      "" },
            { kVolumeSustain,    Kind::Knob,     kColEnvVolume, kRow3, "SUSTAIN",     Scale::ZeroToTen, "" },
            { kVolumeRelease,    Kind::Knob,     kColEnvVolume, kRow4, "RELEASE",     Scale::Time,      "" },
            { kEnvGate,          Kind::Lever,    kColEnvVolume, kRow5, "ENV. GATE",   Scale::Places,    "ON/EXT|KEYB." },

            // ---- output
            { kMasterVolume,     Kind::BigKnob,  kColOutput,    kRow1, "MASTER VOLUME", Scale::ZeroToTen, "" },
            { kHeadphoneVolume,  Kind::Knob,     kColOutput,    kRow2, "HEADPH. VOLUME", Scale::ZeroToTen, "" },
            { kPanelBrightness,  Kind::Knob,     kColOutput,    kRow4, "PANEL BRIGHTNESS", Scale::ZeroToTen, "" },
            { kPower,            Kind::Lever,    kColOutput,    kRow5, "POWER",       Scale::Places,    "I|O" },
        };
        return all;
    }
}
