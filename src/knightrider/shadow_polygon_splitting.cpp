// Cutting a polygon in two at a plane. CDaviNiPolygon is the game's name (from its RTTI, vtable 0x0061bbc0), the others are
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
        return p_point.m_z * m_normal.m_z + p_point.m_y * m_normal.m_y + p_point.m_x * m_normal.m_x - m_along;
    }

    CUnkPoint3 m_normal; // 0x00
    float m_along;       // 0x0c
};

// A point that is nearer to the plane than this lies in it. A constant with a name, and not the number itself: the
// original takes the opposite of it while it runs (0x0060352f).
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
    CUnkPlane m_plane;      // 0x10
};

// Gives the parts of the polygon in front of and behind the plane. When all of it lies on one side, that is the polygon
// itself, and the other part is nothing. Otherwise both are new ones from the pool, in the same plane as this polygon.
// There is room for 64 points each, and the original does not check that.
// FUNCTION: KNIGHTRIDER 0x00602ff0
void CDaviNiPolygon::Unk0x00602ff0(const CUnkPlane& p_plane, CDaviNiPolygon** p_front, CDaviNiPolygon** p_back)
{
    CUnkPoint3 back[64];
    CUnkPoint3 front[64];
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
        *p_back = 0;
        return;
    }
    if (allBehind) {
        *p_front = 0;
        *p_back = this;
        return;
    }

    int inFront = 0;
    int behind = 0;
    unsigned short to = count - 1;
    for (i = 0; i < count; i++) {
        unsigned int from = to; // the point before this one
        to = i;
        if (sides[from] >= 0 && sides[to] >= 0) {
            front[inFront++] = m_points[to];
            if (sides[to] == 0) {
                back[behind++] = m_points[to];
            }
        }
        else if (sides[from] == 1 && sides[to] == -1) {
            float part = distances[from] / (distances[from] - distances[to]);
            CUnkPoint3 cut = Between(m_points[to], m_points[from], part);
            front[inFront] = cut;
            back[behind] = cut;
            back[behind + 1] = m_points[to];
            inFront++;
            behind += 2;
        }
        else if (sides[from] == -1 && sides[to] == 1) {
            float part = distances[from] / (distances[from] - distances[to]);
            CUnkPoint3 cut = Between(m_points[to], m_points[from], part);
            back[behind] = cut;
            front[inFront] = cut;
            front[inFront + 1] = m_points[to];
            behind++;
            inFront += 2;
        }
        else {
            back[behind++] = m_points[to];
            if (sides[to] == 0) {
                front[inFront++] = m_points[to];
            }
        }
    }
    *p_front = reinterpret_cast<CDaviNiPolygon*>(CUnkPooledCopy::Unk0x00602c00());
    (*p_front)->Unk0x00602f30(front, inFront, m_plane);
    *p_back = reinterpret_cast<CDaviNiPolygon*>(CUnkPooledCopy::Unk0x00602c00());
    (*p_back)->Unk0x00602f30(back, behind, m_plane);
}
