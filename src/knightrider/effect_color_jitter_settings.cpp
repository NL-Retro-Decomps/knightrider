// Reads the settings of the colour jitter of an effect: how it goes from one colour to the next, how long that takes
// and the pairs of colours. The words are the game's; the names are ours. CUnkObject0x004ee6a0 is the program's
// CEffectColorJitter: its constructor 0x004ee6a0 sets the table of that class (0x0061430c).

#include "davi_rc.h"
#include "davi_setting.h"
#include "ini_file.h"

struct CUnkReadColour {
    CUnkReadColour() {}

    float r;
    float g;
    float b;
    float a;
};

class CUnkColourChange;

CUnkReadColour Unk0x004fae20(const DaviString& p_text, CUnkColourChange* p_change); // constructors_with_steps.cpp

struct CUnkQuad;

CUnkQuad* Unk0x004fb660(const CUnkQuad* p_first, const CUnkQuad* p_last, CUnkQuad* p_to); // small_vectors.cpp

class CUnk0x004ee8e0 {
public:
    void Unk0x004ee740(); // effect_color_jitter_reset.cpp
};

// Copies in place.
struct CUnkCopyHere {
    static __forceinline void Copy(const CUnkReadColour* p_from, const CUnkReadColour* p_end, CUnkReadColour* p_to)
    {
        for (; p_from != p_end; p_from++) {
            new (p_to) CUnkReadColour(*p_from);
            p_to++;
        }
    }
};

// Copies through the function for four words.
struct CUnkCopyByCall {
    static __forceinline void Copy(const CUnkReadColour* p_from, const CUnkReadColour* p_end, CUnkReadColour* p_to)
    {
        Unk0x004fb660(reinterpret_cast<const CUnkQuad*>(p_from), reinterpret_cast<const CUnkQuad*>(p_end),
            reinterpret_cast<CUnkQuad*>(p_to));
    }
};

// A growing row of colours. The original has the copying in place for the first row and calls it for the second.
template <class Copier>
struct CUnkColourRow {
    __forceinline void Add(const CUnkReadColour& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x7ffffff) {
                capacity = 0x7ffffff;
            }
            CUnkReadColour* items = (CUnkReadColour*) operator new(capacity * sizeof(CUnkReadColour));
            Copier::Copy(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkReadColour(p_item);
        m_count++;
    }

    CUnkReadColour* m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
};

class CUnkObject0x004ee6a0 : public CDaviRC {
public:
    void Unk0x004ee900(IniSection* p_section);

    int m_kind;                               // 0x08
    float m_minTime;                          // 0x0c
    float m_maxTime;                          // 0x10
    CUnkColourRow<CUnkCopyHere> m_starts;     // 0x14
    CUnkColourRow<CUnkCopyByCall> m_ends;     // 0x20
};

// The pairs are StartColor and EndColor, and then the same with the numbers 0 to 99. The reading stops at the eleventh
// start colour that is not there. A pair without an end colour ends in its start colour, with another alpha.
// FUNCTION: KNIGHTRIDER 0x004ee900
void CUnkObject0x004ee6a0::Unk0x004ee900(IniSection* p_section)
{
    int kind = p_section->GetInt("ColorJitter", m_kind);
    if (kind < 0 || kind >= 4) {
        kind = 0;
    }
    m_kind = kind;
    m_minTime = p_section->GetFloat("MinColorJitterTime", m_minTime);
    m_maxTime = p_section->GetFloat("MaxColorJitterTime", m_maxTime);
    float endAlpha = p_section->GetFloat("EndColorAlpha", 0.0f);
    int missing = 0;
    for (int i = -1; i < 100; i++) {
        DaviString startKey = i == -1 ? DaviString("StartColor") : DaviString::Format("StartColor%d", i);
        IniEntry* entry = p_section->FindEntry(startKey.Text());
        if (entry) {
            CUnkReadColour start = Unk0x004fae20(reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850(), 0);
            CUnkReadColour end = start;
            end.a = endAlpha;
            DaviString endKey = i == -1 ? DaviString("EndColor") : DaviString::Format("EndColor%d", i);
            entry = p_section->FindEntry(endKey.Text());
            if (entry) {
                end = Unk0x004fae20(reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850(), 0);
            }
            m_starts.Add(start);
            m_ends.Add(end);
        }
        else if (++missing > 10) {
            break;
        }
    }
    if (!m_starts.m_count) {
        reinterpret_cast<CUnk0x004ee8e0*>(this)->Unk0x004ee740();
    }
}
