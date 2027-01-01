// Adding an option to the options by name, which are kept in the order of their names, and the insert of that row. The
// names are ours; option_readers_and_curves.cpp switches the options on and off.

#include "davi_array.h"
#include "davi_string.h"

struct CUnkFlaggedName {
    CUnkFlaggedName(const DaviString& p_name, bool p_flag) : m_name(p_name), m_flag(p_flag) {}

    DaviString m_name; // 0x00
    char m_flag;       // 0x04
};

// SYNTHETIC: KNIGHTRIDER 0x0053aa70
// CUnkFlaggedName::operator=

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

// The insert of davi_array.h in the form of numbered_row_inserting.cpp, where it was found by trying.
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

#pragma auto_inline(off) // the function below calls this one
// FUNCTION: KNIGHTRIDER 0x0053a820
template <>
void DaviArray<CUnkFlaggedName>::Insert(CUnkFlaggedName* p_where, int p_count, const CUnkFlaggedName& p_item)
{
    static_cast<CUnkInsertRow<CUnkFlaggedName>*>(this)->InsertHere(p_where, p_count, p_item);
}
#pragma auto_inline(on)

struct CUnkNumberedName;

// Only what is called here (pair_searches.cpp).
template <>
class DaviArray<CUnkNumberedName> {
public:
    const CUnkNumberedName& operator[](int p_index) const;
};

// The search as a function of its own (pair_searches.cpp).
template <class T, class K>
class DaviSortedArray {
public:
    int Search(const K& p_key, bool& p_found) const;
};

struct CUnkOptionNames : public DaviArray<CUnkFlaggedName> {
    typedef int (*Compare)(CUnkFlaggedName p_item, const DaviString& p_key);

    int IndexOf(const DaviString& p_key) const
    {
        bool found;
        int index =
            reinterpret_cast<const DaviSortedArray<CUnkFlaggedName, DaviString>*>(this)->Search(p_key, found);
        return found ? index : -1;
    }

    // The same search in place, as in camera_controller_adding.cpp.
    int Search(const DaviString& p_key, bool& p_found) const
    {
        if (m_count == 0) {
            p_found = false;
            return 0;
        }
        int direction = m_descending ? 1 : -1;
        int low = 0;
        int high = m_count - 1;
        p_found = false;
        int middle;
        int order;
        do {
            middle = (low + high) / 2;
            // The linker kept one operator[] for this row and another one with items of the same size.
            order = m_compare(
                reinterpret_cast<const CUnkFlaggedName&>(
                    (*reinterpret_cast<const DaviArray<CUnkNumberedName>*>(this))[middle]),
                p_key);
            if (order == 0) {
                p_found = true;
                return middle;
            }
            else {
                order = order < 0 ? -1 : 1;
                if (order == direction) {
                    low = middle + 1;
                }
                else {
                    high = middle - 1;
                }
            }
        } while (low <= high);
        if (order == direction) {
            return middle + 1;
        }
        return middle;
    }

    int Add(const CUnkFlaggedName& p_item, const DaviString& p_key)
    {
        bool found;
        int index = Search(p_key, found);
        if (m_unique && found) {
            return -1;
        }
        Insert(m_items + index, 1, p_item);
        return index;
    }

    int m_descending;  // 0x0c
    Compare m_compare; // 0x10
    bool m_unique;     // 0x14
};

class CUnkNamedOptions {
public:
    void Unk0x0053a2d0(const DaviString& p_name);

    void* m_owner;             // 0x00
    CUnkOptionNames m_entries; // 0x04
};

// Adds an option that is off. The original searches twice, and does nothing with the result of the first time.
// FUNCTION: KNIGHTRIDER 0x0053a2d0
void CUnkNamedOptions::Unk0x0053a2d0(const DaviString& p_name)
{
    m_entries.IndexOf(p_name);
    m_entries.Add(CUnkFlaggedName(p_name, false), p_name);
}
