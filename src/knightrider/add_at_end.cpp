// Adding an item when its place is the end of the list. The names are ours.

#include "davi_array.h"

class CUnkPlacedItem;

// Grows like the other lists here: the choice between the count and one is written as one expression.
struct CUnkPlacedRow {
    __forceinline void Add(CUnkPlacedItem* const& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CUnkPlacedItem** items = (CUnkPlacedItem**) operator new(capacity * sizeof(CUnkPlacedItem*));
            CopyItems(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkPlacedItem*(p_item);
        m_count++;
    }

    CUnkPlacedItem** m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

class CUnkPlacedList {
public:
    void Unk0x00508fb0(int p_place, CUnkPlacedItem* p_item);

    char m_unk0x00[0x10];
    CUnkPlacedRow m_items; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00508fb0
void CUnkPlacedList::Unk0x00508fb0(int p_place, CUnkPlacedItem* p_item)
{
    if (m_items.m_count == p_place) {
        m_items.Add(p_item);
    }
}
