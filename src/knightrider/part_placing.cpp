// Puts one turning part of a vehicle, such as a wheel, in its place. All names are ours.

#include <math.h>

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVector operator+(const CUnkVector& p_other) const
    {
        return CUnkVector(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkVector operator-(const CUnkVector& p_other) const
    {
        return CUnkVector(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTurn {
    CUnkTurn() {}

    CUnkVector Unk0x005b2e00(const CUnkVector& p_point) const; // turns a point
    CUnkTurn Unk0x005b2c70(const CUnkTurn& p_other) const;     // the one after the other
    void Unk0x005b2b60(float p_angle);                         // about the first axis

    float m_entry[3][3]; // 0x00
};

struct CUnkRotatedPart {
    char m_unk0x00[0x2c];
    CUnkTurn m_rotation; // 0x2c
    CUnkVector m_place;  // 0x50
};

struct CUnkPartPlace {
    CUnkVector m_place; // 0x00
    CUnkTurn m_turn;    // 0x0c
    float m_speed;      // 0x30
    char m_unk0x34[0x40 - 0x34];
};

struct CUnkPassedTime {
    int m_unk0x00;
    float m_seconds; // 0x04
};

struct CUnkPartEntry {
    void Unk0x005074a0(void* p_unk, const CUnkTurn& p_rotation, const CUnkPartPlace* p_place, int p_unk2, int p_unk3);

    CUnkRotatedPart* m_part; // 0x00
    int m_index;             // 0x04
    char m_unk0x08[0x40 - 0x08];
    float m_height;      // 0x40: added to the height
    float m_highest;     // 0x44
    float m_lowest;      // 0x48
    float m_speedFactor; // 0x4c: 1 for a part that turns as the place says
    float m_angle;       // 0x50
    CUnkVector m_offset; // 0x54
};

// The first argument is the place of the vehicle, the second the rotation that undoes its own.
// Does not match yet: one `push ecx` stands one instruction earlier than in the original.
// FUNCTION: KNIGHTRIDER 0x005074a0
void CUnkPartEntry::Unk0x005074a0(
    void* p_unk, const CUnkTurn& p_rotation, const CUnkPartPlace* p_place, int p_unk2, int p_unk3)
{
    CUnkTurn turn = p_rotation.Unk0x005b2c70(p_place->m_turn);
    if (m_speedFactor != 1.0f) {
        CUnkTurn back;
        back.Unk0x005b2b60(-static_cast<float>(atan2(turn.m_entry[1][2], turn.m_entry[1][1])));
        turn = turn.Unk0x005b2c70(back);
        float delta = p_place->m_speed;
        delta *= reinterpret_cast<const CUnkPassedTime*>(p_unk3)->m_seconds;
        delta = delta * m_speedFactor;
        m_angle = delta + m_angle;
        CUnkTurn own;
        own.Unk0x005b2b60(-m_angle);
        turn = turn.Unk0x005b2c70(own);
    }
    m_part->m_rotation = turn;
    CUnkVector up(0.0f, 0.0f, m_height);
    CUnkVector place = up + p_rotation.Unk0x005b2e00(p_place->m_place - *static_cast<const CUnkVector*>(p_unk));
    place.m_z = place.m_z > m_highest ? m_highest : (place.m_z < m_lowest ? m_lowest : place.m_z);
    m_part->m_place = place + m_offset;
}
