#ifndef CORONA_AND_BOLT_NODES_H
#define CORONA_AND_BOLT_NODES_H

// What the coronas and the bolts use of the engine's nodes and properties. All names are ours, except NiProperty.

#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkNiBase {
public:
    CUnkNiBase(); // 0x0058c0f0
    virtual ~CUnkNiBase();

    char m_unk0x04[0x14 - 0x04];
};

class CUnkPropertyA;

// The functions of the flags are in lazy_properties.cpp and tiny_methods.cpp under the names used here.
class CUnkBitField {
public:
    void Unk0x00403db0(unsigned short p_value, unsigned short p_mask, unsigned short p_shift);
};

class NiProperty : public CUnkNiBase {
public:
    NiProperty(); // 0x00403de0
    virtual ~NiProperty();

    inline void SetBit(bool p_set, unsigned char p_bit);
    void SetField(unsigned short p_value, unsigned short p_mask, unsigned short p_shift)
    {
        reinterpret_cast<CUnkBitField*>(this)->Unk0x00403db0(p_value, p_mask, p_shift);
    }

    unsigned short m_flags; // 0x14
};

// NetImmerse's property for the depth buffer; its table is in lazy_properties.cpp.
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

inline void NiProperty::SetBit(bool p_set, unsigned char p_bit)
{
    reinterpret_cast<CUnkPropertyA*>(this)->Unk0x004bf8f0(p_set, p_bit);
}

class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp

    int m_unk0x00;
};

class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();

    void Unk0x00403d90(); // node_iterators.cpp: release

    int m_refCount; // 0x04
};

// A pointer to such an object.
class CUnkOwnPointer {
public:
    CUnkOwnPointer() : m_object(0) {}
    ~CUnkOwnPointer()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    void operator=(CUnkOwnCounted* p_object)
    {
        if (p_object) {
            p_object->m_refCount++;
        }
        if (m_object) {
            m_object->Unk0x00403d90();
        }
        m_object = p_object;
    }

    CUnkOwnCounted* m_object; // 0x00
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
    void Unk0x0056b5b0(); // leaf_methods_three.cpp
};

// A node that others are attached to.
class CUnkSceneParent {
public:
    virtual ~CUnkSceneParent();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Update(float p_time, bool p_unk); // 0x60
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94();
    virtual void Unk0x98();
    virtual void Attach(void* p_child, bool p_unk); // 0x9c
};

#endif
