// Wanderer: a preset (a name and the panel's values), its file form, the factory banks and the memory. The memory and
// its files' form are Code\Libraries\PresetMenu's, made from Wanderer's own (2026) for every synth of the line; here
// is what is Wanderer's: a preset's values are every parameter in the order of engine/param_list.h, and those a
// preset does not hold (FINE TUNE, the headphones, the panel's light, POWER, KEY TRANSPOSE) are never written.
// The memory is a row of banks, each holding as many presets as are put into it; there is no fixed count of
// either. The factory banks are built into the plugin; the banks made by the player are files.
#pragma once

#include "engine/params.h"

#include "presetmenu/bank_memory.h"

#include <vector>

namespace wanderer
{
    constexpr int kNameLength = 24;                 // as the instrument: two lines of twelve characters
    inline const char* const kPresetExtension = ".wanderer";
    inline const char* const kBankExtension = ".wandererbank";

    // A preset: its name and its values, every parameter in the order of param_list.h
    using presetmenu::Preset;
    using presetmenu::BankFile;

    // How Wanderer's memory is kept (the files' form)
    const presetmenu::FileForm& fileForm();

    // "Init. Parameters": the basic sound new sounds are started from
    Preset initPreset();
    // A preset's values as the engine reads them
    Patch patchOf (const Preset& preset);

    // The sounds the instrument comes with. They are bank files like any other (data/banks/*.wandererbank), carried
    // inside the plugin and written to Documents\Wanderer\Banks, where the plugin reads them from. Here: every
    // factory bank in a row, and where each bank lies in that row.
    struct FactoryBank
    {
        juce::String name;
        int first = 0, count = 0;
        juce::String stamp;                         // tells one issue of the bank's sounds from another
    };
    const std::vector<Preset>& factoryBank();
    const std::vector<FactoryBank>& factoryBanks();

    // A preset as XML: <Preset name="..."><p id="cutoff" v="7"/>...</Preset>. Parameters a file does not name
    // take the Init value, so old files open after parameters are added.
    std::unique_ptr<juce::XmlElement> presetToXml (const Preset& preset);
    bool presetFromXml (const juce::XmlElement& xml, Preset& preset);

    bool savePresetFile (const juce::File& file, const Preset& preset);
    bool loadPresetFile (const juce::File& file, Preset& preset);

    // A bank as a file: <WandererBank name="..."> with its presets in order. A factory bank's file in the player's
    // folder also says which issue of the factory sounds it was written from (`stamp`) and whether the player
    // has changed it since (`edited`).
    BankFile readBankFile (const juce::File& file);
    BankFile readBankText (const juce::String& xmlText);
    bool writeBankFile (const juce::File& file, const juce::String& name, const std::vector<Preset>& presets,
                        const juce::String& stamp = {}, bool edited = false);

    // Documents\Wanderer: banks, presets, skins and arps are kept here
    juce::File dataFolder();
    // Documents\Wanderer\Banks: one file a bank. The checks point it elsewhere, to leave the player's banks alone
    // (before the memory is first made).
    juce::File banksFolder();
    void setBanksFolder (const juce::File& folder);

    // The instrument's memory, shared by every copy of the plugin (the library's, with Wanderer's form and factory
    // banks; a factory bank's file is named after the bank). Used from the window's thread only.
    class BankMemory : public presetmenu::BankMemory
    {
    public:
        BankMemory();
    };
}
