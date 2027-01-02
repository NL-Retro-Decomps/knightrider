// The destructor of a vehicle's particle system adapter. The class name is the game's (from its RTTI); the member
// and helper names are ours.

#include "davi_string.h"

#pragma auto_inline(off)

class CDaviObjectVirtual {
public:
    virtual ~CDaviObjectVirtual() {}
};

// CDaviRC, with both of its functions only declared: the original calls them.
class CDaviRC : public CDaviObjectVirtual {
public:
    void Release();
    void DeleteThis();

    int m_refs; // 0x04
};

struct CUnkParticleCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkParticleUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkParticleCount* m_uses; // 0x04
};

class CUnkParticleSystem : public CDaviRC {
public:
    void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    CUnkParticleUsed* m_used; // 0x08
};

struct CUnkParticlePtr {
    ~CUnkParticlePtr()
    {
        if (m_system) {
            m_system->Drop();
        }
    }

    void Clear()
    {
        if (m_system) {
            m_system->Release();
        }
        m_system = 0;
    }

    CUnkParticleSystem* m_system;
};

// A reference to a particle system, which deletes its used object when only it and one other still use it.
struct CUnkParticleRef {
    ~CUnkParticleRef()
    {
        if (m_ptr.m_system && m_ptr.m_system->m_used && m_ptr.m_system->m_used->m_uses && m_ptr.m_system->m_used->m_uses->m_count - 1 == 1) {
            m_ptr.m_system->m_used->Unk0x00(1);
        }
    }

    CUnkParticlePtr m_ptr;
};

class CUnkParticleTarget {
public:
    virtual ~CUnkParticleTarget();

    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
    int m_unk0x08;
    int m_unk0x0c;
};

struct CUnkParticleTargetRef {
    ~CUnkParticleTargetRef()
    {
        if (m_target) {
            m_target->Release();
        }
    }

    CUnkParticleTarget* m_target;
};

class CVehicleParticleSystemAdapter : public CDaviRC {
public:
    virtual ~CVehicleParticleSystemAdapter();

    DaviString m_name; // 0x08
    char m_unk0x0c[0x1c - 0x08 - sizeof(DaviString)];
    CUnkParticleRef m_unk0x1c;
    CUnkParticleTargetRef m_unk0x20;
};

// FUNCTION: KNIGHTRIDER 0x00513860
CVehicleParticleSystemAdapter::~CVehicleParticleSystemAdapter()
{
    m_unk0x1c.m_ptr.Clear();
    if (m_unk0x20.m_target) {
        m_unk0x20.m_target->m_unk0x0c = 0;
        if (m_unk0x20.m_target) {
            m_unk0x20.m_target->Release();
        }
        m_unk0x20.m_target = 0;
    }
}

// SYNTHETIC: KNIGHTRIDER 0x00513840
// CVehicleParticleSystemAdapter::`scalar deleting destructor'
