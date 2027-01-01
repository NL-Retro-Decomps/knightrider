// The geometry of particle systems, kept to be used again. CNiDirectedTriangles and CParticleSystemType are the
// game's names (from its RTTI); the others are ours.

#include "davi_array.h"

struct CUnkTriple3 {
    CUnkTriple3() {}

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkVector4 {
    CUnkVector4() : m_x(0.0f), m_y(0.0f), m_z(0.0f), m_w(0.0f) {}

    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

struct CUnkPicturePlace {
    CUnkPicturePlace() {}

    float m_u;
    float m_v;
};

extern CUnkTriple3 g_unk0x0065ce60; // small_vectors.cpp: zero
extern CUnkVector4 g_unk0x0065ce00; // small_constructors.cpp

// GLOBAL: KNIGHTRIDER 0x0065c9f8
CUnkPicturePlace g_unk0x0065c9f8;

struct CUnkRtti {
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

// The type of the data of triangles.
// GLOBAL: KNIGHTRIDER 0x0065cd58
CUnkRtti g_unk0x0065cd58;

// The data of a geometry.
class CUnkGeometryData {
public:
    virtual ~CUnkGeometryData();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04
    virtual void V08(); virtual void V0c(); virtual void V10(); virtual void V14();
    virtual void V18(); virtual void V1c(); virtual void V20(); virtual void V24();
    virtual void V28();
    virtual void SetActiveVertices(unsigned short p_count); // vtable+0x2c

    bool IsKindOf(const CUnkRtti* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }

    void Unk0x0057c700(unsigned short p_count, CUnkTriple3* p_places, CUnkTriple3* p_normals, CUnkVector4* p_colors,
        CUnkPicturePlace* p_pictures);
    void Unk0x005adb30(unsigned short p_triangles, unsigned short* p_corners);

    char m_unk0x04[0x08 - 0x04];
    unsigned short m_vertices; // 0x08
    char m_unk0x0a[0x2e - 0x0a];
    unsigned short m_unk0x2e; // 0x2e
    char m_unk0x30[0x34 - 0x30];
    unsigned short m_triangles; // 0x34
};

// The engine's own, so only declared to be called.
#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0057c700
void CUnkGeometryData::Unk0x0057c700(unsigned short p_count, CUnkTriple3* p_places, CUnkTriple3* p_normals,
    CUnkVector4* p_colors, CUnkPicturePlace* p_pictures)
{
}

// STUB: KNIGHTRIDER 0x005adb30
void CUnkGeometryData::Unk0x005adb30(unsigned short p_triangles, unsigned short* p_corners)
{
}
#pragma auto_inline(on)

static inline CUnkGeometryData* CastTo(const CUnkRtti* p_rtti, CUnkGeometryData* p_data)
{
    return p_data ? (p_data->IsKindOf(p_rtti) ? p_data : 0) : 0;
}

class CUnkTriangleGroup {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34();
    virtual void SetActiveTriangles(unsigned short p_count); // vtable+0x38
};

class CNiDirectedTriangles {
public:
    CNiDirectedTriangles(); // engine_and_menu_constructors.cpp
    virtual ~CNiDirectedTriangles();
    virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void Update(float p_time, bool p_controllers); // vtable+0x60
    virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9c();
    virtual void Va0(); virtual void Va4(); virtual void Va8(); virtual void Vac();
    virtual CUnkTriangleGroup* Triangles(); // vtable+0xb0

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    int Vertices() const { return m_data->m_vertices; }

    int m_refs; // 0x04
    char m_unk0x08[0xe8 - 0x08];
    CUnkGeometryData* m_data; // 0xe8
    char m_unk0xec[0x100 - 0xec];
};

void Unk0x00574250(void* p_node, int p_first, int p_on, int p_last); // leaf_methods_three.cpp

class CUnkSceneRef;
CUnkSceneRef* MoveRefs(CUnkSceneRef* p_from, CUnkSceneRef* p_end, CUnkSceneRef* p_to); // scene_collect.cpp

// The counted pointer to a geometry.
struct CUnkTrianglesRef {
    CUnkTrianglesRef(CNiDirectedTriangles* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    CUnkTrianglesRef(const CUnkTrianglesRef& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkTrianglesRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CNiDirectedTriangles* m_object; // 0x00
};

class CUnkTrianglesRow {
public:
    void Add(const CUnkTrianglesRef& p_ref)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CUnkTrianglesRef* items = (CUnkTrianglesRef*) operator new(capacity * sizeof(CUnkTrianglesRef));
            MoveRefs(reinterpret_cast<CUnkSceneRef*>(m_items), reinterpret_cast<CUnkSceneRef*>(m_items + m_count),
                reinterpret_cast<CUnkSceneRef*>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkTrianglesRef(p_ref);
        m_count++;
    }

    CUnkTrianglesRef* m_items; // 0x00
    int m_count;               // 0x04
    int m_capacity;            // 0x08
};

class CParticleSystemType {
public:
    void Unk0x004e4e60(CNiDirectedTriangles* p_geometry, int p_vertices);
    CNiDirectedTriangles* Unk0x004e5070(int p_vertices);

    char m_unk0x00[0x88];
    DaviArray<CNiDirectedTriangles*> m_free; // 0x88
    char m_unk0x94[0xa0 - 0x94];
    CUnkTrianglesRow m_all; // 0xa0
    char m_unk0xac[0xb0 - 0xac];
    int m_used;     // 0xb0
    int m_vertices; // 0xb4
};

// Gives a geometry room for its vertices, three to a triangle.
// FUNCTION: KNIGHTRIDER 0x004e4e60
void CParticleSystemType::Unk0x004e4e60(CNiDirectedTriangles* p_geometry, int p_vertices)
{
    CUnkTriple3* places = new CUnkTriple3[p_vertices];
    CUnkVector4* colors = new CUnkVector4[p_vertices];
    CUnkPicturePlace* pictures = new CUnkPicturePlace[p_vertices];
    unsigned short* corners = new unsigned short[p_vertices];
    for (int i = 0; i < p_vertices; i++) {
        corners[i] = i;
        places[i] = g_unk0x0065ce60;
        colors[i] = g_unk0x0065ce00;
        pictures[i] = g_unk0x0065c9f8;
    }
    p_geometry->m_data->Unk0x0057c700(p_vertices, places, 0, colors, pictures);
    int triangles = p_vertices / 3;
    p_geometry->m_data->Unk0x005adb30(triangles, corners);
    CastTo(&g_unk0x0065cd58, p_geometry->m_data)->m_triangles = triangles;
    p_geometry->m_data->m_unk0x2e = 0xffff;
    p_geometry->Triangles()->SetActiveTriangles(triangles);
    p_geometry->m_data->SetActiveVertices(p_vertices);
    p_geometry->Update(-1.0f, true);
    m_vertices += p_vertices;
}

// The next multiple of 16.
inline int RoundUp(int p_number)
{
    int over = p_number % 16;
    if (over > 0) {
        p_number = p_number - over + 16;
    }
    return p_number;
}

// Gives a geometry that is free and of the right size, or makes one. The number of vertices is a multiple of 16.
// FUNCTION: KNIGHTRIDER 0x004e5070
CNiDirectedTriangles* CParticleSystemType::Unk0x004e5070(int p_vertices)
{
    p_vertices = RoundUp(p_vertices);
    int count = m_free.Count();
    for (int i = 0; i < count; i++) {
        CNiDirectedTriangles* found = m_free[i];
        if (found->Vertices() == p_vertices) {
            m_free[i] = m_free[count - 1];
            m_free.Remove(count - 1, 1);
            m_used++;
            return found;
        }
    }
    CNiDirectedTriangles* made = new CNiDirectedTriangles;
    Unk0x00574250(made, 4, 1, 0);
    Unk0x004e4e60(made, p_vertices);
    m_used++;
    m_all.Add(made);
    return made;
}
