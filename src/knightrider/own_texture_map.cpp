// Gives an object in the scene a property with pictures of its own, and a fifth map that is set like its first. All names
// are ours, except NiTexturingProperty (ni_texturing_property.h).

#include "davi_rc_ptr.h"

class CUnkRtti {
public:
    const char* m_name;
    CUnkRtti* m_base; // 0x04
};

extern CUnkRtti g_unk0x0065c948; // leaf_methods_three.cpp: the kind of a property with pictures

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object

    CUnk0x00517f80() : m_object(0) {}

    CUnkPlain* m_object;
};

// One map of a property with pictures.
class NiTexturingProperty {
public:
    NiTexturingProperty(int p_unk0x10, int p_unk0x08, int p_unk0x0c)
    {
        m_texture.Unk0x00517f80(0);
        m_unk0x08 = p_unk0x08;
        m_unk0x0c = p_unk0x0c;
        m_unk0x10 = p_unk0x10;
        m_unk0x14 = 0;
        m_unk0x16 = -75;
    }
    virtual ~NiTexturingProperty();

    CUnk0x00517f80 m_texture; // 0x04
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    short m_unk0x14;
    short m_unk0x16;
};

template <class T>
class CUnkSlotArray {
public:
    virtual ~CUnkSlotArray();
    void SetAt(unsigned int p_index, const T& p_element); // counted_slot_arrays.cpp
    T GetAt(unsigned int p_index) const { return m_base[p_index]; }

    T* m_base; // 0x04
    unsigned int m_maxSize;
    unsigned int m_size;
    unsigned int m_used;
    unsigned int m_growBy;
};

// Counted like a CDaviRC, but its count is not marked before it goes.
class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();
    virtual const CUnkRtti* GetKind() const;

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    unsigned int m_refs; // 0x04
};

class CUnkPictureProperty : public CUnkPlainCounted {
public:
    void Unk0x0059f970(NiTexturingProperty* p_map); // the engine's

    NiTexturingProperty* Map(int p_index) const { return reinterpret_cast<NiTexturingProperty*>(m_maps.GetAt(p_index)); }
    void SetFifth(NiTexturingProperty* p_map)
    {
        NiTexturingProperty* old = Map(4);
        if (p_map != old) {
            delete old;
            m_maps.SetAt(4, reinterpret_cast<const int&>(p_map));
        }
        Unk0x0059f970(p_map);
    }

    int m_unk0x08[6];
    CUnkSlotArray<int> m_maps; // 0x20
};

// This empty body is not the engine's: it only gives the call a name.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0059f970
// CUnkPictureProperty::Unk0x0059f970

void CUnkPictureProperty::Unk0x0059f970(NiTexturingProperty* p_map)
{
}
#pragma auto_inline(on)

static inline bool IsKindIn(const CUnkPlainCounted* p_object, const void* p_kind)
{
    for (const CUnkRtti* kind = p_object->GetKind(); kind; kind = kind->m_base) {
        if (kind == p_kind) {
            return true;
        }
    }
    return false;
}

static inline CUnkPlainCounted* CastKind(const void* p_kind, CUnkPlainCounted* p_object)
{
    return p_object ? (IsKindIn(p_object, p_kind) ? p_object : 0) : 0;
}

class CUnkKindObject;
struct CUnkKindLink;
CUnkKindObject* Unk0x004c50d0(CUnkKindLink* p_link); // leaf_methods_three.cpp: the first property with pictures

class CUnkFreedItem;
template <>
class CDaviRCPtr<CUnkFreedItem> {
public:
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkPlainCounted* m_object;
};

class CUnkLoadSource;
CDaviRCPtr<CUnkFreedItem> Unk0x0048e860(CUnkLoadSource* p_source); // leaf_methods_three.cpp: a copy of an object

class CUnkCarriedSet {
public:
    void Unk0x0048fc80(CDaviRCPtr<CUnkPlainCounted> p_value); // carried_removal.cpp: takes it out
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp: puts it in
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp

    void Remove(CUnkPlainCounted* p_property) { m_properties.Unk0x0048fc80(p_property); }
    void Add(CUnkPlainCounted* p_property) { m_properties.Unk0x0043b270(p_property); }

    char m_unk0x00[0xbc];
    CUnkCarriedSet m_properties; // 0xbc
};

class CUnkRefreshed {
public:
    void Unk0x00502e50();

    char m_unk0x00[0x0c];
    CUnkSceneNodeTimer* m_object; // 0x0c
    int m_unk0x10;
    CDaviRCPtr<CUnkPlainCounted> m_property; // 0x14
    NiTexturingProperty* m_map;              // 0x18
};

// A property that other objects use too is copied first.
// FUNCTION: KNIGHTRIDER 0x00502e50
void CUnkRefreshed::Unk0x00502e50()
{
    CUnkPlainCounted* property =
        reinterpret_cast<CUnkPlainCounted*>(Unk0x004c50d0(reinterpret_cast<CUnkKindLink*>(&m_object->m_properties)));
    if (property->m_refs > 1) {
        CDaviRCPtr<CUnkFreedItem> copy = Unk0x0048e860(reinterpret_cast<CUnkLoadSource*>(property));
        m_object->Remove(property);
        property = CastKind(&g_unk0x0065c948, copy.m_object);
        m_object->Add(property);
    }
    m_property = property;
    NiTexturingProperty* first = static_cast<CUnkPictureProperty*>(property)->Map(0);
    m_map = new NiTexturingProperty(first->m_unk0x10, first->m_unk0x08, first->m_unk0x0c);
    static_cast<CUnkPictureProperty*>(m_property.Get())->SetFifth(m_map);
    m_object->Unk0x0056b1f0();
}
