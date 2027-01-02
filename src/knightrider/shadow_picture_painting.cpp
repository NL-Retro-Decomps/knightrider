// Painting the picture of a shadow without a camera: the triangles of the object go straight into the pixels. All names
// are ours.

struct CUnkPaintPoint {
    CUnkPaintPoint() {}
    CUnkPaintPoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkPaintPoint operator-(const CUnkPaintPoint& p_other) const
    {
        return CUnkPaintPoint(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkPaintPoint operator+(const CUnkPaintPoint& p_other) const
    {
        return CUnkPaintPoint(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkPaintPoint operator*(float p_scale) const
    {
        return CUnkPaintPoint(m_x * p_scale, m_y * p_scale, m_z * p_scale);
    }
    CUnkPaintPoint Cross(const CUnkPaintPoint& p_other) const
    {
        return CUnkPaintPoint(m_y * p_other.m_z - m_z * p_other.m_y,
            m_z * p_other.m_x - m_x * p_other.m_z,
            m_x * p_other.m_y - m_y * p_other.m_x);
    }
    float Dot(const CUnkPaintPoint& p_other) const
    {
        return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z;
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// A plane: its direction, and its distance along that.
struct CUnkPaintPlane {
    float Distance(const CUnkPaintPoint& p_point) const { return m_normal.Dot(p_point) - m_along; }
    // The same, with the factors the other way round: only for the match.
    float DistanceOf(const CUnkPaintPoint& p_point) const { return p_point.Dot(m_normal) - m_along; }

    CUnkPaintPoint m_normal; // 0x00
    float m_along;           // 0x0c
};

// A place in the picture.
struct CUnkSpot {
    float m_x; // 0x00
    float m_y; // 0x04
};

struct CUnkPaintMesh {
    char m_unk0x00[0x34];
    unsigned short m_triangles; // 0x34: how many
};

// The run-time type of the scene graph's objects, a chain up to the root.
struct CUnkPaintType {
    const char* m_name;          // 0x00
    const CUnkPaintType* m_base; // 0x04
};

struct CUnkWalked;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

// An object of the scene graph: a group or a shape.
class CUnkPaintNode {
public:
    virtual void V00();
    virtual const CUnkPaintType* GetType() const; // vtable+0x04
    virtual void V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c(), V30(), V34();
    virtual void Unk0x38(); // vtable+0x38
    virtual void Unk0x3c(); // vtable+0x3c
    virtual void V40(), V44(), V48(), V4c(), V50(), V54(), V58(), V5c(), V60(), V64(), V68(), V6c(), V70(), V74(), V78();
    virtual void V7c(), V80(), V84(), V88(), V8c(), V90(), V94(), V98(), V9c(), Va0(), Va4(), Va8(), Vac(), Vb0(), Vb4();
    virtual void Vb8();
    // vtable+0xbc: the corners of a triangle
    virtual void Unk0xbc(int p_index, CUnkPaintPoint*& p_first, CUnkPaintPoint*& p_second, CUnkPaintPoint*& p_third);

    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkPaintType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x04[0xe4 - 0x04];
    CUnkPaintNode** m_children; // 0xe4: of a group
    CUnkPaintMesh* m_mesh;      // 0xe8: of a shape
    unsigned int m_count;       // 0xec: of a group
};

struct CUnkShapeType;
extern CUnkShapeType g_unk0x0065ca88; // the type of a shape, of shape_triangles.cpp
extern int g_unk0x0065cdb0;           // the type of a group, of name_links.cpp

inline CUnkPaintNode* Cast(const void* p_type, CUnkPaintNode* p_node)
{
    return p_node ? (p_node->IsKindOf(p_type) ? p_node : 0) : 0;
}

// The same, with a call.
inline CUnkPaintNode* CastByCall(const void* p_type, CUnkPaintNode* p_node)
{
    return p_node
        ? (reinterpret_cast<CUnkWalker*>(p_node)->Unk0x0043abd0(static_cast<const CUnkWalked*>(p_type)) ? p_node : 0)
        : 0;
}

// The members are those of CDaviNiRealDynamicShadowMap, in shadow_map_drawing.cpp.
class CUnkPaintedSurface {
public:
    void Unk0x006051a0(CUnkPaintNode* p_group);
    void Unk0x006054f0(const CUnkSpot* p_corners); // triangle_filling.cpp: fills a triangle

    char m_unk0x00[0x18];
    bool m_spreads; // 0x18: the light spreads from its place
    char m_unk0x19[0x20 - 0x19];
    CUnkPaintPoint m_light; // 0x20
    char m_unk0x2c[0xb0 - 0x2c];
    unsigned int m_width;    // 0xb0
    unsigned int m_height;   // 0xb4
    float m_size;            // 0xb8: from the middle of the picture to its edge
    float m_distance;        // 0xbc: from the light to the far side of the object
    CUnkPaintPlane m_away;   // 0xc0
    CUnkPaintPlane m_across; // 0xd0
    CUnkPaintPlane m_along;  // 0xe0
};

// Paints every shape in a tree: the triangles that are turned away from the light.
// FUNCTION: KNIGHTRIDER 0x006051a0
void CUnkPaintedSurface::Unk0x006051a0(CUnkPaintNode* p_group)
{
    for (unsigned int i = 0; i < p_group->m_count; i++) {
        CUnkPaintNode* group = CastByCall(&g_unk0x0065cdb0, p_group->m_children[i]);
        if (group) {
            Unk0x006051a0(group);
        }
        CUnkPaintNode* shape = Cast(&g_unk0x0065ca88, p_group->m_children[i]);
        if (shape) {
            shape->Unk0x38();
            shape->Unk0x3c();
            for (unsigned int j = 0; j < shape->m_mesh->m_triangles; j++) {
                CUnkPaintPoint* points[3];
                shape->Unk0xbc(j, points[0], points[1], points[2]);
                CUnkPaintPoint normal = (*points[1] - *points[0]).Cross(*points[2] - *points[0]);
                if (normal.Dot(m_away.m_normal) >= 0.0f) {
                    CUnkSpot corners[3];
                    for (int k = 0; k < 3; k++) {
                        if (m_spreads) {
                            CUnkPaintPoint way = *points[k] - m_light;
                            float distance = m_distance;
                            float scale = distance / (distance - m_away.Distance(*points[k]));
                            *points[k] = way * scale + m_light;
                        }
                        corners[k].m_x = m_across.DistanceOf(*points[k]);
                        corners[k].m_y = m_along.DistanceOf(*points[k]);
                        corners[k].m_x /= m_size;
                        corners[k].m_y /= m_size;
                        float middle = m_width * 0.5f;
                        corners[k].m_x *= middle - 2.0f;
                        float centre = m_height * 0.5f;
                        corners[k].m_y *= centre - 2.0f;
                        corners[k].m_x += middle;
                        corners[k].m_y += centre;
                    }
                    Unk0x006054f0(corners);
                }
            }
        }
    }
}
