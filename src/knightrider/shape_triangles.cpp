// Taking the triangles of a shape over. All names are ours.

struct CUnkCorner {
    CUnkCorner() {}
    CUnkCorner(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkCorner operator+(const CUnkCorner& p_other) const
    {
        return CUnkCorner(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkCorner operator-(const CUnkCorner& p_other) const
    {
        return CUnkCorner(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkCorner operator*(float p_scale) const { return CUnkCorner(m_x * p_scale, m_y * p_scale, m_z * p_scale); }
    float Dot(const CUnkCorner& p_other) const
    {
        return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z;
    }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkClipPlane {
    float Above(const CUnkCorner& p_point) const { return m_normal.Dot(p_point) - m_distance; }

    CUnkCorner m_normal;
    float m_distance; // 0x0c
};

struct CUnkTriangleCorners {
    CUnkCorner m_corner[3];
};

struct CUnkShapeData {
    char m_unk0x00[0x34];
    unsigned short m_triangles; // 0x34
};

class CUnkShape {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9c();
    virtual void Va0(); virtual void Va4(); virtual void Va8(); virtual void Vac();
    virtual void Vb0(); virtual void Vb4();
    virtual void Triangle(int p_index, CUnkCorner*& p_first, CUnkCorner*& p_second, CUnkCorner*& p_third);

    char m_unk0x04[0xe8 - 0x04];
    CUnkShapeData* m_data; // 0xe8
};

class CUnkTriangleStore {
public:
    void Unk0x00601690(CUnkShape* p_shape);
    void Unk0x00601760(CUnkTriangleCorners& p_triangle, int p_plane);
    void Add(const CUnkCorner& p_corner)
    {
        m_corners[m_used] = p_corner;
        m_used++;
    }

    char m_unk0x00[0x84];
    unsigned short m_used; // 0x84
    CUnkCorner* m_corners; // 0x88
    char m_unk0x8c[0x98 - 0x8c];
    CUnkClipPlane m_planes[4]; // 0x98
};

#pragma auto_inline(off)
// Keeps the part of a triangle that is below the four planes: cuts it at one plane and goes on with the next.
// Does not match yet: the three products of the distance to the plane are worked out in another order.
// FUNCTION: KNIGHTRIDER 0x00601760
void CUnkTriangleStore::Unk0x00601760(CUnkTriangleCorners& p_triangle, int p_plane)
{
    float distance[3];
    int side[3];
    bool allAbove = true;
    bool allBelow = true;
    for (int i = 0; i < 3; i++) {
        distance[i] = m_planes[p_plane].Above(p_triangle.m_corner[i]);
        if (distance[i] < 0.0001f) {
            if (distance[i] > -0.0001f) {
                side[i] = 0;
            }
            else {
                side[i] = -1;
                allAbove = false;
            }
        }
        else {
            side[i] = 1;
            allBelow = false;
        }
    }
    if (allAbove) {
        return;
    }
    if (allBelow) {
        if (p_plane == 3) {
            Add(p_triangle.m_corner[0]);
            Add(p_triangle.m_corner[1]);
            Add(p_triangle.m_corner[2]);
        }
        else {
            Unk0x00601760(p_triangle, p_plane + 1);
        }
        return;
    }
    CUnkCorner cut[32];
    unsigned int count = 0;
    for (int j = 0; j < 3; j++) {
        int next = (j + 1) % 3;
        if (side[j] <= 0 && side[next] <= 0) {
            cut[count] = p_triangle.m_corner[next];
            count++;
        }
        else if (side[j] == 1 && side[next] == -1) {
            float part = distance[j] / (distance[j] - distance[next]);
            cut[count] = p_triangle.m_corner[j] + (p_triangle.m_corner[next] - p_triangle.m_corner[j]) * part;
            cut[count + 1] = p_triangle.m_corner[next];
            count += 2;
        }
        else if (side[j] == -1 && side[next] == 1) {
            float part = distance[j] / (distance[j] - distance[next]);
            cut[count] = p_triangle.m_corner[j] + (p_triangle.m_corner[next] - p_triangle.m_corner[j]) * part;
            count++;
        }
        else if (side[j] > 0 && side[next] == 0) {
            cut[count] = p_triangle.m_corner[next];
            count++;
        }
        if (count >= 4) {
            count = 4;
            break;
        }
    }
    if (p_plane == 3) {
        if (count == 3) {
            Add(cut[0]);
            Add(cut[1]);
            Add(cut[2]);
        }
        else {
            Add(cut[0]);
            Add(cut[1]);
            Add(cut[2]);
            Add(cut[0]);
            Add(cut[2]);
            Add(cut[3]);
        }
    }
    else if (count == 3) {
        Unk0x00601760(reinterpret_cast<CUnkTriangleCorners&>(cut), p_plane + 1);
    }
    else {
        CUnkTriangleCorners rest;
        rest.m_corner[0] = cut[0];
        rest.m_corner[1] = cut[2];
        rest.m_corner[2] = cut[3];
        Unk0x00601760(reinterpret_cast<CUnkTriangleCorners&>(cut), p_plane + 1);
        Unk0x00601760(rest, p_plane + 1);
    }
}
#pragma auto_inline()

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00601690
void CUnkTriangleStore::Unk0x00601690(CUnkShape* p_shape)
{
    CUnkCorner* corner[3];
    for (int i = 0; i < p_shape->m_data->m_triangles; i++) {
        if (m_used + 0x18 >= 0x200) {
            break;
        }
        p_shape->Triangle(i, corner[0], corner[1], corner[2]);
        CUnkTriangleCorners triangle;
        triangle.m_corner[0] = *corner[0];
        triangle.m_corner[1] = *corner[1];
        triangle.m_corner[2] = *corner[2];
        Unk0x00601760(triangle, 0);
    }
}
#pragma auto_inline()

// A record of the type of an object: its name and the record of the type it comes from.
struct CUnkNodeRecord {
    const char* m_name;
    const CUnkNodeRecord* m_base;
};

class CUnkTreeNode {
public:
    virtual void V00();
    virtual const CUnkNodeRecord* GetType() const; // vtable+0x04

    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkNodeRecord* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x04[0xe4 - 0x04];
    CUnkTreeNode** m_children; // 0xe4: of a group
    int m_unk0xe8;
    unsigned int m_count; // 0xec
};

struct CUnkShapeType {
    int m_unk0x00;
};

// GLOBAL: KNIGHTRIDER 0x0065ca88
CUnkShapeType g_unk0x0065ca88;
extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp
extern int g_unk0x00675750; // forwards_by_member.cpp

static inline CUnkTreeNode* CastNode(const void* p_type, CUnkTreeNode* p_node)
{
    return p_node ? (p_node->IsKindOf(p_type) ? p_node : 0) : 0;
}

class CUnkTriangleCollector {
public:
    void Unk0x00601530(CUnkTreeNode* p_group);
};

// Takes the triangles of every shape in a tree.
// FUNCTION: KNIGHTRIDER 0x00601530
void CUnkTriangleCollector::Unk0x00601530(CUnkTreeNode* p_group)
{
    for (unsigned int i = 0; i < p_group->m_count; i++) {
        CUnkShape* shape = reinterpret_cast<CUnkShape*>(CastNode(&g_unk0x0065ca88, p_group->m_children[i]));
        if (shape) {
            g_unk0x00675750 += shape->m_data->m_triangles;
            reinterpret_cast<CUnkTriangleStore*>(this)->Unk0x00601690(shape);
        }
        CUnkTreeNode* group = CastNode(&g_unk0x0065cdb0, p_group->m_children[i]);
        if (group) {
            Unk0x00601530(group);
        }
    }
}
