// Wanderer: what a transconductance amplifier (the instrument's LM13700s) does to a signal, shared by the parts
// that are built round one: the envelopes, the glide, the smoothed sample-and-hold.
#pragma once

namespace wanderer
{
    // The amplifier's curve: a straight line for small inputs, flat for large ones (tanh, near enough; exactly
    // flat from 3 on)
    template <typename Number>
    inline Number softCurve (Number x)
    {
        x = x > Number (3) ? Number (3) : (x < Number (-3) ? Number (-3) : x);
        return x * (Number (27) + x * x) / (Number (27) + Number (9) * x * x);
    }

    // The amplifier charging a capacitor towards a target: the move of one sample for a voltage `error` away from
    // the target. Far away the current is steady (`step` per sample); within about `landing` of the target it
    // falls off, so the voltage lands softly. Never past the target.
    template <typename Number>
    inline Number towards (Number error, Number step, Number landing)
    {
        const Number move = step * softCurve (error / landing);
        if (error >= Number (0))
            return move > error ? error : move;
        return move < error ? error : move;
    }
}
