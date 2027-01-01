// Where a particle starts: somewhere in the cone of its system. The first 25 places are kept, after that one of them is
// taken again. All names are ours.

#include <math.h>

float Unk0x004de9a0(float p_from, float p_to); // a random number
int Unk0x004de960(int p_from, int p_to);       // a random number

static inline float Radians(float p_degrees)
{
    return p_degrees * 0.0174532924f;
}

struct CUnkVector {
    float m_x;
    float m_y;
    float m_z;
};

class CUnkTurnedSystem {
public:
    void Unk0x004e60a0(CUnkVector* p_point);

    char m_unk0x00[0xc8];
    CUnkVector m_right; // 0xc8
    CUnkVector m_up;    // 0xd4
    char m_unk0xe0[0xe8 - 0xe0];
    CUnkVector m_ahead; // 0xe8
    char m_unk0xf4[0x1f4 - 0xf4];
    float m_angleFrom; // 0x1f4: in degrees
    float m_angleTo;   // 0x1f8
    char m_unk0x1fc[0x24c - 0x1fc];
    float m_distanceFrom; // 0x24c
    float m_distanceTo;   // 0x250
    char m_unk0x254[0x2ac - 0x254];
    CUnkVector m_places[25]; // 0x2ac
    int m_count;             // 0x3d8
};

// Does not match yet: the address of the place is loaded two instructions earlier than in the original.
// FUNCTION: KNIGHTRIDER 0x004e60a0
void CUnkTurnedSystem::Unk0x004e60a0(CUnkVector* p_point)
{
    if (m_count < 25) {
        CUnkVector v;
        float angle = Radians(Unk0x004de9a0(m_angleFrom, m_angleTo));
        float distance = Unk0x004de9a0(m_distanceFrom, m_distanceTo);
        float c = cos(angle);
        v.m_y = distance * c;
        float radius = tan(angle) * v.m_y;
        float turn = Radians(Unk0x004de9a0(0.0f, 360.0f));
        v.m_x = cos(turn) * radius;
        v.m_z = sin(turn) * radius;
        p_point->m_x = v.m_z * m_right.m_x + v.m_x * m_up.m_x + v.m_y * m_ahead.m_x;
        p_point->m_y = v.m_z * m_right.m_y + v.m_x * m_up.m_y + v.m_y * m_ahead.m_y;
        p_point->m_z = v.m_z * m_right.m_z + v.m_x * m_up.m_z + v.m_y * m_ahead.m_z;
        m_places[m_count] = *p_point;
        m_count++;
    }
    else {
        *p_point = m_places[Unk0x004de960(0, 24)];
    }
}
