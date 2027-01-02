// How the camera that fades the picture out gets the polygon that it lays over everything. CAppCameraPropertyStaticFadeOut
// and the names that start with Ni are the game's (from its RTTI), LIKELY NiScreenPolygon (see screen_polygon_item.cpp).
// CUnkPropertyA is its NiZBufferProperty and CUnkPropertyB its NiVertexColorProperty. The other names are ours.

#include "corona_and_bolt_nodes.h"

void Unk0x00557ae7(const char* p_text, const char* p_file, unsigned int p_line); // the engine's: a check that failed

struct CUnkTriple3 {
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkPicturePlace;

struct CUnkVector4 {
    CUnkVector4(float p_x, float p_y, float p_z, float p_w) : m_x(p_x), m_y(p_y), m_z(p_z), m_w(p_w) {}

    float m_x; // 0x00: red
    float m_y; // 0x04: green
    float m_z; // 0x08: blue
    float m_w; // 0x0c: how much of it is seen
};

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object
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
    // See corona_construction.cpp for why this is here.
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
};

class CUnkPlacedRef;

// The properties of a polygon, one place for each kind.
class CUnkPlacedTable {
public:
    void Unk0x00409710(CUnkPlacedRef* p_item); // ref_setters.cpp
};

class NiScreenPolygon {
public:
    NiScreenPolygon(unsigned short p_count, const CUnkTriple3* p_places, const CUnkPicturePlace* p_pictures,
        const CUnkVector4* p_colors); // 0x00591ae0, the engine's
    virtual ~NiScreenPolygon();

    void AddRef() { m_refs++; }
    void Changed(unsigned short p_what) { m_flags |= p_what; }
    void AddProperty(NiProperty* p_property)
    {
        m_properties->Unk0x00409710(reinterpret_cast<CUnkPlacedRef*>(p_property));
    }

    int m_refs;                    // 0x04
    CUnkPlacedTable* m_properties; // 0x08
    char m_unk0x0c[0x1c - 0x0c];
    unsigned short m_flags; // 0x1c
    char m_unk0x1e[0x24 - 0x1e];
};

// A counted pointer whose release is a call.
template <class T>
class CUnkMemberPtr {
public:
    void operator=(T* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }
    T* operator->() const { return m_object; }
    T* Get() const { return m_object; }

    T* m_object; // 0x00
};

// The same, for a place on the stack.
struct CUnkThingRef {
    CUnkThingRef(NiScreenPolygon* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkThingRef()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }

    NiScreenPolygon* m_object; // 0x00
};

class CUnkHullPartPtr;

class CUnkPartArray {
public:
    int Unk0x0043b3f0(const CUnkHullPartPtr& p_part); // part_array_growing.cpp

    char m_unk0x00[0x18];
};

class CUnkViewCamera : public CUnkPlainCounted {
public:
    CUnkViewCamera(); // 0x0056f120, the engine's

    void AddPolygon(NiScreenPolygon* p_polygon)
    {
        if (!p_polygon) {
            Unk0x00557ae7("pkPoly", "..\\..\\..\\..\\..\\Release\\Libraries\\NiSdk\\Win32\\NiCamera.inl", 0x72);
        }
        m_polygons.Unk0x0043b3f0(reinterpret_cast<const CUnkHullPartPtr&>(CUnkThingRef(p_polygon)));
        p_polygon->Changed(1);
    }

    char m_unk0x08[0x180 - 0x08];
    CUnkPartArray m_polygons; // 0x180
    char m_unk0x198[0x1b0 - 0x198];
    CUnk0x00517f80 m_renderer; // 0x1b0
    char m_unk0x1b1[0x250 - 0x1b1];
};

struct CUnkFadeApplication {
    char m_unk0x00[0x0c];
    CUnkPlain* m_renderer; // 0x0c
};

struct CUnkFadeStart {
    char m_unk0x00[0x08];
    CUnkFadeApplication* m_application; // 0x08
};

class CAppCameraPropertyStaticFadeOut {
public:
    void Unk0x00438f90(CUnkFadeStart* p_info);

    char m_unk0x00[0x0c];
    CUnkMemberPtr<CUnkViewCamera> m_camera;   // 0x0c
    CUnkMemberPtr<NiScreenPolygon> m_polygon; // 0x10
};

// Makes the polygon, if it is not there yet, and a camera of its own that shows it. Its corners are those of the whole
// screen. It is black, blended, and at first nothing of it is seen.
// FUNCTION: KNIGHTRIDER 0x00438f90
void CAppCameraPropertyStaticFadeOut::Unk0x00438f90(CUnkFadeStart* p_info)
{
    if (!m_polygon.Get()) {
        CUnkTriple3 places[4] = {CUnkTriple3(0.0f, 0.0f, 0.0f), CUnkTriple3(1.0f, 0.0f, 0.0f),
            CUnkTriple3(1.0f, 1.0f, 0.0f), CUnkTriple3(0.0f, 1.0f, 0.0f)};
        CUnkVector4 colors[4] = {CUnkVector4(0.0f, 0.0f, 0.0f, 0.0f), CUnkVector4(0.0f, 0.0f, 0.0f, 0.0f),
            CUnkVector4(0.0f, 0.0f, 0.0f, 0.0f), CUnkVector4(0.0f, 0.0f, 0.0f, 0.0f)};
        m_polygon = new NiScreenPolygon(4, places, 0, colors);

        CUnkPropertyB* shading = new CUnkPropertyB;
        shading->m_unk0x18 = 1;
        shading->m_unk0x1c = 0;
        m_polygon->AddProperty(shading);

        NiAlphaProperty* alpha = new NiAlphaProperty;
        alpha->SetBit(false, 9);
        alpha->SetBit(true, 0);
        alpha->SetField(6, 0xf, 1);
        alpha->SetField(7, 0xf, 5);
        m_polygon->AddProperty(alpha);

        CUnkPropertyA* depth = new CUnkPropertyA;
        depth->SetBit(false, 0);
        depth->SetBit(false, 1);
        m_polygon->AddProperty(depth);

        m_camera = new CUnkViewCamera;
        m_camera->m_renderer.Unk0x00517f80(p_info->m_application->m_renderer);
        m_camera->AddPolygon(m_polygon.Get());
    }
}