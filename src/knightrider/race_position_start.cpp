// Putting what follows the road at the place of a vehicle. All names are ours.

#include "davi_array.h"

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

struct CUnkFollowPoint {
    char m_unk0x00[0x18];
    bool m_passed; // 0x18
    bool m_ahead;  // 0x19
};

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

    char m_unk0x00[0x08];
    DaviArray<CUnkFollowPoint*> m_points; // 0x08
    DaviArray<CUnkFollowRow> m_rows;      // 0x14
    char m_unk0x20[0x80 - 0x20];
    CUnkTriple3 m_unk0x80;
    CUnkTriple3 m_unk0x8c;
    int m_unk0x98;
    int m_index; // 0x9c
    int m_unk0xa0;
    int m_last; // 0xa4
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004ae240
int CUnkRoadFollower::Unk0x004ae240(const CUnkTriple3& p_place, int p_index)
{
    return 0;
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
