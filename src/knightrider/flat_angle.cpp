// The angle between two directions, seen from above. The names are ours.

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

static inline float Square(float p_value)
{
    return p_value * p_value;
}

struct CUnkFlatDirection {
    float m_x;
    float m_y;
    float m_z;

    void Normalize()
    {
        float length = (float) sqrt(Square(m_x) + Square(m_y));
        if (length > 0.000001f) {
            float scale = g_unk0x0060e420 / length;
            m_x = m_x * scale;
            m_y = m_y * scale;
        }
        else {
            m_x = 0.0f;
            m_y = 0.0f;
        }
        m_z = 0.0f;
    }
};

// FUNCTION: KNIGHTRIDER 0x0048e290
float Unk0x0048e290(const CUnkFlatDirection& p_from, const CUnkFlatDirection& p_to)
{
    CUnkFlatDirection from = p_from;
    CUnkFlatDirection to = p_to;
    from.Normalize();
    to.Normalize();

    float angle = (float) acos(from.m_x * to.m_x + from.m_y * to.m_y + from.m_z * to.m_z);
    if (from.m_x * to.m_y - from.m_y * to.m_x > 0.0f) {
        return angle > 3.14159265f ? -angle : -angle;
    }
    return angle;
}
