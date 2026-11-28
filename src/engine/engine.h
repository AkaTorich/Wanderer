// Wanderer: the sound engine. Takes the panel's values, the keys and the controllers, gives stereo sound.
// Inside: the key logic, the gates and the two envelopes (contour.h), Pot Mapping and the programmable shapers,
// the voice (voice.h) computed above the output rate, and Vital's half-band filters that bring it down. Nothing is
// computed while the instrument is silent.
#pragma once

#include "contour.h"
#include "key_assigner.h"
#include "params.h"
#include "voice.h"

#include "../vital/iir_halfband_decimator.h"

#include <atomic>
#include <memory>

namespace wanderer
{
    class Engine
    {
    public:
        Engine();
        ~Engine();

        void prepare (double sampleRate);
        void reset();

        // The panel. Call before render() whenever the values may have changed.
        void setPatch (const Patch& patch);

        // Playing
        void noteOn (int note, float velocity);
        void noteOff (int note, float releaseVelocity);
        void allNotesOff();
        void setPitchBend (float value)   { pitchBend_ = value; }                      // -1..1
        void setModWheel (float value)    { modWheel_ = value; }                       // 0..1
        void setPressure (float value)    { pressure_ = value; }                       // 0..1
        void setMod1 (float value)        { mod1_ = value; }                           // controller 2, 0..1, rests at 1
        void setMod2 (float value)        { mod2_ = value; }                           // controller 4, 0..1, rests at 1
        void setGlideSwitch (bool on)     { glideOn_ = on; }                           // controller 65
        void setReleaseSwitch (bool on)   { releaseOn_ = on; }                         // controller 64

        // The host's clock, for the MIDI positions of LFO SYNC and of the envelope gate sources
        void setTransport (bool playing, double quarterNotes, double beatsPerMinute);

        // `external` is the input signal or null. Any number of samples.
        void render (float* left, float* right, const float* external, int numSamples);

        // True while nothing sounds and nothing is being computed
        bool idle() const                 { return idle_; }
        int oversampling() const          { return oversampling_; }

        // For the window's lamps
        float lfoLamp() const             { return lfoLamp_.load (std::memory_order_relaxed); }
        float externalLamp() const        { return externalLamp_.load (std::memory_order_relaxed); }

    private:
        struct Performance;

        void renderChunk (float* left, float* right, const float* external, int numSamples);
        void restSilent (float* left, float* right, const float* external, int numSamples);
        void aim (VoiceTargets& targets, Performance& performance);
        void runGates();
        float pointValue (int point, const Performance& performance, bool centred) const;
        bool canWake() const;

        double sampleRate_ = 44100.0;
        int oversampling_ = 4;

        Patch patch_ {};
        KeyAssigner keys_;
        Voice voice_;
        VoiceTargets targets_;

        // playing controls
        float pitchBend_ = 0.0f, modWheel_ = 0.0f, pressure_ = 0.0f, mod1_ = 1.0f, mod2_ = 1.0f;
        bool glideOn_ = false, releaseOn_ = true;
        float lastGlideParam_ = -1.0f, lastReleaseParam_ = -1.0f;
        bool keyTrigger_ = false, noteOnSeen_ = false;

        // gates of the two envelopes (0 filter, 1 volume)
        bool gate_[2] = { false, false };
        bool clockGate_ = false;
        bool hostPlaying_ = false;
        double quarterNotes_ = 0.0, beatsPerMinute_ = 120.0;

        // the two envelopes (0 filter, 1 volume) and their values for the block being computed, at the voice's rate
        static constexpr int kMaxVoiceSamples = 128;
        Contour contours_[2];
        vital::poly_float envelopes_[kMaxVoiceSamples];

        // above the output rate, then down
        std::unique_ptr<vital::Output> voiceOut_;
        std::unique_ptr<vital::IirHalfbandDecimator> half1_, half2_;
        float externalUp_[vital::kMaxBufferSize] = {};
        float lastExternal_ = 0.0f;

        // silence
        bool idle_ = true;
        int quietSamples_ = 0;
        float power_ = 0.0f;                 // 0..1, the POWER switch, moved without a click
        float restLfoKnob_ = -1.0f, restLfoHz_ = 1.0f;
        float sustain_[2] = { 0.5f, 1.0f };  // the two SUSTAIN levels as the envelopes get them (smoothed)

        std::atomic<float> lfoLamp_ { 0.0f }, externalLamp_ { 0.0f };
    };
}
