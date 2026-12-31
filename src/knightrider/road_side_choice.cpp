// Which way a vehicle joins the road. The names are ours.

#include <math.h>

struct CUnkTriple3 {
    CUnkTriple3() {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

class CUnk0x005323b0 {
public:
    bool Unk0x005323b0(); // trivial_methods.cpp
};

struct CUnkGrid {
    char m_unk0x00[0x58];
    CUnk0x005323b0* m_turn; // 0x58
};

struct CUnkGridOwner {
    char m_unk0x00[0x0c];
    CUnkGrid* m_grid; // 0x0c
};

bool Unk0x004de9d0(); // forwards_by_member.cpp

struct CUnkRoadBody {
    char m_unk0x00[0x228];
    CUnkTriple3 m_ahead; // 0x228
};

struct CUnkRoadSlot {
    char m_unk0x00[0x08];
    CUnkRoadBody* m_body; // 0x08
};

struct CUnkRoadUser {
    char m_unk0x00[0xdc];
    CUnkRoadSlot* m_slot; // 0xdc
};

class CUnkRoadChooser {
public:
    void* Unk0x00526f00(const CUnkGridOwner* p_owner, int p_index); // tiny_methods3.cpp
    int Unk0x00526e10(float p_limit, const CUnkGridOwner* p_owner);
    CUnkTriple3 Unk0x00526f30(const CUnkGridOwner* p_owner, const CUnkRoadUser* p_user);
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00526f30
CUnkTriple3 CUnkRoadChooser::Unk0x00526f30(const CUnkGridOwner* p_owner, const CUnkRoadUser* p_user)
{
    return CUnkTriple3();
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00526e10
int CUnkRoadChooser::Unk0x00526e10(float p_limit, const CUnkGridOwner* p_owner)
{
    const CUnkRoadUser* user = static_cast<const CUnkRoadUser*>(Unk0x00526f00(p_owner, 0));
    CUnkTriple3 way;
    way = Unk0x00526f30(p_owner, user);
    const CUnkTriple3& ahead = user->m_slot->m_body->m_ahead;
    float along = way.m_x * ahead.m_x + way.m_y * ahead.m_y + way.m_z * ahead.m_z;
    if (static_cast<float>(fabs(along)) > p_limit) {
        if (along > 0.0f) {
            return Unk0x004de9d0() ? 2 : 0;
        }
        return (Unk0x004de9d0() ? 2 : 0) + 1;
    }
    bool side = Unk0x004de9d0();
    bool other = p_owner->m_grid->m_turn->Unk0x005323b0() ? side : !side;
    if (side) {
        return other ? 2 : 0;
    }
    return (other ? 2 : 0) + 1;
}
