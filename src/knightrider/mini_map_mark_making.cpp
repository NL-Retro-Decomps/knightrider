// Making a mark of the mini map: a square with a picture. NiProperty and NiAlphaProperty are the game's names (from its
// RTTI), CUnkPropertyB is its NiVertexColorProperty (vtable 0x0060e4d8); the others are ours unless mini_map.h says more.

#include "bolt_effect.h"
#include "mini_map.h"

#include <math.h>

void Unk0x00557ae7(const char* p_text, const char* p_file, unsigned int p_line); // the engine's: a check that failed

// A colour; the constructor is the library's (bolt_skin_stepping.cpp).
struct CUnkSkinTint {
    CUnkSkinTint() {}
    CUnkSkinTint(float p_r, float p_g, float p_b, float p_a) : m_r(p_r), m_g(p_g), m_b(p_b), m_a(p_a) {}

    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

struct CUnkSkinColour : public CUnkSkinTint {
    CUnkSkinColour(float p_r = 0.0f, float p_g = 0.0f, float p_b = 0.0f, float p_a = 0.0f);

    void operator=(const CUnkSkinTint& p_tint) { *static_cast<CUnkSkinTint*>(this) = p_tint; }
};

struct CUnkSkinPlace {
    CUnkSkinPlace() {}
    CUnkSkinPlace(float p_u, float p_v) : m_u(p_u), m_v(p_v) {}

    float m_u;
    float m_v;
};

struct CUnkHullPoint {
    CUnkHullPoint() {}
    CUnkHullPoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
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

class CUnkHullShapeData {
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
    virtual void Unk0x2c(int p_unk); // vtable+0x2c
};

class CUnkHullShapePart {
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
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void Unk0x38(int p_unk); // vtable+0x38
};

// The shape of shadow_hulls.cpp, made of triangles.
class CUnkHullShape {
public:
    CUnkHullShape(unsigned short p_count, CUnkHullPoint* p_points, CUnkHullPoint* p_normals, void* p_colours,
                  void* p_texture, unsigned short p_triangles, unsigned short* p_corners); // 0x005ac830
    virtual ~CUnkHullShape();
    virtual void V04(); virtual void V08(); virtual void V0c(); virtual void V10(); virtual void V14();
    virtual void V18(); virtual void V1c(); virtual void V20(); virtual void V24(); virtual void V28();
    virtual void V2c(); virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c(); virtual void V50();
    virtual void V54(); virtual void V58(); virtual void V5c(); virtual void V60(); virtual void V64();
    virtual void V68(); virtual void V6c(); virtual void V70(); virtual void V74(); virtual void V78();
    virtual void V7c(); virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9c(); virtual void Va0();
    virtual void Va4(); virtual void Va8(); virtual void Vac();
    virtual CUnkHullShapePart* Unk0xb0(); // vtable+0xb0

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    // As in bolt_effect.h: the cast has the counted pointer made by a call.
    void AddProperty(NiProperty* p_property)
    {
        (m_properties.*reinterpret_cast<CUnkAddProperty>(&CUnkCarriedSet::Unk0x0043b270))(
            reinterpret_cast<NiNode*>(p_property));
    }
    void SetScale(float p_scale)
    {
        if (p_scale < 0.0f) {
            Unk0x00557ae7("fScale >= 0.0f", "..\\..\\..\\..\\..\\Release\\Libraries\\NiSdk\\Win32\\NiAVObject.inl", 0x88);
        }
        m_scale = static_cast<float>(fabs(p_scale));
    }

    int m_refs; // 0x04
    char m_unk0x08[0x5c - 0x08];
    float m_scale; // 0x5c
    char m_unk0x60[0xbc - 0x60];
    CUnkCarriedSet m_properties; // 0xbc
    char m_unk0xc0[0xe8 - 0xc0];
    CUnkHullShapeData* m_data; // 0xe8
    char m_unk0xec[0x100 - 0xec];
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp
};

// The square lies in the plane of the map, two units wide before it is scaled, and is white: a mark gets its colour when
// it is placed (0x004348a0). The colour that is made inside the loop and the local for the picture were found by trying
// variants.
// FUNCTION: KNIGHTRIDER 0x00434330
CUnkCounted* CAppCameraPropertyStaticMiniMap::Unk0x00434330()
{
    CUnkHullPoint* points = new CUnkHullPoint[4];
    CUnkSkinColour* colours = new CUnkSkinColour[4];
    CUnkSkinPlace* places = new CUnkSkinPlace[4];
    unsigned short* corners = new unsigned short[6];

    points[0] = CUnkHullPoint(1.0f, 1.0f, 0.0f);
    points[1] = CUnkHullPoint(-1.0f, 1.0f, 0.0f);
    points[2] = CUnkHullPoint(1.0f, -1.0f, 0.0f);
    points[3] = CUnkHullPoint(-1.0f, -1.0f, 0.0f);

    for (int i = 0; i < 4; i++) {
        colours[i] = CUnkSkinTint(1.0f, 1.0f, 1.0f, 1.0f);
    }

    places[0] = CUnkSkinPlace(0.0f, 0.0f);
    places[1] = CUnkSkinPlace(1.0f, 0.0f);
    places[2] = CUnkSkinPlace(0.0f, 1.0f);
    places[3] = CUnkSkinPlace(1.0f, 1.0f);

    corners[0] = 0;
    corners[1] = 1;
    corners[2] = 2;
    corners[3] = 2;
    corners[4] = 1;
    corners[5] = 3;

    CDaviRCPtr<CUnkHullShape> shape(new CUnkHullShape(4, points, 0, colours, places, 2, corners));
    shape->m_data->Unk0x2c(4);
    shape->Unk0xb0()->Unk0x38(2);

    CUnkPropertyB* colouring = new CUnkPropertyB;
    colouring->m_unk0x1c = 0;
    colouring->m_unk0x18 = 1;
    shape->AddProperty(colouring);

    NiAlphaProperty* blending = new NiAlphaProperty;
    blending->SetBit(true, 9);
    blending->SetField(4, 7, 10);
    shape->AddProperty(blending);

    CUnkPictureProperty* picture = new CUnkPictureProperty;
    picture->m_mode = 2;
    picture->Map()->m_unk0x0c = 1;
    CUnkPlain* shown = m_picture;
    picture->Map()->m_picture.Unk0x00517f80(shown);
    shape->AddProperty(picture);

    shape->SetScale(m_size);
    reinterpret_cast<CUnkSceneNodeTimer*>(shape.Get())->Unk0x0056b1f0();
    reinterpret_cast<CUnkSceneNodeTimer*>(shape.Get())->Unk0x0056b5b0();
    reinterpret_cast<CUnkSceneNode*>(shape.Get())->Unk0x0056af70(0.0f, true);
    m_root->Attach(shape.Get(), false);
    reinterpret_cast<CUnkSceneNode*>(m_root)->Unk0x0056af70(0.0f, true);
    return reinterpret_cast<CUnkCounted*>(shape.Get());
}
