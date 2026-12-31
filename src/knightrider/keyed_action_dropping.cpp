// Dropping the action of a key, and clearing a list of objects. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkNumberedB : public CDaviRC {};

class CUnkRoundRobinOwnerB {
public:
    CDaviRCPtr<CUnkNumberedB> Unk0x004c6f40(int p_number); // round_robin_rows.cpp
};

class CUnkKeyedActions {
public:
    void Unk0x004c73c0(CDaviRCPtr<CDaviRC> p_action); // list_takes_and_removes.cpp
};

class CUnkListed : public CDaviRC {};

// As in element_lists.cpp. The steps are LIKELY.
template <class T>
struct CUnkDroppedRow {
    ~CUnkDroppedRow() { DropAll(); }

    void DropAll()
    {
        Free();
        Forget();
    }
    void Free()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
    }
    void Forget()
    {
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnkRowsAction : public CDaviRC {
public:
    int m_unk0x08;
    int m_unk0x0c;
    CUnkDroppedRow<CUnkDroppedRow<CDaviRCPtr<CUnkListed> > > m_rows; // 0x10
};

// This deep, the compiler calls the clean-up of a row, as the original does. The wrappers are ours.
inline void DropRows(CUnkRowsAction* p_action)
{
    p_action->m_rows.DropAll();
}

inline void DropRowsB(CUnkRowsAction* p_action)
{
    DropRows(p_action);
}

inline void DropRowsC(CUnkRowsAction* p_action)
{
    DropRowsB(p_action);
}

inline void DropRowsD(CUnkRowsAction* p_action)
{
    DropRowsC(p_action);
}

inline void DropRowsE(CUnkRowsAction* p_action)
{
    DropRowsD(p_action);
}

// Empties the action of the key and takes it out of the list.
// FUNCTION: KNIGHTRIDER 0x00418fe0
void Unk0x00418fe0(CUnkKeyedActions* p_actions, int p_key)
{
    CDaviRCPtr<CDaviRC> action;
    action = reinterpret_cast<const CDaviRCPtr<CDaviRC>&>(
        reinterpret_cast<CUnkRoundRobinOwnerB*>(p_actions)->Unk0x004c6f40(p_key));
    if (action.Get()) {
        DropRowsE(static_cast<CUnkRowsAction*>(action.Get()));
        p_actions->Unk0x004c73c0(action);
    }
}

struct CUnkHolderCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkHolderUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkHolderCount* m_uses; // 0x04
};

class CUnkHolderUser : public CDaviRC {
public:
    CUnkHolderUsed* m_used; // 0x08
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp

    int m_unk0x00;
    CUnkHolderUser* m_property; // 0x04
};

struct CUnkHolderRef {
    CUnkHolderRef(CUnkHolderUser* p_user) : m_user(p_user) {}
    ~CUnkHolderRef()
    {
        CUnkHolderUser* user = m_user.Get();
        if (user && user->m_used && user->m_used->m_uses && user->m_used->m_uses->m_count - 1 == 1) {
            user->m_used->Unk0x00(user->m_used->m_uses->m_count - 1);
        }
    }

    CDaviRCPtr<CUnkHolderUser> m_user;
};

class CUnkObjectKeeper {
public:
    void Unk0x004b4970(int p_unused);
    void Unk0x004b4a30();
    void Unk0x004b5710(const CUnkHolderRef& p_object);

    CDaviObjectWithRefProp* First() const { return m_doomed ? *m_doomed : 0; }

    char m_unk0x00[0x0c];
    int m_count; // 0x0c
    int m_unk0x10;
    int m_removed; // 0x14
    char m_unk0x18[0x3c - 0x18];
    CDaviObjectWithRefProp** m_doomed; // 0x3c
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004b4a30
void CUnkObjectKeeper::Unk0x004b4a30()
{
}

// STUB: KNIGHTRIDER 0x004b5710
void CUnkObjectKeeper::Unk0x004b5710(const CUnkHolderRef& p_object)
{
}
#pragma auto_inline(on)

// Removes the objects that have to go, and closes the gaps when a third is gone.
// FUNCTION: KNIGHTRIDER 0x004b4970
void CUnkObjectKeeper::Unk0x004b4970(int p_unused)
{
    while (CDaviObjectWithRefProp* object = First()) {
        object->Unk0x004da6b0();
        CUnkHolderRef held(object->m_property);
        Unk0x004b5710(held);
        m_removed++;
    }
    if (m_removed > m_count / 3) {
        Unk0x004b4a30();
    }
}
