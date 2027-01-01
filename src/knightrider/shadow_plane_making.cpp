// The planes along the edges of a shape that throws a shadow. The names are ours.

struct CUnkPlanePoint {
    float m_x;
    float m_y;
    float m_z;
};

// A plane of the engine: a direction and a distance.
class CUnkEdgePlane {
public:
    CUnkEdgePlane(const CUnkPlanePoint& p_first, const CUnkPlanePoint& p_second, const CUnkPlanePoint& p_third);

    CUnkPlanePoint m_normal;
    float m_distance;
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0058ef60
// CUnkEdgePlane::CUnkEdgePlane

CUnkEdgePlane::CUnkEdgePlane(const CUnkPlanePoint& p_first, const CUnkPlanePoint& p_second, const CUnkPlanePoint& p_third)
{
}
#pragma auto_inline(on)

struct CUnkEdgeShape {
    unsigned short Count() const { return m_count; }
    CUnkPlanePoint Point(int p_index) const { return m_points[p_index]; }

    char m_unk0x00[0x08];
    CUnkPlanePoint* m_points; // 0x08
    unsigned short m_count;   // 0x0c
};

class CUnkPooledCopy {
public:
    void Unk0x00607a40(int p_light);

    CUnkEdgeShape* m_shape;  // 0x00
    CUnkEdgePlane* m_planes; // 0x04
};

// A plane through every edge and the place of the light.
// FUNCTION: KNIGHTRIDER 0x00607a40
void CUnkPooledCopy::Unk0x00607a40(int p_light)
{
    int count = m_shape->Count();
    for (int i = 0; i < count; i++) {
        CUnkPlanePoint from = m_shape->Point(i);
        CUnkPlanePoint to = m_shape->Point((i + 1) % count);
        m_planes[i] = CUnkEdgePlane(from, to, *reinterpret_cast<const CUnkPlanePoint*>(p_light));
    }
}
