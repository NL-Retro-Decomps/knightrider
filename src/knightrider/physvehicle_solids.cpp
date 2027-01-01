// The solids of the physics: a box around the middle, a box between two corners, one around a row of points, and a
// triangle that is added to a growing shape. The names are ours, except IVP_SurfaceManager_Polygon (from the RTTI).

#include "davi_string.h"

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVector3 operator*(float p_scale) const { return CUnkVector3(m_x * p_scale, m_y * p_scale, m_z * p_scale); }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

void Unk0x004d0980(CUnkVector3& p_vector); // tiny_methods2.cpp: to the scale and the axes of the engine

// A point of the physics engine.
struct CUnkSolidPoint {
    CUnkSolidPoint() {}
    void Set(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
    float m_w; // 0x0c
};

void Unk0x0044b260(void* p_block); // shadow_hulls.cpp

// The growing row of the physics engine, as in shadow_hulls.cpp.
class CUnkSolidPoints {
public:
    CUnkSolidPoints() : m_capacity(0), m_count(0), m_items(0) {}
    ~CUnkSolidPoints()
    {
        if (m_items != reinterpret_cast<CUnkSolidPoint**>(this + 1) && m_items) {
            Unk0x0044b260(m_items);
        }
    }

    void Unk0x0044b450();
    void Add(CUnkSolidPoint* p_point)
    {
        if (m_count >= m_capacity) {
            Unk0x0044b450();
        }
        m_items[m_count] = p_point;
        m_count++;
    }

    unsigned short m_capacity; // 0x00
    unsigned short m_count;    // 0x02
    CUnkSolidPoint** m_items;  // 0x04
};

class IVP_SurfaceManager_Polygon;

// The class below by another name: 0x004cb1c0 writes the surface at 0x10.
class CUnkSurfaceOwner {
public:
    IVP_SurfaceManager_Polygon* Unk0x004cb1c0(void* p_data); // engine_and_menu_constructors.cpp
};

void* Unk0x005cee60(void* p_points); // the engine's: LIKELY makes a solid (0x004cb6b0 passes it on when there is one)

class CUnkOwnedShape {
public:
    void Unk0x005cf140(void* p_solid); // the engine's: LIKELY adds a solid
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x005cee60
// Unk0x005cee60

void* Unk0x005cee60(void* p_points)
{
    return 0;
}

// LIBRARY: KNIGHTRIDER 0x005cf140
// CUnkOwnedShape::Unk0x005cf140

void CUnkOwnedShape::Unk0x005cf140(void* p_solid)
{
}
#pragma auto_inline(on)

// A named solid, of 0x18 bytes. CONFIRMED that it is one class: 0x004bb510 calls 0x004cb660, 0x004cb6b0 and 0x004cb850 on
// what 0x004d0a70 made with the constructor at 0x004cb020 and filled with 0x004cb0a0. Parts of it are also in
// string_holders.cpp, leaf_methods_three.cpp, surface_compile.cpp (CUnkSurfaceBuilder), engine_and_menu_constructors.cpp
// (CUnkSurfaceOwner) and leaf_constructors_sounds.cpp (CUnk0x004cb020).
class CUnkShapeHolder {
public:
    IVP_SurfaceManager_Polygon* Unk0x004cb200(const CUnkVector3* p_size);
    IVP_SurfaceManager_Polygon* Unk0x004cb3a0(int p_count, const CUnkVector3* p_corners);
    IVP_SurfaceManager_Polygon* Unk0x004cb4a0(const CUnkVector3* p_second, const CUnkVector3* p_first);
    void Unk0x004cb6b0(const CUnkVector3& p_first, const CUnkVector3& p_second, const CUnkVector3& p_third);

    DaviString m_name; // 0x00
    int m_unk0x04;
    CUnkOwnedShape* m_shape;               // 0x08: what the triangles are collected in
    IVP_SurfaceManager_Polygon* m_manager; // 0x0c
    void* m_surface;                       // 0x10
    bool m_collecting;                     // 0x14: from 0x004cb660 until 0x004cb850
};

// A box around the middle; the argument is its whole size: half of it goes to each side.
// FUNCTION: KNIGHTRIDER 0x004cb200
IVP_SurfaceManager_Polygon* CUnkShapeHolder::Unk0x004cb200(const CUnkVector3* p_size)
{
    CUnkVector3 half = *p_size * 0.5f;
    Unk0x004d0980(half);
    CUnkSolidPoints row;
    CUnkSolidPoint points[8];
    for (int i = 0; i < 8; i++) {
        row.Add(&points[i]);
    }
    points[0].Set(-half.m_x, -half.m_y, -half.m_z);
    points[1].Set(half.m_x, -half.m_y, -half.m_z);
    points[2].Set(-half.m_x, half.m_y, -half.m_z);
    points[3].Set(half.m_x, half.m_y, -half.m_z);
    points[4].Set(-half.m_x, -half.m_y, half.m_z);
    points[5].Set(half.m_x, -half.m_y, half.m_z);
    points[6].Set(-half.m_x, half.m_y, half.m_z);
    points[7].Set(half.m_x, half.m_y, half.m_z);
    return reinterpret_cast<CUnkSurfaceOwner*>(this)->Unk0x004cb1c0(&row);
}

// The solid around a number of points.
// FUNCTION: KNIGHTRIDER 0x004cb3a0
IVP_SurfaceManager_Polygon* CUnkShapeHolder::Unk0x004cb3a0(int p_count, const CUnkVector3* p_corners)
{
    CUnkSolidPoints row;
    CUnkSolidPoint* points = new CUnkSolidPoint[p_count];
    for (int i = 0; i < p_count; i++) {
        row.Add(&points[i]);
    }
    for (int j = 0; j < p_count; j++) {
        CUnkVector3 corner(p_corners[j].m_x, p_corners[j].m_y, p_corners[j].m_z);
        Unk0x004d0980(corner);
        points[j].Set(corner.m_x, corner.m_y, corner.m_z);
    }
    IVP_SurfaceManager_Polygon* manager = reinterpret_cast<CUnkSurfaceOwner*>(this)->Unk0x004cb1c0(&row);
    delete[] points;
    return manager;
}

// A box between two corners; the first corner is the last argument.
// FUNCTION: KNIGHTRIDER 0x004cb4a0
IVP_SurfaceManager_Polygon* CUnkShapeHolder::Unk0x004cb4a0(const CUnkVector3* p_second, const CUnkVector3* p_first)
{
    CUnkVector3 first = *p_first;
    CUnkVector3 second = *p_second;
    Unk0x004d0980(first);
    Unk0x004d0980(second);
    CUnkSolidPoints row;
    CUnkSolidPoint points[8];
    for (int i = 0; i < 8; i++) {
        row.Add(&points[i]);
    }
    points[0].Set(first.m_x, first.m_y, first.m_z);
    points[1].Set(second.m_x, first.m_y, first.m_z);
    points[2].Set(first.m_x, second.m_y, first.m_z);
    points[3].Set(second.m_x, second.m_y, first.m_z);
    points[4].Set(first.m_x, first.m_y, second.m_z);
    points[5].Set(second.m_x, first.m_y, second.m_z);
    points[6].Set(first.m_x, second.m_y, second.m_z);
    points[7].Set(second.m_x, second.m_y, second.m_z);
    return reinterpret_cast<CUnkSurfaceOwner*>(this)->Unk0x004cb1c0(&row);
}

// Adds a triangle, for as long as the shape is being collected.
// FUNCTION: KNIGHTRIDER 0x004cb6b0
void CUnkShapeHolder::Unk0x004cb6b0(const CUnkVector3& p_first, const CUnkVector3& p_second, const CUnkVector3& p_third)
{
    CUnkSolidPoints row;
    CUnkVector3 first = p_first;
    CUnkVector3 second = p_second;
    CUnkVector3 third = p_third;
    Unk0x004d0980(first);
    Unk0x004d0980(second);
    Unk0x004d0980(third);
    CUnkSolidPoint points[3];
    points[0].Set(first.m_x, first.m_y, first.m_z);
    points[1].Set(second.m_x, second.m_y, second.m_z);
    points[2].Set(third.m_x, third.m_y, third.m_z);
    row.Add(&points[0]);
    row.Add(&points[1]);
    row.Add(&points[2]);
    if (m_collecting) {
        void* solid = Unk0x005cee60(&row);
        if (solid) {
            m_shape->Unk0x005cf140(solid);
        }
    }
}
