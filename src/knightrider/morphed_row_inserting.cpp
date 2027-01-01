// Putting one counted pointer into a row a number of times. The names are ours, except CFixedProperty and
// CDaviGameState (from the game's RTTI). It has a file of its own because the compiler reads the depth of the inlining
// at the end of the file as well, and numbered_row_inserting.cpp needs the usual one there.

#include "davi_array.h"

class CDaviGameState;
class CDaviRC;
class CFixedProperty;
struct IniUse;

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

void Unk0x004b4440(const CDaviRCPtr<CDaviRC>& p_item, int p_count, CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_three.cpp

// LIKELY moves counted pointers up, from the last to the first, as MoveItemsUp of davi_array.h does: only its calls can
// be read, because it lies in the scrambled pages (docs/research/open-questions.md).
void Unk0x005566b0(void* p_from, void* p_end, void* p_to);

template <class T>
inline T* CopyRow(const T* p_from, const T* p_end, T* p_to)
{
    for (; p_from != p_end; p_to++, p_from++) {
        new (p_to) T(*p_from);
    }
    return p_to;
}

// The row of scene_colour_morpher.cpp. Its items are counted pointers; the casts give each step the name that the
// program's folded function has in our source.
struct CUnkNewElement {
    void* m_object; // 0x00
};

class CUnkMorphedRow : public DaviArray<IniUse*> {
public:
    void InsertAt(int p_index, int p_count, const CUnkNewElement& p_item);
};

template <class T>
inline void DestroyRow(T* p_from, T* p_end)
{
    for (; p_from != p_end; p_from++) {
        DestroyItem(p_from);
    }
}

typedef CDaviRCPtr<CDaviGameState> CUnkCopiedPtr;
typedef CDaviRCPtr<CFixedProperty> CUnkEndedPtr;

#pragma inline_depth(2)
// FUNCTION: KNIGHTRIDER 0x0043c800
void CUnkMorphedRow::InsertAt(int p_index, int p_count, const CUnkNewElement& p_item)
{
    CUnkCopiedPtr* where = reinterpret_cast<CUnkCopiedPtr*>(m_items) + p_index;
    const CUnkCopiedPtr& item = reinterpret_cast<const CUnkCopiedPtr&>(p_item);
    CUnkCopiedPtr* end = reinterpret_cast<CUnkCopiedPtr*>(m_items) + m_count;
    if (m_count + p_count > m_capacity) {
        int capacity = m_count + (p_count < m_count ? m_count : p_count);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        CUnkCopiedPtr* items = static_cast<CUnkCopiedPtr*>(operator new(capacity * sizeof(CUnkCopiedPtr)));
        CUnkCopiedPtr* to = CopyRow(reinterpret_cast<CUnkCopiedPtr*>(m_items), where, items);
        to = FillItems(item, p_count, to);
        CopyRow(where, end, to);
        DestroyRow(reinterpret_cast<CUnkEndedPtr*>(m_items), reinterpret_cast<CUnkEndedPtr*>(end));
        operator delete(m_items);
        m_items = reinterpret_cast<IniUse**>(items);
        m_count += p_count;
        m_capacity = capacity;
    }
    else {
        int tail = end - where;
        if (tail < p_count) {
            CopyRow(where, end, where + p_count);
            FillItems(item, p_count - tail, end);
            AssignItems(reinterpret_cast<const CUnkEndedPtr&>(p_item), tail, reinterpret_cast<CUnkEndedPtr*>(where));
            m_count += p_count;
        }
        else if (p_count > 0) {
            CopyRow(end - p_count, end, end);
            Unk0x005566b0(where, end - p_count, end);
            Unk0x004b4440(reinterpret_cast<const CDaviRCPtr<CDaviRC>&>(p_item), p_count,
                          reinterpret_cast<CDaviRCPtr<CDaviRC>*>(where));
            m_count += p_count;
        }
    }
}
