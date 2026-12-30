// Adding a point to a polygon. CDaviNiPolygon is the game's name (from its RTTI); the rest is ours.

#include <string.h>

struct CUnkPolygonPoint {
    CUnkPolygonPoint() {}

    float m_x;
    float m_y;
    float m_z;
};

class CDaviNiPolygon {
public:
    void Unk0x006039f0(unsigned short p_at, const CUnkPolygonPoint& p_point);

    int m_unk0x00;
    int m_unk0x04;
    CUnkPolygonPoint* m_points; // 0x08
    unsigned short m_count;     // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x006039f0
void CDaviNiPolygon::Unk0x006039f0(unsigned short p_at, const CUnkPolygonPoint& p_point)
{
    CUnkPolygonPoint* points = new CUnkPolygonPoint[m_count + 1];
    memcpy(points, m_points, p_at * sizeof(CUnkPolygonPoint));
    memcpy(points + p_at + 1, m_points + p_at, (m_count - p_at) * sizeof(CUnkPolygonPoint));
    points[p_at] = p_point;
    m_count++;
    delete[] m_points;
    m_points = points;
}
