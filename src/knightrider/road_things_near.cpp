// Collects what stands near a place along the road. The names are ours.

#include "davi_array.h"

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator+(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

class CUnk0x00482b70 {
public:
    bool Unk0x00482b70(const float* p_center, float p_radius); // small_methods2.cpp
};

struct CUnkRoadThing {
    bool Near(const CUnkTriple3& p_center, float p_radius) { return m_area.Unk0x00482b70(&p_center.m_x, p_radius); }

    char m_unk0x00[0x08];
    void* m_shown;         // 0x08
    char m_unk0x0c[0x10 - 0x0c];
    CUnk0x00482b70 m_area; // 0x10
};

struct CUnkRoadPoint {
    int Take(void** p_found, bool p_both)
    {
        int count = 1;
        p_found[0] = m_first;
        if (p_both) {
            p_found[1] = m_second;
            count = 2;
        }
        return count;
    }

    char m_unk0x00[0x28];
    DaviArray<CUnkRoadThing*> m_things; // 0x28
    char m_unk0x34[0x5c - 0x34];
    void* m_second; // 0x5c: what is shown of the point, of two parts
    void* m_first;  // 0x60
};

struct CUnkFollowState {
    char m_unk0x00[0x08];
    int m_index; // 0x08
};

template <class T>
inline const T& Least(const T& p_first, const T& p_second)
{
    return p_second > p_first ? p_first : p_second;
}

class CUnkRoadFollower {
public:
    int Unk0x004ae240(const CUnkTriple3& p_place, int p_index); // race_position_start.cpp: the nearest point

    void Unk0x004af010(const CUnkTriple3& p_center, const CUnkTriple3& p_offset, float p_radius, unsigned int p_most,
        void** p_found, unsigned int& p_count, const CUnkFollowState* p_state);

    void Unk0x004af150(const CUnkTriple3& p_center, const CUnkTriple3& p_offset, float p_radius, unsigned int p_most,
        void** p_found, unsigned int& p_count, const CUnkFollowState* p_state);

    CUnkRoadPoint* Around(int p_index) { return m_points[(p_index + m_points.Count() * 10) % m_points.Count()]; }

    char m_unk0x00[0x08];
    DaviArray<CUnkRoadPoint*> m_points; // 0x08
    char m_unk0x14[0x24 - 0x14];
    int m_unk0x24; // 0x24
    char m_unk0x28[0xb7 - 0x28];
    bool m_inParts; // 0xb7
    void* m_whole;  // 0xb8
};

// Looks at five points of the road before the nearest one and five after it. The road goes round.
// FUNCTION: KNIGHTRIDER 0x004af010
void CUnkRoadFollower::Unk0x004af010(const CUnkTriple3& p_center, const CUnkTriple3& p_offset, float p_radius,
    unsigned int p_most, void** p_found, unsigned int& p_count, const CUnkFollowState* p_state)
{
    int index = p_state->m_index;
    int nearest = Unk0x004ae240(p_center + p_offset, index);
    int reach = Least(5, m_points.Count());
    p_count = 0;
    for (int i = -reach; p_count < p_most && i <= reach; i++) {
        DaviArray<CUnkRoadThing*>& things =
            m_points[(i + m_points.Count() * 10 + nearest) % m_points.Count()]->m_things;
        for (int j = 0; p_count < p_most && j < things.Count(); j++) {
            if (things[j]->Near(p_center, p_radius)) {
                p_found[p_count] = things[j]->m_shown;
                p_count++;
            }
        }
    }
}

// Collects what is shown of the road: all of it, or the nearest point with the one before it and the one after it.
// Does not match yet: the original works out the place of the point before and that of the one after separately.
// FUNCTION: KNIGHTRIDER 0x004af150
void CUnkRoadFollower::Unk0x004af150(const CUnkTriple3& p_center, const CUnkTriple3& p_offset, float p_radius,
    unsigned int p_most, void** p_found, unsigned int& p_count, const CUnkFollowState* p_state)
{
    if (!m_unk0x24) {
        p_count = 0;
        return;
    }
    if (!m_inParts) {
        p_found[0] = m_whole;
        p_count = 1;
        return;
    }
    int index = p_state->m_index;
    int nearest = Unk0x004ae240(p_center + p_offset, index);
    CUnkRoadPoint* points[3];
    points[0] = Around(nearest - 1);
    points[1] = m_points[nearest];
    points[2] = Around(nearest + 1);
    p_count = 0;
    for (int i = 0; i < 3; i++) {
        p_count += points[i]->Take(p_found + p_count, i == 0);
    }
}
