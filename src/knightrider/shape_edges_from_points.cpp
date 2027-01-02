// Finds the edges around the points of a flat shape. C2DShape is the game's name (from its RTTI), the others are ours. That
// 0x00482640 is of that class is LIKELY: 0x00482b10 of the class calls it with its own this.

#include "davi_array.h"

#include <math.h>

struct IniEntry;

// The linker kept one copy of Clear for all rows. Written out so that it stays a call.
template <>
class DaviArray<IniEntry*> {
public:
    void Clear(bool p_free); // 0x004b3c10, ini_file.cpp
};

class CLeaf0x004023f0 {
public:
    float Unk0x004023f0(); // leaf_getters_100c.cpp: the length
};

struct CUnkPoint3 {
    CUnkPoint3 Unk0x004034c0(float p_divisor) const; // small_arrays.cpp: divides by a number

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

inline bool IsNear(float p_a, float p_b)
{
    return static_cast<float>(fabs(p_a - p_b)) < 0.001f;
}

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    bool operator==(const CUnkTriple3& p_other) const
    {
        return IsNear(m_x, p_other.m_x) && IsNear(m_y, p_other.m_y) && IsNear(m_z, p_other.m_z);
    }
    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    float Length() { return reinterpret_cast<CLeaf0x004023f0*>(this)->Unk0x004023f0(); }
    void Normalise()
    {
        float length = static_cast<float>(sqrt(m_x * m_x + m_y * m_y + m_z * m_z));
        if (length > 0.000001f) {
            float scale = 1.0f / length;
            m_x *= scale;
            m_y *= scale;
            m_z *= scale;
        }
        else {
            m_x = 0.0f;
            m_y = 0.0f;
            m_z = 0.0f;
        }
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// The same three numbers, with the constructor that the original calls (tiny_methods.cpp).
struct CUnkThree : public CUnkTriple3 {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0
};

inline CUnkTriple3 Divide(const CUnkTriple3& p_vector, float p_divisor)
{
    return reinterpret_cast<const CUnkTriple3&>(
        reinterpret_cast<const CUnkPoint3&>(p_vector).Unk0x004034c0(p_divisor));
}

// The direction at right angles to both, or zero when they lie along one line; as in camera_turn_along.cpp.
inline CUnkTriple3 UnitCross(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
{
    CUnkTriple3 cross(p_a.m_y * p_b.m_z - p_a.m_z * p_b.m_y, p_a.m_z * p_b.m_x - p_a.m_x * p_b.m_z,
        p_a.m_x * p_b.m_y - p_a.m_y * p_b.m_x);
    float length = cross.Length();
    if (length > 0.000001f) {
        return Divide(cross, length);
    }
    return CUnkThree(0.0f, 0.0f, 0.0f);
}

inline CUnkTriple3 operator-(const CUnkTriple3& p_vector)
{
    return CUnkThree(-p_vector.m_x, -p_vector.m_y, -p_vector.m_z);
}

bool Unk0x00482a30(const float* p_plane, const float* p_point, float p_radius); // leaf_methods_three.cpp

struct CUnkPlane {
    CUnkPlane(const CUnkTriple3& p_normal, const CUnkTriple3& p_point); // 0x0058ef20, shadow_quad_texture.cpp

    CUnkTriple3 m_normal; // 0x00
    float m_distance;     // 0x0c
};

struct CUnkPlaneRow;
bool Unk0x00482960(const CUnkPlane& p_plane, const CUnkPlaneRow& p_row); // view_and_curve_steps.cpp: whether it is there

struct CUnkRecord16;

class CUnkRecords16 {
public:
    void Unk0x004901a0(const CUnkRecord16& p_record); // row_adds_of_records.cpp: adds one
    void Clear() { reinterpret_cast<DaviArray<IniEntry*>*>(this)->Clear(true); }

    void* m_items;  // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

struct CUnkShapeEdge;

class C2DShape {
public:
    bool Unk0x00482400(const CUnkShapeEdge& p_edge); // shape_edge_adding.cpp
    void Unk0x00482640();

    __forceinline bool AllInside(const CUnkPlane& p_edge) const
    {
        const CUnkTriple3* points = &m_points[0];
        for (int i = 0; i < m_points.Count(); i++) {
            CUnkThree point(points[i].m_x, points[i].m_y, 0.0f);
            if (!Unk0x00482a30(&p_edge.m_normal.m_x, &point.m_x, 0.01f)) {
                return false;
            }
        }
        return true;
    }

    // LIKELY 0x00482400 itself, put in place.
    __forceinline bool AddEdge(const CUnkPlane& p_edge)
    {
        if (Unk0x00482960(p_edge, reinterpret_cast<const CUnkPlaneRow&>(m_edges))) {
            return false;
        }
        if (!AllInside(p_edge)) {
            return false;
        }
        m_edges.Unk0x004901a0(reinterpret_cast<const CUnkRecord16&>(p_edge));
        return true;
    }

    char m_unk0x00[0x18];
    CUnkRecords16 m_edges;           // 0x18
    DaviArray<CUnkTriple3> m_points; // 0x24
};

// Tries the line through each pair of points, both ways round. Fewer than four edges are none.
// FUNCTION: KNIGHTRIDER 0x00482640
void C2DShape::Unk0x00482640()
{
    const CUnkTriple3* points = &m_points[0];
    if (m_points.Count() <= 8) {
        return;
    }
    for (int i = 0; i < m_points.Count(); i++) {
        CUnkTriple3 first(points[i].m_x, points[i].m_y, 0.0f);
        for (int j = i + 1; j < m_points.Count(); j++) {
            CUnkTriple3 second(points[j].m_x, points[j].m_y, 0.0f);
            if (first == second) {
                continue;
            }
            CUnkTriple3 along = first - second;
            along.Normalise();
            CUnkTriple3 normal = UnitCross(along, CUnkTriple3(0.0f, 0.0f, 1.0f));
            CUnkPlane edge(normal, first);
            if (!AddEdge(edge)) {
                CUnkTriple3 opposite = -normal;
                CUnkPlane back(opposite, first);
                Unk0x00482400(reinterpret_cast<const CUnkShapeEdge&>(back));
            }
        }
    }
    if (m_edges.m_count < 4) {
        m_edges.Clear();
    }
}
