// The texturing properties of particle systems, one for each texture. CParticleSystemType and NiProperty are the
// program's names (from its RTTI). NiTexturingProperty is the name that ni_texturing_property.h gives to one map of
// such a property; the RTTI calls that NiTexturingProperty::Map (vtable 0x0060e550). The others are ours.

#include "davi_memory.h"
#include "davi_rc_ptr.h"

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

class CUnkNiTexture {
public:
    virtual ~CUnkNiTexture();

    int m_refs; // 0x04
};

class CUnkTexturePointer {
public:
    void operator=(CUnkNiTexture* p_object)
    {
        if (p_object) {
            p_object->m_refs++;
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }

    CUnkNiTexture* m_object; // 0x00
};

class NiTexturingProperty {
public:
    NiTexturingProperty(); // leaf_getters.cpp
    virtual ~NiTexturingProperty();

    CUnkTexturePointer m_texture; // 0x04
    int m_unk0x08;                // 0x08
    int m_unk0x0c;                // 0x0c
    int m_unk0x10;                // 0x10
    short m_unk0x14;              // 0x14
    short m_unk0x16;              // 0x16
};

template <class T>
class CUnkSlotArray {
public:
    virtual ~CUnkSlotArray();
    void SetAt(unsigned int p_index, const T& p_element); // counted_slot_arrays.cpp

    T* m_base;              // 0x04
    unsigned int m_maxSize; // 0x08
    unsigned int m_size;    // 0x0c
    unsigned int m_used;    // 0x10
    unsigned int m_growBy;  // 0x14: added to an index that does not fit (0x0059f4d0, which starts it at 1)
};

class CUnkPictureSlots : public CUnkSlotArray<int> {
public:
    NiTexturingProperty* At(unsigned int p_index) const
    {
        return reinterpret_cast<NiTexturingProperty*>(m_base[p_index]);
    }
    void Put(unsigned int p_index, NiTexturingProperty* const& p_picture)
    {
        SetAt(p_index, reinterpret_cast<const int&>(p_picture));
    }
};

class NiProperty {
public:
    virtual ~NiProperty();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
    unsigned short m_flags; // 0x14
};

// The texturing property itself, LIKELY the program's own NiTexturingProperty.
class CUnkPictureProperty : public NiProperty {
public:
    CUnkPictureProperty(); // 0x0059f4d0, the engine's
    virtual ~CUnkPictureProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    NiTexturingProperty* Map()
    {
        NiTexturingProperty* map = m_maps.At(0);
        if (!map) {
            map = new NiTexturingProperty;
            m_maps.Put(0, map);
        }
        return map;
    }

    int m_mode;              // 0x18
    bool m_unk0x1c;          // 0x1c
    CUnkPictureSlots m_maps; // 0x20
    int m_unk0x38;           // 0x38
};

class CUnkHullPartPtr {
public:
    void operator=(const CUnkHullPartPtr& p_other); // target_settings.cpp
};

typedef CDaviRCPtr<CUnkPictureProperty> CUnkPicturePtr;

struct CUnkTableNode {
    int m_key;                 // 0x00
    CUnkHullPartPtr* m_value;  // 0x04
    CUnkTableNode* m_next;     // 0x08
};

class CUnkChainValue : public CUnkPictureProperty {};

class CUnkChainedTableSet {
public:
    virtual void Unk0x00();
    virtual unsigned int Hash(int p_key);      // vtable+0x04
    virtual bool Same(int p_key, int p_other); // vtable+0x08

    void Unk0x004faed0(int p_key, CDaviRCPtr<CUnkChainValue> p_value); // chained_table_set.cpp

    bool GetAt(int p_key, CUnkPicturePtr& p_value)
    {
        unsigned int slot = Hash(p_key);
        for (CUnkTableNode* node = m_chains[slot]; node; node = node->m_next) {
            if (Same(p_key, node->m_key)) {
                reinterpret_cast<CUnkHullPartPtr&>(p_value) = reinterpret_cast<const CUnkHullPartPtr&>(node->m_value);
                return true;
            }
        }
        return false;
    }

    int m_count;              // 0x04
    unsigned int m_size;      // 0x08
    CUnkTableNode** m_chains; // 0x0c
};

class CParticleSystemType {
public:
    CUnkPictureProperty* Unk0x004e4af0(CUnkNiTexture* p_texture);

    char m_unk0x00[0x6c];
    CUnkChainedTableSet m_properties; // 0x6c
};

// FUNCTION: KNIGHTRIDER 0x004e4af0
CUnkPictureProperty* CParticleSystemType::Unk0x004e4af0(CUnkNiTexture* p_texture)
{
    CUnkPicturePtr property;
    if (m_properties.GetAt(reinterpret_cast<int>(p_texture), property)) {
        return property.Get();
    }
    property = new CUnkPictureProperty;
    property->m_mode = 2;
    property->Map()->m_unk0x0c = 1;
    property->Map()->m_texture = p_texture;
    m_properties.Unk0x004faed0(reinterpret_cast<int>(p_texture),
        reinterpret_cast<const CDaviRCPtr<CUnkChainValue>&>(property));
    return property.Get();
}
