// Cutting a polygon off at a plane. CDaviNiPolygon is the game's name (from its RTTI, vtable 0x0061bbc0), the others are
// ours.

struct CUnkPoint3 {
    CUnkPoint3() {}
    CUnkPoint3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkPoint3 operator+(const CUnkPoint3& p_other) const
    {
        return CUnkPoint3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkPoint3 operator-(const CUnkPoint3& p_other) const
    {
        return CUnkPoint3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkPoint3 operator*(float p_scale) const { return CUnkPoint3(m_x * p_scale, m_y * p_scale, m_z * p_scale); }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// A point on the line between two others, at a part of the way. That the far end comes first was found by searching.
inline CUnkPoint3 Between(const CUnkPoint3& p_to, const CUnkPoint3& p_from, float p_part)
{
    return p_from + (p_to - p_from) * p_part;
}

// A plane: its direction, and its distance along that.
struct CUnkPlane {
    float Distance(const CUnkPoint3& p_point) const
    {
        return m_normal.m_x * p_point.m_x + m_normal.m_y * p_point.m_y + m_normal.m_z * p_point.m_z - m_along;
    }

    CUnkPoint3 m_normal; // 0x00
    float m_along;       // 0x0c
};

// A point that is nearer to the plane than this lies in it. A constant with a name, and not the number itself: the
// original takes the opposite of it while it runs (0x0060352f).
// GLOBAL: KNIGHTRIDER 0x0061ba7c
static const float c_near = 0.001f;

class CDaviNiPolygon;
class CUnkPoolSource;

class CUnkPooledCopy {
public:
    static CUnkPoolSource* Unk0x00602c00(); // polygon_pool.cpp: a polygon of the pool
};

class CDaviNiPolygon {
public:
    virtual ~CDaviNiPolygon();
    virtual void Unk0x00602f30(const CUnkPoint3* p_points, int p_count, const CUnkPlane& p_plane); // vtable+0x04
    virtual void Unk0x00602dc0(const CUnkPoint3* p_points, unsigned short p_count);                // vtable+0x08
    // vtable+0x0c
    virtual void Unk0x00602ff0(const CUnkPlane& p_plane, CDaviNiPolygon** p_front, CDaviNiPolygon** p_back);
    virtual void Unk0x006034b0(const CUnkPlane& p_plane, CDaviNiPolygon** p_front); // vtable+0x10

    int m_unk0x04;
    CUnkPoint3* m_points;   // 0x08
    unsigned short m_count; // 0x0c
};

// Gives the part of the polygon that lies in front of the plane: the polygon itself when nothing of it lies behind, and
// nothing when nothing of it lies in front. Otherwise a new one from the pool.
// There is room for 64 points, and the original does not check that. The result can have one point more than a convex
// polygon that is cut: one corner goes, and two points at the plane come.
// FUNCTION: KNIGHTRIDER 0x006034b0
void CDaviNiPolygon::Unk0x006034b0(const CUnkPlane& p_plane, CDaviNiPolygon** p_front)
{
    CUnkPoint3 points[64];
    float distances[64];
    signed char sides[64];
    bool allInFront = true;
    bool allBehind = true;
    unsigned short count = m_count;
    unsigned int i;
    for (i = 0; i < count; i++) {
        distances[i] = p_plane.Distance(m_points[i]);
        if (distances[i] > c_near) {
            allBehind = false;
            sides[i] = 1;
        }
        else if (distances[i] < -c_near) {
            allInFront = false;
            sides[i] = -1;
        }
        else {
            sides[i] = 0;
        }
    }
    if (allInFront) {
        *p_front = this;
        return;
    }
    if (allBehind) {
        *p_front = 0;
        return;
    }

    int made = 0;
    unsigned short to = count - 1;
    for (i = 0; i < count; i++) {
        unsigned int from = to; // the point before this one; the type was found by searching
        to = i;
        if (sides[from] >= 0 && sides[to] >= 0) {
            points[made++] = m_points[to];
        }
        else if (sides[from] == 1 && sides[to] == -1) {
            float part = distances[from] / (distances[from] - distances[to]);
            points[made++] = Between(m_points[to], m_points[from], part);
        }
        else if (sides[from] == -1 && sides[to] == 1) {
            float part = distances[from] / (distances[from] - distances[to]);
            points[made] = Between(m_points[to], m_points[from], part);
            points[made + 1] = m_points[to];
            made += 2; // at once, and not in two steps: found by searching
        }
        else if (sides[to] == 0) {
            points[made++] = m_points[to];
        }
    }
    CDaviNiPolygon* polygon = reinterpret_cast<CDaviNiPolygon*>(CUnkPooledCopy::Unk0x00602c00());
    *p_front = polygon;
    polygon->Unk0x00602dc0(points, made);
}
