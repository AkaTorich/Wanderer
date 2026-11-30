// Wanderer: the plugin. An instrument: notes and controllers in, stereo out. Its side input is the mixer's
// EXTERNAL channel (a sound from another track goes through the filters). The PRESETS tab (Code\Libraries\PresetMenu)
// shows the memory.
#pragma once

#include "parameters.h"
#include "presets.h"
#include "engine/engine.h"

#include "arpeggiator/arp_sequencer.h"
#include "presetmenu/preset_host.h"

#include <juce_audio_processors/juce_audio_processors.h>

namespace wanderer
{
    using arpeggiator::ArpSequencer;

    class WandererProcessor : public juce::AudioProcessor,
                              public juce::VST3ClientExtensions,
                              public presetmenu::Host,
                              private juce::AsyncUpdater,
                              private BankMemory::Listener
    {
    public:
        WandererProcessor();
        ~WandererProcessor() override;

        void prepareToPlay (double sampleRate, int maximumExpectedSamplesPerBlock) override;
        void releaseResources() override {}
        bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
        void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
        using AudioProcessor::processBlock;

        juce::AudioProcessorEditor* createEditor() override;
        bool hasEditor() const override { return true; }

        const juce::String getName() const override { return "Wanderer"; }
        bool acceptsMidi() const override { return true; }
        bool producesMidi() const override { return false; }
        double getTailLengthSeconds() const override { return 10.0; }

        // The memory places, counted in one row through all the banks, are also the host's programs
        int getNumPrograms() override { return store->size(); }
        int getCurrentProgram() override { return presetIndex.load(); }
        void setCurrentProgram (int index) override;
        const juce::String getProgramName (int index) override;
        void changeProgramName (int, const juce::String&) override {}

        void getStateInformation (juce::MemoryBlock& destData) override;
        void setStateInformation (const void* data, int sizeInBytes) override;

        // The input is a side input (not the main one): a host offers it as a side-chain of the instrument
        juce::VST3ClientExtensions* getVST3ClientExtensions() override { return this; }
        bool getPluginHasMainInput() const override { return false; }

        juce::AudioProcessorValueTreeState& state() { return apvts; }
        const ParamReader& params() const { return reader; }
        const Engine& engine() const { return synth; }

        // The ARP tab's sequencer: it stands between the incoming notes and the synth. Its pattern is kept with
        // the project (the plugin's state) and in its own files, not in the presets: changing the sound leaves
        // the melody playing.
        ArpSequencer& arp() { return sequencer; }
        // The tab the window shows (0 the panel, 1 ARP), remembered while the plugin lives
        int shownTab() const { return tab.load(); }
        void setShownTab (int index) { tab.store (index); }

        // ---- presets (the window's thread)
        BankMemory& bank() { return *store; }
        int presetNumber() const override { return presetIndex.load(); }        // 0-based place in the row of all banks
        juce::String presetName() const override;
        void setPresetName (const juce::String& name);
        void loadPreset (int index) override;   // a memory place onto the panel; the sound before it is kept for Recall
        void savePreset (int index);            // the panel into a memory place
        int saveNewPreset (int bank);           // the panel into a new place at the end of a bank; that place
        bool canRecall() const { return hasLast; }
        void recallLastSound();                 // the sound that was on the panel before the last preset load
        void initParameters();
        Preset panelSound() const override;     // what is on the panel now
        void applySound (const Preset& sound) override;    // puts a sound on the panel (parameters a preset does not hold stay)
        bool panelEdited() const;               // the panel differs from the memory place it was loaded from

        // presetmenu::Host: what the PRESETS tab asks
        presetmenu::BankMemory& memory() override           { return *store; }
        void storePreset (int index) override               { savePreset (index); }
        int storeNewPreset (int bank) override              { return saveNewPreset (bank); }
        void initSound() override                           { initParameters(); }
        // a short message of the tab ("Bank saved"): the window shows it on the display
        void say (const juce::String& text) override        { message = text; ++messages; }
        juce::String message;
        int messages = 0;
        // counts up whenever a preset brought the ARP tab's pattern: the window reads the tab anew
        std::atomic<int> arpLoads { 0 };

        // For the MIDI lamp: true once after notes or controllers came in
        bool takeMidiActivity() { return midiActivity.exchange (false); }

    private:
        static BusesProperties buses();
        void handleAsyncUpdate() override;
        void handleMidi (const juce::MidiMessage& message);
        void placesMoved (int at, int by) override;     // presets were added or taken out before the place in use

        juce::AudioProcessorValueTreeState apvts;
        ParamReader reader;
        Engine synth;
        ArpSequencer sequencer;
        double preparedRate = 44100.0;
        std::atomic<int> tab { 0 };
        juce::SharedResourcePointer<BankMemory> store;

        std::atomic<int> presetIndex { 0 };
        std::atomic<int> pendingProgram { -1 };
        std::atomic<bool> midiActivity { false };
        juce::String name;
        juce::CriticalSection nameLock;         // the host may ask for the state from another thread
        Preset lastSound;
        bool hasLast = false;

        std::vector<float> external;            // the side input mixed to one channel
    };
}
