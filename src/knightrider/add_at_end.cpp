// Adding an item when its place is the end of the list. The names are ours.

#include "davi_array.h"

// Grows like the other lists here: the choice between the count and one is written as one expression.
struct CUnkPlacedRow {
    __forceinline void Add(const float& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            float* items = (float*) operator new(capacity * sizeof(float));
            CopyItems(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) float(p_item);
        m_count++;
    }

    float* m_items;   // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

class CUnkPlacedList {
public:
    void Unk0x00508fb0(int p_place, float p_item);

    char m_unk0x00[0x10];
    CUnkPlacedRow m_items; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00508fb0
void CUnkPlacedList::Unk0x00508fb0(int p_place, float p_item)
{
    if (m_items.m_count == p_place) {
        m_items.Add(p_item);
    }
}
