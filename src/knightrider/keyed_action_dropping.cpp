// Dropping the action of a key, and clearing a list of objects. The names are ours.

#include "ini_file.h"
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

// What is told of every frame.
class CUnkFrameListener {
public:
    virtual void V00();
    virtual void V04();
    virtual void Update(int p_unk); // vtable+0x08
};

// What a kept object holds: it is told to update itself.
class CUnkKeptThing {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void Update(); // vtable+0x34
};

struct CUnkKeptEntry {
    char m_unk0x00[0x08];
    CUnkKeptThing* m_thing; // 0x08
};

struct CUnkKeptRef {
    CUnkKeptThing* Object() const { return m_entry->m_thing; }
    CUnkKeptThing* Get() const { return !m_entry ? 0 : Object(); }

    CUnkKeptEntry* m_entry; // 0x00
};

class CUnkCountedRow {
public:
    void Unk0x004ddaf0(); // leaf_methods_three.cpp
};

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60(); // leaf_getters_100d.cpp: the number of uses
};

class CFixedProperty;

// The counted pointer whose release the linker folded with others.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr(CDaviRC* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CDaviRCPtr(); // 0x0043b940

    CDaviRC* m_object; // 0x00
};

// The same reference as CUnkHolderRef, where the game asks the count and releases through functions.
struct CUnkHeldObject {
    CUnkHeldObject(CUnkHolderUser* p_user) : m_user(p_user) {}
    ~CUnkHeldObject()
    {
        CUnkHolderUser* user = static_cast<CUnkHolderUser*>(m_user.m_object);
        if (user) {
            CUnkHolderUsed* used = user->m_used;
            if (used) {
                int uses = reinterpret_cast<CLeaf0x00401c60*>(used)->Unk0x00401c60();
                if (uses == 1) {
                    used->Unk0x00(uses);
                }
            }
        }
    }

    CDaviRCPtr<CFixedProperty> m_user;
};

class CUnkObjectKeeper {
public:
    void Unk0x004b4d60(int p_unk);
    void Unk0x004b4970(int p_unused);
    void Unk0x004b4a30();
    void Unk0x004b5710(const CUnkHolderRef& p_object);

    CDaviObjectWithRefProp* First() const { return m_doomed ? *m_doomed : 0; }

    char m_unk0x00[0x08];
    CUnkKeptRef* m_entries;     // 0x08
    int m_count;               // 0x0c
    int m_unk0x10;
    int m_removed;                   // 0x14
    CUnkFrameListener** m_listeners; // 0x18
    int m_listenerCount;             // 0x1c
    char m_unk0x20[0x3c - 0x20];
    CDaviObjectWithRefProp** m_doomed; // 0x3c
    char m_unk0x40[0x4a - 0x40];
    bool m_updated; // 0x4a
    char m_unk0x4b[0x68 - 0x4b];
    CUnkCountedRow m_rows; // 0x68
};

#pragma auto_inline(off)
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

// Updates what listens and what is kept, and then clears away.
// FUNCTION: KNIGHTRIDER 0x004b4d60
void CUnkObjectKeeper::Unk0x004b4d60(int p_unk)
{
    for (int i = 0; i < m_listenerCount; i++) {
        m_listeners[i]->Update(p_unk);
    }
    for (int j = 0; j < m_count; j++) {
        CUnkKeptThing* thing = m_entries[j].Get();
        if (thing) {
            thing->Update();
        }
    }
    while (CDaviObjectWithRefProp* object = First()) {
        object->Unk0x004da6b0();
        CUnkHeldObject held(object->m_property);
        Unk0x004b5710(reinterpret_cast<const CUnkHolderRef&>(held));
        m_removed++;
    }
    if (m_removed > m_count / 3) {
        Unk0x004b4a30();
    }
    if (m_removed > 0) {
        Unk0x004b4a30();
    }
    m_rows.Unk0x004ddaf0();
    CDaviIniFileSystem::Default()->RemoveUnused();
    m_updated = true;
}
