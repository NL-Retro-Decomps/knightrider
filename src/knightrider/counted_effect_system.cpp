// What a particle effect lets go of when it goes. The class names are the game's (from its RTTI); members are
// ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// Released as its deleting destructor has it elsewhere (0x0043c3d0): the count is marked here.
class CFixedProperty : public CDaviRC {
public:
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
};

// The call of the item's destructor lies further in than the compiler puts code in place; these steps stand for
// that.
inline void DestroyDeeper0(CDaviRCPtr<CFixedProperty>* p_from, CDaviRCPtr<CFixedProperty>* p_end)
{
    for (; p_from != p_end; p_from++) {
        p_from->~CDaviRCPtr<CFixedProperty>();
    }
}
inline void DestroyDeeper1(CDaviRCPtr<CFixedProperty>* p_from, CDaviRCPtr<CFixedProperty>* p_end)
{
    DestroyDeeper0(p_from, p_end);
}
inline void DestroyDeeper2(CDaviRCPtr<CFixedProperty>* p_from, CDaviRCPtr<CFixedProperty>* p_end)
{
    DestroyDeeper1(p_from, p_end);
}
inline void DestroyDeeper3(CDaviRCPtr<CFixedProperty>* p_from, CDaviRCPtr<CFixedProperty>* p_end)
{
    DestroyDeeper2(p_from, p_end);
}
template <>
inline void DestroyItems<CDaviRCPtr<CFixedProperty> >(CDaviRCPtr<CFixedProperty>* p_from, CDaviRCPtr<CFixedProperty>* p_end)
{
    DestroyDeeper3(p_from, p_end);
}

// Its destructor is called, not put in place.

// A thing that counts the pointers to it and deletes itself without marking the count first.
class CUnkShared {
public:
    virtual ~CUnkShared();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    __forceinline void ReleaseMarked()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkSharedPtr {
public:
    ~CUnkSharedPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkShared* m_object; // 0x00
};

// The same, for one that does mark it.
class CUnkMarkedPtr {
public:
    ~CUnkMarkedPtr()
    {
        if (m_object) {
            m_object->ReleaseMarked();
        }
    }

    CUnkShared* m_object; // 0x00
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc8 - 0x04];
};

class CEffect : public CDaviGameObject {
public:
    DaviString m_unk0xc8;             // 0xc8
    int m_unk0xcc;                    // 0xcc
    CDaviRCPtr<CDaviRC> m_unk0xd0;    // 0xd0
};

class CEffectParticleSystem : public CEffect {
public:
    CEffectParticleSystem(); // only so that the compiler writes the table

    DaviArray<CDaviRCPtr<CFixedProperty> > m_events; // 0xd4
    CUnkMarkedPtr m_unk0xe0;                         // 0xe0
    CUnkSharedPtr m_unk0xe4;                         // 0xe4
    CUnkSharedPtr m_unk0xe8;                         // 0xe8
    int m_unk0xec;                                   // 0xec
    CUnkSharedPtr m_unk0xf0;                         // 0xf0
    CUnkSharedPtr m_unk0xf4;                         // 0xf4
};

CEffectParticleSystem::CEffectParticleSystem()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004f3e30
// CEffectParticleSystem::`scalar deleting destructor'
