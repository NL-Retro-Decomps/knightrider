// A row of pointers that takes its memory from the pools, a static member: emptied before main and given back when the
// program ends. The names are ours.

#include "davi_memory.h"

#pragma auto_inline(off)

// Destroying pointers does nothing; the empty loop is still needed for the match, as in DaviArray::Clear.
inline void Destroy(void** p_from, void** p_end)
{
    for (; p_from != p_end; p_from++) {
    }
}

inline void GiveBack(void** p_items, int p_count)
{
    DaviMemory::Get()->Free(p_items, p_count * sizeof(void*));
}

struct CUnkPooledRow {
    CUnkPooledRow() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkPooledRow()
    {
        Destroy(m_items, m_items + m_count);
        GiveBack(m_items, m_capacity);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    void** m_items; // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnkPooledStatics {
public:
    static CUnkPooledRow s_row;
};

// GLOBAL: KNIGHTRIDER 0x00675738
// CUnkPooledStatics::s_row
CUnkPooledRow CUnkPooledStatics::s_row;

// The guard byte that the destructor tests. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x00660b08
// $S5
