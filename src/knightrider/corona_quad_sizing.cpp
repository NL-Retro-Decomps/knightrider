// How large, strong and turned a corona is for one camera. All names are ours.

#include <math.h>

// Three numbers; the name is that of its constructor in tiny_methods.cpp.
struct CUnkThree {
    CUnkThree() {}
    CUnkThree(float p_x, float p_y, float p_z); // 0x0041fcd0

    CUnkThree operator-(const CUnkThree& p_other) const
    {
        return CUnkThree(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkThree operator-() const { return CUnkThree(-m_x, -m_y, -m_z); }
    float Dot(const CUnkThree& p_other) const
    {
        return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z;
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkCoronaTurn {
    CUnkThree Unk0x005b2e00(const CUnkThree& p_point) const;

    float m_entry[3][3]; // 0x00
};

// A value that depends on the angle, on the distance and on its square.
struct CUnkCoronaCurve {
    float m_angleSquare; // 0x00
    float m_angle;       // 0x04
    float m_least;       // 0x08
};

struct CUnkCoronaReach {
    float m_distanceSquare; // 0x00
    float m_distance;       // 0x04
    float m_base;           // 0x08
};

struct CUnkCoronaSource {
    char m_unk0x00[0x60];
    CUnkCoronaTurn m_turn; // 0x60
    CUnkThree m_place; // 0x84
    char m_unk0x90[0xf4 - 0x90];
    CUnkThree m_ahead; // 0xf4
    char m_unk0x100[0x114 - 0x100];
    CUnkCoronaCurve m_sizeByAngle;        // 0x114
    CUnkCoronaCurve m_turnByAngle;        // 0x120
    CUnkCoronaCurve m_strengthByAngle;    // 0x12c
    CUnkCoronaReach m_sizeByDistance;     // 0x138
    CUnkCoronaReach m_turnByDistance;     // 0x144
    CUnkCoronaReach m_strengthByDistance; // 0x150
    float m_leastSize;                    // 0x15c
    float m_leastStrength;                // 0x160
};

struct CUnkCoronaEye {
    char m_unk0x00[0x84];
    CUnkThree m_place; // 0x84
    char m_unk0x90[0x130 - 0x90];
    CUnkThree m_ahead; // 0x130
};

class CUnkCoronaQuadSized {
public:
    void Unk0x00600080();
    void SetSize(float p_size) { m_size = p_size; }
    void SetStrength(float p_strength) { m_strength = p_strength; }

    int m_unk0x00;
    CUnkCoronaSource* m_source; // 0x04
    CUnkCoronaEye* m_eye;       // 0x08
    float m_size;               // 0x0c
    float m_strength;           // 0x10
    float m_angle;              // 0x14
};

extern const float g_unk0x0060e420; // 1.0

// LIKELY pi, which the engine works out at the start.
// GLOBAL: KNIGHTRIDER 0x0065cca0
float g_unk0x0065cca0;

static inline float SafeAcos(float p_value)
{
    if (-1.0f < p_value) {
        if (p_value < g_unk0x0060e420) {
            return (float) acos(p_value);
        }
        return 0.0f;
    }
    return g_unk0x0065cca0;
}

// FUNCTION: KNIGHTRIDER 0x00600080
void CUnkCoronaQuadSized::Unk0x00600080()
{
    CUnkThree way;
    way = m_eye->m_place - m_source->m_place;
    float square = way.Dot(way);
    float distance = (float) sqrt(square);
    way = m_source->m_turn.Unk0x005b2e00(m_source->m_ahead);
    way = -way;
    float cosine = way.Dot(m_eye->m_ahead);
    float angle = SafeAcos(cosine);
    CUnkCoronaSource* source = m_source;
    m_strength = (angle * source->m_strengthByAngle.m_angleSquare + source->m_strengthByAngle.m_angle) * angle
        + distance * source->m_strengthByDistance.m_distance + square * source->m_strengthByDistance.m_distanceSquare
        + source->m_strengthByDistance.m_base + source->m_strengthByAngle.m_least;
    m_size = (angle * source->m_sizeByAngle.m_angleSquare + source->m_sizeByAngle.m_angle) * angle
        + distance * source->m_sizeByDistance.m_distance + square * source->m_sizeByDistance.m_distanceSquare
        + source->m_sizeByDistance.m_base + source->m_sizeByAngle.m_least;
    m_angle = (angle * source->m_turnByAngle.m_angleSquare + source->m_turnByAngle.m_angle) * angle
        + distance * source->m_turnByDistance.m_distance + square * source->m_turnByDistance.m_distanceSquare
        + source->m_turnByDistance.m_base + source->m_turnByAngle.m_least + 0.7853981633974483f;
    if (source->m_leastStrength > m_strength) {
        SetStrength(source->m_leastStrength);
    }
    if (source->m_leastSize > m_size) {
        SetSize(source->m_leastSize);
    }
}
