// Wanderer: the factory banks. They are ordinary bank files, data/banks/*.wandererbank, carried inside the plugin
// (CMakeLists.txt puts them into the binary data); the number a file's name starts with is the bank's place in
// the row. To change a factory sound: change it in the synth, Save Bank, put the file in data/banks under its
// name there, build. A bank is as long as its file makes it.
#include "presets.h"

#include "BinaryData.h"

#include <algorithm>

namespace wanderer
{
    namespace
    {
        struct Made
        {
            std::vector<Preset> sounds;
            std::vector<FactoryBank> banks;
        };

        const Made& made()
        {
            static const Made all = []
            {
                // the bank files among the plugin's data, in the order of their names
                std::vector<int> files;
                for (int i = 0; i < BinaryData::namedResourceListSize; ++i)
                    if (juce::String (BinaryData::originalFilenames[i]).endsWithIgnoreCase (kBankExtension))
                        files.push_back (i);
                std::sort (files.begin(), files.end(), [] (int a, int b)
                {
                    return juce::String (BinaryData::originalFilenames[a]).compare (BinaryData::originalFilenames[b]) < 0;
                });

                Made result;
                for (int i : files)
                {
                    int size = 0;
                    const char* data = BinaryData::getNamedResource (BinaryData::namedResourceList[i], size);
                    const juce::String text = juce::String::fromUTF8 (data, size);
                    const BankFile bank = readBankText (text);
                    if (! bank.read || bank.presets.empty())
                        continue;
                    result.banks.push_back ({ bank.name, (int) result.sounds.size(), (int) bank.presets.size(),
                                              juce::String::toHexString (text.hashCode64()) });
                    result.sounds.insert (result.sounds.end(), bank.presets.begin(), bank.presets.end());
                }
                return result;
            }();
            return all;
        }
    }

    const std::vector<Preset>& factoryBank()            { return made().sounds; }
    const std::vector<FactoryBank>& factoryBanks()      { return made().banks; }
}
