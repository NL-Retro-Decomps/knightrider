// Whether the outline of a shadow turns sharply at one of its points. All names are ours.

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkOutlinePoint {
    CUnkOutlinePoint() {}
    CUnkOutlinePoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkOutlinePoint operator-(const CUnkOutlinePoint& p_other) const
    {
        return CUnkOutlinePoint(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    float Dot(const CUnkOutlinePoint& p_other) const { return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z; }
    float Length() const { return static_cast<float>(sqrt(m_x * m_x + m_y * m_y + m_z * m_z)); }
    void Normalize()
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

class CUnkTakenRing {
public:
    bool Unk0x00603aa0(unsigned short p_index);

    char m_unk0x00[0x08];
    CUnkOutlinePoint* m_points; // 0x08
    unsigned short m_size;      // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00603aa0
bool CUnkTakenRing::Unk0x00603aa0(unsigned short p_index)
{
    unsigned short before = p_index == 0 ? m_size - 1 : p_index - 1;
    CUnkOutlinePoint from = m_points[p_index] - m_points[before];
    CUnkOutlinePoint to = m_points[p_index] - m_points[(p_index + 1) % m_size];
    from.Normalize();
    to.Normalize();
    if (from.Dot(to) < -0.9945f) {
        return true;
    }
    return false;
}
