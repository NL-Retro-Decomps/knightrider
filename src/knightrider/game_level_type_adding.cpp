// Adds a type of game objects to the row of a level that is sorted by name. All names are ours.

#include "davi_string.h"

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

// The row of davi_array.h, here without the bodies: index_load.cpp holds the one that the linker keeps.
template <class T>
class DaviArray {
public:
    void Insert(T* p_where, int p_count, const T& p_item);
};

int Unk0x0043c700(int p_value); // tiny_methods.cpp: -1, 0 or 1

// STRONGLY SUPPORTED: a CDaviGameObjectType of object_types.h. menu_mouse_level.cpp adds a CDaviMenuMouseType, and the
// members fit. The name here is the one with which the search at 0x004c5bc0 pairs; rows of other items share it.
class CUnkNamedItem {
public:
    int m_unk0x00[2];
    DaviString m_name; // 0x08
    char m_unk0x0c[0x30 - 0x0c];
    class CUnkItemSink* m_level; // 0x30
};

// The sorted row of davi_sorted_array.h, with a search in place.
template <class T, class K>
class DaviSortedArray {
public:
    typedef int (*Compare)(T p_item, const K& p_key);

    int Search(const K& p_key, bool& p_found) const; // node_type_finding.cpp

    int Find(const K& p_key, bool& p_found) const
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
            order = Unk0x0043c700(m_compare(m_items[middle], p_key));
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

    int Add(const T& p_item, const K& p_key)
    {
        bool found;
        int index = Find(p_key, found);
        if (!m_unique || !found) {
            reinterpret_cast<DaviArray<int>*>(this)->Insert(
                reinterpret_cast<int*>(m_items + index), 1, reinterpret_cast<const int&>(p_item));
        }
        return index;
    }

    int Put(const T& p_item, const K& p_key) { return Add(p_item, p_key); }
    T Lookup(const K& p_key) const
    {
        int index = IndexOf(p_key);
        return index < 0 ? 0 : m_items[index];
    }

    int IndexOf(const K& p_key) const
    {
        bool found;
        int index = Search(p_key, found);
        return found ? index : -1;
    }

    T* m_items;        // 0x00
    int m_count;       // 0x04
    int m_capacity;    // 0x08
    int m_descending;  // 0x0c
    Compare m_compare; // 0x10
    bool m_unique;     // 0x14
};

// The same object as CDaviGameLevel in game_level_constructor.cpp.
class CUnkItemSink {
public:
    void Unk0x004b5470(int p_item);

    char m_unk0x00[0x18];
    DaviSortedArray<CUnkNamedItem*, DaviString> m_types; // 0x18
};

// A second type with the same name is not added. The last search does nothing: the place is never below 0, and what it
// finds is not used.
// Does not match yet: the original keeps `this` on the stack only, here it stays in ebp.
// FUNCTION: KNIGHTRIDER 0x004b5470
void CUnkItemSink::Unk0x004b5470(int p_item)
{
    CUnkNamedItem* const& item = reinterpret_cast<CUnkNamedItem* const&>(p_item);
    if (m_types.Put(item, item->m_name) < 0) {
        m_types.Lookup(item->m_name);
    }
    item->m_level = this;
}
