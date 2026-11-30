#include "presets.h"

#include "parameters.h"

#include "arpeggiator/arp_sequencer.h"

#include "WandererBanks.h"

#include <algorithm>
#include <map>

namespace wanderer
{
    namespace
    {
        juce::File& folderInUse()
        {
            static juce::File folder;
            return folder;
        }

        presetmenu::Format makeFormat()
        {
            presetmenu::Format format;
            format.product = "Wanderer";
            format.bankExtension = kBankExtension;
            format.presetExtension = kPresetExtension;
            format.nameLength = kNameLength;
            format.initName = "Default PROG";
            // beside the values a preset keeps the ARP tab whole
            format.extraTag = arpeggiator::ArpSequencer::kXmlTag;
            const Patch init = defaultPatch();
            for (int i = 0; i < kNumParams; ++i)
            {
                presetmenu::Param param;
                param.id = paramId (i);
                param.minimum = details (i).min;
                param.maximum = details (i).max;
                param.initial = init[(size_t) i];
                param.stored = storedInPreset (i);
                format.params.push_back (param);
            }
            return format;
        }

        // The factory banks the plugin carries (data/banks), in the order of their files' names (the number a
        // file's name starts with is the bank's place in the row). A bank's file in the player's folder is named
        // after the bank, as it always was.
        std::vector<presetmenu::FactoryBank> carriedBanks()
        {
            std::map<juce::String, juce::String> files;
            for (int i = 0; i < wandererbanks::namedResourceListSize; ++i)
            {
                int size = 0;
                if (const char* data = wandererbanks::getNamedResource (wandererbanks::namedResourceList[i], size))
                    files[wandererbanks::originalFilenames[i]] = juce::String::fromUTF8 (data, size);
            }
            juce::StringArray names, texts;
            for (const auto& [name, text] : files)
            {
                names.add (name);
                texts.add (text);
            }
            auto banks = presetmenu::factoryBanksFrom (fileForm().format(), names, texts);
            for (auto& bank : banks)
                bank.fileName = {};
            banks.erase (std::remove_if (banks.begin(), banks.end(), [] (const presetmenu::FactoryBank& bank)
                                         { return bank.presets.empty(); }),
                         banks.end());
            return banks;
        }

        struct Made
        {
            std::vector<Preset> sounds;
            std::vector<FactoryBank> banks;
        };

        const Made& made()
        {
            static const Made all = []
            {
                Made result;
                for (const auto& bank : carriedBanks())
                {
                    result.banks.push_back ({ bank.name, (int) result.sounds.size(), (int) bank.presets.size(), bank.stamp });
                    result.sounds.insert (result.sounds.end(), bank.presets.begin(), bank.presets.end());
                }
                return result;
            }();
            return all;
        }
    }

    const presetmenu::FileForm& fileForm()
    {
        static const presetmenu::FileForm form (makeFormat());
        return form;
    }

    Preset initPreset()
    {
        return fileForm().initPreset();
    }

    Patch patchOf (const Preset& preset)
    {
        Patch patch = defaultPatch();
        for (size_t i = 0; i < patch.size() && i < preset.values.size(); ++i)
            patch[i] = preset.values[i];
        return patch;
    }

    const std::vector<Preset>& factoryBank()            { return made().sounds; }
    const std::vector<FactoryBank>& factoryBanks()      { return made().banks; }

    std::unique_ptr<juce::XmlElement> presetToXml (const Preset& preset)                { return fileForm().presetToXml (preset); }
    bool presetFromXml (const juce::XmlElement& xml, Preset& preset)                    { return fileForm().presetFromXml (xml, preset); }
    bool savePresetFile (const juce::File& file, const Preset& preset)                  { return fileForm().savePresetFile (file, preset); }
    bool loadPresetFile (const juce::File& file, Preset& preset)                        { return fileForm().loadPresetFile (file, preset); }
    BankFile readBankFile (const juce::File& file)                                      { return fileForm().readBankFile (file); }
    BankFile readBankText (const juce::String& xmlText)                                 { return fileForm().readBankText (xmlText); }

    bool writeBankFile (const juce::File& file, const juce::String& name, const std::vector<Preset>& presets,
                        const juce::String& stamp, bool edited)
    {
        return fileForm().writeBankFile (file, name, presets, stamp, edited);
    }

    juce::File dataFolder()
    {
        return juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile ("Wanderer");
    }

    juce::File banksFolder()
    {
        if (folderInUse() != juce::File())
            return folderInUse();
        return dataFolder().getChildFile ("Banks");
    }

    void setBanksFolder (const juce::File& folder)
    {
        folderInUse() = folder;
    }

    // a folder of the checks' own: its files are removed, not put in the Recycle Bin
    BankMemory::BankMemory()
        : presetmenu::BankMemory (makeFormat(), carriedBanks(), folderInUse())
    {
    }
}
