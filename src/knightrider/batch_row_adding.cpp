// Adding to a row of counted pointers that is sorted by a compare function. It is LIKELY the Add of davi_sorted_array.h
// with its search and insert put in place. CBatchMgr (0x004a9dc0, at 0x004aa0b7) calls it to add a new CBatch to its row
// at +0x08. All names are ours.

class CDaviGameState;
class CDaviRC;
class CFixedProperty;

template <class T>
class CDaviRCPtr {
public:
    T* m_object; // 0x00
};

// The copy of a counted pointer, which the program folded into one function (0x004b4340).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    void* m_object; // 0x00
};

// The same for its end: the loop below calls its deleting destructor (0x0043c3d0).
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    void* m_object; // 0x00
};

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

class CUnkCountedRef;

// The steps of davi_array.h for counted pointers; the linker kept one copy of each.
CUnkCountedRef* Unk0x004b43c0(
    const CUnkCountedRef* p_first, const CUnkCountedRef* p_last, CUnkCountedRef* p_to); // small_tables.cpp: copies
CDaviRCPtr<CDaviRC>* Unk0x004b4400(
    const CDaviRCPtr<CDaviRC>& p_value, int p_count, CDaviRCPtr<CDaviRC>* p_target); // row_appends.cpp: fills
void Unk0x004b4440(
    const CDaviRCPtr<CDaviRC>& p_item, int p_count, CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_three.cpp: assigns

// LIKELY moves them up, from the last to the first: only its calls can be read, because it lies in the scrambled pages
// (docs/research/open-questions.md).
void Unk0x005566b0(void* p_from, void* p_end, void* p_to);

class CLeaf0x004a6a80 {
public:
    int* Unk0x004a6a80(int p_index); // leaf_getters_50.cpp: the item of a row
};

typedef CDaviRCPtr<CDaviGameState> CUnkRowItem;

inline CUnkRowItem* CopyItems(const CUnkRowItem* p_from, const CUnkRowItem* p_end, CUnkRowItem* p_to)
{
    for (; p_from != p_end; p_from++, p_to++) {
        new (p_to) CUnkRowItem(*p_from);
    }
    return p_to;
}

inline CUnkRowItem* CopyByCall(const CUnkRowItem* p_from, const CUnkRowItem* p_end, CUnkRowItem* p_to)
{
    return reinterpret_cast<CUnkRowItem*>(
        Unk0x004b43c0(
            reinterpret_cast<const CUnkCountedRef*>(p_from), reinterpret_cast<const CUnkCountedRef*>(p_end),
            reinterpret_cast<CUnkCountedRef*>(p_to)));
}

inline CUnkRowItem* FillItems(const CUnkRowItem& p_item, int p_count, CUnkRowItem* p_to)
{
    return reinterpret_cast<CUnkRowItem*>(
        Unk0x004b4400(
            reinterpret_cast<const CDaviRCPtr<CDaviRC>&>(p_item), p_count,
            reinterpret_cast<CDaviRCPtr<CDaviRC>*>(p_to)));
}

inline void AssignItems(const CUnkRowItem& p_item, int p_count, CUnkRowItem* p_to)
{
    Unk0x004b4440(
        reinterpret_cast<const CDaviRCPtr<CDaviRC>&>(p_item), p_count, reinterpret_cast<CDaviRCPtr<CDaviRC>*>(p_to));
}

template <class T>
inline void DestroyItem(T* p_item)
{
    p_item->~T();
}

template <class T>
inline void DestroyItems(T* p_from, T* p_end)
{
    for (; p_from != p_end; p_from++) {
        DestroyItem(p_from);
    }
}

class CUnkSortedPointers {
public:
    typedef int (*Compare)(CUnkRowItem p_item, const void* p_key);

    int Unk0x004b3980(const CUnkRowItem& p_item, const void* p_key);

    __forceinline void Search(const void* p_key, int& p_index, bool& p_found)
    {
        if (m_count == 0) {
            p_index = 0;
            p_found = false;
            return;
        }
        int first = 0;
        int up = m_descending ? 1 : -1;
        p_found = false;
        int last = m_count - 1;
        int middle;
        int order;
        do {
            middle = (first + last) / 2;
            order = m_compare(
                *reinterpret_cast<CUnkRowItem*>(reinterpret_cast<CLeaf0x004a6a80*>(this)->Unk0x004a6a80(middle)),
                p_key);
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
            p_index = middle + 1;
        }
        else {
            p_index = middle;
        }
    }

    // At least twice the current count.
    __forceinline int NextCapacity(int p_count) const
    {
        int capacity = m_count + (p_count < m_count ? m_count : p_count);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }

    __forceinline void Insert(CUnkRowItem* p_where, int p_count, const CUnkRowItem& p_item)
    {
        CUnkRowItem* end = m_items + m_count;
        if (m_count + p_count > m_capacity) {
            int capacity = NextCapacity(p_count);
            CUnkRowItem* items = static_cast<CUnkRowItem*>(operator new(capacity * sizeof(CUnkRowItem)));
            CUnkRowItem* to = CopyItems(m_items, p_where, items);
            to = FillItems(p_item, p_count, to);
            CopyByCall(p_where, end, to);
            DestroyItems(
                reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(m_items),
                reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(end));
            operator delete(m_items);
            m_items = items;
            m_count += p_count;
            m_capacity = capacity;
        }
        else {
            int tail = end - p_where;
            if (tail < p_count) {
                CopyByCall(p_where, end, p_where + p_count);
                FillItems(p_item, p_count - tail, end);
                AssignItems(p_item, tail, p_where);
                m_count += p_count;
            }
            else if (p_count > 0) {
                CopyByCall(end - p_count, end, end);
                Unk0x005566b0(p_where, end - p_count, end);
                AssignItems(p_item, p_count, p_where);
                m_count += p_count;
            }
        }
    }

    CUnkRowItem* m_items; // 0x00
    int m_count;          // 0x04
    int m_capacity;       // 0x08
    int m_descending;     // 0x0c
    Compare m_compare;    // 0x10
    bool m_unique;        // 0x14
};

// The depth keeps the call of the deleting destructor.
#pragma inline_depth(3)
// Gives the place, or -1 when the key is there already. That the search hands the place over through a reference, and
// that the count is raised in each branch of the insert, was found by trying.
// FUNCTION: KNIGHTRIDER 0x004b3980
int CUnkSortedPointers::Unk0x004b3980(const CUnkRowItem& p_item, const void* p_key)
{
    bool found;
    int index;
    Search(p_key, index, found);
    if (m_unique && found) {
        return -1;
    }
    Insert(m_items + index, 1, p_item);
    return index;
}
