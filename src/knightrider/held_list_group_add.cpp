// A counted object starts a new list of its own in a row of lists. The names are ours, except CDaviRC.

// the items of the local list are released by a call
#pragma inline_depth(4)

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkAddItemB : public CDaviRC {};

typedef CDaviRCPtr<CUnkAddItemB> CUnkAddPointer;

// The adding of davi_array_adds.cpp, which stays a call here.
template <>
class DaviArray<CUnkAddPointer> {
public:
    void Add(const CUnkAddPointer& p_item);
};

// The constructor of an empty row, which the original shares with this class of memory_pool.cpp.
class MemoryBlock {
public:
    MemoryBlock();

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

// The list of held_list_copy.cpp.
class CUnkHeldList : public MemoryBlock {
public:
    CUnkHeldList() {}
    CUnkHeldList(const CUnkHeldList& p_other);
    ~CUnkHeldList()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }
};

struct CUnkPointerRow;
CUnkPointerRow* Unk0x004c94c0(CUnkPointerRow* p_from, CUnkPointerRow* p_end,
                              CUnkPointerRow* p_to); // row_growth_and_walks.cpp

struct CUnkHeldLists {
    void Add(const CUnkHeldList& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = m_count + 1 - m_count;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x0aaaaaaa) {
                capacity = 0x0aaaaaaa;
            }
            CUnkHeldList* items = (CUnkHeldList*) operator new(capacity * sizeof(CUnkHeldList));
            Unk0x004c94c0(reinterpret_cast<CUnkPointerRow*>(m_items),
                          reinterpret_cast<CUnkPointerRow*>(m_items + m_count),
                          reinterpret_cast<CUnkPointerRow*>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkHeldList(p_item);
        m_count++;
    }

    CUnkHeldList* m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

class CUnkListGroups {
public:
    int Unk0x004c5ed0(CUnkAddPointer p_item);

    char m_unk0x00[0x10];
    CUnkHeldLists m_lists; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x004c5ed0
int CUnkListGroups::Unk0x004c5ed0(CUnkAddPointer p_item)
{
    CUnkHeldList list;
    reinterpret_cast<DaviArray<CUnkAddPointer>*>(&list)->Add(p_item);
    m_lists.Add(list);
    return m_lists.m_count - 1;
}
