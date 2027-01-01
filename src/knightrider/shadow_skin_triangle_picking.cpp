// Picks the triangles of a shadow that lie at the edge between two planes. CShadowSkinTriangles is the program's name
// (from its RTTI, vtable 0x00612988), and LIKELY the class of this function: it has the same two members. The other
// names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

#include <math.h>

class CLeaf0x004023f0 {
public:
    float Unk0x004023f0(); // leaf_getters_100c.cpp: the length
};

// Three numbers, with the constructor that the original calls (tiny_methods.cpp).
struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0

    float m_a; // 0x00
    float m_b; // 0x04
    float m_c; // 0x08
};

struct CUnkTriple3 {
    CUnkTriple3() {}
    __forceinline CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    __forceinline CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    __forceinline void operator+=(const CUnkTriple3& p_other)
    {
        m_x += p_other.m_x;
        m_y += p_other.m_y;
        m_z += p_other.m_z;
    }
    __forceinline void operator*=(float p_factor)
    {
        m_x *= p_factor;
        m_y *= p_factor;
        m_z *= p_factor;
    }
    // Written in steps, in the order of the original (found by trying).
    float Dot(const CUnkTriple3& p_other) const
    {
        float sum = m_z * p_other.m_z;
        sum += m_x * p_other.m_x;
        sum += m_y * p_other.m_y;
        return sum;
    }
    float SquaredLength() const { return m_x * m_x + m_y * m_y + m_z * m_z; }
    __forceinline CUnkTriple3 Cross(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_y * p_other.m_z - m_z * p_other.m_y, m_z * p_other.m_x - m_x * p_other.m_z,
            m_x * p_other.m_y - m_y * p_other.m_x);
    }
    // Makes the length 1, and gives the length that it had.
    __forceinline float Unitize()
    {
        float length = reinterpret_cast<CLeaf0x004023f0*>(this)->Unk0x004023f0();
        if (length > 1e-6f) {
            float part = 1.0f / length;
            m_x *= part;
            m_y *= part;
            m_z *= part;
        }
        else {
            length = 0.0f;
            m_x = 0.0f;
            m_y = 0.0f;
            m_z = 0.0f;
        }
        return length;
    }

    float m_x;
    float m_y;
    float m_z;
};

// The way from the second point to the first, made by the constructor that is called.
static __forceinline CUnkTriple3 Between(const CUnkTriple3& p_to, const CUnkTriple3& p_from)
{
    return reinterpret_cast<const CUnkTriple3&>(
        CUnkThree(p_to.m_x - p_from.m_x, p_to.m_y - p_from.m_y, p_to.m_z - p_from.m_z));
}

class CDaviIniFile;

// The linker kept one copy for all rows of pointers, and of numbers.
template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item); // row_appends.cpp
};

struct CUnkNumberRow {
    void Add(int p_number)
    {
        reinterpret_cast<DaviArray<CDaviIniFile*>*>(this)->Add(reinterpret_cast<CDaviIniFile* const&>(p_number));
    }

    int* m_items;   // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// The corners of triangles, three for each.
class CUnkTrianglePoints : public CDaviRC {
public:
    DaviArray<CUnkTriple3> m_points; // 0x08
};

class CShadowSkinTriangles : public CDaviRC {
public:
    void Unk0x004b2b90(CUnkTrianglePoints* p_triangles, const CUnkTriple3& p_firstPlace, const CUnkTriple3& p_firstWay,
        const CUnkTriple3& p_secondPlace, const CUnkTriple3& p_secondWay);

    CUnkNumberRow m_firstCorners;               // 0x08: for each picked triangle, the index of its first corner
    CDaviRCPtr<CUnkTrianglePoints> m_triangles; // 0x14
};

// Keeps the index of the first corner of each triangle that has a corner in front of the one plane and not in front of
// the other, in the ways that the last loop tells.
// Does not match yet: the original adds the row and the offset of a corner in the other order in the two inner loops.
// FUNCTION: KNIGHTRIDER 0x004b2b90
void CShadowSkinTriangles::Unk0x004b2b90(CUnkTrianglePoints* p_triangles, const CUnkTriple3& p_firstPlace,
    const CUnkTriple3& p_firstWay, const CUnkTriple3& p_secondPlace, const CUnkTriple3& p_secondWay)
{
    m_triangles = p_triangles;
    const DaviArray<CUnkTriple3>& points = m_triangles->m_points;
    for (int i = 0; i < points.Count(); i += 3) {
        CUnkTriple3 side = points[i + 1] - points[i];
        CUnkTriple3 next = points[i + 2] - points[i + 1];
        CUnkTriple3 normal;
        normal = side.Cross(next);
        float size = normal.Unitize();
        // Large triangles that are upright do not count (LIKELY z is up).
        if (static_cast<float>(fabs(normal.m_z)) < 0.3f && size * 0.5f > 100.0f) {
            continue;
        }

        CUnkTriple3 middle(0.0f, 0.0f, 0.0f);
        float reach = 0.0f;
        bool front[2][3];
        int j;
        for (j = 0; j < 3; j++) {
            middle += points[i + j];
            const CUnkTriple3& point = points[i + j];
            CUnkTriple3 fromFirst = point - p_firstPlace;
            CUnkTriple3 fromSecond = Between(point, p_secondPlace);
            front[0][j] = fromFirst.Dot(p_firstWay) >= 0.0f;
            front[1][j] = fromSecond.Dot(p_secondWay) >= 0.0f;
        }
        middle *= 1.0f / 3.0f;
        for (j = 0; j < 3; j++) {
            CUnkTriple3 way = Between(points[i + j], middle);
            float distance = way.SquaredLength();
            if (distance > reach) {
                reach = distance;
            }
        }
        CUnkTriple3 way = Between(middle, p_firstPlace);
        if (way.SquaredLength() > reach + 6250000.0f) {
            continue;
        }
        for (j = 0; j < 3; j++) {
            int next = (j + 1) % 3;
            if (front[0][j] && !front[1][j]) {
                m_firstCorners.Add(i);
                break;
            }
            if ((!front[0][j] && front[1][next]) || (front[1][j] && !front[0][next])) {
                m_firstCorners.Add(i);
                break;
            }
        }
    }
}
