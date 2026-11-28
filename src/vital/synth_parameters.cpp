/* Copyright 2013-2019 Matt Tytel
 * Modified for Wanderer, 2026.
 *
 * vital is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * vital is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with vital.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "synth_parameters.h"

namespace vital {

  // Wanderer: Vital's table of parameters, filled anew from src/engine/param_list.h
  namespace strings {
    const std::string kOffOn[] = { "Off", "On" };
    const std::string kLoHi[] = { "Lo", "Hi" };
    const std::string kLfoSync[] = { "Off/Ext", "MIDI", "KB", "Env. Gate" };
    const std::string kBusSource[] = { "Tri", "Sq", "S+H", "Osc. 3", "On/Mod2", "Noise/PGM" };
    const std::string kBusDestination[] = { "Pitch", "Osc. 2", "Osc. 3", "Filter", "Wave", "LFO/PGM" };
    const std::string kBusShaping[] = { "Filt. Env.", "Velocity", "Pressure", "On/PGM" };
    const std::string kOctave[] = { "32'", "16'", "8'", "4'", "2'", "1'" };
    const std::string kFilterMode[] = { "Dual LP", "HP/LP" };
    const std::string kEnvGate[] = { "Keyb.", "On/Ext" };
    const std::string kPitchBend[] = {
      "Off", "+/- 2 Semitones", "+/- Minor Third", "+/- Major Third", "+/- Fourth", "+/- Fifth",
      "+/- 1 Octave", "+/- 1 Octave & 5th", "+/- 2 Octaves", "+/- 2 Octaves & 5th"
    };
    const std::string kPgmSource[] = {
      "Noise", "Filter ENV", "Amplitude ENV", "Smoothed S&H", "Oscillator 1", "Oscillator 2"
    };
    const std::string kPgmDestination[] = {
      "LFO Rate", "Filter Resonance", "Filter Spacing", "Panorama",
      "Osc. 1 Level", "Osc. 2 Level", "Osc. 3 Level", "Noise Level"
    };

#define WANDERER_CONTROL_POINTS \
      "Pitch Bend", "Mod. Wheel", "Pressure", "Velocity Attack", "Velocity Release", "MOD1", "MOD2", "Key Pitch", \
      "LFO Rate", "Glide Rate", "Mod Wheel Amount", "Pedal Amount", \
      "Osc. 1 Octave", "Osc. 1 Wave", "Osc. 2 Frequency", "Osc. 2 Octave", "Osc. 2 Waveform", \
      "Osc. 3 Frequency", "Osc. 3 Octave", "Osc. 3 Waveform", \
      "Ext. Audio Level", "Osc. 1 Level", "Osc. 2 Level", "Osc. 3 Level", "Noise Level", \
      "Filter Cutoff", "Filter Spacing", "Filter Resonance", "Filter KB Cont. Amt.", \
      "Filter Attack", "Filter Decay", "Filter Sustain", "Filter Release", "Filter Env. Amount", \
      "Volume Attack", "Volume Decay", "Volume Sustain", "Volume Release", "Master Volume"

    const std::string kControlPoint[] = { WANDERER_CONTROL_POINTS };
    const std::string kShapingSource[] = { "Fixed Value", WANDERER_CONTROL_POINTS };
#undef WANDERER_CONTROL_POINTS

    const std::string kKeyboardMode[] = { "Lower Key", "Higher Key", "Last Key", "1 Key Only" };
    const std::string kTriggerMode[] = { "Single Trigger", "Multi Trigger" };
    const std::string kPoles[] = { "1 Pole", "2 Pole", "3 Pole", "4 Pole" };
    const std::string kGateSource[] = {
      "Env Gate Input", "S&H Gate", "MIDI Clock", "Keyboard Gate", "Gate is ON", "Gate is OFF"
    };
    const std::string kDirection[] = { "Normal", "Inverted" };
    const std::string kMapAmount[] = { "Off", "25%", "50%", "100%" };
  } // namespace strings

  const ValueDetails ValueDetailsLookup::parameter_list[] = {
#define WANDERER_PARAM(Name, id, min, max, def, scale, units, display, lookup) \
    { id, 0, min, max, def, 0.0f, 1.0f, ValueDetails::scale, false, units, display, lookup },
#include "../engine/param_list.h"
#undef WANDERER_PARAM
  };

  ValueDetailsLookup::ValueDetailsLookup() {
    num_parameters_ = sizeof(parameter_list) / sizeof(ValueDetails);
    for (int i = 0; i < num_parameters_; ++i) {
      details_lookup_[parameter_list[i].name] = &parameter_list[i];

      VITAL_ASSERT(parameter_list[i].default_value <= parameter_list[i].max);
      VITAL_ASSERT(parameter_list[i].default_value >= parameter_list[i].min);
    }
  }

  ValueDetailsLookup Parameters::lookup_;

} // namespace vital
