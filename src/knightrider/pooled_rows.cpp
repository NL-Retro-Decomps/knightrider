// Three lists that tell an item to set itself up and keep it when that worked. Their rows take their block
// from the pools. The names are ours.

#include "davi_memory.h"

class CDaviMenuAnimationRef;

// 0x0060a2f0: the copy of CopyItems for pointers, annotated in davi_menu_animation.cpp.
CDaviMenuAnimationRef** CopyPointers(
    CDaviMenuAnimationRef** p_from, CDaviMenuAnimationRef** p_end, CDaviMenuAnimationRef** p_to);

template <class T>
inline T* AllocatePooled(int& p_capacity)
{
    int size = p_capacity * sizeof(T);
    int given;
    T* items = (T*) DaviMemory::Get()->Allocate(size, &given);
    if (items && given != size) {
        p_capacity = (unsigned int) given / sizeof(T);
    }
    return items;
}

template <class T>
inline void FreePooled(T* p_items, int p_capacity)
{
    DaviMemory::Get()->Free(p_items, p_capacity * sizeof(T));
}

template <class T>
class CUnkPooledRow {
public:
    __forceinline void Append(T* const& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = NextCapacity(m_count + 1);
            T** items = AllocatePooled<T*>(capacity);
            CopyPointers(
                reinterpret_cast<CDaviMenuAnimationRef**>(m_items),
                reinterpret_cast<CDaviMenuAnimationRef**>(m_items + m_count),
                reinterpret_cast<CDaviMenuAnimationRef**>(items));
            FreePooled(m_items, m_capacity);
            m_items = items;
            m_capacity = capacity;
        }
        T** end = m_items + m_count;
        if (end) {
            *end = p_item;
        }
        m_count++;
    }

    int NextCapacity(int p_needed) const
    {
        int extra = p_needed - m_count;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }

    T** m_items;    // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnkPooledItem {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c(int p_unk);

    char m_unk0x04[0x0c - 0x04];
    bool m_unk0x0c; // 0x0c
};

// N is where the row lies.
template <int N>
class CUnkPooledList {
public:
    void Add(CUnkPooledItem* p_item, int p_unk);

    char m_unk0x00[N];
    CUnkPooledRow<CUnkPooledItem> m_row; // N
};

template <int N>
void CUnkPooledList<N>::Add(CUnkPooledItem* p_item, int p_unk)
{
    p_item->Unk0x0c(p_unk);
    if (p_item->m_unk0x0c) {
        m_row.Append(p_item);
    }
}

template class CUnkPooledList<16>;
template class CUnkPooledList<4>;
template class CUnkPooledList<28>;

// TEMPLATE: KNIGHTRIDER 0x004d7ac0
// CUnkPooledList<16>::Add

// TEMPLATE: KNIGHTRIDER 0x004d7bb0
// CUnkPooledList<4>::Add

// TEMPLATE: KNIGHTRIDER 0x004d7ca0
// CUnkPooledList<28>::Add
