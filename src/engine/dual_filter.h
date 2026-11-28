// Wanderer: the two filters of the instrument, each a transistor ladder (transistor_ladder.h).
//   Dual Lowpass:      filter A (right output) sits at the cutoff, filter B (left output) is shifted by SPACING.
//   Highpass/Lowpass:  what filter B does not pass (the signal minus B's output) goes on into filter A; the
//                      result goes to both outputs. Resonance acts on filter A only.
// Each filter has 1..4 poles: the output is taken after that many stages of the ladder.
// The two lanes of one ladder are the two lowpasses, so Dual Lowpass costs one pass.
// The outputs leave through capacitors, as on the instrument.
#pragma once

#include "transistor_ladder.h"

namespace wanderer
{
    class DualFilter
    {
    public:
        void prepare (float sampleRate)
        {
            // lane 0 is filter B, lane 1 filter A; the highpass's ladder is filter B in both lanes
            low_.prepare (sampleRate, cal::kLadderSpreadB, cal::kLadderSpreadA);
            high_.prepare (sampleRate, cal::kLadderSpreadB, cal::kLadderSpreadB);
            outputCoupling_ = 1.0f - std::exp (-6.2831853f * cal::kLadderOutputCouplingHz / sampleRate);
        }

        void reset()
        {
            low_.reset();
            high_.reset();
            outputLow_[0] = outputLow_[1] = 0.0f;
        }

        // One sample. The cutoffs are frequency / sample rate, `feedback` is the ladder's loop gain
        // (cal::resonanceFeedback), the poles are 1..4.
        void process (float in, float cutoffA, float cutoffB, float feedback, bool highLow,
                      int polesA, int polesB, float& left, float& right)
        {
            using vital::poly_float;

            if (highLow)
            {
                // The instrument makes its highpass by subtraction ("Filter Coupling Circuit", sheet 3): filter B
                // stays a lowpass, with its resonance switched off, and its output is taken away from the
                // signal that went into it. What is left is what filter B did not pass.
                high_.tick (in, cutoffB, 0.0f);
                const float passed = in - high_.tap (polesB)[0];
                low_.tick (passed, cutoffA, feedback);
                left = right = low_.tap (polesA)[1];
            }
            else
            {
                low_.tick (in, poly_float (cutoffB, cutoffA), feedback);
                left = low_.tap (polesB)[0];
                right = low_.tap (polesA)[1];
            }

            // through the output capacitors
            outputLow_[0] += (left - outputLow_[0]) * outputCoupling_;
            outputLow_[1] += (right - outputLow_[1]) * outputCoupling_;
            left -= outputLow_[0];
            right -= outputLow_[1];
        }

    private:
        TransistorLadder low_, high_;
        float outputLow_[2] = {};
        float outputCoupling_ = 0.0f;
    };
}
