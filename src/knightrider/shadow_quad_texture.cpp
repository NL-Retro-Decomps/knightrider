// The texture places of a projected shadow, which also puts its corners a little off the road. The class name
// is the game's (from its RTTI); the other names are ours.

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator+(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08

    float Z() const { return m_z; }
};

struct CUnkShadowTurn {
    CUnkTriple3 Unk0x005b2e00(const CUnkTriple3& p_point) const;

    float m_entry[3][3]; // 0x00
};

// A plane: its direction, and its distance along that.
struct CUnkPlane {
    CUnkPlane() {}
    CUnkPlane(const CUnkTriple3& p_normal, const CUnkTriple3& p_point); // 0x0058ef20

    float Distance(const CUnkTriple3& p_point) const
    {
        return m_normal.m_x * p_point.m_x + m_normal.m_y * p_point.m_y + m_normal.m_z * p_point.m_z - m_along;
    }

    CUnkTriple3 m_normal; // 0x00
    float m_along;        // 0x0c
};

extern const float g_unk0x0060e420; // 1.0

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0058ef20
CUnkPlane::CUnkPlane(const CUnkTriple3& p_normal, const CUnkTriple3& p_point)
{
}
#pragma auto_inline(on)

class CUnkSide {
public:
    int Unk0x004ad610(const float* p_point) const; // leaf_methods_four.cpp

    char m_unk0x00[0x50];
    float m_alongX; // 0x50
    float m_alongZ; // 0x54
};

class CUnkRoadFollower {
public:
    int Unk0x004ae240(const CUnkTriple3& p_place, int p_index); // race_position_start.cpp

    char m_unk0x00[0x08];
    CUnkSide** m_points; // 0x08
};

struct CUnkRoadOwner {
    char m_unk0x00[0x14];
    CUnkRoadFollower* m_road; // 0x14
};

struct CUnkRoadHolder {
    int m_unk0x00;
    CUnkRoadOwner* m_owner; // 0x04
};

struct CUnkRoadPlace {
    char m_unk0x00[0x08];
    int Index() const { return m_index; }

    int m_index; // 0x08
};

class CUnk0x006021d0 {
public:
    int Unk0x006021d0(float* p_scale); // scene_children.cpp
};

struct CUnkCastingNode {
    char m_unk0x00[0x60];
    CUnkShadowTurn m_turn; // 0x60
    CUnkTriple3 m_place;   // 0x84
};

struct CUnkQuadNode {
    char m_unk0x00[0x18];
    CUnkCastingNode* m_parent; // 0x18
};

struct CUnkTexturePlace {
    float m_u;
    float m_v;
};

class CDaviNiDynamicProjectedShadowQuad {
public:
    void Unk0x00601df0();

    char m_unk0x00[0x30];
    CUnkRoadHolder* m_road; // 0x30
    char m_unk0x34[0x4c - 0x34];
    float m_width;  // 0x4c
    float m_height; // 0x50
    char m_unk0x54[0x60 - 0x54];
    CUnkTriple3 m_across; // 0x60
    CUnkTriple3 m_along;  // 0x6c
    CUnkTriple3 m_middle; // 0x78
    unsigned short m_count; // 0x84
    CUnkTriple3* m_corners; // 0x88
    CUnkTexturePlace* m_texture; // 0x8c
    CUnkQuadNode* m_node;   // 0x90
};

// FUNCTION: KNIGHTRIDER 0x00601df0
void CDaviNiDynamicProjectedShadowQuad::Unk0x00601df0()
{
    CUnkCastingNode* parent = m_node->m_parent;
    CUnkTriple3 middle;
    middle = parent->m_place + parent->m_turn.Unk0x005b2e00(m_middle);
    CUnkPlane across;
    across = CUnkPlane(m_across, middle);
    CUnkPlane along;
    along = CUnkPlane(m_along, middle);
    float acrossScale = g_unk0x0060e420 / m_width;
    float alongScale = g_unk0x0060e420 / m_height;

    CUnkRoadOwner* owner = m_road->m_owner;
    float scale;
    CUnkRoadPlace* place = reinterpret_cast<CUnkRoadPlace*>(reinterpret_cast<CUnk0x006021d0*>(this)->Unk0x006021d0(&scale));
    int index = owner->m_road->Unk0x004ae240(parent->m_place, place->Index());
    CUnkSide* side = owner->m_road->m_points[index];
    float x;
    float y;
    if (static_cast<char>(side->Unk0x004ad610(&parent->m_place.m_x))) {
        x = side->m_alongZ * -0.2f;
        y = side->m_alongX * 0.2f;
    }
    else {
        x = side->m_alongZ * 0.2f;
        y = side->m_alongX * -0.2f;
    }
    for (int i = 0; i < m_count; i++) {
        m_texture[i].m_u = across.Distance(m_corners[i]) * acrossScale + 0.5f;
        m_texture[i].m_v = along.Distance(m_corners[i]) * alongScale + 0.5f;
        CUnkTriple3& corner = m_corners[i];
        corner.m_x += x;
        corner.m_y += y;
        corner.m_z = corner.Z() + g_unk0x0060e420;
    }
}
