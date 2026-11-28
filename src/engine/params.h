// Wanderer: the engine's numbers for the parameters and the plain block of values the engine reads.
#pragma once

#include <array>

namespace wanderer
{
    enum Param
    {
#define WANDERER_PARAM(Name, id, min, max, def, scale, units, display, lookup) k##Name,
#include "param_list.h"
#undef WANDERER_PARAM
        kNumParams
    };

    // Every parameter as the panel shows it (a knob's position, a switch's place)
    using Patch = std::array<float, kNumParams>;

    // The parameters' values on a fresh panel
    Patch defaultPatch();

    // What Pot Mapping and the programmable shapers can read or move: eight playing controls, then the panel knobs.
    // The order is the order of the menu lists (vital::strings::kControlPoint).
    enum ControlPoint
    {
        kPointPitchBend, kPointModWheel, kPointPressure, kPointVelocityAttack, kPointVelocityRelease,
        kPointMod1, kPointMod2, kPointKeyPitch,
        kFirstPanelPoint,
        kNumControlPoints = 39
    };

    // The parameter behind a panel control point (kFirstPanelPoint and up)
    inline Param controlPointParam (int point)
    {
        static const Param params[] = {
            kLfoRate, kGlideRate, kMwAmount, kPedalAmount,
            kOsc1Octave, kOsc1Wave, kOsc2Frequency, kOsc2Octave, kOsc2Wave, kOsc3Frequency, kOsc3Octave, kOsc3Wave,
            kExternalLevel, kOsc1Level, kOsc2Level, kOsc3Level, kNoiseLevel,
            kCutoff, kSpacing, kResonance, kKbAmount,
            kFilterAttack, kFilterDecay, kFilterSustain, kFilterRelease, kFilterEnvAmount,
            kVolumeAttack, kVolumeDecay, kVolumeSustain, kVolumeRelease, kMasterVolume
        };
        return params[point - kFirstPanelPoint];
    }

    // The range of a parameter (from the table)
    float paramMin (int param);
    float paramMax (int param);
}
