// Making a shadow map: the light that throws the picture, the quad and the node that show it, and for a real one the
// picture to draw on, with its camera. CDaviNiDynamicShadowMap, CDaviNiRealDynamicShadowMap and the Ni names are the
// game's (from its RTTI), except that CUnkPropertyA is its NiZBufferProperty. The others are ours.

#include <string.h>

#include "corona_and_bolt_nodes.h"

class CDaviObjectWithRefProp;

// Also a function of its own (0x00403de0); the properties here have it in place.
__forceinline NiProperty::NiProperty()
{
    m_flags = 0;
}

struct CUnkTriple3 {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkVector4 {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
    float m_w; // 0x0c
};

extern CUnkTriple3 g_unk0x0065ce60; // small_vectors.cpp: the zero vector
extern CUnkVector4 g_unk0x0065ce00; // small_constructors.cpp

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

// The quad that shows the picture, under the name of shadow_polygon_strip.cpp.
struct CUnkStripPoint;
struct CUnkStripColour;
class CUnkStripNode : public CUnkPlainCounted {
public:
    CUnkStripNode(CUnkStripPoint* p_points, CUnkStripPoint* p_normals, CUnkStripColour* p_colours, void* p_texture,
                  unsigned short p_triangles); // 0x005ae7d0

    char m_unk0x08[0x100 - 0x08];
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
    // See corona_construction.cpp for why this is here.
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
};

// One map of the texturing property; ni_texturing_property.h says more of the name.
class NiTexturingProperty {
public:
    NiTexturingProperty(); // leaf_getters.cpp
    virtual ~NiTexturingProperty();

    void* m_texture; // 0x04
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
    void SetClamping(int p_mode) { Map()->m_unk0x0c = p_mode; }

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

// The light that throws the picture on what lies below.
class NiTextureEffect {
public:
    NiTextureEffect(); // 0x0059de80

    char m_unk0x00[0x160];
    int m_unk0x160;
    int m_unk0x164;
    int m_unk0x168;
    char m_unk0x16c[0x1a0 - 0x16c];
};

class CUnkMarkerNode {
public:
    CUnkMarkerNode(); // 0x00580770, the engine's

    char m_unk0x00[0x110];
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp
};

// The same node, for what is done with it.
class CUnkMapNode : public CUnkSceneParent {
public:
    void Carry(CUnkPlainCounted* p_property) { m_properties.Unk0x0043b270(p_property); }

    char m_unk0x04[0xbc - 0x04];
    CUnkCarriedSet m_properties; // 0xbc
};

struct CUnkPixelFormat;
extern CUnkPixelFormat g_unk0x0065cd08; // bit_picture.cpp

class CUnkPixelData {
public:
    CUnkPixelData(unsigned int p_width, unsigned int p_height, const CUnkPixelFormat& p_format,
                  unsigned int p_levels); // 0x0058da50

    char m_unk0x00[0x48];
};

class CUnkRtti {
public:
    const char* m_name; // 0x00
    CUnkRtti* m_base;   // 0x04
};

extern int g_unk0x0065d060; // scene_texture_counting.cpp: the type of NiSourceTexture

// A picture that the engine can draw with.
class CUnkPicture {
public:
    virtual ~CUnkPicture();
    virtual const CUnkRtti* GetKind() const; // vtable+0x04

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    bool IsKindOf(const void* p_kind) const
    {
        for (const CUnkRtti* kind = GetKind(); kind; kind = kind->m_base) {
            if (kind == p_kind) {
                return true;
            }
        }
        return false;
    }

    int m_refs; // 0x04
    char m_unk0x08[0x3c - 0x08];
    bool m_unk0x3c; // 0x3c: of a NiSourceTexture
};

static inline CUnkPicture* Cast(const void* p_kind, CUnkPicture* p_object)
{
    return p_object ? (p_object->IsKindOf(p_kind) ? p_object : 0) : 0;
}

// What kind of picture is asked for. The meaning of the numbers is not known.
struct CUnkPictureWish {
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
};

class CUnkPixelTexture;
CUnkPicture* Unk0x00590a90(int p_width, int p_height, CUnkPixelTexture* p_renderer, void* p_format);

// Here so that 0x00603cc0 calls two different functions: without a definition it and the constructor of CUnkPixelData
// link to one address.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00596f80
// Unk0x00596f80

CUnkPicture* Unk0x00596f80(CUnkPixelData* p_pixels, const CUnkPictureWish* p_wish)
{
    return 0;
}
#pragma auto_inline(on)
struct CUnkRect {
    CUnkRect(float p_left, float p_right, float p_top, float p_bottom)
        : m_left(p_left), m_right(p_right), m_top(p_top), m_bottom(p_bottom)
    {
    }

    float m_left;   // 0x00
    float m_right;  // 0x04
    float m_top;    // 0x08
    float m_bottom; // 0x0c
};

class CUnkViewCamera : public CUnkPlainCounted {
public:
    CUnkViewCamera(); // 0x0056f120, the engine's

    char m_unk0x08[0x16c - 0x08];
    CUnkRect m_port; // 0x16c
    char m_unk0x17c[0x1b0 - 0x17c];
    CUnkMemberPtr<CUnkPixelTexture> m_renderer; // 0x1b0
    char m_unk0x1b4[0x250 - 0x1b4];
};

// The game's name (from its RTTI).
class MasterPropertyAccumulator {
public:
    MasterPropertyAccumulator(); // 0x00609f20, master_accumulator_start.cpp

    char m_unk0x00[0x10];
};

struct CUnkPoolEntry16 {
    CUnkPoolEntry16(); // 0x0058eec0, small_vectors.cpp

    CUnkTriple3 m_vector; // 0x00
    int m_unk0x0c;        // 0x0c
};

class CUnkProjectedShadowBase {
public:
    CUnkProjectedShadowBase(CDaviObjectWithRefProp* p_object); // 0x00602040
    virtual ~CUnkProjectedShadowBase();

    char m_unk0x04[0x4c - 0x04];
};

class CDaviNiDynamicShadowMap : public CUnkProjectedShadowBase {
public:
    CDaviNiDynamicShadowMap(CDaviObjectWithRefProp* p_object);
    virtual ~CDaviNiDynamicShadowMap();

    void Unk0x006027c0(); // shadow_map_picture.cpp: gives the picture to the quad and the light

    CUnkMemberPtr<NiTextureEffect> m_effect; // 0x4c
    CDaviRCPtr<CUnkStripNode> m_quad;        // 0x50
    CUnkMemberPtr<CUnkMapNode> m_node;       // 0x54
    CDaviRCPtr<CUnkPicture> m_picture;       // 0x58
    float m_unk0x5c[16];                     // 0x5c
};

// FUNCTION: KNIGHTRIDER 0x006022f0
CDaviNiDynamicShadowMap::CDaviNiDynamicShadowMap(CDaviObjectWithRefProp* p_object) : CUnkProjectedShadowBase(p_object)
{
    m_effect = new NiTextureEffect;
    m_effect->m_unk0x164 = 0;
    m_effect->m_unk0x160 = 1;
    m_effect->m_unk0x168 = 1;

    CUnkTriple3* points = new CUnkTriple3[4];
    CUnkSkinColour* colours = new CUnkSkinColour[4];
    CUnkPicturePlace* places = new CUnkPicturePlace[4];
    CUnkTriple3* normals = new CUnkTriple3[4];
    points[0] = points[1] = g_unk0x0065ce60;
    colours[0] = colours[1] = colours[2] = colours[3] = reinterpret_cast<const CUnkSkinColour&>(g_unk0x0065ce00);
    normals[0] = normals[1] = normals[2] = normals[3] = g_unk0x0065ce60;
    places[0] = CUnkPicturePlace(0.0f, 1.0f);
    places[1] = CUnkPicturePlace(0.0f, 0.0f);
    places[2] = CUnkPicturePlace(1.0f, 1.0f);
    places[3] = CUnkPicturePlace(1.0f, 0.0f);
    m_quad = new CUnkStripNode(reinterpret_cast<CUnkStripPoint*>(points), reinterpret_cast<CUnkStripPoint*>(normals),
        reinterpret_cast<CUnkStripColour*>(colours), places, 2);

    m_node = reinterpret_cast<CUnkMapNode*>(new CUnkMarkerNode);
    m_node->Attach(m_quad.Get(), false);

    CUnkPictureProperty* picture = new CUnkPictureProperty;
    picture->m_mode = 0;
    picture->SetClamping(1);
    m_node->Carry(reinterpret_cast<CUnkPlainCounted*>(picture));

    CUnkPropertyA* depth = new CUnkPropertyA;
    depth->m_flags |= 3;
    m_node->Carry(reinterpret_cast<CUnkPlainCounted*>(depth));

    NiAlphaProperty* alpha = new NiAlphaProperty;
    alpha->m_flags = (alpha->m_flags & 0xfe29) | 0x29;
    m_node->Carry(reinterpret_cast<CUnkPlainCounted*>(alpha));

    reinterpret_cast<CUnkSceneNodeTimer*>(m_node.m_object)->Unk0x0056b1f0();
    reinterpret_cast<CUnkSceneNode*>(m_node.m_object)->Unk0x0056af70(0.0f, true);
    memset(m_unk0x5c, 0, sizeof(m_unk0x5c));
}

class CDaviNiRealDynamicShadowMap : public CDaviNiDynamicShadowMap {
public:
    CDaviNiRealDynamicShadowMap(int p_width, int p_height, CUnkPixelTexture* p_renderer,
                                CDaviObjectWithRefProp* p_object);
    virtual ~CDaviNiRealDynamicShadowMap();

    bool m_drawn;                       // 0x9c: whether the picture is drawn on by the engine
    CDaviRCPtr<CUnkViewCamera> m_camera; // 0xa0
    CUnkPixelData* m_pixels;            // 0xa4: the picture, when it is not
    int m_unk0xa8;                      // 0xa8
    CDaviRCPtr<CUnkPlainCounted> m_unk0xac; // 0xac
    int m_width;                        // 0xb0
    int m_height;                       // 0xb4
    int m_unk0xb8;                      // 0xb8
    int m_unk0xbc;                      // 0xbc
    CUnkPoolEntry16 m_unk0xc0;          // 0xc0
    CUnkPoolEntry16 m_unk0xd0;          // 0xd0
    CUnkPoolEntry16 m_unk0xe0;          // 0xe0
};

// FUNCTION: KNIGHTRIDER 0x00603cc0
CDaviNiRealDynamicShadowMap::CDaviNiRealDynamicShadowMap(int p_width, int p_height, CUnkPixelTexture* p_renderer,
                                                         CDaviObjectWithRefProp* p_object)
    : CDaviNiDynamicShadowMap(p_object), m_drawn(false), m_pixels(0), m_unk0xa8(0), m_width(p_width),
      m_height(p_height), m_unk0xb8(0), m_unk0xbc(0)
{
    m_drawn = p_renderer != 0;
    if (m_drawn) {
        CUnkPictureWish wish;
        wish.m_unk0x00 = 5;
        wish.m_unk0x08 = 3;
        wish.m_unk0x04 = 0;
        m_picture = Unk0x00590a90(m_width, m_height, p_renderer, &wish);
        if (!m_picture.Get()) {
            m_drawn = false;
        }
        if (m_drawn) {
            m_camera = new CUnkViewCamera;
            m_camera->m_renderer = p_renderer;
            m_camera->m_port = CUnkRect(0.0f, 1.0f, 1.0f, 0.0f);
            reinterpret_cast<CUnkSceneNode*>(m_camera.Get())->Unk0x0056af70(0.0f, true);
            m_unk0xac = reinterpret_cast<CUnkPlainCounted*>(new MasterPropertyAccumulator);
        }
    }
    if (!m_drawn) {
        m_pixels = new CUnkPixelData(m_width, m_height, g_unk0x0065cd08, 1);
        CUnkPictureWish wish;
        wish.m_unk0x00 = 5;
        wish.m_unk0x08 = 3;
        wish.m_unk0x04 = 0;
        m_picture = Unk0x00596f80(m_pixels, &wish);
        Cast(&g_unk0x0065d060, m_picture.Get())->m_unk0x3c = false;
    }
    Unk0x006027c0();
}