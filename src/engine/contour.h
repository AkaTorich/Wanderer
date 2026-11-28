// Wanderer: an envelope generator made the way the instrument's two are (Analog Board, sheets 6 "VCF Envelope" and
// 7 "VCA Envelope"). There a transconductance amplifier charges a capacitor towards the target of the stage
// (the top for ATTACK, the SUSTAIN level for DECAY, zero for RELEASE), and the stage's knob sets the amplifier's
// current. The amplifier is driven far past its linear range, so its current is steady: the voltage moves in a
// straight line, and only rounds off as it lands, over the last few percent, where the amplifier comes back into
// its range. ATTACK is aimed above the top, so it stays straight until a comparator ends it there.
// The time of a stage is the time of a full-height move at that steady rate.
#pragma once

#include "calibration.h"
#include "soft.h"

namespace wanderer
{
    class Contour
    {
    public:
        void reset()
        {
            value_ = 0.0f;
            stage_ = kIdle;
        }

        // The rates are the height moved per sample: 1 / (seconds * sample rate)
        void set (float attackStep, float decayStep, float sustain, float releaseStep)
        {
            attack_ = attackStep;
            decay_ = decayStep;
            sustain_ = sustain;
            release_ = releaseStep;
        }

        // The gate opens: the attack starts from wherever the voltage is
        void gateOn()               { stage_ = kAttack; }
        void gateOff()              { if (stage_ != kIdle) stage_ = kRelease; }

        float value() const         { return value_; }
        bool idle() const           { return stage_ == kIdle; }

        float next()
        {
            switch (stage_)
            {
                case kAttack:
                    value_ += attack_;
                    if (value_ >= 1.0f)
                    {
                        value_ = 1.0f;
                        stage_ = kDecay;
                    }
                    break;
                case kDecay:
                    value_ -= towards (value_ - sustain_, decay_, cal::kContourLanding);
                    break;
                case kRelease:
                    value_ -= towards (value_, release_, cal::kContourLanding);
                    if (value_ < 1.0e-5f)
                    {
                        value_ = 0.0f;
                        stage_ = kIdle;
                    }
                    break;
                default:
                    break;
            }
            return value_;
        }

    private:
        enum Stage { kIdle, kAttack, kDecay, kRelease };

        float value_ = 0.0f;
        float attack_ = 1.0f, decay_ = 1.0f, release_ = 1.0f, sustain_ = 1.0f;
        Stage stage_ = kIdle;
    };
}
