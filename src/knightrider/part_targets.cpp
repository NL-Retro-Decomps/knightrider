// Pointing a part of a vehicle at a game object. CDaviObjectWithRefProp, CDaviObjectRefProp, CVehicleBase and
// CFixedProperty are the game's names (from its RTTI), the others are ours.

// Only declared, so that both steps of releasing a counted object stay calls.
class CDaviRC {
public:
    virtual ~CDaviRC();
    void AddRef() { m_refs++; }
    void Release();    // ini_file_system.cpp
    void DeleteThis(); // ini_file_system.cpp
    void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    int m_refs; // 0x04
};

#include "davi_rc_ptr.h"

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60(); // leaf_getters_100d.cpp

    virtual void Delete(int p_flags);
};

class CDaviObjectRefProp : public CDaviRC {
public:
    CLeaf0x00401c60* m_object; // 0x08
};

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};


class CVehicleBase : public CDaviObjectWithRefProp {};

class CFixedProperty : public CDaviRC {
public:
    CLeaf0x00401c60* m_object; // 0x08
};

// The linker kept one copy of equal destructors, the one of ini_file_system.cpp: it is declared here.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr(const CDaviRCPtr<CFixedProperty>& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CDaviRCPtr();

    CFixedProperty* m_object; // 0x00
};

// The reference as the original takes it here.
struct CUnkTakenRef {
    __forceinline ~CUnkTakenRef()
    {
        if (m_prop.m_object && m_prop.m_object->m_object) {
            CLeaf0x00401c60* object = m_prop.m_object->m_object;
            int others = object->Unk0x00401c60();
            if (others == 1) {
                object->Delete(others);
            }
        }
    }

    CDaviRCPtr<CFixedProperty> m_prop; // 0x00
};

typedef CUnkTakenRef (CDaviObjectWithRefProp::*CUnkGetRef)();

class CUnkTarget0x00602210;

class CUnkHolder0x00602210 {
public:
    void Unk0x00602210(CUnkTarget0x00602210* p_object); // object_ptr_setters.cpp
};

struct CUnkPartTarget {
    void Set(CDaviObjectRefProp* p_prop)
    {
        if (p_prop) {
            p_prop->AddRef();
        }
        if (m_prop) {
            m_prop->Drop();
        }
        m_prop = p_prop;
    }

    CLeaf0x00401c60* Held() const
    {
        if (!m_prop) {
            return 0;
        }
        return m_prop->m_object;
    }

    CDaviObjectRefProp* m_prop; // 0x00
};

class CUnkTargetedPart {
public:
    void Unk0x004bab70(CVehicleBase* p_target);

    char m_unk0x00[0x18];
    CUnkHolder0x00602210* m_follower; // 0x18
    char m_unk0x1c[0x5c - 0x1c];
    CUnkPartTarget m_target; // 0x5c
};

// FUNCTION: KNIGHTRIDER 0x004bab70
void CUnkTargetedPart::Unk0x004bab70(CVehicleBase* p_target)
{
    if (!p_target) {
        m_target.Set(0);
    }
    else {
        CDaviRCPtr<CDaviObjectRefProp> target(reinterpret_cast<const CDaviRCPtr<CDaviObjectRefProp>&>(
            (p_target->*reinterpret_cast<CUnkGetRef>(&CDaviObjectWithRefProp::Unk0x004da710))().m_prop));
        m_target.Set(target.Get());
    }
    if (m_follower) {
        m_follower->Unk0x00602210(reinterpret_cast<CUnkTarget0x00602210*>(m_target.Held()));
    }
}
