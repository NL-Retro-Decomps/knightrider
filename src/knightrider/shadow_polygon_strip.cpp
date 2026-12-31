// A polygon as a strip of triangles that can be shown. CDaviNiPolygon is the game's name (from its RTTI); the rest is
// ours.

struct CUnkStripPoint {
    CUnkStripPoint() {}

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkStripColour {
    CUnkStripColour() : m_r(0.0f), m_g(0.0f), m_b(0.0f), m_a(0.0f) {}
    CUnkStripColour(float p_r, float p_g, float p_b, float p_a) : m_r(p_r), m_g(p_g), m_b(p_b), m_a(p_a) {}

    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

struct CUnkStripType {
    const char* m_name;
    const CUnkStripType* m_base;
};

class CUnkStripNode {
public:
    CUnkStripNode(CUnkStripPoint* p_points, CUnkStripPoint* p_normals, CUnkStripColour* p_colours, void* p_texture,
                  unsigned short p_triangles); // 0x005ae7d0
    virtual void V00();
    virtual const CUnkStripType* GetType() const; // vtable+0x04

    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkStripType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x04[0x100 - 0x04];
};

struct CUnkShapeType;
extern CUnkShapeType g_unk0x0065ca88; // the type of a shape, of shape_triangles.cpp

static inline CUnkStripNode* CastStrip(CUnkStripNode* p_node)
{
    return p_node ? (p_node->IsKindOf(&g_unk0x0065ca88) ? p_node : 0) : 0;
}

class CUnkTakenRing {
public:
    int Unk0x00603c60(unsigned short p_index); // leaf_methods_three.cpp
};

class CDaviNiPolygon {
public:
    CUnkStripNode* Unk0x006037d0();

    int m_unk0x00;
    int m_unk0x04;
    CUnkStripPoint* m_points; // 0x08
    unsigned short m_count;   // 0x0c
    CUnkStripPoint m_normal;  // 0x10
};

// FUNCTION: KNIGHTRIDER 0x006037d0
CUnkStripNode* CDaviNiPolygon::Unk0x006037d0()
{
    CUnkStripPoint* points = new CUnkStripPoint[m_count];
    CUnkStripPoint* normals = new CUnkStripPoint[m_count];
    CUnkStripColour* colours = new CUnkStripColour[m_count];
    unsigned short i;
    for (i = 0; i < m_count; i++) {
        if (static_cast<char>(reinterpret_cast<CUnkTakenRing*>(this)->Unk0x00603c60(i))) {
            break;
        }
    }
    for (i = 0; i < m_count; i++) {
        // From both ends to the middle.
        if (i & 1) {
            points[i] = m_points[i / 2];
        }
        else {
            points[i] = m_points[m_count - (i + 2) / 2];
        }
        colours[i] = CUnkStripColour(0.0f, 0.0f, 1.0f, 1.0f);
        normals[i] = m_normal;
    }
    return CastStrip(new CUnkStripNode(points, normals, colours, 0, m_count - 2));
}
