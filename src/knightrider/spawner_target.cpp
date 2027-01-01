// A spawner finds the object with the name from its settings. CGOSpawner, CDaviGameObject, CDaviObjectRefProp and CDaviRC
// are the game's names (from its RTTI), the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <string.h>

class CDaviObjectWithRefProp;

class CDaviObjectRefProp : public CDaviRC {
public:
    CDaviObjectWithRefProp* GetObject() const { return m_object; }

    CDaviObjectWithRefProp* m_object; // 0x08
};

class CDaviObjectWithRefProp {
public:
    virtual void Delete(int p_flags);
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp

    CDaviObjectRefProp* m_prop; // 0x04
};

// The reference that the object gives also ends the object when only the object itself is left to hold it.
inline void DropObject(CDaviObjectRefProp* p_prop)
{
    if (p_prop && p_prop->GetObject()) {
        CDaviObjectWithRefProp* object = p_prop->GetObject();
        if (object->m_prop && object->m_prop->Refs() - 1 == 1) {
            object->Delete(1);
        }
    }
}

// The game has one copy of this destructor for all counted pointers; ours belongs to this one (ini_file_system.cpp).
class CFixedProperty;
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    CFixedProperty* m_object; // 0x00
};

template <>
inline CDaviRCPtr<CDaviObjectRefProp>::~CDaviRCPtr()
{
    DropObject(m_object);
    typedef CDaviRCPtr<CFixedProperty> Kept;
    reinterpret_cast<Kept*>(this)->~Kept();
}

inline int CompareText(const DaviString& p_left, const char* p_right)
{
    return strcmpi(p_left.Text(), p_right);
}

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

class CUnkMineNode {
public:
    const char* Name() { return reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(this)->Unk0x004820c0()); }
};

inline bool IsNamed(CUnkMineNode* p_node)
{
    return p_node && p_node->Name();
}

struct CUnkMineNodeRef {
    CUnkMineNode* Get() const { return m_unk0x00 ? m_unk0x04 : 0; }

    bool m_unk0x00;
    CUnkMineNode* m_unk0x04; // 0x04
};

class CDaviGameObject : public CDaviObjectWithRefProp {
public:
    CUnkMineNode* Node() const { return m_node.Get(); }

    char m_unk0x08[0x94 - 0x08];
    CUnkMineNodeRef m_node; // 0x94
    char m_unk0x9c[0xa0 - 0x9c];
    int m_unk0xa0; // 0xa0
};

struct CUnkSpawnProxy {
    char m_unk0x00[0x8];
    CDaviGameObject* m_object; // 0x08
};

struct CUnkSpawnPtr {
    CDaviGameObject* Object() const { return m_proxy->m_object; }
    CDaviGameObject* Get() const { return !m_proxy ? 0 : Object(); }

    CUnkSpawnProxy* m_proxy;
};

struct CUnkSpawnContact {
    char m_unk0x00[0x08];
    CUnkSpawnPtr* m_objects; // 0x08
    int m_count;             // 0x0c
};

// The original calls the function that ends an object here instead of having it in place.
class CUnkHeldProp : public CDaviRC {
public:
    void LetGo()
    {
        if (--m_refs == 0) {
            (this->*(&CDaviRC::DeleteThis))();
        }
    }
};

struct CUnkPropHolder {
    CUnkPropHolder(CDaviRC* p_prop) : m_prop(static_cast<CUnkHeldProp*>(p_prop))
    {
        if (m_prop) {
            m_prop->AddRef();
        }
    }
    ~CUnkPropHolder()
    {
        if (m_prop) {
            m_prop->LetGo();
        }
    }

    CUnkHeldProp* m_prop; // 0x00
};

// Follows an object, LIKELY without keeping it alive: what it counts is the reference that the object gives of itself
// (0x004da710), not the object.
struct CUnkFollowedObject {
    void operator=(CDaviGameObject* p_object)
    {
        if (!p_object) {
            m_prop = 0;
        }
        else {
            CUnkPropHolder prop(p_object->Unk0x004da710().Get());
            m_prop = prop.m_prop;
        }
    }

    CDaviRCPtr<CDaviRC> m_prop; // 0x00
};

// GLOBAL: KNIGHTRIDER 0x00631e3c
const char* g_unk0x00631e3c = "None";

class CGOSpawner {
public:
    void Unk0x004260d0();

    char m_unk0x00[0x34];
    CUnkSpawnContact* m_contact; // 0x34
    char m_unk0x38[0xd0 - 0x38];
    DaviString m_targetName;       // 0xd0: the setting "Target" (spawner_factory.cpp)
    CUnkFollowedObject m_followed; // 0xd4: spawner_step.cpp
};

// FUNCTION: KNIGHTRIDER 0x004260d0
void CGOSpawner::Unk0x004260d0()
{
    int count = m_contact->m_count;
    if (CompareText(m_targetName, g_unk0x00631e3c)) {
        for (int i = 0; i < count; i++) {
            CDaviGameObject* object = m_contact->m_objects[i].Get();
            if (object && IsNamed(object->Node())) {
                const char* name = object->Node()->Name();
                if (!strcmp(m_targetName.Text(), name) && !object->m_unk0xa0) {
                    m_followed = object;
                    return;
                }
            }
        }
    }
}
