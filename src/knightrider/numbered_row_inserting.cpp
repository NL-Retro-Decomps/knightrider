// Putting one value into a row a number of times: three rows that share the source but not the type of their items. The
// names are ours, except CFixedProperty and CDaviGameState (from the game's RTTI).

#include "davi_array.h"
#include "davi_string.h"

class CDaviGameState;
class CFixedProperty;

template <class T>
class CDaviRCPtr;

// The copy of a counted pointer, which the program folded into one function (game_state_tree.cpp).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    void* m_object; // 0x00
};

// The same for its end and its assignment (ini_file_system.cpp).
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();
    void operator=(const CDaviRCPtr<CFixedProperty>& p_other); // 0x0043b5a0

    void* m_object; // 0x00
};

// A counted pointer that does not mark the count of what it ends (target_settings.cpp).
class CUnkHullPartPtr {
public:
    void operator=(const CUnkHullPartPtr& p_other); // 0x0043ba90

    void* m_object; // 0x00
};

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

class CUnkNumberRow : public CUnkInsertRow<int> {
public:
    void InsertAt(int p_index, int p_count, const int& p_item);
};

// FUNCTION: KNIGHTRIDER 0x0043c540
void CUnkNumberRow::InsertAt(int p_index, int p_count, const int& p_item)
{
    InsertHere(m_items + p_index, p_count, p_item);
}

// A number and a name (pair_searches.cpp).
struct CUnkNumberedName {
    int m_number;      // 0x00
    DaviString m_name; // 0x04
};

// SYNTHETIC: KNIGHTRIDER 0x0043d280
// CUnkNumberedName::operator=

// FUNCTION: KNIGHTRIDER 0x0043cd30
template <>
void DaviArray<CUnkNumberedName>::Insert(CUnkNumberedName* p_where, int p_count, const CUnkNumberedName& p_item)
{
    static_cast<CUnkInsertRow<CUnkNumberedName>*>(this)->InsertHere(p_where, p_count, p_item);
}

// A number and two counted pointers.
struct CUnkNumberedPair {
    CUnkNumberedPair(const CUnkNumberedPair& p_other); // pair_searches.cpp
    ~CUnkNumberedPair();                               // leaf_constructors_engine.cpp

    int m_number;                       // 0x00
    CDaviRCPtr<CFixedProperty> m_first; // 0x04
    CUnkHullPartPtr m_second;           // 0x08
};

// FUNCTION: KNIGHTRIDER 0x0043cfb0
template <>
void DaviArray<CUnkNumberedPair>::Insert(CUnkNumberedPair* p_where, int p_count, const CUnkNumberedPair& p_item)
{
    static_cast<CUnkInsertRow<CUnkNumberedPair>*>(this)->InsertHere(p_where, p_count, p_item);
}
