// A battle vehicle puts something above its target, turned only about the upright axis. CBattleVehicle is the
// game's name; the other names are ours.

#include <math.h>

#pragma auto_inline(off)

struct CUnkAbovePlace {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkAboveTurn {
    float m_entries[9];

    void Unk0x005b2ba0(float p_angle);
};

struct CUnkAboveTarget {
    char m_unk0x00[0x60];
    CUnkAboveTurn m_turn;   // 0x60
    CUnkAbovePlace m_place; // 0x84
};

struct CUnkAboveShape {
    char m_unk0x00[0x28];
    float m_radius; // 0x28
};

struct CUnkAboveModel {
    char m_unk0x00[0x60];
    CUnkAboveShape* m_shape; // 0x60
};

class CUnkAboveShown {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void Unk0x14(const CUnkAbovePlace* p_place, const CUnkAboveTurn* p_turn);
};

struct CUnkAboveHolder {
    char m_unk0x00[0x14];
    CUnkAboveShown* m_shown; // 0x14
};

class CBattleVehicle {
public:
    void Unk0x0043a080(int p_unk0, int p_unk1, int p_unk2);

    CUnkAboveTarget* Target() const { return m_hasTarget ? m_target : 0; }

    char m_unk0x00[0x34];
    CUnkAboveModel* m_model; // 0x34
    char m_unk0x38[0x94 - 0x38];
    bool m_hasTarget;          // 0x94
    CUnkAboveTarget* m_target; // 0x98
    char m_unk0x9c[0xc4 - 0x9c];
    CUnkAboveHolder* m_above; // 0xc4
};

// FUNCTION: KNIGHTRIDER 0x0043a080
void CBattleVehicle::Unk0x0043a080(int p_unk0, int p_unk1, int p_unk2)
{
    CUnkAboveTurn turn = Target()->m_turn;
    turn.Unk0x005b2ba0((float) atan2(turn.m_entries[1], turn.m_entries[0]));

    CUnkAbovePlace place = Target()->m_place;
    place.m_z += m_model->m_shape->m_radius * 2.0f;
    m_above->m_shown->Unk0x14(&place, &turn);
}

// STUB: KNIGHTRIDER 0x005b2ba0
void CUnkAboveTurn::Unk0x005b2ba0(float p_angle)
{
}
