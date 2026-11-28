// Wanderer: the small sources around the oscillators: noise, the LFO with its sample-and-hold, glide and
// the smoothing of knob moves.
#pragma once

#include "calibration.h"
#include "soft.h"

#include <cmath>
#include <cstdint>

namespace wanderer
{
    // The share of the way a one-pole stage with its corner at `hz` goes each sample
    inline float cornerCoefficient (float hz, float sampleRate)
    {
        return 1.0f - std::exp (-6.2831853f * hz / sampleRate);
    }

    // Noise coloured the way the instrument's noise section colours it (calibration.h): white through a
    // highpass at 159 Hz and two shelves, "a white/pink hybrid" in the manual's words
    class NoiseSource
    {
    public:
        void prepare (float sampleRate)
        {
            high_ = cornerCoefficient (cal::kNoiseHighpassHz, sampleRate);
            pole1_ = cornerCoefficient (cal::kNoiseShelf1PoleHz, sampleRate);
            pole2_ = cornerCoefficient (cal::kNoiseShelf2PoleHz, sampleRate);
        }

        void seed (uint32_t value)
        {
            state_ = value != 0 ? value : 0x9e3779b9u;
            low0_ = low1_ = low2_ = 0.0f;
        }

        float white()
        {
            state_ ^= state_ << 13;
            state_ ^= state_ >> 17;
            state_ ^= state_ << 5;
            return (float) (int32_t) state_ * (1.0f / 2147483648.0f);
        }

        float next()
        {
            // a shelf whose gain falls from 1 to pole/zero is that share of the signal plus the rest of it
            // through a lowpass at the pole
            constexpr float rest1 = cal::kNoiseShelf1PoleHz / cal::kNoiseShelf1ZeroHz;
            constexpr float rest2 = cal::kNoiseShelf2PoleHz / cal::kNoiseShelf2ZeroHz;

            const float w = white();
            low0_ += (w - low0_) * high_;
            const float passed = w - low0_;
            low1_ += (passed - low1_) * pole1_;
            const float first = rest1 * passed + (1.0f - rest1) * low1_;
            low2_ += (first - low2_) * pole2_;
            return cal::kNoiseMakeup * (rest2 * first + (1.0f - rest2) * low2_);
        }

    private:
        uint32_t state_ = 0x12345678u;
        float high_ = 0.005f, pole1_ = 0.03f, pole2_ = 0.002f;
        float low0_ = 0.0f, low1_ = 0.0f, low2_ = 0.0f;
    };

    // Triangle and square, and a sample-and-hold that takes the noise at each rising edge of the square
    class Lfo
    {
    public:
        void reset()
        {
            phase_ = 0.0f;
            held_ = smoothed_ = between_ = 0.0f;
        }

        // Start the cycle again (LFO SYNC: a key, a gate or the clock)
        void restart() { phase_ = 0.0f; edge_ = true; }

        // One sample; `increment` is cycles per sample, `noise` is what the sample-and-hold takes
        void process (float increment, float noise)
        {
            phase_ += increment;
            if (phase_ >= 1.0f)
            {
                phase_ -= std::floor (phase_);
                edge_ = true;
            }
            if (edge_)
            {
                const float taken = noise * cal::kSampleHoldGain;
                held_ = taken > 1.0f ? 1.0f : (taken < -1.0f ? -1.0f : taken);
                edge_ = false;
                rose_ = true;
            }
            // the smoothed output: two stages one after the other, each moving at a steady rate tied to the
            // LFO's own and landing softly (calibration.h)
            const float step = increment * (2.0f / cal::kSmoothedCyclesToCross);
            between_ += towards (held_ - between_, step, cal::kSmoothedLanding);
            smoothed_ += towards (between_ - smoothed_, step, cal::kSmoothedLanding);
        }

        float triangle() const   { return 1.0f - 4.0f * std::abs (phase_ - 0.5f); }
        float square() const     { return phase_ < 0.5f ? 1.0f : -1.0f; }
        bool gate() const        { return phase_ < 0.5f; }
        float held() const       { return held_; }
        float smoothed() const   { return smoothed_; }
        float phase() const      { return phase_; }

        // True once after each rising edge of the square
        bool takeRise()
        {
            const bool rose = rose_;
            rose_ = false;
            return rose;
        }

        // Keeps the cycle going through a stretch that is not computed
        void skip (float cycles)
        {
            phase_ += cycles;
            phase_ -= std::floor (phase_);
        }

    private:
        float phase_ = 0.0f;
        float held_ = 0.0f, smoothed_ = 0.0f, between_ = 0.0f;
        bool edge_ = true, rose_ = false;
    };

    // A value that follows its target smoothly (knob moves without steps), one sample at a time
    struct Smooth
    {
        float value = 0.0f;
        float target = 0.0f;

        void snap (float v)                 { value = target = v; }
        float next (float coefficient)      { value += (target - value) * coefficient; return value; }
    };

    inline float onePoleCoefficient (float seconds, float sampleRate)
    {
        if (seconds <= 0.0f)
            return 1.0f;
        return 1.0f - std::exp (-1.0f / (seconds * sampleRate));
    }
}
