// Two walks over a scene graph that keep every object of one type and give their number. The names are ours;
// what is read here of the objects is how NetImmerse lays them out, as far as the program shows it.

#include "davi_array.h"

class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

class CUnkSceneObject {
public:
    virtual ~CUnkSceneObject();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04

    bool IsKindOf(const CUnkRtti* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    void AddRef() { m_refs++; }

    int m_refs; // 0x04
};

inline CUnkSceneObject* CastTo(const CUnkRtti* p_rtti, CUnkSceneObject* p_object)
{
    return p_object ? (p_object->IsKindOf(p_rtti) ? p_object : 0) : 0;
}

class CUnkSceneGroup : public CUnkSceneObject {
public:
    char m_unk0x08[0xe4 - 0x08];
    CUnkSceneObject** m_children; // 0xe4
    char m_unk0xe8[0xec - 0xe8];
    unsigned int m_size; // 0xec
};

// A counted pointer to such an object.
class CUnkSceneRef {
public:
    CUnkSceneRef(CUnkSceneObject* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    CUnkSceneRef(const CUnkSceneRef& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkSceneRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkSceneObject* m_object; // 0x00
};

// GLOBAL: KNIGHTRIDER 0x0065ce40
CUnkRtti g_unk0x0065ce40;

// GLOBAL: KNIGHTRIDER 0x0065cea0
CUnkRtti g_unk0x0065cea0;

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

// Moves the pointers to memory that holds none yet.
#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004fb600
CUnkSceneRef* MoveRefs(CUnkSceneRef* p_from, CUnkSceneRef* p_end, CUnkSceneRef* p_to)
{
    for (; p_from != p_end; p_from++) {
        new (p_to) CUnkSceneRef(*p_from);
        p_from->~CUnkSceneRef();
        p_to++;
    }
    return p_to;
}
#pragma auto_inline(on)

class CDaviGameState;

// The linker kept one copy of equal copy constructors, under the name of this one. It is only declared here,
// so that the compiler calls it.
template <class T>
class CDaviRCPtr {
public:
    CDaviRCPtr(const CDaviRCPtr<T>& p_other);

    T* m_object; // 0x00
};

class CUnkSceneRefRow {
public:
    __forceinline void Add(const CUnkSceneRef& p_ref)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CUnkSceneRef* items = (CUnkSceneRef*) operator new(capacity * sizeof(CUnkSceneRef));
            MoveRefs(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviRCPtr<CDaviGameState>(*reinterpret_cast<const CDaviRCPtr<CDaviGameState>*>(&p_ref));
        m_count++;
    }

    CUnkSceneRef* m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

class CUnkSceneCollector {
public:
    int Unk0x004eb3d0(CUnkSceneGroup* p_group);
    int Unk0x004eb570(CUnkSceneGroup* p_group);

    char m_unk0x00[0xdc];
    CUnkSceneRefRow m_unk0xdc; // 0xdc
    CUnkSceneRefRow m_unk0xe8; // 0xe8
};

// FUNCTION: KNIGHTRIDER 0x004eb3d0
int CUnkSceneCollector::Unk0x004eb3d0(CUnkSceneGroup* p_group)
{
    int count = 0;
    for (unsigned int i = 0; i < p_group->m_size; i++) {
        CUnkSceneObject* found = CastTo(&g_unk0x0065ce40, p_group->m_children[i]);
        if (found) {
            m_unk0xdc.Add(found);
            count++;
        }
        else {
            CUnkSceneGroup* group =
                static_cast<CUnkSceneGroup*>(CastTo(reinterpret_cast<const CUnkRtti*>(&g_unk0x0065cdb0), p_group->m_children[i]));
            if (group) {
                count += Unk0x004eb3d0(group);
            }
        }
    }
    return count;
}

// FUNCTION: KNIGHTRIDER 0x004eb570
int CUnkSceneCollector::Unk0x004eb570(CUnkSceneGroup* p_group)
{
    int count = 0;
    for (unsigned int i = 0; i < p_group->m_size; i++) {
        CUnkSceneObject* found = CastTo(&g_unk0x0065cea0, p_group->m_children[i]);
        if (found) {
            m_unk0xe8.Add(found);
            count++;
        }
        else {
            CUnkSceneGroup* group =
                static_cast<CUnkSceneGroup*>(CastTo(reinterpret_cast<const CUnkRtti*>(&g_unk0x0065cdb0), p_group->m_children[i]));
            if (group) {
                count += Unk0x004eb570(group);
            }
        }
    }
    return count;
}
