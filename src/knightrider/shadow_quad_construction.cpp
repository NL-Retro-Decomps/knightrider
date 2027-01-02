// Making a shadow that is a flat picture: a shape of loose triangles that gets its points later, with its properties.
// CDaviNiDynamicProjectedShadowQuad, NiProperty and NiAlphaProperty are the game's names (from its RTTI), CUnkPropertyA
// is its NiZBufferProperty and CUnkPropertyB its NiVertexColorProperty. The others are ours.

#include "bolt_effect.h"
#include "mini_map.h"

class CDaviObjectWithRefProp;

// Also a function of its own (0x00403de0), which the original calls here.
struct CUnkHullPoint {
    CUnkHullPoint() {}
    CUnkHullPoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// A colour, with the constructor that the original calls (bolt_skin_stepping.cpp).
struct CUnkSkinColour {
    CUnkSkinColour(float p_r = 0.0f, float p_g = 0.0f, float p_b = 0.0f, float p_a = 0.0f); // 0x005f6fd0

    float m_r; // 0x00
    float m_g; // 0x04
    float m_b; // 0x08
    float m_a; // 0x0c
};

struct CUnkPicturePlace {
    CUnkPicturePlace() {}
    CUnkPicturePlace(float p_u, float p_v) : m_u(p_u), m_v(p_v) {}

    float m_u; // 0x00
    float m_v; // 0x04
};

struct CUnkPoolEntry16 {
    CUnkPoolEntry16(); // 0x0058eec0, small_vectors.cpp

    CUnkHullPoint m_vector; // 0x00
    int m_unk0x0c;        // 0x0c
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
    T* operator->() const { return m_object; }

    T* m_object; // 0x00
};

// The shape of shadow_hulls.cpp, made of triangles.
class CUnkHullShape {
public:
    CUnkHullShape(unsigned short p_count, CUnkHullPoint* p_points, CUnkHullPoint* p_normals, void* p_colours,
                  void* p_texture, unsigned short p_triangles, unsigned short* p_corners); // 0x005ac830
    virtual ~CUnkHullShape();

    // As in bolt_effect.h: the cast has the counted pointer made by a call.
    void AddProperty(NiProperty* p_property)
    {
        (m_properties.*reinterpret_cast<CUnkAddProperty>(&CUnkCarriedSet::Unk0x0043b270))(
            reinterpret_cast<NiNode*>(p_property));
    }
    void Carry(CUnkPlainCounted* p_property) { m_properties.Unk0x0043b270(p_property); }

    char m_unk0x04[0xbc - 0x04];
    CUnkCarriedSet m_properties; // 0xbc
    char m_unk0xc0[0x100 - 0xc0];
};

class CUnkNamedParticles {
public:
    void Unk0x0058c460(const char* p_name); // the engine's: sets the name of a node
};

class CUnkProjectedShadowBase {
public:
    CUnkProjectedShadowBase(CDaviObjectWithRefProp* p_object); // 0x00602040
    virtual ~CUnkProjectedShadowBase();

    char m_unk0x04[0x4c - 0x04];
};

class CDaviNiDynamicProjectedShadowQuad : public CUnkProjectedShadowBase {
public:
    CDaviNiDynamicProjectedShadowQuad(void* p_bitmap, void* p_object);
    virtual ~CDaviNiDynamicProjectedShadowQuad();

    float m_width;                        // 0x4c: of what throws the shadow
    float m_height;                       // 0x50
    float m_unk0x54;                      // 0x54
    float m_unk0x58;                      // 0x58
    float m_unk0x5c;                      // 0x5c
    CUnkHullPoint m_unk0x60;                // 0x60
    CUnkHullPoint m_unk0x6c;                // 0x6c
    CUnkHullPoint m_unk0x78;                // 0x78
    short m_unk0x84;                      // 0x84
    int m_unk0x88;                        // 0x88
    int m_unk0x8c;                        // 0x8c
    CUnkMemberPtr<CUnkHullShape> m_shape; // 0x90
    CUnkMemberPtr<CUnkPlain> m_bitmap;    // 0x94
    CUnkPoolEntry16 m_planes[4];          // 0x98
};

// FUNCTION: KNIGHTRIDER 0x006003a0
CDaviNiDynamicProjectedShadowQuad::CDaviNiDynamicProjectedShadowQuad(void* p_bitmap, void* p_object)
    : CUnkProjectedShadowBase(reinterpret_cast<CDaviObjectWithRefProp*>(p_object)), m_width(50.0f), m_height(80.0f),
      m_unk0x54(0.0f), m_unk0x58(25.0f), m_unk0x5c(50.0f), m_unk0x60(1.0f, 0.0f, 0.0f), m_unk0x6c(0.0f, 1.0f, 0.0f),
      m_unk0x78(0.0f, 0.0f, 7.5f), m_unk0x84(0), m_bitmap(reinterpret_cast<CUnkPlain*>(p_bitmap))
{
    unsigned short* corners = new unsigned short[512];
    for (unsigned short i = 0; i < 512; i++) {
        corners[i] = i;
    }
    m_shape = new CUnkHullShape(512, new CUnkHullPoint[512], 0, new CUnkSkinColour[512], new CUnkPicturePlace[512], 170,
                                corners);
    reinterpret_cast<CUnkNamedParticles*>(m_shape.m_object)->Unk0x0058c460("shadowquad");

    CUnkPictureProperty* picture = new CUnkPictureProperty;
    picture->m_mode = 2;
    picture->Map()->m_unk0x0c = 1;
    picture->Map()->m_picture.Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_bitmap));
    m_shape->AddProperty(picture);

    CUnkPropertyA* depth = new CUnkPropertyA;
    depth->SetBit(true, 0);
    depth->SetBit(false, 1);
    m_shape->AddProperty(depth);

    CUnkPropertyB* colouring = new CUnkPropertyB;
    colouring->m_unk0x1c = 0;
    colouring->m_unk0x18 = 1;
    m_shape->AddProperty(colouring);

    NiAlphaProperty* blending = new NiAlphaProperty;
    blending->SetBit(true, 0);
    blending->SetBit(true, 13);
    blending->SetSource(6);
    blending->SetTarget(7);
    m_shape->Carry(reinterpret_cast<CUnkPlainCounted*>(blending));

    reinterpret_cast<CUnkSceneNodeTimer*>(m_shape.m_object)->Unk0x0056b1f0();
    reinterpret_cast<CUnkSceneParent*>(m_shape.m_object)->Update(-1.0f, true);
}
