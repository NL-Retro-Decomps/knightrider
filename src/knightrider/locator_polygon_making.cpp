// The polygons with which a locator marks a target on the screen. The class names with Ni and
// CAppCameraPropertyStaticTargetView::CLocator are the game's (from its RTTI), LIKELY NiScreenPolygon (see
// screen_polygon_item.cpp). CUnkPropertyA is its NiZBufferProperty (vtable 0x0060e468) and CUnkPropertyB its
// NiVertexColorProperty (vtable 0x0060e4d8). The other names are ours.

#include "davi_memory.h"
#include "davi_rc.h"

struct CUnkTriple3 {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkPicturePlace {
    float m_u; // 0x00
    float m_v; // 0x04
};

struct CUnkVector4;
struct CUnkFour;

// What a polygon starts with; both are zero in the file. That these two hold four corners is STRONGLY SUPPORTED: the
// constructor 0x00591ae0 gets them as its places and its places in the picture, the largest count is four (0x00408540),
// and four fill the room up to the next address that the program uses (0x00659280 and 0x006591b0).
// GLOBAL: KNIGHTRIDER 0x00659250
CUnkTriple3 g_unk0x00659250[4];
// GLOBAL: KNIGHTRIDER 0x00659190
CUnkPicturePlace g_unk0x00659190[4];
extern CUnkFour g_unk0x006591f8[4]; // zeroed_group_row.cpp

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
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object
};

class NiProperty {
public:
    NiProperty(); // engine_and_menu_constructors.cpp
    virtual ~NiProperty();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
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
    void ClearBoth() { m_flags &= ~3; }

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

// As in particle_blend_properties.cpp, which explains the two factors and has the table.
enum BlendFactor {
    BlendFactor_SourceAlpha = 6,
    BlendFactor_InverseSourceAlpha = 7
};

class NiAlphaProperty : public NiProperty {
public:
    NiAlphaProperty()
    {
        SetBit(false, 0);
        SetField(BlendFactor_SourceAlpha, 0xf, 1);
        SetField(BlendFactor_InverseSourceAlpha, 0xf, 5);
        SetBit(false, 9);
        SetField(0, 7, 10);
        m_testReference = 0;
        m_unk0x1c = 1;
    }

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    // For the destructor that the linker may take from this file: see particle_blend_properties.cpp.
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    void SetBlending() { m_flags |= 1; }
    void SetSource(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 1)) | (p_factor << 1); }
    void SetTarget(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 5)) | (p_factor << 5); }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
};

// One map of the texturing property, under the name of ni_texturing_property.h. The RTTI calls it
// NiTexturingProperty::Map (vtable 0x0060e550).
class NiTexturingProperty {
public:
    NiTexturingProperty(); // leaf_getters.cpp
    virtual ~NiTexturingProperty();

    void SetPicture(CUnkPlain* p_picture) { m_picture.Unk0x00517f80(p_picture); }

    struct Picture : public CUnk0x00517f80 {
        CUnkPlain* m_object;
    } m_picture;     // 0x04
    int m_unk0x08;   // 0x08
    int m_unk0x0c;   // 0x0c
    int m_unk0x10;   // 0x10
    short m_unk0x14; // 0x14
    short m_unk0x16; // 0x16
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

class CUnkPlacedRef;

// The properties of a thing, one place for each kind. In the original LIKELY one function puts them there: the three
// here differ only in what the compiler put in place.
class CUnkPlacedTable {
public:
    void Unk0x00409710(CUnkPlacedRef* p_item); // ref_setters.cpp

    void Put(NiProperty* p_item)
    {
        if (p_item) {
            m_items[p_item->Kind()].Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_item));
        }
    }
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

    int m_refs;                    // 0x04
    CUnkPlacedTable* m_properties; // 0x08
    char m_unk0x0c[0x24 - 0x0c];
};

class CAppCameraPropertyStaticTargetView {
public:
    // deleting_destructors.cpp has its members, and calls those at 0x08 to 0x28 sounds. They are polygons: 0x00408540
    // puts the nine results of 0x00409490 there.
    class CLocator : public CDaviRC {
    public:
        NiScreenPolygon* Unk0x00409490(CUnkPlain* p_picture, int p_count);
    };
};

// Makes a polygon with p_count corners, see-through and without the depth buffer, and with a picture when there is one.
// That it belongs to the locator is STRONGLY SUPPORTED: 0x00408540, which sets the table of that class (0x0060e648),
// calls it with its own this.
// FUNCTION: KNIGHTRIDER 0x00409490
NiScreenPolygon* CAppCameraPropertyStaticTargetView::CLocator::Unk0x00409490(CUnkPlain* p_picture, int p_count)
{
    NiScreenPolygon* polygon = new NiScreenPolygon(
        p_count, g_unk0x00659250, g_unk0x00659190, reinterpret_cast<const CUnkVector4*>(g_unk0x006591f8));
    if (p_picture) {
        CUnkPictureProperty* picture = new CUnkPictureProperty;
        picture->m_mode = 2;
        picture->Map()->m_unk0x0c = 1;
        picture->Map()->SetPicture(p_picture);
        polygon->m_properties->Unk0x00409710(reinterpret_cast<CUnkPlacedRef*>(picture));
    }

    CUnkPropertyB* shading = new CUnkPropertyB;
    shading->m_unk0x18 = 1;
    shading->m_unk0x1c = 0;
    polygon->m_properties->Put(shading);

    NiAlphaProperty* alpha = new NiAlphaProperty;
    alpha->SetBlending();
    alpha->SetSource(BlendFactor_SourceAlpha);
    alpha->SetTarget(BlendFactor_InverseSourceAlpha);
    polygon->m_properties->Put(alpha);

    CUnkPropertyA* depth = new CUnkPropertyA;
    depth->ClearBoth();
    polygon->m_properties->PutInPlace(depth);
    return polygon;
}
