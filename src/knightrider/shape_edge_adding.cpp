// Adds an edge to a flat shape. C2DShape is the game's name (from its RTTI), the others are ours. That 0x00482400 is of
// that class is LIKELY: it lies between the functions of C2DShape, and the rows at 0x18 and 0x24 are where the
// constructor (0x00482200) has them.

#include <math.h>

#include "davi_array.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkVector0x004825a0 {
    float m_x;
    float m_y;
    float m_z;
};

int Unk0x004825a0(const CUnkVector0x004825a0* p_first, const CUnkVector0x004825a0* p_second,
    float p_margin); // small_math.cpp
int Unk0x004825f0(float p_first, float p_second, float p_part); // leaf_methods_values.cpp

struct CUnkFlatPoint {
    CUnkFlatPoint(float p_x, float p_y) : m_x(p_x), m_y(p_y) {}

    float m_x;
    float m_y;
};

// Both give all of eax, but this file only looks at the lowest byte of it.
inline bool IsSame(const CUnkVector0x004825a0& p_first, const CUnkVector0x004825a0& p_second)
{
    typedef bool (*Comparison)(const CUnkVector0x004825a0*, const CUnkVector0x004825a0*, float);
    return reinterpret_cast<Comparison>(&Unk0x004825a0)(&p_first, &p_second, 0.05f);
}

inline bool IsNear(float p_first, float p_second)
{
    return reinterpret_cast<bool (*)(float, float, float)>(&Unk0x004825f0)(p_first, p_second, 1.01f);
}

// A line: the direction that points away from the shape, and how far it lies from the origin that way.
struct CUnkShapeEdge {
    bool AllInside(const CUnkVector0x004825a0* p_points, int p_count) const
    {
        for (int i = 0; i < p_count; i++) {
            if (!IsInside(p_points[i])) {
                return false;
            }
        }
        return true;
    }

    float DistanceTo(const CUnkFlatPoint& p_point) const
    {
        float along = p_point.m_x * m_normal.m_x;
        along += p_point.m_y * m_normal.m_y;
        return along - m_distance;
    }

    bool IsInside(const CUnkVector0x004825a0& p_point) const
    {
        if (DistanceTo(CUnkFlatPoint(p_point.m_x, p_point.m_y)) <= -0.01f) {
            return false;
        }
        return true;
    }

    bool IsSameAs(const CUnkShapeEdge& p_other) const
    {
        if (!IsSame(m_normal, p_other.m_normal)) {
            return false;
        }
        return IsNear(m_distance, p_other.m_distance)
               || static_cast<float>(fabs(m_distance - p_other.m_distance)) < g_unk0x0060e420;
    }

    CUnkVector0x004825a0 m_normal; // 0x00
    float m_distance;              // 0x0c
};

// With the choice written as below, the inlined growth compares the count with one, as the original does.
template <>
inline int DaviArray<CUnkShapeEdge>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (extra < m_count ? m_count : extra);
    if (capacity > 0x07ffffff) {
        capacity = 0x07ffffff;
    }
    return capacity;
}

// Whether the row has an edge that is the same as the given one.
inline bool Contains(const DaviArray<CUnkShapeEdge>& p_edges, const CUnkShapeEdge& p_edge)
{
    for (int i = 0; i < p_edges.Count(); i++) {
        if (p_edge.IsSameAs(p_edges[i])) {
            return true;
        }
    }
    return false;
}

class C2DShape {
public:
    bool Unk0x00482400(const CUnkShapeEdge& p_edge);

    char m_unk0x00[0x18];
    DaviArray<CUnkShapeEdge> m_edges;         // 0x18
    DaviArray<CUnkVector0x004825a0> m_points; // 0x24
};

// Only adds an edge that is not there yet and that has all points on its inner side.
// The split into Contains, IsSameAs, AllInside, IsInside and DistanceTo, and the two steps of DistanceTo, were found
// by searching.
// FUNCTION: KNIGHTRIDER 0x00482400
bool C2DShape::Unk0x00482400(const CUnkShapeEdge& p_edge)
{
    if (Contains(m_edges, p_edge)) {
        return false;
    }
    if (!p_edge.AllInside(&m_points[0], m_points.Count())) {
        return false;
    }
    m_edges.Add(p_edge);
    return true;
}
