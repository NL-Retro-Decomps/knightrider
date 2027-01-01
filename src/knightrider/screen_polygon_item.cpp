// A polygon of four corners with its own camera and its own properties for the drawing. LIKELY it is a
// NiScreenPolygon: the function that makes one of those from a file, 0x00591e10, is next to the constructor 0x00591ae0.
// The Ni names are the program's (from its RTTI); CUnkPropertyA is its NiZBufferProperty (vtable 0x0060e468) and
// CUnkPropertyB its NiVertexColorProperty (vtable 0x0060e4d8). All other names are ours.

#include "davi_memory.h"
#include "zeroed.h"

struct CUnkTriple3 {
    CUnkTriple3() {}

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkVector4 {
    CUnkVector4() {}

    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

extern CUnkVector4 g_unk0x0065ce00; // small_constructors.cpp

struct CUnkPicturePlace {
    CUnkPicturePlace() {}
    CUnkPicturePlace(float p_u, float p_v) : m_u(p_u), m_v(p_v) {}

    float m_u;
    float m_v;
};

// Three numbers of a colour, with the constructor that the original calls (tiny_methods.cpp).
struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0

    float m_a; // 0x00
    float m_b; // 0x04
    float m_c; // 0x08
};

class CUnkBitField {
public:
    void Unk0x00403db0(unsigned short p_value, unsigned short p_mask, unsigned short p_shift); // tiny_methods.cpp
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp
};

class NiProperty {
public:
    NiProperty(); // engine_and_menu_constructors.cpp
    virtual ~NiProperty();
    virtual void V04(); virtual void V08(); virtual void V0c(); virtual void V10();
    virtual void V14(); virtual void V18(); virtual void V1c(); virtual void V20();
    virtual void V24(); virtual void V28();
    virtual int Kind(); // vtable+0x2c

    void SetBit(bool p_set, unsigned char p_bit);
    void SetField(unsigned short p_value, unsigned short p_mask, unsigned short p_shift)
    {
        reinterpret_cast<CUnkBitField*>(this)->Unk0x00403db0(p_value, p_mask, p_shift);
    }

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
    unsigned short m_flags; // 0x14
};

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

    void Unk0x004bf8f0(bool p_set, unsigned char p_bit); // lazy_properties.cpp

    int m_unk0x18; // 0x18
};

inline void NiProperty::SetBit(bool p_set, unsigned char p_bit)
{
    reinterpret_cast<CUnkPropertyA*>(this)->Unk0x004bf8f0(p_set, p_bit);
}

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

class NiAlphaProperty : public NiProperty {
public:
    NiAlphaProperty()
    {
        SetBit(false, 0);
        SetField(6, 0xf, 1);
        SetField(7, 0xf, 5);
        SetBit(false, 9);
        SetField(0, 7, 10);
        m_testReference = 0;
        m_unk0x1c = 1;
    }
    virtual ~NiAlphaProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void SetSource(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 1)) | (p_factor << 1); }
    void SetTarget(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 5)) | (p_factor << 5); }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
};

class NiFogProperty : public NiProperty {
public:
    NiFogProperty() : m_colour(0.0f, 0.0f, 0.0f)
    {
        SetBit(false, 1);
        m_depth = 1.0f;
        SetField(0, 3, 3);
        m_colour = CUnkThree(0.0f, 0.0f, 0.0f);
    }
    virtual ~NiFogProperty();

    float m_depth;      // 0x18
    CUnkThree m_colour; // 0x1c
};

class CUnkNiTexture {
public:
    virtual ~CUnkNiTexture();

    int m_refs; // 0x04
};

class CUnkTexturePointer {
public:
    CUnkTexturePointer(CUnkNiTexture* p_object); // 0x0047c9d0, the engine's

    void operator=(CUnkNiTexture* p_object)
    {
        reinterpret_cast<CUnk0x00517f80*>(this)->Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_object));
    }

    CUnkNiTexture* m_object; // 0x00
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0047c9d0
// CUnkTexturePointer::CUnkTexturePointer

CUnkTexturePointer::CUnkTexturePointer(CUnkNiTexture* p_object) : m_object(p_object)
{
    if (m_object) {
        m_object->m_refs++;
    }
}
#pragma auto_inline(on)

// One map of the texturing property, under the name of ni_texturing_property.h. The RTTI calls it
// NiTexturingProperty::Map (vtable 0x0060e550).
class NiTexturingProperty {
public:
    NiTexturingProperty() : m_texture(0)
    {
        m_texture = 0;
        m_unk0x08 = 3;
        m_unk0x0c = 0;
        m_unk0x10 = 0;
        m_unk0x14 = 0;
        m_unk0x16 = -75;
    }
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

// The engine's own: the empty body is only here so that the calls to it pair.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0059f4d0
// CUnkPictureProperty::CUnkPictureProperty

CUnkPictureProperty::CUnkPictureProperty()
{
}
#pragma auto_inline(on)

class CUnkPlacedRef;

// The properties of a thing, one place for each kind.
class CUnkPlacedTable {
public:
    void Unk0x00409710(CUnkPlacedRef* p_item); // ref_setters.cpp

    // The same, with the assignment called.
    void Put(NiProperty* p_item)
    {
        if (p_item) {
            m_items[p_item->Kind()].Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_item));
        }
    }
    // The same, with all of it in place.
    void PutInPlace(NiProperty* p_item)
    {
        if (p_item) {
            NiProperty*& place = reinterpret_cast<NiProperty*&>(m_items[p_item->Kind()]);
            if (p_item) {
                p_item->m_refs++;
            }
            if (place) {
                reinterpret_cast<CUnkOwnCounted*>(place)->Unk0x00403d90();
            }
            place = p_item;
        }
    }

    int m_unk0x00;
    int m_unk0x04;
    struct Place : public CUnk0x00517f80 {
        NiProperty* m_object;
    } m_items[1]; // 0x08
};

class NiScreenPolygon {
public:
    NiScreenPolygon(unsigned short p_count, const CUnkTriple3* p_places, const CUnkPicturePlace* p_pictures,
        const CUnkVector4* p_colors); // 0x00591ae0, the engine's
    virtual ~NiScreenPolygon();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs;                    // 0x04
    CUnkPlacedTable* m_properties; // 0x08
    char m_unk0x0c[0x1c - 0x0c];
    unsigned short m_flags; // 0x1c
    char m_unk0x20[0x24 - 0x20];
};

// A counted pointer to it.
struct CUnkPolygonPointer {
    CUnkPolygonPointer() : m_object(0) {}

    void operator=(NiScreenPolygon* p_object)
    {
        if (p_object) {
            p_object->m_refs++;
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }
    NiScreenPolygon* operator->() const { return m_object; }

    NiScreenPolygon* m_object; // 0x00
};

// The same, for a place on the stack.
struct CUnkThingRef {
    __forceinline CUnkThingRef(NiScreenPolygon* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    __forceinline ~CUnkThingRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    NiScreenPolygon* m_object; // 0x00
};

class CUnkHullPartPtr;

// part_array_growing.cpp says what is known about it. Its table is a plain member here: a virtual destructor would give
// the camera and the item below one too.
class CUnkPartArray {
public:
    int Unk0x0043b3f0(const CUnkHullPartPtr& p_part); // part_array_growing.cpp

    void* m_vtable;           // 0x00
    CUnkHullPartPtr* m_parts; // 0x04
    unsigned int m_capacity;  // 0x08
    unsigned int m_size;      // 0x0c
    unsigned int m_used;      // 0x10
    unsigned int m_growBy;    // 0x14
};

class CUnkViewCamera {
public:
    CUnkViewCamera(); // 0x0056f120, the engine's

    char m_unk0x00[0x180];
    CUnkPartArray m_things; // 0x180
    char m_unk0x198[0x250 - 0x198];
};

class CUnkPageItem {
public:
    CUnkPageItem() throw();

    CUnkPreset<int> m_unk0x00;
    CUnkPreset<int> m_unk0x04;
    CUnkPreset<int> m_unk0x08;
    float m_unk0x0c;
    float m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    CUnkViewCamera m_camera;        // 0x20
    CUnkPolygonPointer m_polygon;   // 0x270
    bool m_unk0x274;                // 0x274
    CUnkPictureProperty* m_picture; // 0x278
};

// The three first members have a constructor of their own: LIKELY they are pointers. That the colours are copies of a
// copy was found by trying. The picture reaches from 1/64 to 63/64 in both directions.
// FUNCTION: KNIGHTRIDER 0x005ff590
CUnkPageItem::CUnkPageItem() throw()
    : m_unk0x00(0), m_unk0x04(0), m_unk0x08(0), m_unk0x0c(0.01f), m_unk0x10(1.0f), m_unk0x14(0), m_unk0x18(0),
      m_unk0x1c(0), m_unk0x274(false)
{
    CUnkTriple3 places[4];
    CUnkVector4 colors[4] = {CUnkVector4(g_unk0x0065ce00), CUnkVector4(g_unk0x0065ce00),
        CUnkVector4(g_unk0x0065ce00), CUnkVector4(g_unk0x0065ce00)};
    CUnkPicturePlace pictures[4] = {CUnkPicturePlace(0.015625f, 0.015625f), CUnkPicturePlace(0.015625f, 0.984375f),
        CUnkPicturePlace(0.984375f, 0.984375f), CUnkPicturePlace(0.984375f, 0.015625f)};
    m_polygon = new NiScreenPolygon(4, places, pictures, colors);

    CUnkPropertyA* depth = new CUnkPropertyA;
    depth->SetBit(true, 0);
    depth->SetBit(false, 1);
    m_polygon->m_properties->Unk0x00409710(reinterpret_cast<CUnkPlacedRef*>(depth));

    NiAlphaProperty* alpha = new NiAlphaProperty;
    alpha->SetBit(true, 9);
    alpha->m_testReference = 0;
    alpha->SetField(4, 7, 10);
    alpha->SetBit(true, 0);
    alpha->SetSource(6);
    alpha->SetTarget(0);
    m_polygon->m_properties->Put(alpha);

    NiFogProperty* fog = new NiFogProperty;
    fog->SetBit(false, 1);
    m_polygon->m_properties->Put(fog);

    CUnkPropertyB* shading = new CUnkPropertyB;
    shading->m_unk0x1c = 0;
    shading->m_unk0x18 = 1;
    m_polygon->m_properties->Put(shading);

    m_picture = new CUnkPictureProperty;
    m_picture->m_mode = 2;
    m_picture->Map()->m_unk0x0c = 1;
    m_polygon->m_properties->PutInPlace(m_picture);

    NiScreenPolygon* polygon = m_polygon.m_object;
    m_camera.m_things.Unk0x0043b3f0(reinterpret_cast<const CUnkHullPartPtr&>(CUnkThingRef(polygon)));
    polygon->m_flags |= 1;
}
