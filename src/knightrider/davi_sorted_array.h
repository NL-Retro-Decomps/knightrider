#ifndef DAVI_SORTED_ARRAY_H
#define DAVI_SORTED_ARRAY_H

#include "davi_array.h"

// An array in the order of a compare function. The names are ours.
template <class T, class K>
class DaviSortedArray : public DaviArray<T> {
public:
    typedef int (*Compare)(T p_item, const K& p_key);

    DaviSortedArray(Compare p_compare, bool p_unique = true)
        : m_descending(0), m_compare(p_compare), m_unique(p_unique)
    {
    }

    // The item with this key, or where to put it.
    int Search(const K& p_key, bool& p_found) const;

    int IndexOf(const K& p_key) const
    {
        bool found;
        int index = Search(p_key, found);
        return found ? index : -1;
    }

    // Gives the place, or -1 when the key is there already.
    int Add(const T& p_item, const K& p_key)
    {
        bool found;
        int index = Search(p_key, found);
        if (m_unique && found) {
            return -1;
        }
        Insert(m_items + index, 1, p_item);
        return index;
    }

private:
    int m_descending;  // 0x0c
    Compare m_compare; // 0x10
    bool m_unique;     // 0x14
};

template <class T, class K>
int DaviSortedArray<T, K>::Search(const K& p_key, bool& p_found) const
{
    if (Count() == 0) {
        p_found = false;
        return 0;
    }
    int first = 0;
    int up = m_descending ? 1 : -1;
    p_found = false;
    int last = Count() - 1;
    int middle;
    int order;
    do {
        middle = (first + last) / 2;
        order = m_compare((*this)[middle], p_key);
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

#endif
