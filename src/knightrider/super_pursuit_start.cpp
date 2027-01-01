// How the super pursuit mode of KITT gets its settings and the red polygon that it lays over the picture.
// CAppCameraPropertyStaticSuperPursuitMode and the names that start with Ni are the game's (from its RTTI), LIKELY
// NiScreenPolygon (see screen_polygon_item.cpp). CUnkPropertyA is its NiZBufferProperty (vtable 0x0060e468) and CUnkPropertyB
// its NiVertexColorProperty (vtable 0x0060e4d8). The names of the settings are the game's too; the other names are ours.

#include "davi_memory.h"
#include "hud_parts.h"

extern int* g_unk0x00659444; // leaf_methods_elements.cpp: the engine's camera

// LIKELY the runtime's _assert, under the name of ours that matrix_columns.cpp explains.
void Unk0x00557ae7(const char* p_text, const char* p_file, unsigned int p_line);

struct CUnkTriple3 {
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkPicturePlace {
    CUnkPicturePlace(float p_u, float p_v) : m_u(p_u), m_v(p_v) {}

    float m_u; // 0x00
    float m_v; // 0x04
};

struct CUnkVector4 {
    CUnkVector4(float p_x, float p_y, float p_z, float p_w) : m_x(p_x), m_y(p_y), m_z(p_z), m_w(p_w) {}

    float m_x; // 0x00: red
    float m_y; // 0x04: green
    float m_z; // 0x08: blue
    float m_w; // 0x0c: how much of it is seen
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
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object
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

// The same constructor twice: the original calls it for two of the properties and has it in place for the third.
class NiProperty : public CUnkNiBase {
public:
    NiProperty(); // engine_and_menu_constructors.cpp

    unsigned short m_flags; // 0x14
};

class CUnkNiProperty : public CUnkNiBase {
public:
    CUnkNiProperty() : m_flags(0) {}

    unsigned short m_flags; // 0x14
};

class CUnkPropertyA : public CUnkNiProperty {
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
    virtual ~NiAlphaProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void SetBit(bool p_set, unsigned char p_bit)
    {
        reinterpret_cast<CUnkPropertyA*>(this)->Unk0x004bf8f0(p_set, p_bit);
    }
    void SetField(unsigned short p_value, unsigned short p_mask, unsigned short p_shift)
    {
        reinterpret_cast<CUnkBitField*>(this)->Unk0x00403db0(p_value, p_mask, p_shift);
    }
    void SetBlending() { m_flags |= 1; }
    void SetSource(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 1)) | (p_factor << 1); }
    void SetTarget(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 5)) | (p_factor << 5); }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
};

// The properties of a polygon, one place for each kind.
class CUnkPlacedTable {
public:
    void Put(CUnkNiBase* p_item)
    {
        if (p_item) {
            m_items[p_item->Kind()].Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_item));
        }
    }

    int m_unk0x00;
    int m_unk0x04;
    struct Place : public CUnk0x00517f80 {
        CUnkNiBase* m_object;
    } m_items[1]; // 0x08
};

class NiScreenPolygon {
public:
    NiScreenPolygon(unsigned short p_count, const CUnkTriple3* p_places, const CUnkPicturePlace* p_pictures,
        const CUnkVector4* p_colors); // 0x00591ae0, the engine's
    virtual ~NiScreenPolygon();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    void Changed(unsigned short p_what) { m_flags |= p_what; }

    int m_refs;                    // 0x04
    CUnkPlacedTable* m_properties; // 0x08
    char m_unk0x0c[0x1c - 0x0c];
    unsigned short m_flags; // 0x1c
    char m_unk0x1e[0x24 - 0x1e];
};

// The engine's own: the empty body is only here so that the calls to it pair.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00591ae0
// NiScreenPolygon::NiScreenPolygon

NiScreenPolygon::NiScreenPolygon(unsigned short p_count, const CUnkTriple3* p_places, const CUnkPicturePlace* p_pictures,
    const CUnkVector4* p_colors)
{
}
#pragma auto_inline(on)

// The pointer of the mode to its polygon. Its release is a call.
struct CUnkPolygonPointer {
    void operator=(NiScreenPolygon* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }
    NiScreenPolygon* operator->() const { return m_object; }
    NiScreenPolygon* Get() const { return m_object; }

    NiScreenPolygon* m_object; // 0x00
};

// The same, for a place on the stack.
struct CUnkThingRef {
    __forceinline CUnkThingRef(NiScreenPolygon* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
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

class CUnkPartArray {
public:
    int Unk0x0043b3f0(const CUnkHullPartPtr& p_part); // part_array_growing.cpp
};

// The engine's camera.
class CUnkEngineCamera {
public:
    void AddPolygon(NiScreenPolygon* p_polygon)
    {
        if (!p_polygon) {
            Unk0x00557ae7("pkPoly", "..\\..\\..\\..\\..\\Release\\Libraries\\NiSdk\\Win32\\NiCamera.inl", 0x72);
        }
        m_polygons.Unk0x0043b3f0(reinterpret_cast<const CUnkHullPartPtr&>(CUnkThingRef(p_polygon)));
        p_polygon->Changed(1);
    }

    char m_unk0x00[0x180];
    CUnkPartArray m_polygons; // 0x180
};

// leaf_methods_seven.cpp has the constructor and the table, camera_overlay_updates.cpp uses the members in 0x00405820.
class CAppCameraPropertyStaticSuperPursuitMode : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticSuperPursuitMode();
    virtual ~CAppCameraPropertyStaticSuperPursuitMode();

    void Unk0x004058c0(const CUnkStepInfo* p_info);

    int m_unk0x0c;
    float m_narrow;            // 0x10
    float m_slow;              // 0x14
    float m_wide;              // 0x18
    float m_strength;          // 0x1c
    CUnkPolygonPointer m_tint; // 0x20
};

// Reads the section "SuperPursuitMode" and makes a red polygon, if it is not there yet. Its corners are those of the whole
// screen. It is blended. LIKELY it gets the colours of its corners and does not use the depth buffer: that is what the values
// in the two other properties seem to mean. How much of it is seen starts at nothing; 0x00405820 sets that. The camera gets
// the polygon.
// Written out, and not with p_info->Settings(): found by trying, with that helper the settings are asked for before the
// names are passed.
// FUNCTION: KNIGHTRIDER 0x004058c0
void CAppCameraPropertyStaticSuperPursuitMode::Unk0x004058c0(const CUnkStepInfo* p_info)
{
    m_narrow = reinterpret_cast<CUnk0x00483ec0*>(p_info->Application())
               ->Unk0x00483ec0()
               ->Unk0x004dc210("SuperPursuitMode")
               ->Unk0x004dca10("PreFov", "80")
               ->Unk0x004dd850()
               .ToFloat();
    m_slow = reinterpret_cast<CUnk0x00483ec0*>(p_info->Application())
             ->Unk0x00483ec0()
             ->Unk0x004dc210("SuperPursuitMode")
             ->Unk0x004dca10("PreSpeed", "40")
             ->Unk0x004dd850()
             .ToFloat();
    m_wide = reinterpret_cast<CUnk0x00483ec0*>(p_info->Application())
             ->Unk0x00483ec0()
             ->Unk0x004dc210("SuperPursuitMode")
             ->Unk0x004dca10("MaxFov", "120")
             ->Unk0x004dd850()
             .ToFloat();
    m_strength = reinterpret_cast<CUnk0x00483ec0*>(p_info->Application())
                 ->Unk0x00483ec0()
                 ->Unk0x004dc210("SuperPursuitMode")
                 ->Unk0x004dca10("MaxScreenPolyAlpha", "0.3")
                 ->Unk0x004dd850()
                 .ToFloat();
    if (!m_tint.Get()) {
        CUnkTriple3 places[4] = {CUnkTriple3(0.0f, 0.0f, 0.0f), CUnkTriple3(1.0f, 0.0f, 0.0f),
            CUnkTriple3(1.0f, 1.0f, 0.0f), CUnkTriple3(0.0f, 1.0f, 0.0f)};
        CUnkPicturePlace pictures[4] = {CUnkPicturePlace(0.05f, 0.05f), CUnkPicturePlace(0.95f, 0.05f),
            CUnkPicturePlace(0.95f, 0.95f), CUnkPicturePlace(0.05f, 0.95f)};
        CUnkVector4 colors[4] = {CUnkVector4(1.0f, 0.0f, 0.0f, 0.0f), CUnkVector4(1.0f, 0.0f, 0.0f, 0.0f),
            CUnkVector4(1.0f, 0.0f, 0.0f, 0.0f), CUnkVector4(1.0f, 0.0f, 0.0f, 0.0f)};
        m_tint = new NiScreenPolygon(4, places, pictures, colors);

        CUnkPropertyB* shading = new CUnkPropertyB;
        shading->m_unk0x18 = 1;
        shading->m_unk0x1c = 0;
        m_tint->m_properties->Put(shading);

        NiAlphaProperty* alpha = new NiAlphaProperty;
        alpha->SetBlending();
        alpha->SetSource(BlendFactor_SourceAlpha);
        alpha->SetTarget(BlendFactor_InverseSourceAlpha);
        m_tint->m_properties->Put(alpha);

        CUnkPropertyA* depth = new CUnkPropertyA;
        depth->ClearBoth();
        m_tint->m_properties->Put(depth);
    }
    reinterpret_cast<CUnkEngineCamera*>(g_unk0x00659444)->AddPolygon(m_tint.Get());
}
