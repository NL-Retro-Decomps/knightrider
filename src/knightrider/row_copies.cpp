// The copy constructors of two rows that the compiler wrote out. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"

#pragma auto_inline(off)

struct CUnkThreeWords {
    int m_first;
    int m_second;
    int m_third;
};

class CUnkThreeWordRow {
public:
    CUnkThreeWordRow(const CUnkThreeWordRow& p_other);

    CUnkThreeWords* m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
};

// FUNCTION: KNIGHTRIDER 0x005186a0
CUnkThreeWordRow::CUnkThreeWordRow(const CUnkThreeWordRow& p_other) : m_items(0), m_count(0), m_capacity(0)
{
    int count = p_other.m_count;
    if (count) {
        m_items = (CUnkThreeWords*) operator new(count * sizeof(CUnkThreeWords));
        m_capacity = count;
        CopyItems(p_other.m_items, p_other.m_items + p_other.m_count, m_items);
        m_count = p_other.m_count;
    }
}

struct CUnkTwoWords {
    int m_first;
    int m_second;
};

class CUnkTwoWordRow {
public:
    CUnkTwoWordRow(const CUnkTwoWordRow& p_other) : m_items(0), m_count(0), m_capacity(0)
    {
        int count = p_other.m_count;
        if (count) {
            m_items = (CUnkTwoWords*) operator new(count * sizeof(CUnkTwoWords));
            m_capacity = count;
            CopyItems(p_other.m_items, p_other.m_items + p_other.m_count, m_items);
            m_count = p_other.m_count;
        }
    }

    CUnkTwoWords* m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

// An empty base that the game copies as one byte.
struct CUnkNothing {};

class CUnkHeldPointer : public CUnkNothing {
public:
    CUnkHeldPointer(const CUnkHeldPointer& p_other) : CUnkNothing(p_other), m_pointer(p_other.m_pointer)
    {
        if (m_pointer) {
            m_pointer->AddRef();
        }
    }

    CDaviRC* m_pointer;
};

class CUnkHeldRow {
public:
    CUnkHeldRow(const CUnkHeldRow& p_other);

    CUnkHeldPointer m_held; // 0x00
    CUnkTwoWordRow m_row;       // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004b3d70
CUnkHeldRow::CUnkHeldRow(const CUnkHeldRow& p_other) : m_held(p_other.m_held), m_row(p_other.m_row)
{
}

// With the choice written as below, the inlined growth compares the count with one, as the original does.
template <>
inline int DaviArray<CUnkThreeWords>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (extra < m_count ? m_count : extra);
    if (capacity > 0x0aaaaaaa) {
        capacity = 0x0aaaaaaa;
    }
    return capacity;
}

class CUnkWordsList {
public:
    void Unk0x004822e0(const CUnkThreeWords* p_items, int p_count, bool p_changed);

    char m_unk0x00[0x24];
    DaviArray<CUnkThreeWords> m_rows; // 0x24
    int m_current;                    // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004822e0
void CUnkWordsList::Unk0x004822e0(const CUnkThreeWords* p_items, int p_count, bool p_changed)
{
    for (int i = 0; i < p_count; i++) {
        m_rows.Add(p_items[i]);
        if (p_changed) {
            m_current = -1;
        }
    }
}
