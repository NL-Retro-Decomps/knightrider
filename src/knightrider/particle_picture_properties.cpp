// The properties with which particles are drawn: one per picture, and the whole list that the settings ask for.
// CEffectParticleNiCache, NiProperty and the Davi names are the game's (from its RTTI). NiTexturingProperty is the name
// that ni_texturing_property.h gives to one map of such a property; the RTTI calls that NiTexturingProperty::Map (vtable
// 0x0060e550). The others are ours.

#include "davi_array.h"
#include "davi_memory.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// A section of the settings, of ini_file.cpp.
struct IniSection {
    bool GetBool(const char* p_key, bool p_default) const;
    int GetInt(const char* p_key, int p_default) const;
    DaviString ReadString(const char* p_key, const char* p_default) const;
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

// An object of the engine that counts its holders; its release does not mark the count.
class CUnkHullPart {
public:
    virtual ~CUnkHullPart();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The counted pointer to one. The linker kept one copy of its two helpers, of target_settings.cpp.
class CUnkHullPartPtr {
public:
    CUnkHullPartPtr() : m_object(0) {}
    CUnkHullPartPtr(CUnkHullPart* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    void operator=(const CUnkHullPartPtr& p_other);
    ~CUnkHullPartPtr();

    CUnkHullPart* m_object; // 0x00
};

// The same pointer, with all of it in place.
class CUnkHeldProperty {
public:
    CUnkHeldProperty() : m_object(0) {}
    CUnkHeldProperty(CUnkHullPart* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    CUnkHeldProperty(const CUnkHeldProperty& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    __forceinline ~CUnkHeldProperty()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    __forceinline void operator=(CUnkHullPart* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CUnkHullPart* m_object; // 0x00
};

// One map of a texturing property: NiTexturingProperty::Map in the RTTI.
class NiTexturingProperty {
public:
    NiTexturingProperty(); // leaf_getters.cpp
    virtual ~NiTexturingProperty();

    void SetPicture(CUnkHullPart* p_picture)
    {
        CUnkHullPart*& place = m_picture;
        if (p_picture) {
            p_picture->AddRef();
        }
        if (place) {
            reinterpret_cast<CUnkOwnCounted*>(place)->Unk0x00403d90();
        }
        place = p_picture;
    }

    CUnkHullPart* m_picture; // 0x04
    int m_unk0x08;           // 0x08
    int m_unk0x0c;           // 0x0c
    int m_unk0x10;           // 0x10
    short m_unk0x14;         // 0x14
    short m_unk0x16;         // 0x16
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
    unsigned int m_growBy;  // 0x14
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

// As in screen_polygon_item.cpp. LIKELY the program's own NiTexturingProperty: it makes the maps.
class CUnkPictureProperty : public CUnkHullPart {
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

    char m_unk0x08[0x18 - 0x08];
    int m_mode;              // 0x18
    bool m_unk0x1c;          // 0x1c
    CUnkPictureSlots m_maps; // 0x20
    int m_unk0x38;           // 0x38
};

struct CUnkTableNode {
    int m_key;               // 0x00
    CUnkHullPartPtr m_value; // 0x04
    CUnkTableNode* m_next;   // 0x08
};

class CUnkChainValue;

template <>
class CDaviRCPtr<CUnkChainValue> {
public:
    CDaviRCPtr(CUnkHullPart* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    CDaviRCPtr(const CDaviRCPtr<CUnkChainValue>& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CDaviRCPtr();

    CUnkHullPart* m_object;
};

// The properties by the address of their picture.
class CUnkChainedTableSet {
public:
    virtual void Unk0x00();
    virtual unsigned int Hash(int p_key); // 0x04
    virtual bool Same(int p_key, int p_other); // 0x08

    void Unk0x004faed0(int p_key, CDaviRCPtr<CUnkChainValue> p_value); // chained_table_set.cpp

    bool Find(int p_key, CUnkHullPartPtr& p_value)
    {
        unsigned int slot = Hash(p_key);
        for (CUnkTableNode* node = m_chains[slot]; node; node = node->m_next) {
            if (Same(p_key, node->m_key)) {
                p_value = node->m_value;
                return true;
            }
        }
        return false;
    }

    int m_count;              // 0x04
    unsigned int m_size;      // 0x08
    CUnkTableNode** m_chains; // 0x0c
};

class CUnkPropertyA;
class CUnkPropertyB;
class CUnkPropertyC;
class NiAlphaProperty;

// The linker kept one copy of equal functions: the growth of the ini sections, the reserving of
// leaf_methods_three.cpp, the copy of game_state_tree.cpp and the adding of davi_array_adds.cpp.
class CDaviGameState;
class CUnkFreedItem;
class CUnkAddItemC;

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    void* m_object;
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const;
};

template <>
class DaviArray<CDaviRCPtr<CUnkFreedItem> > {
public:
    void Reserve(int p_capacity);
};

template <>
class DaviArray<CDaviRCPtr<CUnkAddItemC> > {
public:
    void Add(const CDaviRCPtr<CUnkAddItemC>& p_item);
};

// A pointer to a property whose release is a call.
class CUnkPassedProperty {
public:
    CUnkPassedProperty(void* p_object) : m_object(static_cast<CUnkHullPart*>(p_object))
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkPassedProperty()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }

    CUnkHullPart* m_object; // 0x00
};

// The properties of a particle system. The game has one way to add one, LIKELY that of DaviArray; the three here
// differ only in what the compiler put in place.
struct CUnkParticleProperties {
    __forceinline void MakeRoom()
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkFreedItem> >*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
    }
    __forceinline void AddInPlace(const CUnkHeldProperty& p_item)
    {
        MakeRoom();
        new (m_items + m_count) CUnkHeldProperty(p_item);
        m_count++;
    }
    __forceinline void Add(const CUnkPassedProperty& p_item)
    {
        MakeRoom();
        new (m_items + m_count)
            CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        m_count++;
    }
    void AddByCall(const CUnkHullPartPtr& p_item)
    {
        reinterpret_cast<DaviArray<CDaviRCPtr<CUnkAddItemC> >*>(this)->Add(
            reinterpret_cast<const CDaviRCPtr<CUnkAddItemC>&>(p_item));
    }

    CUnkHullPart** m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
};

class CEffectParticleNiCache {
public:
    CUnkHullPart* Unk0x004f21a0(const DaviString& p_name); // lighting_settings.cpp
    CUnkHullPart* Unk0x004f2290(CUnkHullPart* p_picture);
    CUnkPropertyA* Unk0x004f2470(); // lazy_properties.cpp
    CUnkPropertyB* Unk0x004f2510(); // lazy_properties.cpp
    NiAlphaProperty* Unk0x004f25b0(int p_blend, int p_unk0x1c); // particle_blend_properties.cpp
    CUnkPropertyC* Unk0x004f2970(); // lazy_properties.cpp
    void Unk0x004f2720(IniSection* p_section, CUnkParticleProperties* p_properties);

    char m_unk0x00[0x58];
    CUnkChainedTableSet m_table; // 0x58
};

// FUNCTION: KNIGHTRIDER 0x004f2290
CUnkHullPart* CEffectParticleNiCache::Unk0x004f2290(CUnkHullPart* p_picture)
{
    CUnkHeldProperty property;
    if (m_table.Find(reinterpret_cast<int>(p_picture), reinterpret_cast<CUnkHullPartPtr&>(property))) {
        return property.m_object;
    }
    property = new CUnkPictureProperty;
    static_cast<CUnkPictureProperty*>(property.m_object)->m_mode = 2;
    static_cast<CUnkPictureProperty*>(property.m_object)->Map()->m_unk0x0c = 1;
    static_cast<CUnkPictureProperty*>(property.m_object)->Map()->SetPicture(p_picture);
    m_table.Unk0x004faed0(reinterpret_cast<int>(p_picture), property.m_object);
    return property.m_object;
}

// FUNCTION: KNIGHTRIDER 0x004f2720
void CEffectParticleNiCache::Unk0x004f2720(IniSection* p_section, CUnkParticleProperties* p_properties)
{
    {
        DaviString texture = p_section->ReadString("Texture", "");
        if (texture.Length() != 0) {
            p_properties->AddInPlace(CUnkHeldProperty(Unk0x004f21a0(texture)));
        }
    }
    int blend = p_section->GetInt("BlendMode", 0);
    if (blend < 0 || blend >= 4) {
        blend = 0;
    }
    int priority = p_section->GetInt("SorterPriority", 2);
    if (priority < 0 || priority >= 4) {
        priority = 2;
    }
    p_properties->Add(CUnkPassedProperty(Unk0x004f25b0(blend, priority)));
    if (p_section->GetBool("DoubleSided", false)) {
        p_properties->Add(CUnkPassedProperty(Unk0x004f2970()));
    }
    p_properties->Add(CUnkPassedProperty(Unk0x004f2470()));
    p_properties->AddByCall(CUnkHullPartPtr(
        reinterpret_cast<CUnkHullPart*>(Unk0x004f2510())));
}
