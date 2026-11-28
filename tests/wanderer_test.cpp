// WandererTest: checks of the sound and of the window without a DAW.
//   WandererTest [folder]      all checks; with a folder, sounds and window snapshots are written there
//   WandererTest --probe       prints raw measurements of the engine (used to set src/engine/calibration.h)
//   WandererTest --profile     how much of a block the sound takes, playing and silent
//   WandererTest --window      a live window on screen: how much of a core it takes
//   WandererTest --shots <folder>   only the window snapshots
//   WandererTest --bank <banks> <report>   the bank files of a folder (data/banks) in one pass: evens their
//                              loudness out (the files are written again) and lists the sounds that sound alike
//   WandererTest --export-banks <folder>   writes the factory banks the program carries to bank files
//   WandererTest --skin-template <folder>  writes the built-in look there as a skin's pictures
#include "test_tools.h"

#include "plugin/presets.h"

namespace wanderer::test
{
    void probe();
    int soundChecks (const juce::File& folder);
    void profile();
    void bankFiles (const juce::File& banksFolder, const juce::File& reportFolder);
    void exportBanks (const juce::File& folder);
    void skinTemplate (const juce::File& folder);
    void windowShots (const juce::File& folder);
    void menuChecks();
    void skinCheck (const juce::File& folder);
    void tabChecks (const juce::File& folder);
    void windowProfile();
}

int main (int argc, char* argv[])
{
    using namespace wanderer::test;
    juce::ScopedJuceInitialiser_GUI juce;

    // the checks keep their banks in a folder of their own, emptied at the start: the player's banks are not
    // read and not written
    {
        const auto banks = juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("WandererTestBanks");
        for (const auto& file : banks.findChildFiles (juce::File::findFiles, false, juce::String ("*") + wanderer::kBankExtension))
            file.deleteFile();
        wanderer::setBanksFolder (banks);
    }

    const juce::String first = argc > 1 ? juce::String (argv[1]) : juce::String();
    auto folderFrom = [] (const juce::String& name)
    {
        auto folder = juce::File::getCurrentWorkingDirectory().getChildFile (name);
        folder.createDirectory();
        return folder;
    };

    if (first == "--probe")
    {
        probe();
        return 0;
    }
    if (first == "--profile")
    {
        profile();
        return 0;
    }
    if (first == "--window")
    {
        windowProfile();
        return 0;
    }
    if (first == "--export-banks" && argc > 2)
    {
        exportBanks (folderFrom (argv[2]));
        return 0;
    }
    if (first == "--bank" && argc > 3)
    {
        bankFiles (folderFrom (argv[2]), folderFrom (argv[3]));
        return 0;
    }
    if (first == "--skin-template" && argc > 2)
    {
        skinTemplate (folderFrom (argv[2]));
        return 0;
    }
    if (first == "--shots" && argc > 2)
    {
        windowShots (folderFrom (argv[2]));
        skinCheck (folderFrom (argv[2]));
        tabChecks (folderFrom (argv[2]));
        return failures() == 0 ? 0 : 1;
    }

    juce::File folder;
    if (first.isNotEmpty() && ! first.startsWith ("--"))
        folder = folderFrom (first);

    soundChecks (folder);
    menuChecks();
    windowShots (folder);
    skinCheck (folder);
    tabChecks (folder);

    std::printf ("\n%s (%d failed)\n", failures() == 0 ? "ALL PASSED" : "FAILED", failures());
    return failures() == 0 ? 0 : 1;
}
