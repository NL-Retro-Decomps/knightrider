// The start of what finds the edges of a shape for its shadow. All names are ours.

struct CUnkOutlinePoint {
    CUnkOutlinePoint() {}
    CUnkOutlinePoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkOutlinePoint operator-(const CUnkOutlinePoint& p_other) const
    {
        return CUnkOutlinePoint(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }

    CUnkOutlinePoint Cross(const CUnkOutlinePoint& p_other) const
    {
        return CUnkOutlinePoint(m_y * p_other.m_z - m_z * p_other.m_y,
            m_z * p_other.m_x - m_x * p_other.m_z,
            m_x * p_other.m_y - m_y * p_other.m_x);
    }

    bool operator==(const CUnkOutlinePoint& p_other) const
    {
        return m_x == p_other.m_x && m_y == p_other.m_y && m_z == p_other.m_z;
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

class CUnkPoint {
public:
    bool Unk0x00521b10(const CUnkPoint& p_other) const; // leaf_methods_four.cpp: whether they are equal
};

struct CUnkTriple3;

struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0

    float m_a;
    float m_b;
    float m_c;
};

struct CUnkVector3 {
    float Unk0x004ae1a0() const; // leaf_methods_two.cpp: the square of the length
};

struct CUnkPoint3 {
    CUnkPoint3 Unk0x00402e80(const CUnkPoint3& p_other) const; // small_arrays.cpp: the difference

    float m_x;
    float m_y;
    float m_z;
};

// At 0x0061ba7c, as in shadow_polygon_clipping.cpp.
static const float c_near = 0.001f;

// Whether two points are as good as the same.
inline bool IsNear(const CUnkOutlinePoint* p_a, const CUnkOutlinePoint* p_b)
{
    CUnkOutlinePoint way = reinterpret_cast<const CUnkOutlinePoint&>(
        CUnkThree(p_a->m_x - p_b->m_x, p_a->m_y - p_b->m_y, p_a->m_z - p_b->m_z));
    return way.m_x * way.m_x + way.m_y * way.m_y + way.m_z * way.m_z <= c_near;
}

// The same, with calls: the original has both forms, LIKELY because there was no more room to have them in place. It is
// a macro and not an inline function, because only then the point is read after the place of the answer is taken, as the
// original does (0x00606516).
#define IsNearByCall(p_a, p_b)                                                                                         \
    (reinterpret_cast<const CUnkVector3&>(                                                                             \
         static_cast<const CUnkPoint3&>(reinterpret_cast<const CUnkPoint3*>(p_a)->Unk0x00402e80(                       \
             *reinterpret_cast<const CUnkPoint3*>(p_b))))                                                              \
         .Unk0x004ae1a0() <= c_near)

// A plane: its direction, and its distance along that.
struct CUnkPlane {
    CUnkPlane(const CUnkTriple3& p_normal, const CUnkTriple3& p_point); // 0x0058ef20, shadow_quad_texture.cpp

    // On which side of it a point is.
    int Side(const CUnkOutlinePoint& p_point) const
    {
        float distance =
            m_normal.m_x * p_point.m_x + m_normal.m_y * p_point.m_y + m_normal.m_z * p_point.m_z - m_along;
        if (distance < 0.0f) {
            return 2;
        }
        if (distance > 0.0f) {
            return 1;
        }
        return 0;
    }

    CUnkOutlinePoint m_normal; // 0x00
    float m_along;             // 0x0c
};

struct CUnkEdgeTriangle {
    // Whether an outline can start here.
    bool IsOpen(int p_round) const
    {
        return !m_away && m_rounds[0] != p_round && m_rounds[1] != p_round && m_rounds[2] != p_round;
    }

    // Which of its points this is, or -1.
    int IndexOf(const CUnkOutlinePoint* p_point) const
    {
        if (*m_points[0] == *p_point) {
            return 0;
        }
        if (*m_points[1] == *p_point) {
            return 1;
        }
        if (*m_points[2] == *p_point) {
            return 2;
        }
        return -1;
    }

    // The same, with calls for the last two: the original has those only in the innermost loop.
    int IndexOfInLoop(const CUnkOutlinePoint* p_point) const
    {
        if (*m_points[0] == *p_point) {
            return 0;
        }
        if (reinterpret_cast<CUnkPoint*>(m_points[1])->Unk0x00521b10(*reinterpret_cast<const CUnkPoint*>(p_point))) {
            return 1;
        }
        if (reinterpret_cast<CUnkPoint*>(m_points[2])->Unk0x00521b10(*reinterpret_cast<const CUnkPoint*>(p_point))) {
            return 2;
        }
        return -1;
    }

    bool HasPointByCall(const CUnkOutlinePoint* p_point) const
    {
        return IsNearByCall(m_points[0], p_point) || IsNearByCall(m_points[1], p_point) ||
               IsNearByCall(m_points[2], p_point);
    }

    // Whether both ends of an edge are points of this triangle too.
    bool HasFirstEdge(const CUnkOutlinePoint* p_from, const CUnkOutlinePoint* p_to) const
    {
        return (IsNear(m_points[0], p_from) || IsNear(m_points[1], p_from) || IsNearByCall(m_points[2], p_from)) &&
               HasPointByCall(p_to);
    }
    bool HasSecondEdge(const CUnkOutlinePoint* p_from, const CUnkOutlinePoint* p_to) const
    {
        return (IsNear(m_points[0], p_from) || IsNearByCall(m_points[1], p_from) ||
                   IsNearByCall(m_points[2], p_from)) &&
               HasPointByCall(p_to);
    }
    bool HasThirdEdge(const CUnkOutlinePoint* p_from, const CUnkOutlinePoint* p_to) const
    {
        return HasPointByCall(p_from) && HasPointByCall(p_to);
    }

    CUnkEdgeTriangle* m_neighbours[3]; // 0x00: across each edge
    CUnkOutlinePoint* m_points[3];     // 0x0c
    int m_rounds[3];                   // 0x18: when each edge was last done
    bool m_away;                       // 0x24: whether it is turned away from the light
};

struct CUnkEdgeMesh {
    char m_unk0x00[0x34];
    unsigned short m_triangles; // 0x34: how many
};

class CUnkEdgeShape {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c(), v70(), v74();
    virtual void v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98(), v9c(), va0(), va4(), va8(), vac();
    virtual void vb0(), vb4(), vb8();
    virtual void Unk0xbc(int p_triangle, CUnkOutlinePoint*& p_first, CUnkOutlinePoint*& p_second, CUnkOutlinePoint*& p_third);

    unsigned short Count() const { return m_mesh->m_triangles; }

    char m_unk0x04[0xe8 - 0x04];
    CUnkEdgeMesh* m_mesh; // 0xe8
};

class CUnkEdgeMaker {
public:
    CUnkEdgeMaker(CUnkEdgeShape* p_shape);

    // The points of the outlines: each outline ends with a null, and the row of outlines too.
    CUnkOutlinePoint** Unk0x00605f90(const CUnkOutlinePoint& p_light);
    void Unk0x006063f0();

    CUnkEdgeShape* m_shape;        // 0x00
    CUnkOutlinePoint** m_outline;  // 0x04
    int m_round;                   // 0x08
    int m_unk0x0c;                 // 0x0c
    CUnkEdgeTriangle* m_triangles; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00605e60
CUnkEdgeMaker::CUnkEdgeMaker(CUnkEdgeShape* p_shape)
    : m_shape(p_shape), m_outline(0), m_round(0), m_unk0x0c(0), m_triangles(0)
{
    m_shape->Unk0x38();
    m_shape->Unk0x3c();
    m_triangles = new CUnkEdgeTriangle[m_shape->Count()];
    for (unsigned int i = 0; i < m_shape->m_mesh->m_triangles; i++) {
        m_triangles[i].m_neighbours[0] = 0;
        m_triangles[i].m_neighbours[1] = 0;
        m_triangles[i].m_neighbours[2] = 0;
        m_triangles[i].m_rounds[0] = 0;
        m_triangles[i].m_rounds[1] = 0;
        m_triangles[i].m_rounds[2] = 0;
        m_triangles[i].m_away = false;
        m_shape->Unk0xbc(i, m_triangles[i].m_points[0], m_triangles[i].m_points[1], m_triangles[i].m_points[2]);
    }
    Unk0x006063f0();
    m_outline = new CUnkOutlinePoint*[m_shape->Count() * 15 / 10];
}

// FUNCTION: KNIGHTRIDER 0x00605f90
CUnkOutlinePoint** CUnkEdgeMaker::Unk0x00605f90(const CUnkOutlinePoint& p_light)
{
    m_shape->Unk0x3c();
    for (unsigned int i = 0; i < m_shape->m_mesh->m_triangles; i++) {
        CUnkOutlinePoint* points[3];
        m_shape->Unk0xbc(i, points[0], points[1], points[2]);
        CUnkOutlinePoint normal = (*points[1] - *points[0]).Cross(*points[2] - *points[0]);
        CUnkPlane plane =
            CUnkPlane(reinterpret_cast<const CUnkTriple3&>(normal), reinterpret_cast<const CUnkTriple3&>(*points[0]));
        if (plane.Side(p_light) == 2) {
            m_triangles[i].m_away = true;
        }
        else {
            m_triangles[i].m_away = false;
        }
    }

    m_round++;
    int count = 0;
    for (unsigned int j = 0; j < m_shape->m_mesh->m_triangles; j++) {
        if (m_triangles[j].IsOpen(m_round)) {
            CUnkEdgeTriangle* start = 0;
            int edge;
            for (edge = 0; edge < 3; edge++) {
                if (m_triangles[j].m_rounds[edge] != m_round) {
                    if (m_triangles[j].m_neighbours[edge]->m_away) {
                        start = &m_triangles[j];
                        break;
                    }
                    m_triangles[j].m_rounds[edge] = m_round;
                    CUnkEdgeTriangle* neighbour = m_triangles[j].m_neighbours[edge];
                    neighbour->m_rounds[neighbour->IndexOf(m_triangles[j].m_points[edge])] = m_round;
                }
            }
            if (start) {
                CUnkEdgeTriangle* triangle = start;
                int at = edge;
                do {
                    m_outline[count++] = triangle->m_points[at];
                    triangle->m_rounds[at] = m_round;
                    CUnkEdgeTriangle* neighbour = triangle->m_neighbours[at];
                    neighbour->m_rounds[neighbour->IndexOf(triangle->m_points[at])] = m_round;
                    at = (at + 1) % 3;
                    CUnkOutlinePoint* point = triangle->m_points[at];
                    while (!triangle->m_neighbours[at]->m_away) {
                        triangle = triangle->m_neighbours[at];
                        at = triangle->IndexOfInLoop(point);
                    }
                } while (at != edge || triangle != start);
                m_outline[count++] = triangle->m_points[at];
                m_outline[count++] = 0;
            }
        }
    }
    m_outline[count] = 0;
    return m_outline;
}

// Finds the triangle on the other side of each edge: the one that has both ends of it.
// FUNCTION: KNIGHTRIDER 0x006063f0
void CUnkEdgeMaker::Unk0x006063f0()
{
    for (unsigned int i = 0; i < m_shape->m_mesh->m_triangles; i++) {
        for (unsigned int j = 0; j < m_shape->m_mesh->m_triangles; j++) {
            if (j != i) {
                if (m_triangles[j].HasFirstEdge(m_triangles[i].m_points[0], m_triangles[i].m_points[1])) {
                    m_triangles[i].m_neighbours[0] = &m_triangles[j];
                }
                if (m_triangles[j].HasSecondEdge(m_triangles[i].m_points[1], m_triangles[i].m_points[2])) {
                    m_triangles[i].m_neighbours[1] = &m_triangles[j];
                }
                if (m_triangles[j].HasThirdEdge(m_triangles[i].m_points[2], m_triangles[i].m_points[0])) {
                    m_triangles[i].m_neighbours[2] = &m_triangles[j];
                }
            }
        }
    }
}
