// Wanderer: the transistor ladder filter, modelled from its circuit.
// The circuit (the instrument's Analog Board 11-404P, sheets 4 and 5: three CA3086 transistor arrays and four
// 150 nF capacitors per filter): four stages, each a differential pair of matched transistors with a capacitor
// across it; the pair passes current by tanh (v / 2Vt), so every stage bends the signal, not the input alone.
// The fourth stage's output is fed back inverted to the input pair (resonance; at a loop gain of 4 the ladder
// sings by itself). The number of poles is chosen by tapping the ladder after one, two, three or four stages.
// The signal comes in through a capacitor and the resonance comes back through one, so no standing voltage goes
// round the loop. The four capacitors of a real filter are not quite equal: each stage has its own small offset
// (calibration.h).
// The equations and their trapezoidal integration follow S. D'Angelo and V. Valimaki, "An improved virtual analog
// model of the Moog ladder filter" (ICASSP 2013). The code is written for this engine: two filters at once, one in
// each lane, with the cutoff free to move every sample.
#pragma once

#include "calibration.h"
#include "../vital/futils.h"

namespace wanderer
{
    class TransistorLadder
    {
    public:
        // The thermal voltage, scaled to the engine's signal level: a mixer output of about half of full scale
        // already bends, three loud oscillators saturate.
        static constexpr float kThermal = 0.312f;

        // `sampleRate` is the rate tick() is called at. `spreadLane0` and `spreadLane1` are how far each of the
        // four capacitors is off (0.01: one percent large), for the filter in each lane.
        void prepare (float sampleRate, const float* spreadLane0, const float* spreadLane1)
        {
            inputCoupling_ = 1.0f - std::exp (-6.2831853f * cal::kLadderInputCouplingHz / sampleRate);
            feedbackCoupling_ = 1.0f - std::exp (-6.2831853f * cal::kLadderFeedbackCouplingHz / sampleRate);
            for (int i = 0; i < 4; ++i)
                speed_[i] = vital::poly_float (1.0f / (1.0f + spreadLane0[i]), 1.0f / (1.0f + spreadLane1[i]));
        }

        void reset()
        {
            for (int i = 0; i < 4; ++i)
                v_[i] = dv_[i] = tv_[i] = 0.0f;
            inputLow_ = feedbackLow_ = 0.0f;
        }

        // One sample. `ratio` is cutoff / sample rate, `feedback` the loop gain (4 at self-oscillation).
        // Afterwards tap (1..4) is the output after that many poles, tap (0) the input as the first pair sees it.
        void tick (vital::poly_float in, vital::poly_float ratio, vital::poly_float feedback)
        {
            using vital::poly_float;
            const float invTwoVt = 1.0f / (2.0f * kThermal);

            // the integrator's step for half a sample, with the bilinear pre-warp of the paper
            const poly_float x = ratio * vital::kPi;
            const poly_float step = ratio * (2.0f * vital::kPi * kThermal) * (poly_float (1.0f) - x) / (x + 1.0f);

            // through the input capacitor
            inputLow_ += (in - inputLow_) * inputCoupling_;
            const poly_float coupled = in - inputLow_;

            // The feedback goes through a transconductance amplifier (the instrument's U57, an LM13700 fed straight
            // from the top of the ladder): for small signals it is plain gain, large ones it flattens by tanh.
            // That, with the stages' own bending, sets how loud the ladder sings. It returns through a capacitor.
            feedbackLow_ += (tv_[3] - feedbackLow_) * feedbackCoupling_;
            input_ = coupled + feedback * (2.0f * kThermal) * (tv_[3] - feedbackLow_);
            const poly_float d0 = step * speed_[0] * (-(vital::futils::tanh (input_ * invTwoVt) + tv_[0]));
            v_[0] += d0 + dv_[0];
            dv_[0] = d0;
            tv_[0] = vital::futils::tanh (v_[0] * invTwoVt);

            for (int i = 1; i < 4; ++i)
            {
                const poly_float d = step * speed_[i] * (tv_[i - 1] - tv_[i]);
                v_[i] += d + dv_[i];
                dv_[i] = d;
                tv_[i] = vital::futils::tanh (v_[i] * invTwoVt);
            }
        }

        // The first stage inverts, so the taps are given back upright
        force_inline vital::poly_float tap (int poles) const
        {
            return poles == 0 ? input_ : -v_[poles - 1];
        }

    private:
        vital::poly_float v_[4], dv_[4], tv_[4];
        vital::poly_float speed_[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
        vital::poly_float input_ = 0.0f, inputLow_ = 0.0f, feedbackLow_ = 0.0f;
        float inputCoupling_ = 0.0f, feedbackCoupling_ = 0.0f;
    };
}
