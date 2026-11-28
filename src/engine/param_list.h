// Wanderer: every parameter of the synth, once. The table of parameters (src/vital/synth_parameters.cpp), the
// engine's numbers for them (params.h) and the host's parameter list (src/plugin/parameters.cpp) are all made from
// this list, in this order. New parameters go to the end: hosts remember parameters by their place.
//
// WANDERER_PARAM(Name, "id", min, max, default, scale, "units", "Display name", strings)
//   scale:   kLinear for knobs (the value is the knob's position as printed on the panel), kIndexed for switches
//   strings: the names of a switch's positions, or nullptr

// ---- front panel: LFO
WANDERER_PARAM(LfoRate,          "lfo_rate",            0.0f, 10.0f, 5.0f,  kLinear,  "",    "LFO Rate", nullptr)
WANDERER_PARAM(LfoSync,          "lfo_sync",            0.0f, 3.0f,  0.0f,  kIndexed, "",    "LFO Sync", strings::kLfoSync)
WANDERER_PARAM(FineTune,         "fine_tune",          -2.0f, 2.0f,  0.0f,  kLinear,  "st",  "Fine Tune", nullptr)
WANDERER_PARAM(GlideRate,        "glide_rate",          0.0f, 10.0f, 0.0f,  kLinear,  "",    "Glide Rate", nullptr)

// ---- front panel: modulation busses
WANDERER_PARAM(MwSource,         "mw_source",           0.0f, 5.0f,  0.0f,  kIndexed, "",    "Mod Wheel Source", strings::kBusSource)
WANDERER_PARAM(MwDestination,    "mw_destination",      0.0f, 5.0f,  0.0f,  kIndexed, "",    "Mod Wheel Destination", strings::kBusDestination)
WANDERER_PARAM(MwShaping,        "mw_shaping",          0.0f, 3.0f,  3.0f,  kIndexed, "",    "Mod Wheel Shaping", strings::kBusShaping)
WANDERER_PARAM(MwAmount,         "mw_amount",           0.0f, 10.0f, 0.0f,  kLinear,  "",    "Mod Wheel Amount", nullptr)
WANDERER_PARAM(PedalSource,      "pedal_source",        0.0f, 5.0f,  0.0f,  kIndexed, "",    "Pedal Source", strings::kBusSource)
WANDERER_PARAM(PedalDestination, "pedal_destination",   0.0f, 5.0f,  3.0f,  kIndexed, "",    "Pedal Destination", strings::kBusDestination)
WANDERER_PARAM(PedalShaping,     "pedal_shaping",       0.0f, 3.0f,  3.0f,  kIndexed, "",    "Pedal Shaping", strings::kBusShaping)
WANDERER_PARAM(PedalAmount,      "pedal_amount",        0.0f, 10.0f, 0.0f,  kLinear,  "",    "Pedal Amount", nullptr)

// ---- front panel: oscillators
WANDERER_PARAM(Osc1Octave,       "osc_1_octave",        0.0f, 5.0f,  2.0f,  kIndexed, "",    "Osc 1 Octave", strings::kOctave)
WANDERER_PARAM(Osc1Wave,         "osc_1_wave",          0.0f, 10.0f, 3.3f,  kLinear,  "",    "Osc 1 Wave", nullptr)
WANDERER_PARAM(Osc2Frequency,    "osc_2_frequency",    -7.0f, 7.0f,  0.0f,  kLinear,  "st",  "Osc 2 Frequency", nullptr)
WANDERER_PARAM(Osc2Octave,       "osc_2_octave",        0.0f, 5.0f,  2.0f,  kIndexed, "",    "Osc 2 Octave", strings::kOctave)
WANDERER_PARAM(Osc2Wave,         "osc_2_wave",          0.0f, 10.0f, 3.3f,  kLinear,  "",    "Osc 2 Wave", nullptr)
WANDERER_PARAM(Osc3Frequency,    "osc_3_frequency",    -7.0f, 7.0f,  0.0f,  kLinear,  "st",  "Osc 3 Frequency", nullptr)
WANDERER_PARAM(Osc3Octave,       "osc_3_octave",        0.0f, 5.0f,  2.0f,  kIndexed, "",    "Osc 3 Octave", strings::kOctave)
WANDERER_PARAM(Osc3Wave,         "osc_3_wave",          0.0f, 10.0f, 3.3f,  kLinear,  "",    "Osc 3 Wave", nullptr)
WANDERER_PARAM(OscSync,          "osc_sync",            0.0f, 1.0f,  0.0f,  kIndexed, "",    "1-2 Sync", strings::kOffOn)
WANDERER_PARAM(OscFm,            "osc_fm",              0.0f, 1.0f,  0.0f,  kIndexed, "",    "3-1 FM", strings::kOffOn)
WANDERER_PARAM(Osc3KbControl,    "osc_3_kb_control",    0.0f, 1.0f,  1.0f,  kIndexed, "",    "3 KB Cont", strings::kOffOn)
WANDERER_PARAM(Osc3Range,        "osc_3_range",         0.0f, 1.0f,  1.0f,  kIndexed, "",    "3 Freq", strings::kLoHi)

// ---- front panel: mixer
WANDERER_PARAM(ExternalLevel,    "external_level",      0.0f, 10.0f, 5.0f,  kLinear,  "",    "External Level", nullptr)
WANDERER_PARAM(ExternalOn,       "external_on",         0.0f, 1.0f,  0.0f,  kIndexed, "",    "External On", strings::kOffOn)
WANDERER_PARAM(Osc1Level,        "osc_1_level",         0.0f, 10.0f, 7.0f,  kLinear,  "",    "Osc 1 Level", nullptr)
WANDERER_PARAM(Osc1On,           "osc_1_on",            0.0f, 1.0f,  1.0f,  kIndexed, "",    "Osc 1 On", strings::kOffOn)
WANDERER_PARAM(Osc2Level,        "osc_2_level",         0.0f, 10.0f, 7.0f,  kLinear,  "",    "Osc 2 Level", nullptr)
WANDERER_PARAM(Osc2On,           "osc_2_on",            0.0f, 1.0f,  0.0f,  kIndexed, "",    "Osc 2 On", strings::kOffOn)
WANDERER_PARAM(Osc3Level,        "osc_3_level",         0.0f, 10.0f, 7.0f,  kLinear,  "",    "Osc 3 Level", nullptr)
WANDERER_PARAM(Osc3On,           "osc_3_on",            0.0f, 1.0f,  0.0f,  kIndexed, "",    "Osc 3 On", strings::kOffOn)
WANDERER_PARAM(NoiseLevel,       "noise_level",         0.0f, 10.0f, 5.0f,  kLinear,  "",    "Noise Level", nullptr)
WANDERER_PARAM(NoiseOn,          "noise_on",            0.0f, 1.0f,  0.0f,  kIndexed, "",    "Noise On", strings::kOffOn)

// ---- front panel: filters
WANDERER_PARAM(Cutoff,           "cutoff",              0.0f, 10.0f, 7.0f,  kLinear,  "",    "Cutoff", nullptr)
WANDERER_PARAM(Spacing,          "spacing",            -3.0f, 3.0f,  0.0f,  kLinear,  "oct", "Spacing", nullptr)
WANDERER_PARAM(Resonance,        "resonance",           0.0f, 10.0f, 0.0f,  kLinear,  "",    "Resonance", nullptr)
WANDERER_PARAM(KbAmount,         "kb_amount",           0.0f, 10.0f, 5.0f,  kLinear,  "",    "KB Cont Amount", nullptr)
WANDERER_PARAM(FilterMode,       "filter_mode",         0.0f, 1.0f,  0.0f,  kIndexed, "",    "Filter Mode", strings::kFilterMode)

// ---- front panel: envelopes
WANDERER_PARAM(FilterAttack,     "filter_attack",       0.0f, 10.0f, 0.0f,  kLinear,  "",    "Filter Attack", nullptr)
WANDERER_PARAM(FilterDecay,      "filter_decay",        0.0f, 10.0f, 6.0f,  kLinear,  "",    "Filter Decay", nullptr)
WANDERER_PARAM(FilterSustain,    "filter_sustain",      0.0f, 10.0f, 5.0f,  kLinear,  "",    "Filter Sustain", nullptr)
WANDERER_PARAM(FilterRelease,    "filter_release",      0.0f, 10.0f, 5.0f,  kLinear,  "",    "Filter Release", nullptr)
WANDERER_PARAM(FilterEnvAmount,  "filter_env_amount",  -5.0f, 5.0f,  0.0f,  kLinear,  "",    "Amount To Filter", nullptr)
WANDERER_PARAM(VolumeAttack,     "volume_attack",       0.0f, 10.0f, 0.0f,  kLinear,  "",    "Volume Attack", nullptr)
WANDERER_PARAM(VolumeDecay,      "volume_decay",        0.0f, 10.0f, 6.0f,  kLinear,  "",    "Volume Decay", nullptr)
WANDERER_PARAM(VolumeSustain,    "volume_sustain",      0.0f, 10.0f, 10.0f, kLinear,  "",    "Volume Sustain", nullptr)
WANDERER_PARAM(VolumeRelease,    "volume_release",      0.0f, 10.0f, 4.0f,  kLinear,  "",    "Volume Release", nullptr)
WANDERER_PARAM(EnvGate,          "env_gate",            0.0f, 1.0f,  0.0f,  kIndexed, "",    "Env Gate", strings::kEnvGate)

// ---- front panel: output
WANDERER_PARAM(MasterVolume,     "master_volume",       0.0f, 10.0f, 7.0f,  kLinear,  "",    "Master Volume", nullptr)
WANDERER_PARAM(HeadphoneVolume,  "headphone_volume",    0.0f, 10.0f, 5.0f,  kLinear,  "",    "Headphone Volume", nullptr)
WANDERER_PARAM(PanelBrightness,  "panel_brightness",    0.0f, 10.0f, 7.0f,  kLinear,  "",    "Panel Brightness", nullptr)
WANDERER_PARAM(Power,            "power",               0.0f, 1.0f,  1.0f,  kIndexed, "",    "Power", strings::kOffOn)

// ---- PANEL menu
WANDERER_PARAM(GlideOn,          "glide_on",            0.0f, 1.0f,  0.0f,  kIndexed, "",    "Glide Function", strings::kOffOn)
WANDERER_PARAM(ReleaseOn,        "release_on",          0.0f, 1.0f,  1.0f,  kIndexed, "",    "Release Function", strings::kOffOn)

// ---- EDIT menu
WANDERER_PARAM(PitchBendAmount,  "pitch_bend_amount",   0.0f, 9.0f,  4.0f,  kIndexed, "",    "Pitch Bend Amt.", strings::kPitchBend)
WANDERER_PARAM(PgmMwSource,      "pgm_mw_source",       0.0f, 5.0f,  0.0f,  kIndexed, "",    "PGM M-Whl. Source", strings::kPgmSource)
WANDERER_PARAM(PgmMwDestination, "pgm_mw_destination",  0.0f, 7.0f,  0.0f,  kIndexed, "",    "PGM M-Whl. Dest.", strings::kPgmDestination)
WANDERER_PARAM(PgmPedalSource,   "pgm_pedal_source",    0.0f, 5.0f,  0.0f,  kIndexed, "",    "PGM Pedal Source", strings::kPgmSource)
WANDERER_PARAM(PgmPedalDestination, "pgm_pedal_destination", 0.0f, 7.0f, 0.0f, kIndexed, "", "PGM Pedal Dest.", strings::kPgmDestination)
WANDERER_PARAM(Shaping1Source,   "shaping_1_source",    0.0f, 39.0f, 0.0f,  kIndexed, "",    "PGM Shaping 1 SRC", strings::kShapingSource)
WANDERER_PARAM(Shaping1High,     "shaping_1_high",    -64.0f, 64.0f, 0.0f,  kIndexed, "",    "PGM Shaping 1 High", nullptr)
WANDERER_PARAM(Shaping1Low,      "shaping_1_low",     -64.0f, 64.0f, 0.0f,  kIndexed, "",    "PGM Shaping 1 Low", nullptr)
WANDERER_PARAM(Shaping2Source,   "shaping_2_source",    0.0f, 39.0f, 0.0f,  kIndexed, "",    "PGM Shaping 2 SRC", strings::kShapingSource)
WANDERER_PARAM(Shaping2High,     "shaping_2_high",    -64.0f, 64.0f, 0.0f,  kIndexed, "",    "PGM Shaping 2 High", nullptr)
WANDERER_PARAM(Shaping2Low,      "shaping_2_low",     -64.0f, 64.0f, 0.0f,  kIndexed, "",    "PGM Shaping 2 Low", nullptr)
WANDERER_PARAM(KeyboardMode,     "keyboard_mode",       0.0f, 3.0f,  0.0f,  kIndexed, "",    "Keyboard Modes", strings::kKeyboardMode)
WANDERER_PARAM(TriggerMode,      "trigger_mode",        0.0f, 1.0f,  0.0f,  kIndexed, "",    "Trigger Modes", strings::kTriggerMode)
WANDERER_PARAM(FilterAPoles,     "filter_a_poles",      0.0f, 3.0f,  3.0f,  kIndexed, "",    "Fil. A Pole Sel.", strings::kPoles)
WANDERER_PARAM(FilterBPoles,     "filter_b_poles",      0.0f, 3.0f,  3.0f,  kIndexed, "",    "Fil. B Pole Sel.", strings::kPoles)
WANDERER_PARAM(FilterEnvGateSource, "filter_env_gate_source", 0.0f, 5.0f, 0.0f, kIndexed, "", "Fil. ENV Gate SRC", strings::kGateSource)
WANDERER_PARAM(AmpEnvGateSource, "amp_env_gate_source", 0.0f, 5.0f,  0.0f,  kIndexed, "",    "Amp. ENV Gate SRC", strings::kGateSource)
WANDERER_PARAM(PotMap1Source,    "pot_map_1_source",    0.0f, 38.0f, 3.0f,  kIndexed, "",    "Pot Map 1 Source", strings::kControlPoint)
WANDERER_PARAM(PotMap1Destination, "pot_map_1_destination", 0.0f, 38.0f, 38.0f, kIndexed, "", "Pot Map 1 Dest.", strings::kControlPoint)
WANDERER_PARAM(PotMap1Direction, "pot_map_1_direction", 0.0f, 1.0f,  0.0f,  kIndexed, "",    "Pot Map 1 Direction", strings::kDirection)
WANDERER_PARAM(PotMap1Amount,    "pot_map_1_amount",    0.0f, 3.0f,  0.0f,  kIndexed, "",    "Pot Map 1 Amount", strings::kMapAmount)
WANDERER_PARAM(PotMap2Source,    "pot_map_2_source",    0.0f, 38.0f, 7.0f,  kIndexed, "",    "Pot Map 2 Source", strings::kControlPoint)
WANDERER_PARAM(PotMap2Destination, "pot_map_2_destination", 0.0f, 38.0f, 27.0f, kIndexed, "", "Pot Map 2 Dest.", strings::kControlPoint)
WANDERER_PARAM(PotMap2Direction, "pot_map_2_direction", 0.0f, 1.0f,  1.0f,  kIndexed, "",    "Pot Map 2 Direction", strings::kDirection)
WANDERER_PARAM(PotMap2Amount,    "pot_map_2_amount",    0.0f, 3.0f,  0.0f,  kIndexed, "",    "Pot Map 2 Amount", strings::kMapAmount)
WANDERER_PARAM(PotMap3Source,    "pot_map_3_source",    0.0f, 38.0f, 1.0f,  kIndexed, "",    "Pot Map 3 Source", strings::kControlPoint)
WANDERER_PARAM(PotMap3Destination, "pot_map_3_destination", 0.0f, 38.0f, 26.0f, kIndexed, "", "Pot Map 3 Dest.", strings::kControlPoint)
WANDERER_PARAM(PotMap3Direction, "pot_map_3_direction", 0.0f, 1.0f,  0.0f,  kIndexed, "",    "Pot Map 3 Direction", strings::kDirection)
WANDERER_PARAM(PotMap3Amount,    "pot_map_3_amount",    0.0f, 3.0f,  0.0f,  kIndexed, "",    "Pot Map 3 Amount", strings::kMapAmount)
WANDERER_PARAM(PotMap4Source,    "pot_map_4_source",    0.0f, 38.0f, 5.0f,  kIndexed, "",    "Pot Map 4 Source", strings::kControlPoint)
WANDERER_PARAM(PotMap4Destination, "pot_map_4_destination", 0.0f, 38.0f, 25.0f, kIndexed, "", "Pot Map 4 Dest.", strings::kControlPoint)
WANDERER_PARAM(PotMap4Direction, "pot_map_4_direction", 0.0f, 1.0f,  0.0f,  kIndexed, "",    "Pot Map 4 Direction", strings::kDirection)
WANDERER_PARAM(PotMap4Amount,    "pot_map_4_amount",    0.0f, 3.0f,  0.0f,  kIndexed, "",    "Pot Map 4 Amount", strings::kMapAmount)
WANDERER_PARAM(LfoClockDivider,  "lfo_clock_divider",   1.0f, 96.0f, 24.0f, kIndexed, "",    "LFO Clock Divider", nullptr)

// ---- MASTER menu
WANDERER_PARAM(KeyTranspose,     "key_transpose",     -12.0f, 12.0f, 0.0f,  kIndexed, "st",  "Key Transpose", nullptr)
