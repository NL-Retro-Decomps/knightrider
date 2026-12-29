// Copying a list of items of 0xd8 bytes. The names are ours.

#include <new.h>

#include "davi_string.h"

class CUnkVoiceItem {
public:
    CUnkVoiceItem(const CUnkVoiceItem& p_other);

    char m_unk0x00[0xd8];
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004d6460
CUnkVoiceItem::CUnkVoiceItem(const CUnkVoiceItem& p_other)
{
}
#pragma auto_inline(on)

// The list starts from an empty base, which its copy copies along.
class CUnkVoiceTag {
};

class CUnkVoiceItems : public CUnkVoiceTag {
public:
    CUnkVoiceItems(const CUnkVoiceItems& p_other) : CUnkVoiceTag(p_other), m_items(0), m_count(0), m_capacity(0)
    {
        int count = p_other.m_count;
        if (count) {
            m_items = (CUnkVoiceItem*) operator new(count * sizeof(CUnkVoiceItem));
            m_capacity = count;
            CUnkVoiceItem* target = m_items;
            CUnkVoiceItem* end = p_other.m_items + p_other.m_count;
            for (CUnkVoiceItem* source = p_other.m_items; source != end; source++, target++) {
                new (target) CUnkVoiceItem(*source);
            }
            m_count = p_other.m_count;
        }
    }

    CUnkVoiceItem* m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
};

class CUnkVoiceSet {
public:
    CUnkVoiceSet(const CUnkVoiceSet& p_other);

    CUnkVoiceItems m_items;  // 0x00
    bool m_unk0x0c;          // 0x0c
    DaviString m_unk0x10;    // 0x10
    DaviString m_unk0x14;    // 0x14
    int m_unk0x18;           // 0x18
    bool m_unk0x1c;          // 0x1c
    bool m_unk0x1d;          // 0x1d
};

// FUNCTION: KNIGHTRIDER 0x004d6600
CUnkVoiceSet::CUnkVoiceSet(const CUnkVoiceSet& p_other)
    : m_items(p_other.m_items), m_unk0x0c(p_other.m_unk0x0c), m_unk0x10(p_other.m_unk0x10),
      m_unk0x14(p_other.m_unk0x14), m_unk0x18(p_other.m_unk0x18), m_unk0x1c(p_other.m_unk0x1c),
      m_unk0x1d(p_other.m_unk0x1d)
{
}
