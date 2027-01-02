// The insert of davi_array.h in the form that several rows have. The names are ours.

#ifndef DAVI_ARRAY_INSERT_H
#define DAVI_ARRAY_INSERT_H

#include "davi_array.h"

template <class T>
inline T* NewItems(int p_count)
{
    return static_cast<T*>(operator new(p_count * sizeof(T)));
}

inline void FreeItems(void* p_items)
{
    operator delete(p_items);
}

template <class T>
inline T* CopyRow(const T* p_from, const T* p_end, T* p_to)
{
    for (; p_from != p_end; p_to++, p_from++) {
        new (p_to) T(*p_from);
    }
    return p_to;
}

// The insert of davi_array.h in the form that these rows have. Found by trying: the room as a function that is not
// forced, the two functions for the memory, the order of the steps in CopyRow, and the count raised in each branch.
template <class T>
class CUnkInsertRow : public DaviArray<T> {
public:
    int RoomFor(int p_count) const
    {
        int capacity = m_count + (p_count < m_count ? m_count : p_count);
        if (capacity > static_cast<int>(0x7fffffff / sizeof(T))) {
            capacity = 0x7fffffff / sizeof(T);
        }
        return capacity;
    }

    __forceinline void InsertHere(T* p_where, int p_count, const T& p_item)
    {
        T* end = m_items + m_count;
        if (m_count + p_count > m_capacity) {
            int capacity = RoomFor(p_count);
            T* items = NewItems<T>(capacity);
            T* to = CopyRow(m_items, p_where, items);
            to = FillItems(p_item, p_count, to);
            CopyRow(p_where, end, to);
            DestroyItems(m_items, end);
            FreeItems(m_items);
            m_items = items;
            m_count += p_count;
            m_capacity = capacity;
        }
        else {
            int tail = end - p_where;
            if (tail < p_count) {
                CopyRow(p_where, end, p_where + p_count);
                FillItems(p_item, p_count - tail, end);
                AssignItems(p_item, tail, p_where);
                m_count += p_count;
            }
            else if (p_count > 0) {
                CopyRow(end - p_count, end, end);
                MoveItemsUp(p_where, end - p_count, end);
                AssignItems(p_item, p_count, p_where);
                m_count += p_count;
            }
        }
    }
};

#endif
