// Making the polygon over the whole screen, and the camera for it, that the windows of the pages share. NiProperty,
// NiAlphaProperty and NiScreenPolygon are the game's names (from its RTTI), CUnkPropertyA is its NiZBufferProperty and
// CUnkPropertyB its NiVertexColorProperty. The others are ours.

#include "davi_memory.h"

// 0x00607960 (static_arrays.cpp).
struct CUnkPair8 {
    CUnkPair8();

    int m_unk0x00;
    int m_unk0x04;
};

struct CUnkTriple3 {
    CUnkTriple3() {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

extern CUnkTriple3 g_unk0x0065ce60; // small_vectors.cpp: the zero vector

struct CUnkPicturePlace {
    CUnkPicturePlace() {}

    float m_u; // 0x00
    float m_v; // 0x04
};

struct CUnkVector4 {
    CUnkVector4() {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
    float m_w; // 0x0c
};

extern CUnkVector4 g_unk0x0065ce00; // small_constructors.cpp

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90();
};

class CUnkBitField {
public:
    void Unk0x00403db0(unsigned short p_value, unsigned short p_mask, unsigned short p_shift); // tiny_methods.cpp
};

// The engine's base of a property, as in lazy_properties.cpp.
class CUnkNiBase {
public:
    CUnkNiBase(); // 0x0058c0f0
    virtual ~CUnkNiBase();
    virtual void V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28();
    virtual int Kind(); // vtable+0x2c

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
};

class NiProperty : public CUnkNiBase {
public:
    NiProperty(); // engine_and_menu_constructors.cpp
    virtual ~NiProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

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

    void Unk0x004bf8f0(bool p_set, unsigned char p_bit); // lazy_properties.cpp

    int m_unk0x18; // 0x18
};

class CUnkPropertyB : public NiProperty {
public:
    CUnkPropertyB()
    {
        m_unk0x18 = 0;
        m_unk0x1c = 1;
    }
    virtual ~CUnkPropertyB();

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

    void SetBit(bool p_set, unsigned char p_bit)
    {
        reinterpret_cast<CUnkPropertyA*>(this)->Unk0x004bf8f0(p_set, p_bit);
    }
    void SetField(unsigned short p_value, unsigned short p_mask, unsigned short p_shift)
    {
        reinterpret_cast<CUnkBitField*>(this)->Unk0x00403db0(p_value, p_mask, p_shift);
    }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
};

class CUnkPlacedRef;

// The properties of a polygon, one place for each kind.
class CUnkPlacedTable {
public:
    void Unk0x00409710(CUnkPlacedRef* p_item); // ref_setters.cpp

    // The same, put in place.
    void Put(NiProperty* p_item)
    {
        if (p_item) {
            m_items[p_item->Kind()].Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_item));
        }
    }

    struct Place : public CUnk0x00517f80 {
        NiProperty* m_object;
    };

    int m_unk0x00;
    int m_unk0x04;
    Place m_items[1]; // 0x08
};

class NiScreenPolygon {
public:
    NiScreenPolygon(unsigned short p_count, const CUnkTriple3* p_places, const CUnkPicturePlace* p_pictures,
                    const CUnkVector4* p_colors); // 0x00591ae0, the engine's
    virtual ~NiScreenPolygon();

    int m_refs;                    // 0x04
    CUnkPlacedTable* m_properties; // 0x08
    char m_unk0x0c[0x1c - 0x0c];
    unsigned short m_changed; // 0x1c
    char m_unk0x1e[0x24 - 0x1e];
};

// A counted pointer whose release is a call.
struct CUnkPolygonPtr {
    CUnkPolygonPtr(NiScreenPolygon* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    ~CUnkPolygonPtr()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }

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
    NiScreenPolygon* Get() const { return m_object; }
    NiScreenPolygon* operator->() const { return m_object; }

    NiScreenPolygon* m_object; // 0x00
};

class CUnkHullPartPtr;

class CUnkPartArray {
public:
    virtual ~CUnkPartArray();

    int Unk0x0043b3f0(const CUnkHullPartPtr& p_part); // part_array_growing.cpp

    char m_unk0x04[0x18 - 0x04];
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp
};

// The type of an object of the engine, with the type it is made from.
struct CUnkEngineType {
    const char* m_name;           // 0x00
    const CUnkEngineType* m_base; // 0x04
};

// What draws the camera's picture.
class CUnkRenderer {
public:
    virtual ~CUnkRenderer();
    virtual const CUnkEngineType* GetType() const; // vtable+0x04

    bool IsType(const void* p_type) const
    {
        for (const CUnkEngineType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
};

extern int g_unk0x0065d358; // video_surface.cpp

inline CUnkRenderer* AsSurface(CUnkRenderer* p_renderer)
{
    return p_renderer ? (p_renderer->IsType(&g_unk0x0065d358) ? p_renderer : 0) : 0;
}

// The engine's camera.
class CUnkViewCamera {
public:
    CUnkViewCamera(); // 0x0056f120, the engine's
    virtual ~CUnkViewCamera();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    void AddPolygon(NiScreenPolygon* p_polygon)
    {
        m_polygons.Unk0x0043b3f0(reinterpret_cast<const CUnkHullPartPtr&>(CUnkPolygonPtr(p_polygon)));
        p_polygon->m_changed |= 1;
    }

    int m_refs; // 0x04
    char m_unk0x08[0x180 - 0x08];
    CUnkPartArray m_polygons; // 0x180
    char m_unk0x198[0x1b0 - 0x198];
    struct Renderer : public CUnk0x00517f80 {
        CUnkRenderer* m_object;
    } m_renderer; // 0x1b0
    char m_unk0x1b4[0x250 - 0x1b4];
};

struct CUnkCameraPtr {
    void operator=(CUnkViewCamera* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }
    CUnkViewCamera* operator->() const { return m_object; }

    CUnkViewCamera* m_object; // 0x00
};

// As in shared_pair.cpp, which drops it with its last user.
struct CUnkSharedPair {
    CUnkPolygonPtr m_first;
    CUnkCameraPtr m_second;
};

extern CUnkSharedPair* g_unk0x00675754; // shared_pair.cpp
extern int g_unk0x00675758;             // shared_pair.cpp: how many use it

// FUNCTION: KNIGHTRIDER 0x00606860
void Unk0x00606860(int p_unk) throw()
{
    g_unk0x00675758++;
    if (!g_unk0x00675754) {
        g_unk0x00675754 = reinterpret_cast<CUnkSharedPair*>(new CUnkPair8);
        CUnkTriple3 places[4] = {g_unk0x0065ce60, g_unk0x0065ce60, g_unk0x0065ce60, g_unk0x0065ce60};
        CUnkPicturePlace pictures[4];
        CUnkVector4 colors[4] = {g_unk0x0065ce00, g_unk0x0065ce00, g_unk0x0065ce00, g_unk0x0065ce00};
        g_unk0x00675754->m_first = new NiScreenPolygon(4, places, pictures, colors);

        CUnkPropertyA* depth = new CUnkPropertyA;
        depth->Unk0x004bf8f0(true, 0);
        depth->Unk0x004bf8f0(false, 1);
        g_unk0x00675754->m_first->m_properties->Unk0x00409710(reinterpret_cast<CUnkPlacedRef*>(depth));

        CUnkPropertyB* colouring = new CUnkPropertyB;
        colouring->m_unk0x18 = 1;
        colouring->m_unk0x1c = 0;
        g_unk0x00675754->m_first->m_properties->Unk0x00409710(reinterpret_cast<CUnkPlacedRef*>(colouring));

        NiAlphaProperty* blending = new NiAlphaProperty;
        blending->SetBit(true, 0);
        blending->SetBit(false, 9);
        blending->SetField(1, 0xf, 5);
        blending->SetField(5, 0xf, 1);
        blending->m_flags &= ~(7 << 10);
        blending->m_testReference = 0;
        g_unk0x00675754->m_first->m_properties->Put(blending);

        g_unk0x00675754->m_second = new CUnkViewCamera;
        g_unk0x00675754->m_second->m_renderer.Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_unk));
        g_unk0x00675754->m_second->AddPolygon(g_unk0x00675754->m_first.Get());
        reinterpret_cast<CUnkSceneNode*>(g_unk0x00675754->m_second.m_object)->Unk0x0056af70(0.0f, true);
        AsSurface(reinterpret_cast<CUnkRenderer*>(p_unk));
    }
}