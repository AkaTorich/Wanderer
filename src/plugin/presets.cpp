#include "presets.h"

#include "parameters.h"

#include <algorithm>

namespace wanderer
{
    namespace
    {
        const char* const kPresetTag = "Preset";
        const char* const kBankTag = "WandererBank";

        juce::File& folderInUse()
        {
            static juce::File folder;
            return folder;
        }

        // A bank file that is no longer wanted goes to the Recycle Bin; the checks' own files are simply removed
        bool discard (const juce::File& file)
        {
            return folderInUse() != juce::File() ? file.deleteFile() : file.moveToTrash();
        }

        BankFile bankFrom (const juce::XmlElement* xml)
        {
            BankFile bank;
            if (xml == nullptr || ! xml->hasTagName (kBankTag))
                return bank;
            bank.read = true;
            bank.name = xml->getStringAttribute ("name").trim();
            bank.stamp = xml->getStringAttribute ("factory");
            bank.edited = xml->getBoolAttribute ("edited", false);
            for (auto* child : xml->getChildWithTagNameIterator (kPresetTag))
            {
                Preset preset;
                if (presetFromXml (*child, preset))
                    bank.presets.push_back (preset);
            }
            return bank;
        }
    }

    BankFile readBankFile (const juce::File& file)
    {
        if (! file.existsAsFile())
            return {};
        BankFile bank = bankFrom (juce::parseXML (file).get());
        if (bank.read && bank.name.isEmpty())
            bank.name = file.getFileNameWithoutExtension();
        return bank;
    }

    BankFile readBankText (const juce::String& xmlText)
    {
        return bankFrom (juce::parseXML (xmlText).get());
    }

    Preset initPreset()
    {
        Preset preset;
        preset.name = "Default PROG";
        preset.values = defaultPatch();
        return preset;
    }

    std::unique_ptr<juce::XmlElement> presetToXml (const Preset& preset)
    {
        // only what differs from Init is written: a reader gives every parameter a file does not name its Init
        // value, and a bank of hundreds of sounds stays a file one can read
        static const Patch init = defaultPatch();
        auto xml = std::make_unique<juce::XmlElement> (kPresetTag);
        xml->setAttribute ("name", preset.name);
        for (int i = 0; i < kNumParams; ++i)
        {
            if (! storedInPreset (i) || std::abs (preset.values[(size_t) i] - init[(size_t) i]) < 1.0e-6f)
                continue;
            auto* p = xml->createNewChildElement ("p");
            p->setAttribute ("id", paramId (i));
            // four decimals: a knob has no finer place, and the file reads 3.33, not 3.329999923706055
            p->setAttribute ("v", std::round ((double) preset.values[(size_t) i] * 10000.0) / 10000.0);
        }
        return xml;
    }

    bool presetFromXml (const juce::XmlElement& xml, Preset& preset)
    {
        if (! xml.hasTagName (kPresetTag))
            return false;
        preset = initPreset();
        preset.name = xml.getStringAttribute ("name", preset.name).substring (0, kNameLength);
        for (auto* p : xml.getChildWithTagNameIterator ("p"))
        {
            const std::string id = p->getStringAttribute ("id").toStdString();
            if (! vital::Parameters::isParameter (id))
                continue;
            for (int i = 0; i < kNumParams; ++i)
            {
                if (details (i).name == id)
                {
                    preset.values[(size_t) i] = juce::jlimit (details (i).min, details (i).max,
                                                               (float) p->getDoubleAttribute ("v", details (i).default_value));
                    break;
                }
            }
        }
        return true;
    }

    bool savePresetFile (const juce::File& file, const Preset& preset)
    {
        file.getParentDirectory().createDirectory();
        return presetToXml (preset)->writeTo (file);
    }

    bool loadPresetFile (const juce::File& file, Preset& preset)
    {
        const auto xml = juce::parseXML (file);
        return xml != nullptr && presetFromXml (*xml, preset);
    }

    bool writeBankFile (const juce::File& file, const juce::String& name, const std::vector<Preset>& presets,
                        const juce::String& stamp, bool edited)
    {
        juce::XmlElement xml (kBankTag);
        xml.setAttribute ("name", name);
        if (stamp.isNotEmpty())
        {
            xml.setAttribute ("factory", stamp);
            xml.setAttribute ("edited", edited ? 1 : 0);
        }
        for (const auto& preset : presets)
            xml.addChildElement (presetToXml (preset).release());
        file.getParentDirectory().createDirectory();
        return xml.writeTo (file);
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

    // ---- the memory

    BankMemory::BankMemory()
    {
        const auto& sounds = factoryBank();
        const auto& factory = factoryBanks();
        for (int i = 0; i < (int) factory.size(); ++i)
        {
            const auto& made = factory[(size_t) i];
            Bank bank;
            bank.name = made.name;
            bank.factory = i;
            bank.file = fileFor (bank.name);
            // the bank's file is what counts. It is written from the plugin's copy when it is missing, and when it
            // comes from another issue of the factory sounds and the player has not changed it.
            BankFile read = readBankFile (bank.file);
            if (read.read && (read.edited || read.stamp == made.stamp) && (int) read.presets.size() >= made.count)
            {
                bank.presets = std::move (read.presets);
                bank.edited = read.edited;
            }
            else
            {
                bank.presets.assign (sounds.begin() + made.first, sounds.begin() + made.first + made.count);
                write (bank, false);
            }
            banks.push_back (std::move (bank));
        }

        // the player's banks: every other bank file of the folder, the oldest first
        auto files = banksFolder().findChildFiles (juce::File::findFiles, false, juce::String ("*") + kBankExtension);
        std::sort (files.begin(), files.end(), [] (const juce::File& a, const juce::File& b)
        {
            const auto first = a.getCreationTime(), second = b.getCreationTime();
            return first != second ? first < second : a.getFileName().compareIgnoreCase (b.getFileName()) < 0;
        });
        for (const auto& file : files)
        {
            bool known = false;
            for (const auto& bank : banks)
                known = known || bank.file == file;
            if (known)
                continue;
            const BankFile read = readBankFile (file);
            if (! read.read)
                continue;
            Bank bank;
            bank.name = freeName (read.name.isEmpty() ? file.getFileNameWithoutExtension() : read.name);
            bank.file = file;
            bank.presets = read.presets;
            banks.push_back (std::move (bank));
        }
        recount();
    }

    void BankMemory::recount()
    {
        firsts.resize (banks.size());
        total = 0;
        for (size_t i = 0; i < banks.size(); ++i)
        {
            firsts[i] = total;
            total += (int) banks[i].presets.size();
        }
    }

    void BankMemory::changed (int at, int by)
    {
        recount();
        ++changeCount;
        if (by != 0)
            listeners.call ([at, by] (Listener& listener) { listener.placesMoved (at, by); });
    }

    BankMemory::Where BankMemory::where (int index) const
    {
        index = juce::jlimit (0, juce::jmax (0, total - 1), index);
        Where found;
        for (int bank = 0; bank < (int) banks.size(); ++bank)
        {
            const int size = (int) banks[(size_t) bank].presets.size();
            if (size > 0 && index >= firsts[(size_t) bank] && index < firsts[(size_t) bank] + size)
            {
                found.bank = bank;
                found.place = index - firsts[(size_t) bank];
                break;
            }
        }
        return found;
    }

    int BankMemory::indexOf (int bank, int place) const
    {
        bank = juce::jlimit (0, (int) banks.size() - 1, bank);
        const int size = (int) banks[(size_t) bank].presets.size();
        return firsts[(size_t) bank] + juce::jlimit (0, juce::jmax (0, size - 1), place);
    }

    const Preset& BankMemory::get (int index) const
    {
        const Where found = where (index);
        return banks[(size_t) found.bank].presets[(size_t) found.place];
    }

    int BankMemory::findBank (const juce::String& name) const
    {
        for (int bank = 0; bank < (int) banks.size(); ++bank)
            if (banks[(size_t) bank].name.equalsIgnoreCase (name))
                return bank;
        return -1;
    }

    bool BankMemory::canRemove (int index) const
    {
        if (! juce::isPositiveAndBelow (index, total))
            return false;
        const Where found = where (index);
        const Bank& bank = banks[(size_t) found.bank];
        return bank.factory < 0 || found.place >= factoryBanks()[(size_t) bank.factory].count;
    }

    juce::String BankMemory::freeName (const juce::String& wanted, int except) const
    {
        const juce::String base = wanted.trim().isEmpty() ? juce::String ("New Bank") : wanted.trim();
        for (int number = 1;; ++number)
        {
            const juce::String name = number == 1 ? base : base + " " + juce::String (number);
            const int taken = findBank (name);
            if (taken < 0 || taken == except)
                return name;
        }
    }

    juce::File BankMemory::fileFor (const juce::String& name) const
    {
        return banksFolder().getChildFile (juce::File::createLegalFileName (name) + kBankExtension);
    }

    // `byPlayer`: the change is the player's, so a factory bank's file is his from now on and a later version
    // of the plugin leaves it alone
    void BankMemory::write (Bank& bank, bool byPlayer) const
    {
        if (bank.factory < 0)
        {
            writeBankFile (bank.file, bank.name, bank.presets);
            return;
        }
        if (byPlayer)
            bank.edited = true;
        writeBankFile (bank.file, bank.name, bank.presets, factoryBanks()[(size_t) bank.factory].stamp, bank.edited);
    }

    void BankMemory::set (int index, const Preset& preset)
    {
        if (! juce::isPositiveAndBelow (index, total))
            return;
        const Where found = where (index);
        Bank& bank = banks[(size_t) found.bank];
        bank.presets[(size_t) found.place] = preset;
        write (bank);
        changed (index, 0);
    }

    int BankMemory::add (int bankNumber, const Preset& preset)
    {
        bankNumber = juce::jlimit (0, (int) banks.size() - 1, bankNumber);
        Bank& bank = banks[(size_t) bankNumber];
        bank.presets.push_back (preset);
        write (bank);
        const int index = firsts[(size_t) bankNumber] + (int) bank.presets.size() - 1;
        changed (index, 1);
        return index;
    }

    bool BankMemory::remove (int index)
    {
        if (! canRemove (index))
            return false;
        const Where found = where (index);
        Bank& bank = banks[(size_t) found.bank];
        bank.presets.erase (bank.presets.begin() + found.place);
        write (bank);
        changed (index, -1);
        return true;
    }

    int BankMemory::addBank (const juce::String& name)
    {
        Bank bank;
        bank.name = freeName (name);
        bank.file = fileFor (bank.name);
        if (bank.file.exists())
            bank.file = bank.file.getNonexistentSibling (false);
        write (bank);
        banks.push_back (std::move (bank));
        changed (total, 0);
        return (int) banks.size() - 1;
    }

    bool BankMemory::renameBank (int bankNumber, const juce::String& name)
    {
        if (! juce::isPositiveAndBelow (bankNumber, (int) banks.size()) || name.trim().isEmpty())
            return false;
        Bank& bank = banks[(size_t) bankNumber];
        if (bank.factory >= 0)
            return false;
        const juce::String newName = freeName (name, bankNumber);
        juce::File newFile = fileFor (newName);
        if (newFile != bank.file)
        {
            if (newFile.exists())
                newFile = newFile.getNonexistentSibling (false);
            if (bank.file.existsAsFile() && ! bank.file.moveFileTo (newFile))
                return false;
            bank.file = newFile;
        }
        bank.name = newName;
        write (bank);
        changed (0, 0);
        return true;
    }

    bool BankMemory::removeBank (int bankNumber)
    {
        if (! juce::isPositiveAndBelow (bankNumber, (int) banks.size()) || banks[(size_t) bankNumber].factory >= 0)
            return false;
        const Bank& bank = banks[(size_t) bankNumber];
        if (bank.file.existsAsFile() && ! discard (bank.file))
            return false;
        const int at = firsts[(size_t) bankNumber], count = (int) bank.presets.size();
        banks.erase (banks.begin() + bankNumber);
        changed (at, -count);
        return true;
    }

    int BankMemory::importBank (const juce::File& file)
    {
        const BankFile read = readBankFile (file);
        if (! read.read)
            return -1;
        Bank bank;
        bank.name = freeName (read.name.isEmpty() ? file.getFileNameWithoutExtension() : read.name);
        bank.file = fileFor (bank.name);
        if (bank.file.exists())
            bank.file = bank.file.getNonexistentSibling (false);
        bank.presets = read.presets;
        write (bank);
        banks.push_back (std::move (bank));
        changed (total, 0);
        return (int) banks.size() - 1;
    }

    bool BankMemory::exportBank (int bankNumber, const juce::File& file) const
    {
        const Bank& bank = at (bankNumber);
        return writeBankFile (file, bank.name, bank.presets);
    }

    void BankMemory::restoreFactory()
    {
        const auto& sounds = factoryBank();
        for (auto& bank : banks)
        {
            if (bank.factory < 0)
                continue;
            const auto& made = factoryBanks()[(size_t) bank.factory];
            std::copy (sounds.begin() + made.first, sounds.begin() + made.first + made.count, bank.presets.begin());
            // with nothing added after the factory places the file is the factory's own again
            bank.edited = (int) bank.presets.size() > made.count;
            write (bank, false);
        }
        changed (0, 0);
    }
}
