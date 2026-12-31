// Giving the pooled copy of a text. All names are ours.

#include "davi_string.h"

int Unk0x0043c700(int p_value); // tiny_methods.cpp

template <class T>
class DaviArray;

// Only the insertion, which davi_array.h has the code of: with that header it would be put in place here.
template <>
class DaviArray<DaviString> {
public:
    void Insert(DaviString* p_where, int p_count, const DaviString& p_item);
};

class CLeaf0x004a6a80 {
public:
    int* Unk0x004a6a80(int p_index); // leaf_getters_50.cpp: the item of a row
};

// The sorted row of the pool. Its search and insertion are in copy_constructors.cpp.
template <class T, class K>
class DaviSortedArray;

template <>
class DaviSortedArray<DaviString, DaviString> {
public:
    int Search(const DaviString& p_key, bool& p_found) const;

    __forceinline int Add(const DaviString& p_item, const DaviString& p_key)
    {
        bool found;
        int index = Search(p_key, found);
        if (m_unique && found) {
            return -1;
        }
        reinterpret_cast<DaviArray<DaviString>*>(this)->Insert(m_items + index, 1, p_item);
        return index;
    }

    // The same search, with the sign of a compare from a function.
    __forceinline int Find(const DaviString& p_name, bool& p_found)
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
            order = Unk0x0043c700(m_compare(*reinterpret_cast<DaviString*>(reinterpret_cast<CLeaf0x004a6a80*>(this)->Unk0x004a6a80(middle)), p_name));
            if (order == 0) {
                p_found = true;
            }
            else if (order == up) {
                first = middle + 1;
            }
            else {
                last = middle - 1;
            }
        } while (!p_found && first <= last);
        if (!p_found && order == up) {
            return middle + 1;
        }
        return middle;
    }

    int IndexOf(const DaviString& p_name)
    {
        bool found;
        int index = Find(p_name, found);
        return found ? index : -1;
    }

    // The linker kept one copy of this for several rows.
    DaviString& At(int p_index)
    {
        return *reinterpret_cast<DaviString*>(reinterpret_cast<CLeaf0x004a6a80*>(this)->Unk0x004a6a80(p_index));
    }

    DaviString* m_items; // 0x00
    int m_count;         // 0x04
    int m_capacity;      // 0x08
    int m_descending;    // 0x0c
    int (*m_compare)(DaviString p_item, const DaviString& p_name); // 0x10
    bool m_unique; // 0x14
};

class CUnkPoolLookup {
public:
    DaviString& Unk0x004e11e0(const DaviString& p_name);

    char m_unk0x00[0x08];
    DaviSortedArray<DaviString, DaviString> m_row; // 0x08
};

// Gives the pooled copy of a text, and adds it when the pool does not have it yet.
// FUNCTION: KNIGHTRIDER 0x004e11e0
DaviString& CUnkPoolLookup::Unk0x004e11e0(const DaviString& p_name)
{
    int index = m_row.IndexOf(p_name);
    if (index < 0) {
        index = m_row.Add(p_name, p_name);
    }
    return m_row.m_items[index];
}
