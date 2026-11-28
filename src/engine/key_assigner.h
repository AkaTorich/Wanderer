// Wanderer: which key of those held down sounds, and when the envelopes start again.
// Keyboard Modes: Lower Key, Higher Key, Last Key, 1 Key Only (the first key pressed sounds).
// Trigger Modes: Single (the envelopes start again only after all keys are up), Multi (with each new sounding note).
#pragma once

namespace wanderer
{
    class KeyAssigner
    {
    public:
        enum Mode { kLowerKey, kHigherKey, kLastKey, kOneKeyOnly };

        struct Change
        {
            bool noteChanged = false;   // another key sounds now
            bool trigger = false;       // the envelopes start (again)
            bool gateOff = false;       // the last key went up
        };

        void clear() { count_ = 0; }

        void setMode (int mode)      { mode_ = mode; }
        void setMultiTrigger (bool multi) { multi_ = multi; }

        bool gate() const            { return count_ > 0; }
        int note() const             { return note_; }
        float velocity() const       { return velocity_; }
        float releaseVelocity() const { return releaseVelocity_; }

        Change noteOn (int note, float velocity)
        {
            const bool hadKeys = count_ > 0;
            remove (note);
            if (count_ < kMaxKeys)
            {
                keys_[count_] = note;
                velocities_[count_] = velocity;
                ++count_;
            }
            return settle (hadKeys, true);
        }

        Change noteOff (int note, float releaseVelocity)
        {
            const bool hadKeys = count_ > 0;
            if (! remove (note))
                return {};
            releaseVelocity_ = releaseVelocity;
            return settle (hadKeys, false);
        }

    private:
        static constexpr int kMaxKeys = 32;

        bool remove (int note)
        {
            for (int i = 0; i < count_; ++i)
            {
                if (keys_[i] == note)
                {
                    for (int j = i + 1; j < count_; ++j)
                    {
                        keys_[j - 1] = keys_[j];
                        velocities_[j - 1] = velocities_[j];
                    }
                    --count_;
                    return true;
                }
            }
            return false;
        }

        int chosen() const
        {
            int best = 0;
            for (int i = 1; i < count_; ++i)
            {
                if (mode_ == kLowerKey && keys_[i] < keys_[best])
                    best = i;
                else if (mode_ == kHigherKey && keys_[i] > keys_[best])
                    best = i;
                else if (mode_ == kLastKey)
                    best = i;
                // kOneKeyOnly: the oldest key held, which is the first in the list
            }
            return best;
        }

        Change settle (bool hadKeys, bool pressed)
        {
            Change change;
            if (count_ == 0)
            {
                change.gateOff = hadKeys;
                return change;
            }

            const int index = chosen();
            const bool changed = ! hadKeys || keys_[index] != note_;
            if (changed)
            {
                note_ = keys_[index];
                // the force of a key pressed now; a key returned to keeps the force of the last strike
                if (pressed || ! hadKeys)
                    velocity_ = velocities_[index];
                change.noteChanged = true;
            }
            change.trigger = ! hadKeys || (multi_ && changed);
            return change;
        }

        int keys_[kMaxKeys] = {};
        float velocities_[kMaxKeys] = {};
        int count_ = 0;
        int mode_ = kLowerKey;
        bool multi_ = false;
        int note_ = 60;
        float velocity_ = 1.0f;
        float releaseVelocity_ = 0.0f;
    };
}
