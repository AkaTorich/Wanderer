#include "plugin_processor.h"

#include "ui/plugin_editor.h"

namespace wanderer
{
    namespace
    {
        const char* const kStateTag = "Wanderer";
    }

    juce::AudioProcessor::BusesProperties WandererProcessor::buses()
    {
        auto properties = BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true);
        // the standalone program opens no input: it would ask for the microphone
        if (! juce::JUCEApplicationBase::isStandaloneApp())
            properties = properties.withInput ("External", juce::AudioChannelSet::stereo(), false);
        return properties;
    }

    WandererProcessor::WandererProcessor()
        : AudioProcessor (buses()),
          apvts (*this, nullptr, kStateTag, createParameterLayout()),
          reader (apvts)
    {
        // the panel starts on the first memory place
        const Preset& first = store->get (0);
        name = first.name;
        for (int i = 0; i < kNumParams; ++i)
            if (storedInPreset (i))
                if (auto* parameter = apvts.getParameter (paramId (i)))
                    parameter->setValueNotifyingHost (parameter->convertTo0to1 (first.values[(size_t) i]));
        store->addListener (this);
    }

    WandererProcessor::~WandererProcessor()
    {
        store->removeListener (this);
        cancelPendingUpdate();
    }

    void WandererProcessor::placesMoved (int at, int by)
    {
        int index = presetIndex.load();
        if (by > 0)
            index += index >= at ? by : 0;
        else if (index >= at - by)
            index += by;
        else if (index >= at)
            index = at;
        presetIndex.store (juce::jlimit (0, juce::jmax (0, store->size() - 1), index));
    }

    void WandererProcessor::prepareToPlay (double sampleRate, int maximumExpectedSamplesPerBlock)
    {
        synth.setPatch (reader.read());
        synth.prepare (sampleRate);
        preparedRate = sampleRate;
        external.assign ((size_t) juce::jmax (maximumExpectedSamplesPerBlock, 4096), 0.0f);
    }

    bool WandererProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
    {
        const auto out = layouts.getMainOutputChannelSet();
        if (out != juce::AudioChannelSet::stereo() && out != juce::AudioChannelSet::mono())
            return false;
        const auto in = layouts.getMainInputChannelSet();
        return in.isDisabled() || in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo();
    }

    void WandererProcessor::handleMidi (const juce::MidiMessage& m)
    {
        if (m.isNoteOn())
            synth.noteOn (m.getNoteNumber(), m.getFloatVelocity());
        else if (m.isNoteOff())
            synth.noteOff (m.getNoteNumber(), m.getFloatVelocity());
        else if (m.isPitchWheel())
            synth.setPitchBend ((float) (m.getPitchWheelValue() - 8192) / 8192.0f);
        else if (m.isChannelPressure())
            synth.setPressure ((float) m.getChannelPressureValue() / 127.0f);
        else if (m.isAftertouch())
            synth.setPressure ((float) m.getAfterTouchValue() / 127.0f);
        else if (m.isAllNotesOff() || m.isAllSoundOff())
            synth.allNotesOff();
        else if (m.isProgramChange())
        {
            pendingProgram.store (m.getProgramChangeNumber());
            triggerAsyncUpdate();
        }
        else if (m.isController())
        {
            const float value = (float) m.getControllerValue() / 127.0f;
            switch (m.getControllerNumber())
            {
                case 1:   synth.setModWheel (value); break;
                case 2:   synth.setMod1 (value); break;                         // MOD1: the PEDAL/ON bus
                case 4:   synth.setMod2 (value); break;                         // MOD2: the ON/MOD2 source
                case 64:  synth.setReleaseSwitch (m.getControllerValue() >= 64); break;
                case 65:  synth.setGlideSwitch (m.getControllerValue() >= 64); break;
                default:  break;
            }
        }
        else
            return;
        midiActivity.store (true);
    }

    void WandererProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
    {
        juce::ScopedNoDenormals noDenormals;
        const int numSamples = buffer.getNumSamples();

        // the host's clock; without a host (or without a tempo from it) the sequencer runs at 120
        bool hostPlaying = false;
        double hostQuarters = 0.0, tempo = 120.0;
        if (auto* head = getPlayHead())
        {
            if (auto position = head->getPosition())
            {
                const auto quarters = position->getPpqPosition();
                const auto bpm = position->getBpm();
                hostPlaying = position->getIsPlaying() && quarters.hasValue();
                hostQuarters = quarters.orFallback (0.0);
                if (bpm.orFallback (0.0) > 1.0)
                    tempo = *bpm;
                synth.setTransport (hostPlaying, hostQuarters, bpm.orFallback (0.0));
            }
        }

        // the ARP tab's sequencer: with it on, the notes that came in are the tonic and its pattern is what plays
        sequencer.process (midi, numSamples, preparedRate, tempo, hostPlaying, hostQuarters);

        synth.setPatch (reader.read());

        // the side input, mixed to one channel before the output overwrites the shared buffer
        const float* input = nullptr;
        if (getBusCount (true) > 0 && getBus (true, 0)->isEnabled() && reader.get (kExternalOn) > 0.5f
            && numSamples <= (int) external.size())
        {
            const auto in = getBusBuffer (buffer, true, 0);
            if (in.getNumChannels() > 0)
            {
                const float gain = 1.0f / (float) in.getNumChannels();
                std::fill (external.begin(), external.begin() + numSamples, 0.0f);
                for (int channel = 0; channel < in.getNumChannels(); ++channel)
                    juce::FloatVectorOperations::addWithMultiply (external.data(), in.getReadPointer (channel), gain, numSamples);
                input = external.data();
            }
        }

        auto out = getBusBuffer (buffer, false, 0);
        float* left = out.getWritePointer (0);
        float* right = out.getNumChannels() > 1 ? out.getWritePointer (1) : nullptr;
        // with one output channel the right side is made in a spare stretch and mixed into the left
        float rightScratch[512];
        int done = 0;
        auto renderTo = [&] (int until)
        {
            while (done < until)
            {
                const int count = juce::jmin (until - done, 512);
                float* r = right != nullptr ? right + done : rightScratch;
                synth.render (left + done, r, input != nullptr ? input + done : nullptr, count);
                if (right == nullptr)
                    for (int i = 0; i < count; ++i)
                        left[done + i] = 0.5f * (left[done + i] + rightScratch[i]);
                done += count;
            }
        };

        for (const auto metadata : midi)
        {
            renderTo (juce::jlimit (0, numSamples, metadata.samplePosition));
            handleMidi (metadata.getMessage());
        }
        renderTo (numSamples);
        midi.clear();

        // a host may hand over more channels than the two buses have
        for (int channel = getTotalNumOutputChannels(); channel < buffer.getNumChannels(); ++channel)
            buffer.clear (channel, 0, numSamples);
    }

    juce::AudioProcessorEditor* WandererProcessor::createEditor()
    {
        return new WandererEditor (*this);
    }

    void WandererProcessor::handleAsyncUpdate()
    {
        const int program = pendingProgram.exchange (-1);
        if (program >= 0)
            setCurrentProgram (program);
    }

    void WandererProcessor::setCurrentProgram (int index)
    {
        if (juce::isPositiveAndBelow (index, store->size()))
            loadPreset (index);
    }

    const juce::String WandererProcessor::getProgramName (int index)
    {
        return store->get (index).name;
    }

    juce::String WandererProcessor::presetName() const
    {
        const juce::ScopedLock lock (nameLock);
        return name;
    }

    void WandererProcessor::setPresetName (const juce::String& newName)
    {
        const juce::ScopedLock lock (nameLock);
        name = newName.substring (0, kNameLength);
    }

    Preset WandererProcessor::panelSound() const
    {
        // the sound and the ARP tab whole (its pattern, ON, LATCH): what a preset handed on needs to play the same
        Preset sound;
        sound.name = presetName();
        const Patch patch = reader.read();
        sound.values.assign (patch.begin(), patch.end());
        sound.extra = sequencer.toXml()->toString (juce::XmlElement::TextFormat().singleLine().withoutHeader());
        return sound;
    }

    void WandererProcessor::applySound (const Preset& sound)
    {
        setPresetName (sound.name);
        for (int i = 0; i < kNumParams; ++i)
            if (storedInPreset (i))
                setParam (apvts, i, sound.values[(size_t) i]);
        // the ARP tab as the preset keeps it (a factory preset has none: the tab stays as it is)
        if (sound.extra.isNotEmpty())
            if (const auto arp = juce::parseXML (sound.extra))
            {
                sequencer.fromXml (*arp);
                arpLoads.fetch_add (1);
            }
    }

    bool WandererProcessor::panelEdited() const
    {
        const Preset& stored = store->get (presetIndex.load());
        for (int i = 0; i < kNumParams; ++i)
            if (storedInPreset (i) && std::abs (stored.values[(size_t) i] - reader.get (i)) > 1.0e-4f)
                return true;
        return false;
    }

    void WandererProcessor::loadPreset (int index)
    {
        if (! juce::isPositiveAndBelow (index, store->size()))
            return;
        if (panelEdited())
        {
            lastSound = panelSound();
            hasLast = true;
        }
        presetIndex.store (index);
        applySound (store->get (index));
    }

    void WandererProcessor::savePreset (int index)
    {
        if (! juce::isPositiveAndBelow (index, store->size()))
            return;
        store->set (index, panelSound());
        presetIndex.store (index);
        updateHostDisplay (ChangeDetails().withProgramChanged (true));
    }

    int WandererProcessor::saveNewPreset (int bank)
    {
        const int index = store->add (bank, panelSound());
        presetIndex.store (index);
        updateHostDisplay (ChangeDetails().withProgramChanged (true));
        return index;
    }

    void WandererProcessor::recallLastSound()
    {
        if (! hasLast)
            return;
        const Preset now = panelSound();
        applySound (lastSound);
        lastSound = now;
    }

    void WandererProcessor::initParameters()
    {
        lastSound = panelSound();
        hasLast = true;
        applySound (initPreset());
    }

    void WandererProcessor::getStateInformation (juce::MemoryBlock& destData)
    {
        auto tree = apvts.copyState();
        // the place in use by its bank and its number there: the row's own count moves as banks grow
        const auto place = store->where (presetIndex.load());
        tree.setProperty ("presetNumber", presetIndex.load(), nullptr);
        tree.setProperty ("presetBank", store->bankName (place.bank), nullptr);
        tree.setProperty ("presetPlace", place.place, nullptr);
        tree.setProperty ("presetName", presetName(), nullptr);
        if (auto xml = tree.createXml())
        {
            xml->addChildElement (sequencer.toXml().release());
            copyXmlToBinary (*xml, destData);
        }
    }

    void WandererProcessor::setStateInformation (const void* data, int sizeInBytes)
    {
        if (auto xml = getXmlFromBinary (data, sizeInBytes))
        {
            if (! xml->hasTagName (apvts.state.getType()))
                return;
            // the sequencer's pattern travels beside the parameters, not among them
            if (auto* arpXml = xml->getChildByName (ArpSequencer::kXmlTag))
            {
                sequencer.fromXml (*arpXml);
                xml->removeChildElement (arpXml, true);
            }
            const auto tree = juce::ValueTree::fromXml (*xml);
            int index = (int) tree.getProperty ("presetNumber", 0);
            const int bank = store->findBank (tree.getProperty ("presetBank", juce::String()).toString());
            if (bank >= 0 && store->bankSize (bank) > 0)
                index = store->indexOf (bank, (int) tree.getProperty ("presetPlace", 0));
            presetIndex.store (juce::jlimit (0, juce::jmax (0, store->size() - 1), index));
            setPresetName (tree.getProperty ("presetName", store->get (presetIndex.load()).name).toString());
            apvts.replaceState (tree);
        }
    }
}
