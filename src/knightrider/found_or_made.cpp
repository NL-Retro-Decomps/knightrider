// Finding an action or making it, and a list made from an array. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnkNumberedB : public CDaviRC {};

class CUnkRoundRobinOwnerB {
public:
    CDaviRCPtr<CUnkNumberedB> Unk0x004c6f40(int p_number); // round_robin_rows.cpp
};

class CDaviBindedAction : public CDaviRC {};

class CUnkActionList {
public:
    CDaviRCPtr<CDaviBindedAction> Unk0x004c72d0(int p_key, const DaviString& p_name); // list_makers_and_dispatch.cpp
    CDaviRCPtr<CDaviBindedAction> Unk0x004c74b0(int p_key, const DaviString& p_name);
};

// Gives the action of the key, and makes one when there is none yet.
// FUNCTION: KNIGHTRIDER 0x004c74b0
CDaviRCPtr<CDaviBindedAction> CUnkActionList::Unk0x004c74b0(int p_key, const DaviString& p_name)
{
    CDaviRCPtr<CUnkNumberedB> found = reinterpret_cast<CUnkRoundRobinOwnerB*>(this)->Unk0x004c6f40(p_key);
    CDaviRCPtr<CDaviBindedAction>& action = reinterpret_cast<CDaviRCPtr<CDaviBindedAction>&>(found);
    if (!action.Get()) {
        action = Unk0x004c72d0(p_key, p_name);
    }
    return action;
}

class CUnkListed;

// Grows like the other lists here: the choice between the count and one is written as one expression.
struct CUnkListedRow {
    CUnkListedRow() : m_items(0), m_count(0), m_capacity(0) {}

    __forceinline void Add(CUnkListed* const& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CUnkListed** items = (CUnkListed**) operator new(capacity * sizeof(CUnkListed*));
            CopyItems(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkListed*(p_item);
        m_count++;
    }

    CUnkListed** m_items; // 0x00
    int m_count;          // 0x04
    int m_capacity;       // 0x08
};

class CUnkListOfListed {
public:
    CUnkListOfListed(int p_count, CUnkListed** p_items, void* p_owner);

    int m_current; // 0x00
    int m_count;   // 0x04
    void* m_owner; // 0x08
    int m_unk0x0c;
    CUnkListedRow m_chosen; // 0x10
    CUnkListedRow m_items;  // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004cae80
CUnkListOfListed::CUnkListOfListed(int p_count, CUnkListed** p_items, void* p_owner)
    : m_current(0), m_count(p_count), m_owner(p_owner)
{
    for (; p_count > 0; p_count--, p_items++) {
        m_items.Add(*p_items);
    }
}
