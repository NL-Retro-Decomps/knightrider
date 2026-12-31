// Gives a polygon its points and the plane they lie in. CDaviNiPolygon is the game's name (from its RTTI), the others
// are ours.

#include <math.h>
#include <string.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

// The locals for the third values are LIKELY not the original's: with them the floating-point stack is used as there.
struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;

    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        CUnkTriple3 r;
        r.m_x = m_x - p_other.m_x;
        r.m_y = m_y - p_other.m_y;
        float z = m_z - p_other.m_z;
        r.m_z = z;
        return r;
    }
    CUnkTriple3 operator*(float p_scale) const
    {
        return CUnkTriple3(m_x * p_scale, m_y * p_scale, m_z * p_scale);
    }
    void SetCross(const CUnkTriple3& p_first, const CUnkTriple3& p_second)
    {
        m_x = p_first.m_y * p_second.m_z - p_first.m_z * p_second.m_y;
        float az = p_second.m_z;
        m_y = p_first.m_z * p_second.m_x - p_first.m_x * az;
        m_z = p_first.m_x * p_second.m_y - p_first.m_y * p_second.m_x;
    }
    float Length() const
    {
        float square = m_x * m_x + m_y * m_y + m_z * m_z;
        float length = (float) sqrt(square);
        return length;
    }
    void Normalize()
    {
        float length = Length();
        if (length > 0.000001f) {
            *this = *this * (g_unk0x0060e420 / length);
        }
        else {
            *this = CUnkTriple3(0.0f, 0.0f, 0.0f);
        }
    }
};

struct CUnkPoolEntry12;
CUnkPoolEntry12* Unk0x00602d50(int p_count); // leaf_methods_one.cpp

// A plane, through a point and across a direction.
class CUnkPlane {
public:
    CUnkPlane(const CUnkTriple3& p_normal, const CUnkTriple3& p_point); // at 0x0058ef20

    CUnkTriple3 m_normal; // 0x00
    float m_distance;           // 0x0c
};

class CDaviNiPolygon {
public:
    void Unk0x00602dc0(const CUnkTriple3* p_points, unsigned short p_count);

    char m_unk0x00[0x08];
    CUnkTriple3* m_points; // 0x08
    unsigned short m_count;      // 0x0c
    CUnkPlane m_plane;    // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00602dc0
void CDaviNiPolygon::Unk0x00602dc0(const CUnkTriple3* p_points, unsigned short p_count)
{
    m_count = p_count;
    m_points = reinterpret_cast<CUnkTriple3*>(Unk0x00602d50(m_count));
    memcpy(m_points, p_points, m_count * sizeof(CUnkTriple3));
    CUnkTriple3 normal;
    normal.SetCross(m_points[1] - m_points[0], m_points[2] - m_points[0]);
    normal.Normalize();
    m_plane = CUnkPlane(normal, m_points[0]);
}
