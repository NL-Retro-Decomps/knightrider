// The volume of a shadow: finds the triangles below what casts it, cuts them along the pieces of its outline, and gives
// the mesh of the shadow its corners, texture and colours. The name of CDaviNiDynamicShadowVolume is the game's (from
// its RTTI), the others are ours. The end of 0x00609b80 is the same as that of 0x00601df0 in shadow_quad_texture.cpp.

#include <math.h>
class CLeaf0x004023f0 {
public:
    float Unk0x004023f0(); // leaf_getters_100c.cpp: the length
};

// Three numbers, with the constructor that the original calls (tiny_methods.cpp).
struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0

    float m_a; // 0x00
    float m_b; // 0x04
    float m_c; // 0x08
};

struct CUnkPoint3 {
    CUnkPoint3 Unk0x004034c0(float p_divisor) const; // small_arrays.cpp: divides by a number

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator-() const { return CUnkTriple3(-m_x, -m_y, -m_z); }
    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }

    CUnkTriple3 operator+(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkTriple3 operator*(float p_scale) const { return CUnkTriple3(m_x * p_scale, m_y * p_scale, m_z * p_scale); }

    float Length() { return reinterpret_cast<CLeaf0x004023f0*>(this)->Unk0x004023f0(); }
    float Z() const { return m_z; }
    void Add(const CUnkTriple3& p_other)
    {
        m_x += p_other.m_x;
        m_y += p_other.m_y;
        m_z += p_other.m_z;
    }
    void Scale(float p_by)
    {
        m_x *= p_by;
        m_y *= p_by;
        m_z *= p_by;
    }
    float SquaredLength() const { return m_x * m_x + m_y * m_y + m_z * m_z; }
    float Dot(const CUnkTriple3& p_other) const { return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z; }

    // Gives it the length 1.
    void Normalize()
    {
        float length = Length();
        if (length > 0.000001f) {
            float scale = 1.0f / length;
            m_x *= scale;
            m_y *= scale;
            m_z *= scale;
        }
        else {
            m_x = 0.0f;
            m_y = 0.0f;
            m_z = 0.0f;
        }
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// The direction at right angles to two others.
inline CUnkTriple3 UnitCross(const CUnkTriple3& p_first, const CUnkTriple3& p_second)
{
    CUnkThree cross(p_first.m_y * p_second.m_z - p_first.m_z * p_second.m_y,
        p_first.m_z * p_second.m_x - p_first.m_x * p_second.m_z,
        p_first.m_x * p_second.m_y - p_first.m_y * p_second.m_x);
    float length = reinterpret_cast<CUnkTriple3&>(cross).Length();
    if (length > 0.000001f) {
        return reinterpret_cast<const CUnkTriple3&>(reinterpret_cast<CUnkPoint3&>(cross).Unk0x004034c0(length));
    }
    return reinterpret_cast<const CUnkTriple3&>(CUnkThree(0.0f, 0.0f, 0.0f));
}

// A plane: its direction, and its distance along that.
struct CUnkPlane {
    CUnkPlane() {}
    CUnkPlane(const CUnkTriple3& p_normal, const CUnkTriple3& p_point); // 0x0058ef20, shadow_quad_texture.cpp

    float Distance(const CUnkTriple3& p_point) const
    {
        return m_normal.m_x * p_point.m_x + m_normal.m_y * p_point.m_y + m_normal.m_z * p_point.m_z - m_along;
    }

    CUnkTriple3 m_normal; // 0x00
    float m_along;        // 0x0c
};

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

struct CUnkShadowHits;

class CUnkRoadOwner {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30();
    virtual void Unk0x34(const CUnkTriple3& p_from, const CUnkTriple3& p_way, float p_reach, int p_room,
        CUnkShadowHits** p_hits, unsigned int* p_count, int p_place);

    char m_unk0x04[0x14 - 0x04];    CUnkRoadFollower* m_road; // 0x14
};

struct CUnkShadowLamp {
    char m_unk0x00[0x50];
    CUnkTriple3 m_place; // 0x50
};

struct CUnkRoadHolder {
    int m_unk0x00;
    CUnkRoadOwner* m_owner; // 0x04
    char m_unk0x08[0x28 - 0x08];
    CUnkShadowLamp* m_lamp; // 0x28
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

class CUnkTurn {
public:
    CUnkTurn() {}
    CUnkTurn Unk0x005b2ff0() const;                                   // rotation_results.cpp: the other way round
    CUnkTriple3 Unk0x005b2e00(const CUnkTriple3& p_point) const;      // the engine's: turns a point

    float m_rows[3][3];
};

class CUnkAboveTurn {
public:
    void Unk0x005b2ba0(float p_angle); // upright_placing.cpp
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // the engine's; leaf_methods_three.cpp
    void Unk0x0056b5b0();
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: lets go of it
};

struct CUnkNodeRef {
    ~CUnkNodeRef()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }

    void* m_object; // 0x00
};

struct CUnkTexturePlace;

struct CUnkShadowColour {
    CUnkShadowColour(float p_red, float p_green, float p_blue, float p_alpha)
        : m_red(p_red), m_green(p_green), m_blue(p_blue), m_alpha(p_alpha)
    {
    }

    float m_red;
    float m_green;
    float m_blue;
    float m_alpha;
};

class CUnkShadowMesh {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28();
    virtual void Unk0x2c(unsigned short p_corners);

    char m_unk0x04[0x0c - 0x04];
    CUnkTriple3 m_centre;        // 0x0c
    float m_radius;              // 0x18
    CUnkTriple3* m_corners;      // 0x1c
    char m_unk0x20[0x24 - 0x20];
    CUnkShadowColour* m_colours; // 0x24
    CUnkTexturePlace* m_texture; // 0x28
    char m_unk0x2c[0x2e - 0x2c];
    unsigned short m_changed;    // 0x2e
    char m_unk0x30[0x34 - 0x30];
    unsigned short m_triangles;  // 0x34
};

class CUnkShadowTriangles {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void Unk0x38(int p_triangles);
};

class CUnkShadowNode {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void v38(), v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c();
    virtual void Unk0x60(float p_time, bool p_all);
    virtual void v64(), v68(), v6c(), v70(), v74(), v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98();
    virtual void Unk0x9c(CUnkShadowNode* p_child, int p_first);
    virtual CUnkNodeRef Unk0xa0(CUnkShadowNode* p_child);
    virtual void va4(), va8(), vac();
    virtual CUnkShadowTriangles* Unk0xb0();

    void SetTriangles(int p_triangles) { Unk0xb0()->Unk0x38(p_triangles); }

    char m_unk0x04[0x14 - 0x04];
    unsigned short m_hidden : 1; // 0x14
    CUnkShadowNode* m_parent;    // 0x18
    char m_unk0x1c[0x28 - 0x1c];
    float m_size;                // 0x28
    CUnkTurn m_ownTurn;          // 0x2c
    CUnkTriple3 m_ownPlace;      // 0x50
    char m_unk0x5c[0x60 - 0x5c];
    CUnkTurn m_turn;             // 0x60
    CUnkTriple3 m_place;         // 0x84
    char m_unk0x90[0xe8 - 0x90];
    CUnkShadowMesh* m_mesh;      // 0xe8
};

struct CUnkHitCorners {
    char m_unk0x00[0x08];
    CUnkTriple3* m_corners; // 0x08
};

// Triangles that the light can reach.
struct CUnkShadowHits {
    char m_unk0x00[0x08];
    int* m_triangles;         // 0x08: the first corner of each
    int m_count;              // 0x0c
    char m_unk0x10[0x14 - 0x10];
    CUnkHitCorners* m_points; // 0x14
};

// How far a triangle is, and where on it the nearest point lies. It has a corner, and the two sides from there.
float Unk0x006085b0(const CUnkTriple3* p_triangle, float* p_first, float* p_second);
struct CUnkTexturePlace {
    float m_u;
    float m_v;
};

struct CUnkPieceSource {
    char m_unk0x00[0x0c];
    unsigned short m_count; // 0x0c
};

class CUnkPooledCopy {
public:
    CUnkPieceSource* m_source; // 0x00
    CUnkPlane* m_entries;      // 0x04
};

extern CUnkPooledCopy* g_unk0x00674b30[256]; // shadow_volume_outlines.cpp: the pieces of the outline
extern int g_unk0x0067575c;                  // how many
extern CUnkTriple3 g_unk0x0065ce60;          // small_vectors.cpp: the zero vector
extern float g_unk0x00658eb4;                // 5.0: how fast a shadow appears

// How strong a shadow is at a distance.
inline float ShadowStrength(float p_distance, float p_start, float p_end)
{
    float range = p_end - p_start;
    float past = p_distance - p_start;
    if (past <= 0.0f) {
        return 1.0f;
    }
    if (past >= range) {
        return 0.0f;
    }
    return 1.0f - past / range;
}

inline float Limit(float p_value)
{
    float value = p_value;
    if (p_value < 0.0f) {
        value = 0.0f;
    }
    else if (p_value > 1.0f) {
        value = 1.0f;
    }
    return value;
}

inline CUnkThree Sum(const CUnkTriple3& p_first, const CUnkTriple3& p_second)
{
    return CUnkThree(p_first.m_x + p_second.m_x, p_first.m_y + p_second.m_y, p_first.m_z + p_second.m_z);
}

inline CUnkTriple3 Opposite(const CUnkTriple3& p_point)
{
    return reinterpret_cast<const CUnkTriple3&>(CUnkThree(-p_point.m_x, -p_point.m_y, -p_point.m_z));
}

class CDaviNiDynamicShadowVolume {
public:
    float Angle() const { return m_angle; }

    void Unk0x00608430(); // shadow_volume_outlines.cpp
    void Unk0x00608ad0(float p_time);
    void Unk0x00609570(const CUnkTriple3* p_triangle, int p_plane);
    void Unk0x00609b80();

    void AddCorner(const CUnkTriple3& p_corner)
    {
        m_corners[m_count] = p_corner;
        m_count++;
    }
    void AddPlane(const CUnkPlane& p_plane)
    {
        m_planes[m_planeCount] = p_plane;
        m_planeCount++;
    }
    // Goes a part of the way to a strength.
    void Approach(float p_strength, float p_time)
    {
        m_strength = (p_strength - m_strength) * p_time * g_unk0x00658eb4 + m_strength;
    }
    static bool IsSome(unsigned short p_count) { return p_count > 0; }
    bool HasCorners() const { return IsSome(m_count); }

    char m_unk0x00[0x14];
    float m_angle;            // 0x14
    char m_unk0x18[0x2c - 0x18];
    CUnkShadowNode* m_scene;  // 0x2c: its parent gets the shadow
    CUnkRoadHolder* m_road;   // 0x30
    char m_unk0x34[0x4c - 0x34];
    float m_width;    // 0x4c
    float m_height;   // 0x50
    float m_strength; // 0x54
    float m_start;    // 0x58
    float m_end;      // 0x5c
    unsigned short m_count;      // 0x60
    CUnkTriple3* m_corners;      // 0x64
    CUnkTexturePlace* m_texture; // 0x68
    CUnkShadowNode* m_node;      // 0x6c
    void* m_unk0x70;             // 0x70: without it, the texture stays as it is
    CUnkTriple3 m_light;         // 0x74
    CUnkShadowNode* m_second;    // 0x80
    CUnkTriple3 m_way;           // 0x84
    float m_reach;               // 0x90
    CUnkTriple3 m_from;          // 0x94
    void* m_maker;               // 0xa0
    int m_planeCount;            // 0xa4
    CUnkPlane m_planes[1];       // 0xa8: more than one, how many is not known here
};

// Makes the shadow again.
// FUNCTION: KNIGHTRIDER 0x00608ad0
void CDaviNiDynamicShadowVolume::Unk0x00608ad0(float p_time)
{
    float scale;
    int below = reinterpret_cast<CUnk0x006021d0*>(this)->Unk0x006021d0(&scale);
    if (below) {
        CUnkShadowNode* old = m_node->m_parent;
        if (m_road && m_road->m_lamp) {
            CUnkShadowLamp* lamp = m_road->m_lamp;
            if (old) {
                m_light = reinterpret_cast<const CUnkTriple3&>(Sum(lamp->m_place, old->m_place));
            }
            else {
                m_light = lamp->m_place;
            }
            if (Angle() != 0.0f) {
                CUnkTurn turn;
                reinterpret_cast<CUnkAboveTurn&>(turn).Unk0x005b2ba0(Angle());
                m_light = turn.Unk0x005b2e00(m_light);
            }
        }
        if (old != m_scene->m_parent) {
            if (old) {
                old->Unk0xa0(m_node);
                old->Unk0x60(-1.0f, true);
            }
            m_scene->m_parent->Unk0x9c(m_node, 0);
            m_scene->m_parent->Unk0x9c(m_second, 0);
            m_node->Unk0x60(-1.0f, true);
            reinterpret_cast<CUnkSceneNodeTimer*>(m_node)->Unk0x0056b1f0();
            reinterpret_cast<CUnkSceneNodeTimer*>(m_node)->Unk0x0056b5b0();
            old = m_node->m_parent;
        }
        CUnkShadowNode* parent = old;

        CUnkShadowNode* node = m_node;
        node->m_ownTurn = parent->m_turn.Unk0x005b2ff0();
        const CUnkTriple3* place = &parent->m_place;
        node = m_node;
        node->m_ownPlace = node->m_ownTurn.Unk0x005b2e00(Opposite(*place));

        m_count = 0;
        m_corners = m_node->m_mesh->m_corners;
        m_texture = m_node->m_mesh->m_texture;
        Unk0x00608430();

        unsigned int count = 0;
        CUnkShadowHits* hits[16];
        m_road->m_owner->Unk0x34(m_from, m_way, m_reach, 16, hits, &count, below);
        if (count > 0) {
            CUnkTriple3 way = m_light - *place;
            way.Normalize();
            m_way = -way;
            m_from = *place;
            m_reach = 2500.0f;
            CUnkTriple3 edge = *place + way * (parent->m_size * 0.5f);
            for (unsigned int i = 0; i < count; i++) {
                CUnkShadowHits* hit = hits[i];
                int amount = hit->m_count;
                if (amount <= 0) {
                    continue;
                }
                const int* firsts = hit->m_triangles;
                int j = 0;
                const CUnkTriple3* corners = hit->m_points->m_corners;
                do {
                    const CUnkTriple3* triangle = &corners[firsts[j]];
                    CUnkTriple3 sides[3];
                    sides[0] = triangle[0] - m_from;
                    sides[1] = triangle[1] - triangle[0];
                    sides[2] = triangle[2] - triangle[0];
                    float first;
                    float second;
                    Unk0x006085b0(sides, &first, &second);
                    CUnkTriple3 nearest = sides[0] + sides[1] * first + sides[2] * second;
                    CUnkTriple3 along = m_way * nearest.Dot(m_way);
                    if ((nearest - along).SquaredLength() <= m_reach) {
                        for (int k = 0; k < g_unk0x0067575c; k++) {
                            m_planeCount = 0;
                            for (int n = 0; n < g_unk0x00674b30[k]->m_source->m_count; n++) {
                                AddPlane(g_unk0x00674b30[k]->m_entries[n]);
                            }
                            AddPlane(CUnkPlane(way, edge));
                            Unk0x00609570(triangle, 0);
                        }
                    }
                    j++;
                } while (j < hit->m_count);
            }
        }
        Unk0x00609b80();

        bool some = HasCorners();
        CUnkShadowMesh* mesh = m_node->m_mesh;
        if (some) {
            CUnkTriple3* corners = mesh->m_corners;
            float nearest = 3.402823466e+38F;
            CUnkTriple3 middle = g_unk0x0065ce60;
            int cornerCount = m_count;
            for (int i = 0; i < cornerCount; i++) {
                middle.Add(corners[i]);
                float distance = (corners[i] - *place).SquaredLength();
                if (distance < nearest) {
                    nearest = distance;
                }
            }
            middle.Scale(1.0f / cornerCount);
            mesh->m_centre = middle;

            float strength = ShadowStrength(static_cast<float>(sqrt(nearest)), m_start, m_end);
            Approach(strength, Limit(p_time));
            if (m_strength > 0.01f) {
                CUnkShadowColour colour(0.0f, 0.0f, 0.0f, m_strength);
                CUnkShadowColour* colours = mesh->m_colours;
                float furthest = 0.0f;
                for (int n = 0; n < m_count; n++) {
                    float distance = (middle - corners[n]).SquaredLength();
                    if (distance > furthest) {
                        furthest = distance;
                    }
                    colours[n] = colour;
                }
                mesh->m_radius = static_cast<float>(sqrt(furthest));
                mesh->m_changed = 0xffff;
                mesh->m_triangles = m_count / 3;
                m_node->SetTriangles(m_count / 3);
                m_node->m_mesh->Unk0x2c(m_count);
                m_node->Unk0x60(-1.0f, true);
                m_node->m_hidden = false;
                return;
            }
        }
        mesh->m_centre = *place;
        mesh->m_radius = 50.0f;
        mesh->m_triangles = 0;
        m_node->SetTriangles(0);
        m_node->m_mesh->Unk0x2c(0);
    }
    m_node->m_hidden = true;
}
// Cuts a triangle along the planes from p_plane on, and adds what lies behind all of them to the corners.
// FUNCTION: KNIGHTRIDER 0x00609570
void CDaviNiDynamicShadowVolume::Unk0x00609570(const CUnkTriple3* p_triangle, int p_plane)
{
    bool inFront = true;
    bool behind = true;
    int sides[3];
    float distances[3];
    int i;
    for (i = 0; i < 3; i++) {
        float distance = m_planes[p_plane].Distance(p_triangle[i]);
        distances[i] = distance;
        if (distance < 0.0001f) {
            if (distance > -0.0001f) {
                sides[i] = 0;
            }
            else {
                sides[i] = -1;
                inFront = false;
            }
        }
        else {
            sides[i] = 1;
            behind = false;
        }
    }
    if (inFront) {
        return;
    }
    if (behind) {
        if (p_plane == m_planeCount - 1) {
            AddCorner(p_triangle[0]);
            AddCorner(p_triangle[1]);
            AddCorner(p_triangle[2]);
        }
        else {
            Unk0x00609570(p_triangle, p_plane + 1);
        }
        return;
    }

    CUnkTriple3 cut[5];
    unsigned int count = 0;
    for (i = 0; i < 3; i++) {
        int next = (i + 1) % 3;
        if (sides[i] <= 0 && sides[next] <= 0) {
            cut[count] = p_triangle[next];
            count++;
        }
        else if (sides[i] == 1 && sides[next] == -1) {
            float part = distances[i] / (distances[i] - distances[next]);
            cut[count] = p_triangle[i] + (p_triangle[next] - p_triangle[i]) * part;
            cut[count + 1] = p_triangle[next];
            count += 2;
        }
        else if (sides[i] == -1 && sides[next] == 1) {
            float part = distances[i] / (distances[i] - distances[next]);
            cut[count] = p_triangle[i] + (p_triangle[next] - p_triangle[i]) * part;
            count++;
        }
        else if (sides[i] > 0 && sides[next] == 0) {
            cut[count] = p_triangle[next];
            count++;
        }
        if (count >= 4) {
            count = 4;
            break;
        }
    }

    if (p_plane == m_planeCount - 1) {
        if (count == 3) {
            AddCorner(cut[0]);
            AddCorner(cut[1]);
            AddCorner(cut[2]);
        }
        else {
            AddCorner(cut[0]);
            AddCorner(cut[1]);
            AddCorner(cut[2]);
            AddCorner(cut[0]);
            AddCorner(cut[2]);
            AddCorner(cut[3]);
        }
    }
    else if (count == 3) {
        Unk0x00609570(cut, p_plane + 1);
    }
    else {
        CUnkTriple3 second[3];
        second[0] = cut[0];
        second[1] = cut[2];
        second[2] = cut[3];
        Unk0x00609570(cut, p_plane + 1);
        Unk0x00609570(second, p_plane + 1);
    }
}

// FUNCTION: KNIGHTRIDER 0x00609b80
void CDaviNiDynamicShadowVolume::Unk0x00609b80()
{
    CUnkShadowNode* parent = m_node->m_parent;
    CUnkTriple3 middle = parent->m_place;
    CUnkTriple3 way;
    way = middle - m_light;
    way.m_z = 0.0f;
    way.Normalize();
    CUnkTriple3 side;
    side = UnitCross(way, CUnkTriple3(0.0f, 0.0f, 1.0f));
    CUnkPlane across;
    across = CUnkPlane(side, middle);
    CUnkPlane along;
    along = CUnkPlane(way, middle);
    float acrossScale = 1.0f / (m_width * 2.0f);
    float alongScale = 1.0f / (m_height * 2.0f);

    CUnkRoadOwner* owner = m_road->m_owner;
    float scale;
    CUnkRoadPlace* place = reinterpret_cast<CUnkRoadPlace*>(reinterpret_cast<CUnk0x006021d0*>(this)->Unk0x006021d0(&scale));
    int index = owner->m_road->Unk0x004ae240(parent->m_place, place->Index());
    CUnkSide* roadSide = owner->m_road->m_points[index];
    CUnkTriple3 shift;
    if (static_cast<char>(roadSide->Unk0x004ad610(&parent->m_place.m_x))) {
        shift.m_x = roadSide->m_alongZ * -0.2f;
        shift.m_y = roadSide->m_alongX * 0.2f;
    }
    else {
        shift.m_x = roadSide->m_alongZ * 0.2f;
        shift.m_y = roadSide->m_alongX * -0.2f;
    }
    if (m_unk0x70) {
        for (int i = 0; i < m_count; i++) {
            m_texture[i].m_u = across.Distance(m_corners[i]) * acrossScale + 0.5f;
            m_texture[i].m_v = 1.0f - (along.Distance(m_corners[i]) * alongScale + 0.5f);
            CUnkTriple3& corner = m_corners[i];
            corner.m_x += shift.m_x;
            corner.m_y += shift.m_y;
            corner.m_z = corner.Z() + 1.0f;
        }
    }
    else {
        for (int i = 0; i < m_count; i++) {
            CUnkTriple3& corner = m_corners[i];
            corner.m_x += shift.m_x;
            corner.m_y += shift.m_y;
            corner.m_z = corner.Z() + 1.0f;
        }
    }
}
