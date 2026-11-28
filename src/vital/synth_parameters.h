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

#pragma once

#include "common.h"

#include <map>
#include <string>
#include <vector>

namespace vital {

  struct ValueDetails {
    enum ValueScale {
      kIndexed,
      kLinear,
      kQuadratic,
      kCubic,
      kQuartic,
      kSquareRoot,
      kExponential
    };

    std::string name;
    int version_added = 0;
    mono_float min = 0.0f;
    mono_float max = 1.0f;
    mono_float default_value = 0.0f;
    // post_offset used to offset quadratic and exponential scaling.
    mono_float post_offset = 0.0f;
    mono_float display_multiply = 1.0f;
    ValueScale value_scale = kLinear;
    bool display_invert = false;
    std::string display_units;
    std::string display_name;
    const std::string* string_lookup = nullptr;
    std::string local_description;
  } typedef ValueDetails;

  // Wanderer: the names of the positions of the switches and of the menu lists
  namespace strings {
    extern const std::string kOffOn[];
    extern const std::string kLoHi[];
    extern const std::string kLfoSync[];
    extern const std::string kBusSource[];
    extern const std::string kBusDestination[];
    extern const std::string kBusShaping[];
    extern const std::string kOctave[];
    extern const std::string kFilterMode[];
    extern const std::string kEnvGate[];
    extern const std::string kPitchBend[];
    extern const std::string kPgmSource[];
    extern const std::string kPgmDestination[];
    extern const std::string kControlPoint[];
    extern const std::string kShapingSource[];
    extern const std::string kKeyboardMode[];
    extern const std::string kTriggerMode[];
    extern const std::string kPoles[];
    extern const std::string kGateSource[];
    extern const std::string kDirection[];
    extern const std::string kMapAmount[];
  } // namespace strings

  class ValueDetailsLookup {
    public:
      ValueDetailsLookup();

      const bool isParameter(const std::string& name) const {
        return details_lookup_.count(name);
      }

      const ValueDetails& getDetails(const std::string& name) const {
        auto details = details_lookup_.find(name);
        VITAL_ASSERT(details != details_lookup_.end());
        return *details->second;
      }

      // Wanderer: the list keeps the order of src/engine/param_list.h, so a place in it is the engine's number
      const ValueDetails* getDetails(int index) const {
        return &parameter_list[index];
      }

      std::string getDisplayName(const std::string& name) const {
        return getDetails(name).display_name;
      }

      int getNumParameters() const {
        return num_parameters_;
      }

      mono_float getParameterRange(const std::string& name) const {
        const ValueDetails& details = getDetails(name);
        return details.max - details.min;
      }

      static const ValueDetails parameter_list[];

    private:
      std::map<std::string, const ValueDetails*> details_lookup_;
      int num_parameters_;

      JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ValueDetailsLookup)
  };

  class Parameters {
    public:
      static const ValueDetails& getDetails(const std::string& name) {
        return lookup_.getDetails(name);
      }

      static int getNumParameters() {
        return lookup_.getNumParameters();
      }

      static const ValueDetails* getDetails(int index) {
        return lookup_.getDetails(index);
      }

      static std::string getDisplayName(const std::string& name) {
        return lookup_.getDisplayName(name);
      }

      static const mono_float getParameterRange(const std::string& name) {
        return lookup_.getParameterRange(name);
      }

      static const bool isParameter(const std::string& name) {
        return lookup_.isParameter(name);
      }

      static ValueDetailsLookup lookup_;

    private:
      Parameters() { }
  };
} // namespace vital
