// Bending a list of points. CEffectDeformerBend is the game's name (from its RTTI); the other names are ours.

#include <math.h>

struct CUnkPoint3 {
    float x;
    float y;
    float z;
};

class CUnkBend {
public:
    // Matched in leaf_methods_nine.cpp, one per axis.
    void Unk0x004ef240(CUnkPoint3& p_out, const CUnkPoint3& p_point) const;
    void Unk0x004ef2d0(CUnkPoint3& p_out, const CUnkPoint3& p_point) const;
    void Unk0x004ef360(CUnkPoint3& p_out, const CUnkPoint3& p_point) const;
};

class CEffectDeformerBend : public CUnkBend {
public:
    bool Unk0x004ef030(int p_count, CUnkPoint3* p_out, const CUnkPoint3* p_points);

    char m_unk0x00[0xd4];
    float m_low[3];  // 0xd4
    float m_high[3]; // 0xe0
    char m_unk0xec[0x108 - 0xec];
    int m_axis;     // 0x108
    float m_angle;  // 0x10c
    float m_radius; // 0x110
    bool m_changed; // 0x114
};

// FUNCTION: KNIGHTRIDER 0x004ef030
bool CEffectDeformerBend::Unk0x004ef030(int p_count, CUnkPoint3* p_out, const CUnkPoint3* p_points)
{
    float length = 0.0f;
    switch (m_axis) {
    case 2:
        length = m_high[2] - m_low[2];
        break;
    case 1:
        length = m_high[1] - m_low[1];
        break;
    case 0:
        length = m_high[0] - m_low[0];
        break;
    }
    if (fabs(m_angle) < 0.0001) {
        m_radius = 0.0f;
    }
    else {
        m_radius = length / m_angle;
    }
    int i;
    switch (m_axis) {
    case 2:
        for (i = 0; i < p_count; i++) {
            Unk0x004ef360(p_out[i], p_points[i]);
        }
        break;
    case 1:
        for (i = 0; i < p_count; i++) {
            Unk0x004ef2d0(p_out[i], p_points[i]);
        }
        break;
    case 0:
        for (i = 0; i < p_count; i++) {
            Unk0x004ef240(p_out[i], p_points[i]);
        }
        break;
    }
    m_changed = false;
    return true;
}
