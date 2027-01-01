// Copying a list of items of 0xd8 bytes. The names are ours.

#include <new.h>

#include "davi_string.h"

// The list starts from an empty base, which its copy copies along.
class CUnkVoiceTag {
};

template <class T>
class DaviArray;

struct IniUse;

// Its constructor is a call in the original.
template <>
class DaviArray<IniUse*> {
public:
    DaviArray();

    int m_items;
    int m_count;
    int m_capacity;
};

class CUnkWordList {
public:
    void Unk0x004d6770(const CUnkWordList& p_other); // leaf_methods_three.cpp
};

class CUnkPairsCopy {
public:
    CUnkPairsCopy(const CUnkPairsCopy& p_other); // leaf_methods_three.cpp

    int m_items;
    int m_count;
    int m_room;
};

// The first row is made empty and then filled.
class CUnkTwiceTag : public CUnkVoiceTag {
public:
    CUnkTwiceTag(const CUnkTwiceTag& p_other) : CUnkVoiceTag(p_other)
    {
        *static_cast<CUnkVoiceTag*>(this) = p_other;
    }
};

class CUnkVoiceFirstRow : public CUnkTwiceTag, public DaviArray<IniUse*> {
public:
    CUnkVoiceFirstRow(const CUnkVoiceFirstRow& p_other) : CUnkTwiceTag(p_other)
    {
        reinterpret_cast<CUnkWordList*>(this)->Unk0x004d6770(reinterpret_cast<const CUnkWordList&>(p_other));
    }
};

class CUnkVoiceRow : public CUnkVoiceTag, public CUnkPairsCopy {
};

class CUnkVoiceItem {
public:
    CUnkVoiceItem(const CUnkVoiceItem& p_other);

    CUnkVoiceFirstRow m_first; // 0x00
    CUnkVoiceRow m_row1; // 0x0c
    CUnkVoiceRow m_row2; // 0x18
    CUnkVoiceRow m_row3; // 0x24
    CUnkVoiceRow m_row4; // 0x30
    CUnkVoiceRow m_row5; // 0x3c
    CUnkVoiceRow m_row6; // 0x48
    CUnkVoiceRow m_row7; // 0x54
    CUnkVoiceRow m_row8; // 0x60
    CUnkVoiceRow m_row9; // 0x6c
    CUnkVoiceRow m_row10; // 0x78
    CUnkVoiceRow m_row11; // 0x84
    CUnkVoiceRow m_row12; // 0x90
    CUnkVoiceRow m_row13; // 0x9c
    CUnkVoiceRow m_row14; // 0xa8
    CUnkVoiceRow m_row15; // 0xb4
    int m_unk0xc0;
    int m_unk0xc4;
    int m_unk0xc8;
    int m_unk0xcc;
    int m_unk0xd0;
    int m_unk0xd4;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004d6460
CUnkVoiceItem::CUnkVoiceItem(const CUnkVoiceItem& p_other)
    : m_first(p_other.m_first),
      m_row1(p_other.m_row1),
      m_row2(p_other.m_row2),
      m_row3(p_other.m_row3),
      m_row4(p_other.m_row4),
      m_row5(p_other.m_row5),
      m_row6(p_other.m_row6),
      m_row7(p_other.m_row7),
      m_row8(p_other.m_row8),
      m_row9(p_other.m_row9),
      m_row10(p_other.m_row10),
      m_row11(p_other.m_row11),
      m_row12(p_other.m_row12),
      m_row13(p_other.m_row13),
      m_row14(p_other.m_row14),
      m_row15(p_other.m_row15),
      m_unk0xc0(p_other.m_unk0xc0),
      m_unk0xc4(p_other.m_unk0xc4),
      m_unk0xc8(p_other.m_unk0xc8),
      m_unk0xcc(p_other.m_unk0xcc),
      m_unk0xd0(p_other.m_unk0xd0),
      m_unk0xd4(p_other.m_unk0xd4)
{
}
#pragma auto_inline(on)

// The item's destructor is at 0x004d58c0, under this name (sixteen_rows_destructor.cpp).
class CUnkSixteenRows {
public:
    ~CUnkSixteenRows();
};

class CUnkFlaggedPairs {
public:
    CUnkFlaggedPairs(const CUnkFlaggedPairs& p_other); // leaf_methods_three.cpp

    char m_unk0x00[0xc];
};

// The first row copies its empty base twice.
class CUnkMovedFirstRow : public CUnkTwiceTag, public CUnkPairsCopy {
};

// The same item as CUnkVoiceItem: 0x004d5480 uses 0x004d6460 and 0x004d67d0 on one row. It is described a second time
// because its copy is put in place in 0x004d67d0, with three rows like the others and thirteen whose copy is a call.
class CUnkMovedItem {
public:
    CUnkMovedFirstRow m_first; // 0x00
    CUnkVoiceRow m_row1;       // 0x0c
    CUnkVoiceRow m_row2;       // 0x18
    CUnkFlaggedPairs m_row3;   // 0x24
    CUnkFlaggedPairs m_row4;
    CUnkFlaggedPairs m_row5;
    CUnkFlaggedPairs m_row6;
    CUnkFlaggedPairs m_row7;
    CUnkFlaggedPairs m_row8;
    CUnkFlaggedPairs m_row9;
    CUnkFlaggedPairs m_row10;
    CUnkFlaggedPairs m_row11;
    CUnkFlaggedPairs m_row12;
    CUnkFlaggedPairs m_row13;
    CUnkFlaggedPairs m_row14;
    CUnkFlaggedPairs m_row15; // 0xb4
    int m_unk0xc0;
    int m_unk0xc4;
    int m_unk0xc8;
    int m_unk0xcc;
    int m_unk0xd0;
    int m_unk0xd4;
};

// Moves a range of such items.
// FUNCTION: KNIGHTRIDER 0x004d67d0
CUnkMovedItem* Unk0x004d67d0(CUnkMovedItem* p_first, CUnkMovedItem* p_last, CUnkMovedItem* p_target)
{
    for (; p_first != p_last; p_first++, p_target++) {
        new (p_target) CUnkMovedItem(*p_first);
        reinterpret_cast<CUnkSixteenRows*>(p_first)->~CUnkSixteenRows();
    }
    return p_target;
}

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

    ~CUnkVoiceItems()
    {
        CUnkVoiceItem* end = m_items + m_count;
        for (CUnkVoiceItem* item = m_items; item != end; item++) {
            reinterpret_cast<CUnkSixteenRows*>(item)->~CUnkSixteenRows();
        }
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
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

// Moves a range of sets: copies each one and destroys the original.
// FUNCTION: KNIGHTRIDER 0x004d69e0
CUnkVoiceSet* Unk0x004d69e0(CUnkVoiceSet* p_first, CUnkVoiceSet* p_last, CUnkVoiceSet* p_target)
{
    for (; p_first != p_last; p_first++, p_target++) {
        new (p_target) CUnkVoiceSet(*p_first);
        p_first->~CUnkVoiceSet();
    }
    return p_target;
}
