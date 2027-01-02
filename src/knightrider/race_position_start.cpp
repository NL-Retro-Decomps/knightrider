// Putting what follows the road at the place of a vehicle. All names are ours.

#include "davi_array.h"

#include <float.h>

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp

struct CUnkFollowedVehicle {
    char m_unk0x00[0x84];
    CUnkTriple3 m_unk0x84;
    char m_unk0x90[0x130 - 0x90];
    CUnkTriple3 m_unk0x130;
};

struct CUnkFollowState {
    char m_unk0x00[0x08];
    int m_index; // 0x08
};

// A difference, as the two calls below give it.
struct CUnkVector3 {
    float Unk0x004ae1a0() const;                          // leaf_methods_two.cpp: the square of the length
    float Unk0x0044bc00(const CUnkTriple3& p_other) const; // the engine's: the product of two vectors

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkPoint3 {
    CUnkPoint3 Unk0x00402e80(const CUnkPoint3& p_other) const; // small_arrays.cpp: the difference

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // tiny_methods.cpp

    float m_a;
    float m_b;
    float m_c;
};

struct CUnkFollowPoint {
    char m_unk0x00[0x08];
    CUnkTriple3 m_place; // 0x08
    char m_unk0x14[0x18 - 0x14];
    bool m_passed; // 0x18
    bool m_ahead;  // 0x19
    char m_unk0x1a[0x50 - 0x1a];
    CUnkTriple3 m_direction; // 0x50
};

struct CUnkFollowRange {
    int m_first;
    int m_last;
};

// A part of the road that has ranges of points of its own, LIKELY a side road.
struct CUnkFollowBranch {
    bool Has(int p_index) const
    {
        for (int i = 0; i < m_ranges.Count(); i++) {
            if (p_index >= m_ranges[i].m_first && p_index <= m_ranges[i].m_last) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x00[0x08];
    DaviArray<CUnkFollowRange> m_ranges; // 0x08
};

static inline float SquaredDistance(const CUnkTriple3& p_from, const CUnkTriple3& p_to)
{
    CUnkVector3 apart = reinterpret_cast<const CUnkVector3&>(
        reinterpret_cast<const CUnkPoint3&>(p_from).Unk0x00402e80(reinterpret_cast<const CUnkPoint3&>(p_to)));
    return apart.Unk0x004ae1a0();
}

// How far a place is past a point, along the direction of that point.
static inline float Past(const CUnkTriple3& p_place, const CUnkFollowPoint* p_point)
{
    CUnkVector3 apart = reinterpret_cast<const CUnkVector3&>(CUnkThree(p_place.m_x - p_point->m_place.m_x,
        p_place.m_y - p_point->m_place.m_y, p_place.m_z - p_point->m_place.m_z));
    return apart.Unk0x0044bc00(p_point->m_direction);
}

struct CUnkFollowPart {
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
};

struct CUnkFollowRow {
    CUnkFollowPart* m_part; // 0x00
    char m_unk0x04[0x0c];
};

class CUnkRoadFollower {
public:
    int Unk0x004ae240(const CUnkTriple3& p_place, int p_index);
    void Unk0x004afcf0(const CUnkFollowedVehicle* p_vehicle, CUnkFollowState* p_state);

    // The point that is the closest, or -1 when there are none.
    int Nearest(const CUnkTriple3& p_place) const
    {
        int nearest = -1;
        float least = FLT_MAX;
        for (int i = 0; i < m_points.Count(); i++) {
            float distance = SquaredDistance(p_place, m_points[i]->m_place);
            if (nearest == -1 || distance < least) {
                least = distance;
                nearest = i;
            }
        }
        return nearest;
    }

    char m_unk0x00[0x08];
    DaviArray<CUnkFollowPoint*> m_points; // 0x08
    DaviArray<CUnkFollowRow> m_rows;      // 0x14
    char m_unk0x20[0x3c - 0x20];
    DaviArray<CUnkFollowBranch*> m_branches; // 0x3c
    char m_unk0x48[0x80 - 0x48];
    CUnkTriple3 m_unk0x80;
    CUnkTriple3 m_unk0x8c;
    int m_unk0x98;
    int m_index; // 0x9c
    int m_unk0xa0;
    int m_last; // 0xa4
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0044bc00
// CUnkVector3::Unk0x0044bc00

float CUnkVector3::Unk0x0044bc00(const CUnkTriple3& p_other) const
{
    return 0.0f;
}

// The point of the road that a place has passed last, when the last time it was p_index. It walks along the ring of points
// from there, forward or back, until the place is on the other side. Without an earlier point, on a branch, or when the
// walk finds nothing, it is the nearest one.
// FUNCTION: KNIGHTRIDER 0x004ae240
int CUnkRoadFollower::Unk0x004ae240(const CUnkTriple3& p_place, int p_index)
{
    if (p_index == -1) {
        return Nearest(p_place);
    }
    int i;
    for (i = 0; i < m_branches.Count(); i++) {
        if (m_branches[i]->Has(p_index)) {
            return Nearest(p_place);
        }
    }
    int step = Past(p_place, m_points[p_index]) < 0.0f ? -1 : 1;
    for (i = 0; i < m_points.Count(); i++) {
        p_index = (p_index + step + m_points.Count() * 10) % m_points.Count();
        if (Past(p_place, m_points[p_index]) < 0.0f) {
            if (step == 1) {
                return (p_index - 1 + m_points.Count() * 10) % m_points.Count();
            }
        }
        else if (step == -1) {
            return p_index;
        }
    }
    return Nearest(p_place);
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004afcf0
void CUnkRoadFollower::Unk0x004afcf0(const CUnkFollowedVehicle* p_vehicle, CUnkFollowState* p_state)
{
    int index = p_state->m_index;
    index = Unk0x004ae240(p_vehicle->m_unk0x84, index);
    m_index = index;
    p_state->m_index = index;
    m_unk0x80 = p_vehicle->m_unk0x130;
    m_unk0x8c = g_unk0x0065ce60;
    m_unk0x98 = 0;
    m_unk0xa0 = 0;
    m_last = m_points.Count() - 1;
    int i;
    for (i = 0; i < m_points.Count(); i++) {
        CUnkFollowPoint* point = m_points[i];
        if (point->m_passed) {
            point->m_passed = false;
            point->m_ahead = true;
        }
    }
    for (i = 0; i < m_rows.Count(); i++) {
        m_rows[i].m_part->m_flags &= 0xfffe;
    }
}
