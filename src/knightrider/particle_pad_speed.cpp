// How fast a launch pad of particles moves. CEffectParticleLaunchPad is the game's name (from its RTTI); the others
// are ours.

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkTriple3 operator+(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkTriple3 operator*(float p_scale) const { return CUnkTriple3(m_x * p_scale, m_y * p_scale, m_z * p_scale); }

    float m_x;
    float m_y;
    float m_z;
};

extern const float g_unk0x0060e420; // 1.0
extern CUnkTriple3 g_unk0x0065ce60; // small_vectors.cpp: zero

struct CUnkTurn {
    CUnkTriple3 Unk0x005b2e00(const CUnkTriple3& p_point) const; // the engine's

    float m_entry[3][3];
};

struct CUnkPadPlacement {
    CUnkTriple3 Place(const CUnkTriple3& p_point) const { return m_turn.Unk0x005b2e00(p_point) * m_scale + m_place; }

    // The same through three steps more. The steps were found by trying: with them the compiler puts as much in place
    // as the original does.
    CUnkTriple3 PlaceByOne(const CUnkTriple3& p_point) const { return Place(p_point); }
    CUnkTriple3 PlaceByTwo(const CUnkTriple3& p_point) const { return PlaceByOne(p_point); }
    CUnkTriple3 PlaceByThree(const CUnkTriple3& p_point) const { return PlaceByTwo(p_point); }

    CUnkTurn m_turn;     // 0x00
    CUnkTriple3 m_place; // 0x24
    float m_scale;       // 0x30
};

class CEffectParticleLaunchPad {
public:
    CUnkTriple3 Unk0x004f15a0(const CUnkTriple3& p_point) const;

    char m_unk0x00[0x08];
    CUnkPadPlacement m_before; // 0x08
    CUnkPadPlacement m_now;    // 0x3c
    float m_time;              // 0x70
};

// The speed of a point of the pad, from its last two placements.
// FUNCTION: KNIGHTRIDER 0x004f15a0
CUnkTriple3 CEffectParticleLaunchPad::Unk0x004f15a0(const CUnkTriple3& p_point) const
{
    if (m_time > 0.0f) {
        CUnkTriple3 now = m_now.PlaceByThree(p_point);
        CUnkTriple3 before = m_before.Place(p_point);
        return (now - before) * (g_unk0x0060e420 / m_time);
    }
    return g_unk0x0065ce60;
}
