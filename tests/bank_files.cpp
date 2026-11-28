// WandererTest --export-banks <folder>: writes every factory bank the program holds to a bank file there
// (01_bass.wandererbank, 02_rolling_acid_bass.wandererbank, ...). The number in a file's name is the bank's place
// in the row; the bank's own name is inside the file.
#include "test_tools.h"

#include "plugin/presets.h"

namespace wanderer::test
{
    void exportBanks (const juce::File& folder)
    {
        const auto& sounds = factoryBank();
        const auto& banks = factoryBanks();
        int written = 0;
        for (size_t i = 0; i < banks.size(); ++i)
        {
            const auto& bank = banks[i];
            // the file's name: the bank's name in small letters, everything else a line
            juce::String plain;
            for (auto c : bank.name.toLowerCase())
                plain << (juce::CharacterFunctions::isLetterOrDigit (c) ? juce::String::charToString (c) : juce::String ("_"));
            while (plain.contains ("__"))
                plain = plain.replace ("__", "_");
            const auto file = folder.getChildFile (juce::String ((int) i + 1).paddedLeft ('0', 2) + "_" + plain + kBankExtension);
            const std::vector<Preset> presets (sounds.begin() + bank.first, sounds.begin() + bank.first + bank.count);
            if (writeBankFile (file, bank.name, presets))
                ++written;
            std::printf ("%s: %s, %d presets\n", file.getFileName().toRawUTF8(), bank.name.toRawUTF8(), bank.count);
        }
        std::printf ("%d of %d banks written to %s\n", written, (int) banks.size(), folder.getFullPathName().toRawUTF8());
    }
}
