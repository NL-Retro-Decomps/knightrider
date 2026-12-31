// Small computations with vectors. All names are ours.

#include <math.h>

extern const float g_unk0x0060e420; // 1.0

struct CUnkVec3 {
    CUnkVec3() {}
    CUnkVec3(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float Length() const
    {
        float fy = y;
        float fz = z;
        return static_cast<float>(sqrt(fz * fz + fy * fy + x * x));
    }

    float x;
    float y;
    float z;
};

struct CUnkMovingThing {
    char m_unk0x00[0x228];
    CUnkVec3 m_velocity; // 0x228
};

inline float UnkSpeedOf(const CUnkMovingThing* p_thing)
{
    CUnkVec3 velocity = p_thing->m_velocity;
    float speed = velocity.Length();
    if (speed <= 0.000001f) {
        speed = 0.0f;
    }
    return speed;
}

inline float UnkClamp(const float& p_value, const float& p_low, const float& p_high)
{
    if (p_value > p_high) {
        return p_high;
    }
    if (p_value < p_low) {
        return p_low;
    }
    return p_value;
}

// FUNCTION: KNIGHTRIDER 0x00513fd0
float Unk0x00513fd0(const CUnkMovingThing* p_thing)
{
    return UnkClamp(UnkSpeedOf(p_thing), 0.0f, 55.555557f) * 0.018f;
}

class CUnkDirected {
public:
    CUnkDirected(CUnkVec3 p_direction, int p_unk0x0c, int p_unk0x10);

    CUnkVec3 m_direction; // 0x00
    int m_unk0x0c;        // 0x0c
    int m_unk0x10;        // 0x10
    bool m_unk0x14;       // 0x14
};

// FUNCTION: KNIGHTRIDER 0x0050d940
CUnkDirected::CUnkDirected(CUnkVec3 p_direction, int p_unk0x0c, int p_unk0x10)
{
    CUnkVec3 direction = p_direction;
    float length
        = static_cast<float>(sqrt(direction.x * direction.x + direction.z * direction.z + direction.y * direction.y));
    if (length > 0.000001f) {
        float scale = g_unk0x0060e420 / length;
        direction.x = scale * direction.x;
        direction.y = scale * direction.y;
        direction.z = scale * direction.z;
    }
    else {
        direction.x = 0.0f;
        direction.y = 0.0f;
        direction.z = 0.0f;
    }
    m_unk0x14 = false;
    m_direction = direction;
    m_unk0x0c = p_unk0x0c;
    m_unk0x10 = p_unk0x10;
}
