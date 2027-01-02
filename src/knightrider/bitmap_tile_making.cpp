// Making one tile of a picture for the screen: its pixels, the texture made from them, and a square with four
// properties. NiProperty, NiAlphaProperty and NiScreenPolygon are the game's names (from its RTTI), CUnkPropertyB is its
// NiVertexColorProperty. The others are ours.

#include "bolt_effect.h"
#include "mini_map.h"
struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

extern CUnkTriple3 g_unk0x0065ce60; // small_vectors.cpp: the zero vector
// The same three numbers; the files that hold these two have their own name for them.
struct CUnkPoint3;
struct CUnkTrailPoint;
extern CUnkPoint3 g_unk0x0065c930;     // scene_environment_effect.cpp: along x
extern CUnkTrailPoint g_unk0x0065cb00; // sibling_shapes.cpp: along y

struct CUnkVector4 {
    CUnkVector4() {}
    CUnkVector4(float p_x, float p_y, float p_z, float p_w) : m_x(p_x), m_y(p_y), m_z(p_z), m_w(p_w) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
    float m_w; // 0x0c
};

struct CUnkPicturePlace {
    CUnkPicturePlace() {}
    CUnkPicturePlace(float p_u, float p_v) : m_u(p_u), m_v(p_v) {}

    float m_u; // 0x00
    float m_v; // 0x04
};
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

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    // For the destructor that the linker may take from this file: see particle_blend_properties.cpp.
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    void SetSource(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 1)) | (p_factor << 1); }
    void SetTarget(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 5)) | (p_factor << 5); }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
};
class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object
};

// One map of the texturing property, as in camera_target_locator_polygon.cpp.
class NiTexturingProperty {
public:
    NiTexturingProperty(); // leaf_getters.cpp
    virtual ~NiTexturingProperty();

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

    void AddRef() { reinterpret_cast<CUnkOwnCounted*>(this)->m_refCount++; }
    void Release()
    {
        if (--reinterpret_cast<CUnkOwnCounted*>(this)->m_refCount == 0) {
            delete this;
        }
    }

    int m_mode;              // 0x18
    bool m_unk0x1c;          // 0x1c
    CUnkPictureSlots m_maps; // 0x20
    int m_unk0x38;           // 0x38
};

// A counted pointer whose release is a call.
template <class T>
class CUnkMemberPtr {
public:
    CUnkMemberPtr() : m_object(0) {}
    CUnkMemberPtr(T* p_object) : m_object(p_object)
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->m_refCount++;
        }
    }

    void operator=(T* p_object)
    {
        if (p_object) {
            reinterpret_cast<CUnkOwnCounted*>(p_object)->m_refCount++;
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }
    T* Get() const { return m_object; }
    T* operator->() const { return m_object; }

    T* m_object; // 0x00
};

// LIKELY how a thing reflects light and how see-through it is: see node_fading.cpp and effect_fade_steps.cpp.
class CUnkFadeProperty {
public:
    CUnkFadeProperty(); // 0x0057fc70, the engine's
    virtual ~CUnkFadeProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void SetValue(float p_value)
    {
        m_value = p_value;
        m_changes++;
    }

    int m_refs; // 0x04
    char m_unk0x08[0x50 - 0x08];
    float m_value; // 0x50
    int m_changes; // 0x54
    int m_unk0x58;
};

struct CUnkPixelFormat;
extern CUnkPixelFormat g_unk0x0065cd08; // bit_picture.cpp

class CUnkPixelData {
public:
    CUnkPixelData(unsigned int p_width, unsigned int p_height, const CUnkPixelFormat& p_format,
                  unsigned int p_levels); // 0x0058da50

    char m_unk0x00[0x48];
};

// What kind of picture is asked for. The meaning of the numbers is not known.
struct CUnkPictureWish {
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
};

class CUnkPicture;
CUnkPicture* Unk0x00596f80(CUnkPixelData* p_pixels, const CUnkPictureWish* p_wish); // shadow_map_construction.cpp

// Anything of the engine that says what kind of property it is.
class CUnkKindred {
public:
    virtual void V00();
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
};

class CUnkPlacedRef;

// The properties of a polygon, one place for each kind.
class CUnkPlacedTable {
public:
    void Unk0x00409710(CUnkPlacedRef* p_item); // ref_setters.cpp

    // The same, put in place.
    void Put(void* p_item)
    {
        if (p_item) {
            reinterpret_cast<CUnk0x00517f80*>(&m_items[static_cast<CUnkKindred*>(p_item)->Kind()])
                ->Unk0x00517f80(static_cast<CUnkPlain*>(p_item));
        }
    }
    // And once more, with the pointer in place too.
    void Keep(CUnkKindred* p_item)
    {
        if (p_item) {
            m_items[p_item->Kind()] = p_item;
        }
    }

    int m_unk0x00;
    int m_unk0x04;
    CUnkMemberPtr<CUnkKindred> m_items[1]; // 0x08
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

// As in bitmap_tiling.cpp.
class CUnkBitmapTile {
public:
    CUnkBitmapTile(unsigned int p_x, unsigned int p_y, unsigned int p_width, unsigned int p_height);

    CUnkMemberPtr<CUnkPicture> m_picture;     // 0x00
    CUnkMemberPtr<CUnkPixelData> m_surface;   // 0x04
    CUnkMemberPtr<NiScreenPolygon> m_polygon; // 0x08
    CUnkMemberPtr<CUnkFadeProperty> m_fade;   // 0x0c
    unsigned int m_x;                         // 0x10
    unsigned int m_y;                         // 0x14
};

// FUNCTION: KNIGHTRIDER 0x0048a6a0
CUnkBitmapTile::CUnkBitmapTile(unsigned int p_x, unsigned int p_y, unsigned int p_width, unsigned int p_height)
{
    m_surface = new CUnkPixelData(p_width, p_height, g_unk0x0065cd08, 1);
    CUnkPictureWish wish;
    wish.m_unk0x08 = 3;
    wish.m_unk0x00 = 2;
    wish.m_unk0x04 = 0;
    m_picture = Unk0x00596f80(m_surface.Get(), &wish);

    CDaviRCPtr<CUnkPictureProperty> picture(new CUnkPictureProperty);
    picture->Map()->m_picture.Unk0x00517f80(reinterpret_cast<CUnkPlain*>(m_picture.Get()));
    NiAlphaProperty* blending = new NiAlphaProperty;
    blending->SetBit(true, 0);
    CUnkPropertyB* colouring = new CUnkPropertyB;
    colouring->m_unk0x1c = 0;
    colouring->m_unk0x18 = 1;
    picture->m_mode = 2;

    CUnkTriple3 places[4] = {g_unk0x0065ce60, reinterpret_cast<CUnkTriple3&>(g_unk0x0065c930),
        CUnkTriple3(1.0f, 1.0f, 0.0f), reinterpret_cast<CUnkTriple3&>(g_unk0x0065cb00)};
    CUnkPicturePlace pictures[4] = {CUnkPicturePlace(0.0f, 1.0f), CUnkPicturePlace(1.0f, 1.0f),
        CUnkPicturePlace(1.0f, 0.0f), CUnkPicturePlace(0.0f, 0.0f)};
    CUnkVector4 colors[4] = {CUnkVector4(1.0f, 1.0f, 1.0f, 1.0f), CUnkVector4(1.0f, 1.0f, 1.0f, 1.0f),
        CUnkVector4(1.0f, 1.0f, 1.0f, 1.0f), CUnkVector4(1.0f, 1.0f, 1.0f, 1.0f)};
    m_fade = new CUnkFadeProperty;
    m_fade->SetValue(1.0f);
    m_polygon = new NiScreenPolygon(4, places, pictures, colors);
    m_polygon->m_properties->Unk0x00409710(reinterpret_cast<CUnkPlacedRef*>(picture.Get()));
    m_polygon->m_properties->Put(blending);
    m_polygon->m_properties->Put(colouring);
    m_polygon->m_properties->Keep(reinterpret_cast<CUnkKindred*>(m_fade.Get()));
    m_x = p_x;
    m_y = p_y;
}
