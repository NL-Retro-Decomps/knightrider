// Reading the gears of the sound of an engine: the section "general" of the ini file, with the number of gears and of
// layers and, for each gear, from where to where the revs go. All names are ours. CUnkFilterRows is the sound, by
// the name that it has in constructors_with_steps.cpp. The same object is CUnkSoundList in voice_controls.cpp,
// sound_pause_and_blink.cpp and leaf_methods_three.cpp, and m_group, a CUnkQueueState, at 0xbc in audible_vehicle.h.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"
#include "separated_text.h"

// What went wrong the last time; static_members_4d5bb0.cpp defines it.
struct CUnkStatics0x004d5bb0 {
    static DaviString s_unk0x0065b5f0;
};

int Unk0x004dec40(const char* p_text, char p_separator);                    // tiny_methods2.cpp: the number of parts
int __cdecl Unk0x004dead0(const char* p_text, char p_separator, int p_unk); // small_families.cpp: one number of a text

inline int CountParts(const CUnkSeparatedText& p_text)
{
    return Unk0x004dec40(p_text.m_text.Text(), p_text.m_separator);
}

inline int Part(const CUnkSeparatedText& p_text, int p_index)
{
    return Unk0x004dead0(p_text.m_text.Text(), p_text.m_separator, p_index);
}

class CDaviMenuAnimationRef;
CDaviMenuAnimationRef** CopyPointers(
    CDaviMenuAnimationRef** p_from, CDaviMenuAnimationRef** p_end, CDaviMenuAnimationRef** p_to); // davi_menu_animation.cpp

// As DaviArray<int>. The original grows the first row with a call and the second in place.
class CUnkNumberRow : public DaviArray<int> {
public:
    int NextCapacity() const
    {
        int capacity = m_count + (m_count > 1 ? m_count : 1);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }

    void AddReserved(const int& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(NextCapacity());
        }
        new (m_items + m_count) int(p_item);
        m_count++;
    }

    void Add(const int& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = NextCapacity();
            int* items = static_cast<int*>(operator new(capacity * sizeof(int)));
            CopyPointers(reinterpret_cast<CDaviMenuAnimationRef**>(m_items),
                         reinterpret_cast<CDaviMenuAnimationRef**>(m_items + m_count),
                         reinterpret_cast<CDaviMenuAnimationRef**>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) int(p_item);
        m_count++;
    }
};

class CUnkFilterRows {
public:
    bool Unk0x004d5c00(CDaviIniFile* p_file);

    char m_unk0x00[0x0c]; // the layers
    int m_gears;          // 0x0c
    char m_unk0x10[0x18 - 0x10];
    int m_layers;         // 0x18
    CUnkNumberRow m_from; // 0x1c
    CUnkNumberRow m_to;   // 0x28
    // 0x34: has been read before. CONFIRMED: 0x004d6030 sets it after it has read all layers, and passes `m_read != 0` to
    // 0x004d5480 as p_again. It is m_on in constructors_with_steps.cpp.
    int m_read;
};

// Gives false, with a text that says what is missing, as soon as something is not there. What an earlier reading put in
// the two rows goes away first.
// FUNCTION: KNIGHTRIDER 0x004d5c00
bool CUnkFilterRows::Unk0x004d5c00(CDaviIniFile* p_file)
{
    CUnkSeparatedText from;
    CUnkSeparatedText to;

    IniSection* section = p_file->FindSection("general");
    if (!section) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 =
            DaviString::Format("Could not find section %s in file %s", "general", p_file->Name().Text());
        return false;
    }

    IniEntry* entry = section->FindEntry("NrGears");
    if (!entry) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
            "Could not find setting %s in section %s", "NrGears", section->m_name.Text());
        return false;
    }
    m_gears = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt();

    entry = section->FindEntry("MinRPMRanges");
    if (!entry) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
            "Could not find setting %s in section %s", "MinRPMRanges", section->m_name.Text());
        return false;
    }
    from.m_text = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850();
    if (CountParts(from) != m_gears) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
            "Number of minrpmrange settings (%d) differ from nrGears (%d)", CountParts(from), m_gears);
        return false;
    }

    entry = section->FindEntry("MaxRPMRanges");
    if (!entry) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
            "Could not find setting %s in section %s", "MaxRPMRanges", section->m_name.Text());
        return false;
    }
    to.m_text = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850();
    if (CountParts(to) != m_gears) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
            "Number of maxrpmrange settings (%d) differ from nrGears (%d)", CountParts(to), m_gears);
        return false;
    }

    if (m_read) {
        m_from.Clear(true);
        m_to.Clear(true);
    }
    for (int i = 0; i < m_gears; i++) {
        m_from.AddReserved(Part(from, i));
        m_to.Add(Part(to, i));
    }

    entry = section->FindEntry("NrLayers");
    if (!entry) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
            "Could not find setting %s in section %s", "NrLayers", section->m_name.Text());
        return false;
    }
    m_layers = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt();
    return true;
}
