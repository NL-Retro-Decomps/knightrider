#ifndef PHYSICS_SORTED_ROW_H
#define PHYSICS_SORTED_ROW_H

// The row of pointers, sorted by name, in which the manager of the physics keeps its solids and its materials. The names
// are ours.

#include "davi_string.h"

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

class CDaviMenuAnimationRef;

// The steps of davi_array.h for pointers; the linker kept one copy of each for all rows of pointers.
CDaviMenuAnimationRef** CopyPointers(CDaviMenuAnimationRef** p_from, CDaviMenuAnimationRef** p_end,
                                     CDaviMenuAnimationRef** p_to); // 0x0060a2f0, davi_menu_animation.cpp
int* Unk0x004d26b0(const int* p_value, int p_count, int* p_to);     // tiny_methods2.cpp: fills
void Unk0x004d26e0(const int* p_value, int p_count, int* p_to);     // tiny_methods2.cpp: assigns

// The sorted row of davi_sorted_array.h, written out here because the functions do not match with that class (tried):
// its Insert has the copying loops in place, where the original calls the three functions above, and it changes the
// count at the end, where the original does so in each branch.
template <class T>
class CUnkPhysicsRow {
public:
    typedef int (*Compare)(T* p_item, const DaviString& p_key);

    int Search(const DaviString& p_key, bool& p_found) const
    {
        if (m_count == 0) {
            p_found = false;
            return 0;
        }
        int first = 0;
        int up = m_descending ? 1 : -1;
        p_found = false;
        int last = m_count - 1;
        int middle;
        int order;
        do {
            middle = (first + last) / 2;
            order = m_compare(m_items[middle], p_key);
            if (order == 0) {
                p_found = true;
            }
            else {
                order = order < 0 ? -1 : 1;
                if (order == up) {
                    first = middle + 1;
                }
                else {
                    last = middle - 1;
                }
            }
        } while (!p_found && first <= last);
        if (!p_found && order == up) {
            return middle + 1;
        }
        return middle;
    }

    int NextCapacity(int p_count) const
    {
        int capacity = m_count + (m_count > p_count ? m_count : p_count);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }

    static T** Copy(T** p_from, T** p_end, T** p_to)
    {
        return reinterpret_cast<T**>(CopyPointers(reinterpret_cast<CDaviMenuAnimationRef**>(p_from),
                                                               reinterpret_cast<CDaviMenuAnimationRef**>(p_end),
                                                               reinterpret_cast<CDaviMenuAnimationRef**>(p_to)));
    }
    static T** Fill(T* const& p_item, int p_count, T** p_to)
    {
        return reinterpret_cast<T**>(
            Unk0x004d26b0(reinterpret_cast<const int*>(&p_item), p_count, reinterpret_cast<int*>(p_to)));
    }
    static void Assign(T* const& p_item, int p_count, T** p_to)
    {
        Unk0x004d26e0(reinterpret_cast<const int*>(&p_item), p_count, reinterpret_cast<int*>(p_to));
    }

    void Insert(T** p_where, int p_count, T* const& p_item)
    {
        T** end = m_items + m_count;
        if (m_count + p_count > m_capacity) {
            int capacity = NextCapacity(p_count);
            T** items =
                static_cast<T**>(operator new(capacity * sizeof(T*)));
            T** to = items;
            for (T** from = m_items; from != p_where; from++, to++) {
                new (to) T*(*from);
            }
            to = Fill(p_item, p_count, to);
            Copy(p_where, end, to);
            // The end of the old items, which is nothing for pointers (DestroyItems of davi_array.h). Found by trying:
            // without this empty loop the registers of the copy above differ.
            for (T** gone = m_items; gone != end; gone++) {
            }
            operator delete(m_items);
            m_items = items;
            m_count += p_count;
            m_capacity = capacity;
        }
        else {
            int tail = end - p_where;
            if (tail < p_count) {
                Copy(p_where, end, p_where + p_count);
                Fill(p_item, p_count - tail, end);
                Assign(p_item, tail, p_where);
                m_count += p_count;
            }
            else if (p_count > 0) {
                Copy(end - p_count, end, end);
                T** from = end - p_count;
                T** to = end;
                // Found by trying: compared the other way round, the operands of the cmp are swapped.
                while (p_where != from) {
                    *--to = *--from;
                }
                Assign(p_item, p_count, p_where);
                m_count += p_count;
            }
        }
    }

    int Add(T* const& p_item, const DaviString& p_key)
    {
        bool found;
        int index = Search(p_key, found);
        if (m_unique && found) {
            return -1;
        }
        Insert(m_items + index, 1, p_item);
        return index;
    }

    T** m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
    int m_descending;         // 0x0c
    Compare m_compare;        // 0x10
    bool m_unique;            // 0x14
};

#endif
