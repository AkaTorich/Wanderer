// Wanderer: one oscillator, its wave made the way the instrument's waveshaping circuit makes it
// (Analog Board 11-404P, sheets 9-11, "WAVESHAPING SECTION"):
//
//   - the core gives a sawtooth;
//   - the WAVE voltage shifts the sawtooth up or down and a transistor stage folds it (a full-wave rectifier):
//     folded in the middle it is a triangle, with the fold moved to the edge it is the plain sawtooth, in
//     between it is a ramp with a short return: one wave with a moving bend, not a blend of two;
//   - that wave goes through a transconductance amplifier whose gain the same WAVE voltage turns down, from
//     full at the triangle through half at the sawtooth (which is twice as tall, so the level stays) to nothing
//     at the square. The amplifier is not quite linear at the level the wave reaches it with: the tall sawtooth
//     has its tips pressed in a little, the triangle hardly at all;
//   - a comparator on the same sawtooth, its threshold moved by WAVE, adds a pulse: it appears at the sawtooth
//     mark as a sliver, is a square when the folded wave has gone, and narrows on to the far end (modulation can
//     push it past the end, to silence);
//   - the sum is taken through a capacitor: no DC.
//
// The wave's steps and bends are rounded over two samples (polyBLEP / polyBLAMP), so high notes stay clean; the
// engine also runs it above the output rate. Hard sync to a master oscillator and linear FM are done here.
#pragma once

#include "calibration.h"

#include <algorithm>
#include <cmath>

namespace wanderer
{
    class AnalogOscillator
    {
    public:
        // What a master oscillator tells its slave: a reset falls `samplesToReset` samples after this sample (0..1],
        // or fell `samplesSinceReset` samples before it [0..1)
        struct Sync
        {
            bool resetAhead = false;
            float samplesToReset = 0.0f;
            bool resetBehind = false;
            float samplesSinceReset = 0.0f;
        };

        void reset (float phase = 0.0f)
        {
            phase_ = phase;
            pendingStep_ = 0.0f;
        }

        float phase() const { return phase_; }

        // The sync signal this oscillator gives as a master, for the step it has just made
        const Sync& sync() const { return sync_; }

        // One sample. `increment` is cycles per sample (may be negative under deep FM), `wave` is the WAVE knob 0..10
        // (modulation may push it past the ends). `master` is null when the oscillator runs free.
        float process (float increment, float wave, const Sync* master = nullptr)
        {
            setShape (wave);

            const float dt = increment;
            float out = naive (phase_);

            // running backwards (deep FM) the wave is left as it is: that sound is rough by nature
            if (dt > 1.0e-7f && dt < 0.5f)
            {
                // next to a reset by the master the cycle start is not the oscillator's own: its rounding is done below
                const bool resetAhead = master != nullptr && master->resetAhead;
                const bool resetBehind = master != nullptr && master->resetBehind;
                out += ownCorrections (phase_, dt, ! resetAhead, ! resetBehind);

                // a reset by the master: the wave jumps from where it was to its start
                if (resetAhead)
                {
                    const float phaseAtReset = wrap (phase_ + increment * master->samplesToReset);
                    pendingStep_ = naive (0.0f) - naive (phaseAtReset);
                    const float t = -master->samplesToReset;                    // -1..0: before the step
                    out += pendingStep_ * 0.5f * (t + 1.0f) * (t + 1.0f);
                }
                else if (resetBehind)
                {
                    const float t = master->samplesSinceReset;                  // 0..1: after the step
                    out -= pendingStep_ * 0.5f * (1.0f - t) * (1.0f - t);
                    pendingStep_ = 0.0f;
                }
            }

            advance (increment, master);
            return out;
        }

    private:
        static float wrap (float phase)
        {
            phase -= std::floor (phase);
            return phase;
        }

        // Where WAVE puts the fold, the folded wave's level and the pulse's width
        void setShape (float wave)
        {
            if (wave == lastWave_)
                return;
            lastWave_ = wave;

            // the fold: at the middle of the sawtooth for the triangle, at its foot from the sawtooth mark on.
            // In phase: the wave rises after `fold_` and falls before it.
            fold_ = std::max (0.0f, std::min (0.5f, 0.5f * (1.0f - wave / cal::kWaveSaw)));

            // the folded wave's level: twice the gain for the triangle (it is half as tall as the sawtooth),
            // falling in a straight line to nothing at the square mark
            foldedGain_ = std::max (0.0f, 2.0f * (1.0f - wave / cal::kWaveSquare));

            // the pulse: the part of the cycle the comparator is high for. Nothing up to the sawtooth mark,
            // one half at the square mark, all but a sliver at 10; past 10 it closes and the wave is silent.
            if (wave <= cal::kWaveSquare)
                width_ = 0.5f * (wave - cal::kWaveSaw) / (cal::kWaveSquare - cal::kWaveSaw);
            else
                width_ = 0.5f + (0.5f - cal::kNarrowPulseWidth) * (wave - cal::kWaveSquare) / (10.0f - cal::kWaveSquare);
            width_ = std::max (0.0f, std::min (1.0f, width_));
            pulse_ = (width_ > 0.0f && width_ < 1.0f) ? 1.0f : 0.0f;

            // the folded wave as the amplifier bends it: the height of its step at the cycle start and how
            // sharply its slope turns there and at the fold
            mean_ = fold_ * fold_ + (1.0f - fold_) * (1.0f - fold_);               // its average over the cycle
            const float atEnd = 2.0f * (1.0f - fold_) - mean_, atStart = 2.0f * fold_ - mean_;
            foldedStep_ = pressed (atStart) - pressed (atEnd);
            bendAtStart_ = -2.0f * (steepness (atStart) + steepness (atEnd));
            bendAtFold_ = 4.0f * steepness (-mean_);
            // bending a lopsided wave leaves it a little off centre; the instrument's coupling capacitors take
            // that out, here it is taken out by its exact amount (the curve's average over the two slopes)
            offset_ = 0.5f * (area (atStart) - 2.0f * area (-mean_) + area (atEnd));
        }

        // The area under the amplifier's curve from 0 to u
        static float area (float u)
        {
            const float x = cal::kShaperDrive * u;
            const float value = 0.5f * (x * x * (1.0f / 9.0f) + (8.0f / 3.0f) * std::log (1.0f + x * x * (1.0f / 3.0f)));
            return value / (cal::kShaperDrive * cal::kShaperDrive);
        }

        // The amplifier's curve, with a gain of one for small signals (a tanh, near enough), and its slope
        static float pressed (float u)
        {
            const float x = cal::kShaperDrive * u;
            return x * (27.0f + x * x) / ((27.0f + 9.0f * x * x) * cal::kShaperDrive);
        }
        static float steepness (float u)
        {
            const float x = cal::kShaperDrive * u;
            const float a = (9.0f - x * x) / (3.0f * (3.0f + x * x));
            return a * a;
        }

        // The wave with sharp steps and bends. Phase 0..1; the sawtooth is 2 * phase - 1.
        // Folded: |phase - fold| without its average, through the amplifier's curve, scaled so that both the
        // triangle and the plain sawtooth run about -1..1 once the amplifier's gain is applied; pulse: +-1 around
        // its own mean.
        float naive (float phase) const
        {
            const float folded = 2.0f * std::abs (phase - fold_);                   // 0 .. 2 * (1 - fold)
            const float pulse = (phase < width_ ? 1.0f : -1.0f) - (2.0f * width_ - 1.0f);
            return foldedGain_ * (pressed (folded - mean_) - offset_) + pulse_ * pulse;
        }

        // The rounding of a step of height 1 at time 0; t is in samples, -1..1
        static float blep (float t)
        {
            if (t < 0.0f)
                return 0.5f * (t + 1.0f) * (t + 1.0f);
            return -0.5f * (1.0f - t) * (1.0f - t);
        }

        // The rounding of a bend: the slope grows by 1 per sample at time 0
        static float blamp (float t)
        {
            const float a = t < 0.0f ? t + 1.0f : 1.0f - t;
            return a * a * a * (1.0f / 6.0f);
        }

        // Distance in samples from the point `at` of the cycle (-1..1), or 2 when it is further than a sample away
        static float samplesFrom (float phase, float at, float dt)
        {
            float distance = phase - at;
            if (distance > 0.5f)
                distance -= 1.0f;
            else if (distance < -0.5f)
                distance += 1.0f;
            const float t = distance / dt;
            return (t > -1.0f && t < 1.0f) ? t : 2.0f;
        }

        float ownCorrections (float phase, float dt, bool beforeStart, bool afterStart) const
        {
            float correction = 0.0f;
            const float half = foldedGain_;         // the folded wave's level
            const float atStart = samplesFrom (phase, 0.0f, dt);

            if (atStart < 2.0f && (atStart < 0.0f ? beforeStart : afterStart))
            {
                // cycle start: the folded wave jumps from its top to its start, and its slope turns from rising
                // to falling when there is a fold at all; the pulse rises by 2
                correction += (half * foldedStep_ + 2.0f * pulse_) * blep (atStart);
                if (fold_ > 0.0f)
                    correction += half * bendAtStart_ * dt * blamp (atStart);
            }
            if (fold_ > 0.0f)
            {
                // the fold: the slope turns from falling to rising
                const float atFold = samplesFrom (phase, fold_, dt);
                if (atFold < 2.0f)
                    correction += half * bendAtFold_ * dt * blamp (atFold);
            }
            if (pulse_ > 0.0f)
            {
                const float atFall = samplesFrom (phase, width_, dt);
                if (atFall < 2.0f)
                    correction -= 2.0f * blep (atFall);
            }
            return correction;
        }

        void advance (float increment, const Sync* master)
        {
            // the sync signal for the sample just made: a wrap in the step before it lies behind it,
            // a wrap in the step now being made lies ahead of it
            sync_.resetBehind = wrappedLastStep_;
            sync_.samplesSinceReset = sinceLastWrap_;
            sync_.resetAhead = false;
            wrappedLastStep_ = false;

            if (master != nullptr && master->resetAhead)
            {
                // the master wraps inside this step: start again from zero for the rest of it
                phase_ = wrap (increment * (1.0f - master->samplesToReset));
                return;
            }

            const float next = phase_ + increment;
            if (increment > 0.0f && next >= 1.0f)
            {
                sync_.resetAhead = true;
                sync_.samplesToReset = std::min (1.0f, std::max (1.0e-6f, (1.0f - phase_) / increment));
                wrappedLastStep_ = true;
                sinceLastWrap_ = 1.0f - sync_.samplesToReset;
            }
            phase_ = wrap (next);
        }

        float phase_ = 0.0f;
        float fold_ = 0.0f, foldedGain_ = 1.0f, width_ = 0.5f, pulse_ = 0.0f;
        float mean_ = 1.0f, foldedStep_ = -2.0f, bendAtStart_ = 0.0f, bendAtFold_ = 0.0f, offset_ = 0.0f;
        float lastWave_ = -1000.0f;
        float pendingStep_ = 0.0f;
        bool wrappedLastStep_ = false;
        float sinceLastWrap_ = 0.0f;
        Sync sync_;
    };
}
