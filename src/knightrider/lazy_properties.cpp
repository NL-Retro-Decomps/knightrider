// Properties of the scene graph that are made when they are first asked for. What is declared here of the
// engine's objects is how the program uses them; the names are ours, except NiProperty.

#include "davi_memory.h"

// The part of an engine object that counts the pointers to it.
class CUnkNiBase {
public:
    CUnkNiBase(); // 0x0058c0f0
    virtual ~CUnkNiBase();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
};

// The engine's own, so only declared to be called.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0058c0f0
// CUnkNiBase::CUnkNiBase

CUnkNiBase::CUnkNiBase()
{
}
#pragma auto_inline(on)

class NiProperty : public CUnkNiBase {
public:
    NiProperty() : m_flags(0) {}
    virtual ~NiProperty(); // 0x0058c200, deleting_destructors2.cpp

    unsigned short m_flags; // 0x14
};

// VTABLE: KNIGHTRIDER 0x0060e4d8
class CUnkPropertyB : public NiProperty {
public:
    CUnkPropertyB()
    {
        m_unk0x18 = 0;
        m_unk0x1c = 1;
    }
    virtual ~CUnkPropertyB();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    int m_unk0x18; // 0x18
    int m_unk0x1c; // 0x1c
};

// VTABLE: KNIGHTRIDER 0x0060e468
class CUnkPropertyA : public NiProperty {
public:
    CUnkPropertyA()
    {
        Unk0x004bf8f0(true, 0);
        Unk0x004bf8f0(true, 1);
        m_unk0x18 = 3;
    }
    virtual ~CUnkPropertyA();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void Unk0x004bf8f0(bool p_set, unsigned char p_bit);

    int m_unk0x18; // 0x18
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004bf8f0
void CUnkPropertyA::Unk0x004bf8f0(bool p_set, unsigned char p_bit)
{
    if (p_set) {
        m_flags |= (unsigned short)(1 << p_bit);
    } else {
        m_flags &= (unsigned short)~(1 << p_bit);
    }
}
#pragma auto_inline(on)

// SYNTHETIC: KNIGHTRIDER 0x004f2a20
// CUnkPropertyC::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006145c4
class CUnkPropertyC : public NiProperty {
public:
    CUnkPropertyC()
    {
        m_unk0x18 = 0;
        m_unk0x1c = 4;
        m_unk0x20 = 0;
        m_unk0x24 = -1;
        m_unk0x28 = 0;
        m_unk0x2c = 0;
        m_unk0x30 = 3;
        m_unk0x34 = 0;
    }
    virtual ~CUnkPropertyC() {}

    char m_unk0x18; // 0x18
    int m_unk0x1c;  // 0x1c
    int m_unk0x20;  // 0x20
    int m_unk0x24;  // 0x24
    int m_unk0x28;  // 0x28
    int m_unk0x2c;  // 0x2c
    int m_unk0x30;  // 0x30
    int m_unk0x34;  // 0x34
};

// A counted pointer to an engine object.
template <class T>
class CUnkNiPointer {
public:
    void operator=(T* p_object)
    {
        if (p_object) {
            p_object->m_refs++;
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    T* operator->() const { return m_object; }
    operator T*() const { return m_object; }

    T* m_object; // 0x00
};

class CUnkPropertyOwnerB {
public:
    CUnkPropertyB* Unk0x004e48d0();

    char m_unk0x00[0x58];
    CUnkNiPointer<CUnkPropertyB> m_unk0x58; // 0x58
};

// FUNCTION: KNIGHTRIDER 0x004e48d0
CUnkPropertyB* CUnkPropertyOwnerB::Unk0x004e48d0()
{
    if (!m_unk0x58) {
        m_unk0x58 = new CUnkPropertyB;
        m_unk0x58->m_unk0x1c = 0;
        m_unk0x58->m_unk0x18 = 1;
    }
    return m_unk0x58;
}

// The name is the game's (from its RTTI); its other functions and members are in particle_picture_properties.cpp.
class CEffectParticleNiCache {
public:
    CUnkPropertyA* Unk0x004f2470();
    CUnkPropertyB* Unk0x004f2510();
    CUnkPropertyC* Unk0x004f2970();

    char m_unk0x00[0x0c];
    CUnkNiPointer<CUnkPropertyA> m_unk0x0c; // 0x0c
    CUnkNiPointer<CUnkPropertyB> m_unk0x10; // 0x10
    char m_unk0x14[0x54 - 0x14];
    CUnkNiPointer<CUnkPropertyC> m_unk0x54; // 0x54
};

// FUNCTION: KNIGHTRIDER 0x004f2510
CUnkPropertyB* CEffectParticleNiCache::Unk0x004f2510()
{
    if (!m_unk0x10) {
        m_unk0x10 = new CUnkPropertyB;
        m_unk0x10->m_unk0x1c = 0;
        m_unk0x10->m_unk0x18 = 1;
    }
    return m_unk0x10;
}

class CUnkPropertyOwnerA {
public:
    CUnkPropertyA* Unk0x004e4830();

    char m_unk0x00[0x54];
    CUnkNiPointer<CUnkPropertyA> m_unk0x54; // 0x54
};

// FUNCTION: KNIGHTRIDER 0x004e4830
CUnkPropertyA* CUnkPropertyOwnerA::Unk0x004e4830()
{
    if (!m_unk0x54) {
        m_unk0x54 = new CUnkPropertyA;
        m_unk0x54->m_flags &= ~2;
        m_unk0x54->m_flags |= 1;
    }
    return m_unk0x54;
}

// FUNCTION: KNIGHTRIDER 0x004f2470
CUnkPropertyA* CEffectParticleNiCache::Unk0x004f2470()
{
    if (!m_unk0x0c) {
        m_unk0x0c = new CUnkPropertyA;
        m_unk0x0c->m_flags &= ~2;
        m_unk0x0c->m_flags |= 1;
    }
    return m_unk0x0c;
}

// FUNCTION: KNIGHTRIDER 0x004f2970
CUnkPropertyC* CEffectParticleNiCache::Unk0x004f2970()
{
    if (!m_unk0x54) {
        m_unk0x54 = new CUnkPropertyC;
        m_unk0x54->m_unk0x18 = 0;
        m_unk0x54->m_unk0x34 = 3;
    }
    return m_unk0x54;
}

// The same members as NiProperty. Here the flags are written after the table.
class CUnkFlagsAtEnd : public CUnkNiBase {
public:
    unsigned short m_flags; // 0x14
};

// VTABLE: KNIGHTRIDER 0x00610ef8
class NiWireframeProperty : public CUnkFlagsAtEnd {
public:
    NiWireframeProperty();
    virtual ~NiWireframeProperty();

    void Toggle() { SetOn(!(m_flags & 1)); }
    void SetOn(bool p_on)
    {
        if (p_on) {
            m_flags |= 1;
        } else {
            m_flags &= ~1;
        }
    }
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0048a270
NiWireframeProperty::NiWireframeProperty()
{
    m_flags = 0;
}
#pragma auto_inline(on)

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp

    NiWireframeProperty* m_object;
};

class CUnk0x0048a1d0 {
public:
    void Unk0x0048a1d0(); // passing_on_values.cpp
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
};

class CUnkWireOwner {
public:
    void Unk0x0048a200();

    char m_unk0x00[0x08];
    CUnkSceneNodeTimer* m_node; // 0x08
    char m_unk0x0c[0x20 - 0x0c];
    CUnk0x00517f80 m_wire; // 0x20
};

// Switches the drawing of lines only, and makes the property for it the first time.
// FUNCTION: KNIGHTRIDER 0x0048a200
void CUnkWireOwner::Unk0x0048a200()
{
    if (!m_wire.m_object) {
        m_wire.Unk0x00517f80(reinterpret_cast<CUnkPlain*>(new NiWireframeProperty));
        reinterpret_cast<CUnkPropertyA*>(m_wire.m_object)->Unk0x004bf8f0(false, 0);
        reinterpret_cast<CUnk0x0048a1d0*>(this)->Unk0x0048a1d0();
    }
    if (m_wire.m_object) {
        m_wire.m_object->Toggle();
        if (m_node) {
            m_node->Unk0x0056b1f0();
        }
    }
}
