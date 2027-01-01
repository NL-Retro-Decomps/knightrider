// Finds the sound of a tune of a mission, and remembers it under its name. All names are ours.

#include "davi_array.h"
#include "davi_string.h"

struct CUnkSoundHandle {
    CUnkSoundHandle() {}
    CUnkSoundHandle(const CUnkSoundHandle& p_other) : m_sound(p_other.m_sound) {}

    void* m_sound;
};

class CUnk0x004d2870 {
public:
    CUnkSoundHandle Unk0x004d2b60(const DaviString& p_name, int p_unk1, int p_unk2); // sound_settings.cpp: makes the sound
};

extern CUnk0x004d2870* g_unk0x0065b5f4; // leaf_methods_five.cpp

class CUnk0x0043fcc0 {
public:
    void* Unk0x0043fcc0(); // trivial_methods.cpp: here the text of a setting
};

class CUnkMissionData {
public:
    char m_unk0x00[0x28];
    CUnk0x0043fcc0* m_start;    // 0x28
    CUnk0x0043fcc0* m_repeated; // 0x2c
    CUnk0x0043fcc0* m_third;    // 0x30
    CUnk0x0043fcc0* m_second;   // 0x34
};

// A flag and a number in the same room. Its copy writes both, as in leaf_methods_three.cpp.
struct CUnkTagged {
    CUnkTagged() {}
    CUnkTagged(int p_number) : m_number(p_number) {}
    CUnkTagged(const CUnkTagged& p_other)
    {
        m_flag = p_other.m_flag;
        m_number = p_other.m_number;
    }

    union {
        char m_flag;
        int m_number;
    };
};

struct CUnkTaggedName {
    CUnkTaggedName(int p_number, const DaviString& p_name) : m_tag(p_number), m_name(p_name) {}

    CUnkTagged m_tag;  // 0x00
    DaviString m_name; // 0x04
};

CUnkTaggedName* Unk0x0043ca20(CUnkTaggedName* p_from, CUnkTaggedName* p_end, CUnkTaggedName* p_to); // leaf_methods_three.cpp

// The row of names. Its growth moves them with a function of its own.
struct CUnkTaggedNames {
    int Count() const { return m_count; }
    int NextCapacity(int p_more) const
    {
        int capacity = m_count + (m_count > p_more ? m_count : p_more);
        if (capacity > 0xfffffff) {
            capacity = 0xfffffff;
        }
        return capacity;
    }
    void Reserve(int p_capacity)
    {
        CUnkTaggedName* items = static_cast<CUnkTaggedName*>(operator new(p_capacity * sizeof(CUnkTaggedName)));
        Unk0x0043ca20(m_items, m_items + m_count, items);
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }
    void Add(const CUnkTaggedName& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity(1));
        }
        new (m_items + m_count) CUnkTaggedName(p_item);
        m_count++;
    }

    CUnkTaggedName* m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
};

struct CUnkTune {
    int m_sound;
};

class CUnkTunePlayer {
public:
    CUnkTune Unk0x0042f590(CUnkMissionData* p_mission, int p_kind);

    char m_unk0x00[0x410];
    CUnkTaggedNames m_names; // 0x410
    int m_previous;          // 0x41c
};

inline const DaviString& Text(CUnk0x0043fcc0* p_setting)
{
    return *static_cast<DaviString*>(p_setting->Unk0x0043fcc0());
}

// FUNCTION: KNIGHTRIDER 0x0042f590
CUnkTune CUnkTunePlayer::Unk0x0042f590(CUnkMissionData* p_mission, int p_kind)
{
    DaviString name;
    switch (p_kind) {
    case 0:
        name = Text(p_mission->m_start);
        break;
    case 1:
        name = Text(p_mission->m_repeated);
        break;
    case 2:
        name = Text(p_mission->m_second);
        break;
    case 3:
        name = Text(p_mission->m_third);
        break;
    }
    for (int i = 0; i < m_names.m_count; i++) {
        if (m_names.m_items[i].m_name.CompareNoCase(name) == 0) {
            CUnkTune found = reinterpret_cast<const CUnkTune&>(m_names.m_items[i].m_tag);
            return found;
        }
    }
    CUnk0x004d2870* sounds = g_unk0x0065b5f4;
    CUnkTune tune = reinterpret_cast<const CUnkTune&>(sounds->Unk0x004d2b60(name, 0, 0));
    m_names.Add(CUnkTaggedName(tune.m_sound, name));
    return tune;
}
