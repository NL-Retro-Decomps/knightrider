// Which way a vehicle joins the road. The names are ours.

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkTriple3 operator-() const { return CUnkTriple3(-m_x, -m_y, -m_z); }

    // Found by trying: only with two doubles does the compiler keep both in registers as the original does.
    float Length() const
    {
        double y = m_y;
        double z = m_z;
        return static_cast<float>(sqrt(m_x * m_x + (y * y + z * z)));
    }

    // One long, or nothing at all when it is too short.
    void Unitize()
    {
        float length = Length();
        if (length > 0.000001f) {
            float scale = g_unk0x0060e420 / length;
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

// A point of a road, with the ones beside it.
struct CUnkRoadPoint {
    char m_unk0x00[0x0c];
    CUnkRoadPoint* m_next; // 0x0c
    char m_unk0x10[0x18 - 0x10];
    CUnkRoadPoint* m_previous; // 0x18
    char m_unk0x1c[0x20 - 0x1c];
    int m_side;          // 0x20
    CUnkTriple3 m_place; // 0x24
};

struct CUnkRoadBody {
    char m_unk0x00[0x228];
    CUnkTriple3 m_ahead; // 0x228
    char m_unk0x234[0x254 - 0x234];
    CUnkRoadPoint* m_point; // 0x254
};

struct CUnkRoadSlot {
    char m_unk0x00[0x08];
    CUnkRoadBody* m_body; // 0x08
};

class CUnkEngineUser {
public:
    void* Unk0x0050e040(void* p_owner); // leaf_methods_three.cpp: 1 when the grid does not turn, otherwise 0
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

static inline int Side(const CUnkGridOwner* p_owner, const CUnkRoadUser* p_user)
{
    return reinterpret_cast<int>(reinterpret_cast<CUnkEngineUser*>(const_cast<CUnkRoadUser*>(p_user))
                                     ->Unk0x0050e040(const_cast<CUnkGridOwner*>(p_owner)));
}

#pragma auto_inline(off)
// The direction of the road where a vehicle is; the other way round when that is not its side.
// FUNCTION: KNIGHTRIDER 0x00526f30
CUnkTriple3 CUnkRoadChooser::Unk0x00526f30(const CUnkGridOwner* p_owner, const CUnkRoadUser* p_user)
{
    CUnkTriple3 way(0.0f, 0.0f, 0.0f);
    CUnkRoadPoint* point = p_user->m_slot->m_body->m_point;
    if (point) {
        if (point->m_next) {
            way = point->m_next->m_place - point->m_place;
        }
        else if (point->m_previous) {
            way = point->m_place - point->m_previous->m_place;
        }
        int side = point->m_side;
        if (side != Side(p_owner, p_user)) {
            way = -way;
        }
        way.Unitize();
    }
    return way;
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
