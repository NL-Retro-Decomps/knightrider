// Adding a game state to the end of a row of them. The names are ours.

#include "davi_array.h"
#include "davi_rc_ptr.h"

class CDaviGameState {
public:
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
    virtual ~CDaviGameState();

    int m_refs; // 0x04
};

typedef CDaviRCPtr<CDaviGameState> CUnkStatePtr;

static inline void CopyItem(CUnkStatePtr* p_to, const CUnkStatePtr& p_from)
{
    new (p_to) CUnkStatePtr(p_from);
}

static inline void MakeItem(CUnkStatePtr* p_to, const CUnkStatePtr& p_from)
{
    CopyItem(p_to, p_from);
}

static inline void MoveItem(CUnkStatePtr* p_to, CUnkStatePtr* p_from)
{
    MakeItem(p_to, *p_from);
    DestroyItem(p_from);
}

// A growing row of game states, grown to at least twice its count.
class CUnkStateRow {
public:
    void Unk0x005148b0(CUnkStatePtr p_state);

    __forceinline void Add(const CUnkStatePtr& p_state)
    {
        if (m_count + 1 > m_capacity) {
            int extra = m_count + 1 - m_count;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CUnkStatePtr* items = (CUnkStatePtr*) operator new(capacity * sizeof(CUnkStatePtr));
            CUnkStatePtr* to = items;
            CUnkStatePtr* end = m_items + m_count;
            for (CUnkStatePtr* from = m_items; from != end; from++) {
                MoveItem(to, from);
                to++;
            }
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkStatePtr(p_state);
        m_count++;
    }

    CUnkStatePtr* m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

// FUNCTION: KNIGHTRIDER 0x005148b0
void CUnkStateRow::Unk0x005148b0(CUnkStatePtr p_state)
{
    Add(p_state);
}

// At this depth the end of an item in a template (davi_array.h) stays a call of the deleting destructor. The compiler
// makes the templates at the end of the file, so that is where the depth counts.
#pragma inline_depth(3)
