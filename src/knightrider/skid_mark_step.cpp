// Whether a skid mark needs a new piece. The names are ours.

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkMarkPoint {
    CUnkMarkPoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkMarkPoint operator-(const CUnkMarkPoint& p_other) const
    {
        return CUnkMarkPoint(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    float Squared() const { return m_x * m_x + m_y * m_y + m_z * m_z; }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkMarkGeometry {
    char m_unk0x00[0x1c];
    CUnkMarkPoint* m_points; // 0x1c
};

struct CUnkMarkShape {
    char m_unk0x00[0xe8];
    CUnkMarkGeometry* m_geometry; // 0xe8
};

// CDaviGameObjectSkidMark (davi_game_object_skidmark.h).
class CUnkSkidMarkPoints {
public:
    bool Unk0x00500a90() const;

    char m_unk0x00[0xc4];
    CUnkMarkShape* m_shape; // 0xc4
    char m_unk0xc8[0xcc - 0xc8];
    int m_last; // 0xcc: the number of the left one of the last two points
    char m_unk0xd0[0x108 - 0xd0];
    float m_step; // 0x108
};

// The last two points move with the wheel. A new piece is needed when one of them is far enough from the one before it,
// and the two distances are not nearly the same.
// FUNCTION: KNIGHTRIDER 0x00500a90
bool CUnkSkidMarkPoints::Unk0x00500a90() const
{
    if (m_last >= 2) {
        const CUnkMarkPoint* points = m_shape->m_geometry->m_points;
        float step = (m_step * m_step);
        float least = step * 0.8f;
        CUnkMarkPoint rightGap = points[m_last + 1] - points[m_last - 1];
        CUnkMarkPoint leftGap = points[m_last] - points[m_last - 2];
        float right = rightGap.Squared();
        float left = leftGap.Squared();
        if (right < least && left < least) {
            return false;
        }
        if (fabs(right - left) > step * 0.25f) {
            return true;
        }
        if (static_cast<float>(fabs(right / left - g_unk0x0060e420)) > 0.1f) {
            return true;
        }
    }
    return false;
}
