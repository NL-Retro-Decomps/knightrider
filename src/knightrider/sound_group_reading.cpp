// Reads the sounds of a group from its settings. All names are ours.

#include "davi_array.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

int Unk0x00484500(); // trivial_methods.cpp: the application

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: a path
};

class CUnkSeparatedText {
public:
    CUnkSeparatedText(const DaviString& p_text); // sibling_shapes.cpp

    DaviString Field(int p_index) const;

    DaviString m_text;
    char m_separator;
};

DaviString Unk0x004dec70(const char* p_text, char p_separator, int p_index); // text_field.cpp

inline DaviString CUnkSeparatedText::Field(int p_index) const
{
    return Unk0x004dec70(m_text.Text(), m_separator, p_index);
}

class CUnkTwoReceivers {
public:
    void Unk0x004d29c0(int p_first, int p_second); // leaf_methods_three.cpp
};

struct CUnkNamedRecord {
    bool m_unk0x00; // whether a sound of this type can be changed while it plays: LIKELY
};

class CUnkNamedRecords {
public:
    CUnkNamedRecord* Unk0x004d4480(const DaviString& p_name) const; // leaf_methods_three.cpp
};

struct CUnkPlayedSound {
    int m_unk0x00;
    bool m_unk0x04;
};

class CUnk0x004d2870 {
public:
    CUnkNamedRecords* Records() { return reinterpret_cast<CUnkNamedRecords*>(m_records); }

    int m_unk0x00;
    char m_records[0x1c - 0x04]; // 0x04
    CUnkPlayedSound** m_sounds;  // 0x1c
};

extern CUnk0x004d2870* g_unk0x0065b5f4; // the sounds

struct CUnkSoundHandle {
    CUnkSoundHandle() {}
    CUnkSoundHandle(int p_sound) : m_sound(p_sound) {}

    int m_sound;
};

class CUnkSoundStarter {
public:
    CUnkSoundHandle Unk0x004e82e0(const DaviString& p_name, int p_kind); // sound_bank_users.cpp
};

class CUnkTextPair {
public:
    CUnkTextPair(DaviString p_text, int p_first, int p_second); // menu_sound_settings.cpp

    DaviString m_text; // 0x00
    int m_first;       // 0x04
    int m_second;      // 0x08
};

class CUnkPathed {
public:
    const DaviString& Unk0x004e8a50(); // menu_sound_settings.cpp
};

// Without the bodies, so that the call goes to the one in index_load.cpp.
template <>
class DaviArray<int> {
public:
    void Insert(int* p_where, int p_count, const int& p_item);
};

class CUnkNamedItem;

template <class T, class K>
class DaviSortedArray;

// The sorted row of davi_sorted_array.h, without the bodies: node_type_finding.cpp has the search.
template <>
class DaviSortedArray<CUnkNamedItem*, DaviString> {
public:
    int Search(const DaviString& p_key, bool& p_found) const;

    int Add(CUnkTextPair* const& p_item, const DaviString& p_key)
    {
        bool found;
        int index = Search(p_key, found);
        if (m_unique && found) {
            return -1;
        }
        reinterpret_cast<DaviArray<int>*>(this)->Insert(m_items + index, 1, reinterpret_cast<const int&>(p_item));
        return index;
    }

    int* m_items;     // 0x00
    int m_count;      // 0x04
    int m_capacity;   // 0x08
    int m_descending; // 0x0c
    void* m_compare;  // 0x10
    bool m_unique;    // 0x14
};

// The same object as CUnkScriptSpeaker in effect_and_level_forwards.cpp.
class CUnkBatchedSounds {
public:
    bool Unk0x004e8030(const DaviString& p_name, int p_kind, int p_unused);

    int m_unk0x00;
    DaviSortedArray<CUnkNamedItem*, DaviString> m_sounds; // 0x04, by name
    DaviSortedArray<CUnkNamedItem*, DaviString> m_paths;  // 0x1c, by path
    char m_unk0x34[0x4c - 0x34];
    DaviString m_folder; // 0x4c
};

static inline CDaviSettingInfo* Entry(IniSection* p_section, int p_index)
{
    return reinterpret_cast<CDaviSettingInfo*>(p_section->m_entries[p_index]);
}

// FUNCTION: KNIGHTRIDER 0x004e8030
bool CUnkBatchedSounds::Unk0x004e8030(const DaviString& p_name, int p_kind, int p_unused)
{
    CDaviRCPtr<CDaviIniFile> file = CDaviIniFileSystem::Default()->OpenCounted(
        reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(p_name, m_folder));
    reinterpret_cast<CUnkTwoReceivers*>(g_unk0x0065b5f4)
        ->Unk0x004d29c0(reinterpret_cast<int>(&p_name), reinterpret_cast<int>(&m_folder));
    IniSection* section = reinterpret_cast<IniSection*>(
        reinterpret_cast<CDaviSettingList*>(file.Get())->Unk0x004dc210("SndTypes"));
    int count = section->GetIntOrAdd("Count", 0);
    for (int i = 0; i < count; i++) {
        CUnkSeparatedText fields(Entry(section, i)->Unk0x004dd850());
        DaviString name = fields.Field(0);
        bool byPath = fields.Field(2).ToBool();
        CUnkNamedRecord* record = g_unk0x0065b5f4->Records()->Unk0x004d4480(name);
        bool kept = record->m_unk0x00;
        record->m_unk0x00 = false;
        int sound = reinterpret_cast<CUnkSoundStarter*>(this)->Unk0x004e82e0(name, p_kind).m_sound;
        CUnkTextPair* pair = new CUnkTextPair(name, sound, p_kind);
        m_sounds.Add(pair, name);
        if (byPath || kept) {
            m_paths.Add(pair, reinterpret_cast<CUnkPathed*>(pair)->Unk0x004e8a50());
        }
        g_unk0x0065b5f4->Records()->Unk0x004d4480(name)->m_unk0x00 = kept;
        g_unk0x0065b5f4->m_sounds[sound]->m_unk0x04 = kept;
    }
    return true;
}
