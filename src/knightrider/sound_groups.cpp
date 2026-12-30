// Reading the list of sound groups. "Count" is the game's word; the names are ours.

#include <new.h>

#include "davi_setting.h"
#include "davi_string.h"

// The name of the section, "SndGroups" in the game.
extern const char* const g_unk0x00613974;

// The rows start from an empty base, which their copies copy along.
class CUnkGroupTag {
};

struct CUnkSoundGroup : public CUnkGroupTag {
    CUnkSoundGroup(const DaviString& p_name) : m_name(p_name), m_volume(100) {}

    DaviString m_name; // 0x00
    int m_volume;      // 0x04
};

#pragma auto_inline(off)

// Gives the end of the copy.
// FUNCTION: KNIGHTRIDER 0x004d6720
CUnkSoundGroup* Unk0x004d6720(CUnkSoundGroup* p_from, CUnkSoundGroup* p_end, CUnkSoundGroup* p_to)
{
    for (; p_from != p_end; p_from++) {
        new (p_to) CUnkSoundGroup(*p_from);
        p_from->~CUnkSoundGroup();
        p_to++;
    }
    return p_to;
}

// The lines of a section, as far as they are needed here.
struct CUnkSectionLines {
    int m_name;                     // 0x00
    CDaviSettingInfo** m_lines;     // 0x04
};

class CUnkSoundGroups {
public:
    void Unk0x004d3080(const DaviString& p_name);
    void Unk0x004d3140(CDaviSettingList* p_file);
    void Unk0x0043bdd0(bool p_free);

    CUnkSoundGroup* m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004d3080
void CUnkSoundGroups::Unk0x004d3080(const DaviString& p_name)
{
    CUnkSoundGroup group(p_name);
    if (m_count + 1 > m_capacity) {
        int extra = 1;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        if (capacity > 0xfffffff) {
            capacity = 0xfffffff;
        }
        CUnkSoundGroup* items = (CUnkSoundGroup*) operator new(capacity * sizeof(CUnkSoundGroup));
        Unk0x004d6720(m_items, m_items + m_count, items);
        operator delete(m_items);
        m_items = items;
        m_capacity = capacity;
    }
    new (m_items + m_count) CUnkSoundGroup(group);
    m_count++;
}

// FUNCTION: KNIGHTRIDER 0x0043bdd0
void CUnkSoundGroups::Unk0x0043bdd0(bool p_free)
{
    CUnkSoundGroup* end = m_items + m_count;
    for (CUnkSoundGroup* item = m_items; item != end; item++) {
        item->~CUnkSoundGroup();
    }
    if (p_free) {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }
    else {
        m_count = 0;
    }
}

#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004d3140
void CUnkSoundGroups::Unk0x004d3140(CDaviSettingList* p_file)
{
    int count = p_file->Unk0x004dc210(g_unk0x00613974)->Unk0x004dca10("Count", "0")->Unk0x004dd850().ToInt();
    for (int i = 0; i < count; i++) {
        CUnkSectionLines* section = reinterpret_cast<CUnkSectionLines*>(p_file->Unk0x004dc210(g_unk0x00613974));
        DaviString name = section->m_lines[i]->Unk0x004dd850();
        Unk0x004d3080(name);
    }
}

// GLOBAL: KNIGHTRIDER 0x00613974
extern const char* const g_unk0x00613974 = "SndGroups";
