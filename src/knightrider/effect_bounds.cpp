// The ball in which the trail of an effect is drawn. All names are ours.

#include <math.h>

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVector3 operator+(const CUnkVector3& p_other) const
    {
        return CUnkVector3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkVector3 operator-(const CUnkVector3& p_other) const
    {
        return CUnkVector3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkVector3 operator*(float p_scale) const { return CUnkVector3(m_x * p_scale, m_y * p_scale, m_z * p_scale); }
    float Square() const { return m_x * m_x + m_y * m_y + m_z * m_z; }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTriple3;
extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp

template <class T>
inline const T& Larger(const T& p_a, const T& p_b)
{
    return p_a < p_b ? p_b : p_a;
}

struct CUnkBall {
    CUnkBall() {}
    CUnkBall(const CUnkVector3& p_centre, float p_radius) : m_centre(p_centre), m_radius(p_radius) {}

    void Set(const CUnkVector3& p_centre, float p_radius)
    {
        m_centre = p_centre;
        m_radius = p_radius;
    }

    CUnkVector3 m_centre; // 0x00
    float m_radius;       // 0x0c
};

struct CUnkTrailPoint {
    int m_unk0x00;
    CUnkVector3 m_place; // 0x04
};

class CUnkTrailStep {
public:
    void Unk0x004f8080();

    char m_unk0x00[0x10];
    CUnkTrailPoint* m_points; // 0x10
    int m_count;              // 0x14
    char m_unk0x18[0x24 - 0x18];
    CUnkBall m_ball; // 0x24
};

// The ball around the first and the last point of a trail.
// FUNCTION: KNIGHTRIDER 0x004f8080
void CUnkTrailStep::Unk0x004f8080()
{
    if (m_count == 0) {
        m_ball.Set(reinterpret_cast<const CUnkVector3&>(g_unk0x0065ce60), 0.0f);
    }
    else if (m_count == 1) {
        m_ball.Set(m_points[0].m_place, 1.0f);
    }
    else {
        const CUnkVector3& first = m_points[0].m_place;
        const CUnkVector3& last = m_points[m_count - 1].m_place;
        CUnkVector3 centre = (last + first) * 0.5f;
        float radius = static_cast<float>(sqrt(Larger((last - centre).Square(), (first - centre).Square())));
        m_ball.Set(centre, radius + 2.0f);
    }
}
