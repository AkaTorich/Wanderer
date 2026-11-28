// Wanderer: a preset (a name and the panel's values), its file form, the factory banks and the memory.
// The memory is a row of banks, each holding as many presets as are put into it; there is no fixed count of
// either. The factory banks are built into the plugin; the banks made by the player are files.
#pragma once

#include "engine/params.h"

#include <juce_core/juce_core.h>

#include <vector>

namespace wanderer
{
    constexpr int kNameLength = 24;                 // as the instrument: two lines of twelve characters
    inline const char* const kPresetExtension = ".wanderer";
    inline const char* const kBankExtension = ".wandererbank";

    struct Preset
    {
        juce::String name;
        Patch values {};
    };

    // "Init. Parameters": the basic sound new sounds are started from
    Preset initPreset();

    // The sounds the instrument comes with. They are bank files like any other (data/banks/*.wandererbank), carried
    // inside the plugin and written to Documents\Wanderer\Banks, where the plugin reads them from. Here: every
    // factory bank in a row (factory_presets.cpp), and where each bank lies in that row.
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
    struct BankFile
    {
        bool read = false;                          // the file was there and is a bank
        juce::String name, stamp;
        bool edited = false;
        std::vector<Preset> presets;
    };
    BankFile readBankFile (const juce::File& file);
    BankFile readBankText (const juce::String& xmlText);
    bool writeBankFile (const juce::File& file, const juce::String& name, const std::vector<Preset>& presets,
                        const juce::String& stamp = {}, bool edited = false);

    // Documents\Wanderer: banks, presets, skins and arps are kept here
    juce::File dataFolder();
    // Documents\Wanderer\Banks: one file a bank. The checks point it elsewhere, to leave the player's banks alone.
    juce::File banksFolder();
    void setBanksFolder (const juce::File& folder);

    // The instrument's memory, shared by every copy of the plugin. Used from the window's thread only.
    //
    // Presets are also counted in one row through all the banks (the display's -1/+1 and the host's programs
    // walk that row): `index` below is a place in the row, `bank` and `place` are a bank and a place inside it.
    //
    // Every bank is a file of Documents\Wanderer\Banks. A factory bank's file is written there from the copy the
    // plugin carries when it is missing, and written anew when a later version brings other factory sounds and
    // the player has not changed the file. Its factory places can be replaced but not taken out, and Factory
    // Presets puts them back.
    class BankMemory
    {
    public:
        // Told when presets appear or go, so a place held by number stays on its preset
        class Listener
        {
        public:
            virtual ~Listener() = default;
            // by > 0: that many places were put in at `at`; by < 0: that many were taken out from `at` on
            virtual void placesMoved (int at, int by) = 0;
        };

        struct Where
        {
            int bank = 0, place = 0;
        };

        BankMemory();

        // ---- the row
        int size() const                                    { return total; }
        const Preset& get (int index) const;
        Where where (int index) const;
        int indexOf (int bank, int place) const;

        // ---- the banks
        int numBanks() const                                { return (int) banks.size(); }
        const juce::String& bankName (int bank) const       { return at (bank).name; }
        int bankSize (int bank) const                       { return (int) at (bank).presets.size(); }
        bool isFactory (int bank) const                     { return at (bank).factory >= 0; }
        int findBank (const juce::String& name) const;      // -1 when there is none
        // A factory sound can be replaced but not taken out; everything else can go
        bool canRemove (int index) const;

        // ---- changes; each is written to the bank's file at once
        void set (int index, const Preset& preset);         // replaces what the place holds
        int add (int bank, const Preset& preset);           // a new place at the bank's end; its place in the row
        bool remove (int index);
        int addBank (const juce::String& name);             // an empty bank; its number
        bool renameBank (int bank, const juce::String& name);
        bool removeBank (int bank);                         // a player's bank: its file goes to the Recycle Bin
        int importBank (const juce::File& file);            // a bank file becomes a new bank; -1 when it is not one
        bool exportBank (int bank, const juce::File& file) const;
        void restoreFactory();                              // the factory sounds back in their places

        // Counts every change, so windows of other copies notice it
        int changes() const                                 { return changeCount; }

        void addListener (Listener* listener)               { listeners.add (listener); }
        void removeListener (Listener* listener)            { listeners.remove (listener); }

    private:
        struct Bank
        {
            juce::String name;
            std::vector<Preset> presets;
            int factory = -1;                               // its number among the factory banks, or -1
            bool edited = false;                            // a factory bank the player has changed
            juce::File file;
        };

        const Bank& at (int bank) const                     { return banks[(size_t) juce::jlimit (0, (int) banks.size() - 1, bank)]; }
        void recount();
        void changed (int at, int by);
        void write (Bank& bank, bool byPlayer = true) const;
        juce::String freeName (const juce::String& wanted, int except = -1) const;
        juce::File fileFor (const juce::String& name) const;

        std::vector<Bank> banks;
        std::vector<int> firsts;                            // where each bank starts in the row
        int total = 0;
        int changeCount = 0;
        juce::ListenerList<Listener> listeners;
    };
}
