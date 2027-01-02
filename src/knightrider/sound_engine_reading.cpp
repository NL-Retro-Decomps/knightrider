// Reading the sound of an engine: the gears, and then each of its layers. All names are ours. The object is CUnkFilterRows
// in sound_engine_gear_reading.cpp and CUnkSoundList in leaf_methods_three.cpp.

#include "davi_string.h"
#include "ini_file.h"

// What went wrong the last time; static_members_4d5bb0.cpp defines it.
struct CUnkStatics0x004d5bb0 {
    static DaviString s_unk0x0065b5f0;
};

class CUnkFilterRows {
public:
    bool Unk0x004d5c00(CDaviIniFile* p_file); // sound_engine_gear_reading.cpp
};

class CUnkFilterItem {
public:
    // sound_engine_layer_reading.cpp
    bool Unk0x004d5480(CDaviIniFile* p_file, int p_layer, int p_gears, bool p_again, bool p_flat, void** p_owner);
};

// The curves of one gear.
class CUnkSixteenRows {
public:
    ~CUnkSixteenRows(); // sixteen_rows_destructor.cpp

    char m_unk0x00[0xd8];
};

struct CUnkCurveRow {
    ~CUnkCurveRow()
    {
        CUnkSixteenRows* end = m_items + m_count;
        for (CUnkSixteenRows* item = m_items; item != end; item++) {
            item->~CUnkSixteenRows();
        }
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkSixteenRows* m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

// A layer, under the name of the file with its constructor. CUnkVoiceSet and CUnkFilterItem are the same.
class CUnk0x004d5350 {
public:
    CUnk0x004d5350(); // leaf_constructors_sounds.cpp

    CUnkCurveRow m_curves; // 0x00
    bool m_effects;        // 0x0c
    DaviString m_soundPcm; // 0x10
    DaviString m_soundVag; // 0x14
    int m_sound;           // 0x18
    bool m_ready;          // 0x1c
    bool m_unk0x1d;        // 0x1d
};

class CUnkVoiceSet {
public:
    CUnkVoiceSet(const CUnkVoiceSet& p_other); // voice_list_copy.cpp

    char m_unk0x00[0x20];
};
CUnkVoiceSet* Unk0x004d69e0(CUnkVoiceSet* p_first, CUnkVoiceSet* p_last, CUnkVoiceSet* p_target); // voice_list_copy.cpp

// As DaviArray, with everything put in place.
struct CUnkLayerRow {
    __forceinline void Add(const CUnk0x004d5350& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x3ffffff) {
                capacity = 0x3ffffff;
            }
            CUnkVoiceSet* items = static_cast<CUnkVoiceSet*>(operator new(capacity * sizeof(CUnkVoiceSet)));
            Unk0x004d69e0(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkVoiceSet(reinterpret_cast<const CUnkVoiceSet&>(p_item));
        m_count++;
    }

    CUnkVoiceSet* m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

class CUnkSoundList {
public:
    bool Unk0x004d6030(const DaviString& p_name, bool p_flat, void** p_owner);

    CUnkLayerRow m_layers; // 0x00
    int m_gears;           // 0x0c
    char m_unk0x10[0x18 - 0x10];
    int m_layerCount; // 0x18
    char m_unk0x1c[0x34 - 0x1c];
    int m_read;  // 0x34: has been read before
    bool m_flat; // 0x38: the sound has no place in the world
};

// Gives false, with a text that says what is missing, as soon as something is not there.
// FUNCTION: KNIGHTRIDER 0x004d6030
bool CUnkSoundList::Unk0x004d6030(const DaviString& p_name, bool p_flat, void** p_owner)
{
    m_flat = p_flat;
    if (m_read) {
        CDaviIniFileSystem::Default()->Close(p_name.Text());
    }
    CDaviIniFile* file = CDaviIniFileSystem::OpenDefaultRaw(p_name);
    if (!file->SectionCount()) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format("Ini file %s could not be found (or the file is empty)!", p_name.Text());
        return false;
    }
    if (!reinterpret_cast<CUnkFilterRows*>(this)->Unk0x004d5c00(file)) {
        return false;
    }
    for (int i = 0; i < m_layerCount; i++) {
        if (!m_read) {
            m_layers.Add(CUnk0x004d5350());
        }
        if (!reinterpret_cast<CUnkFilterItem*>(&m_layers.m_items[i])
                 ->Unk0x004d5480(file, i, m_gears, m_read != 0, p_flat, p_owner)) {
            return false;
        }
    }
    m_read = 1;
    return true;
}
