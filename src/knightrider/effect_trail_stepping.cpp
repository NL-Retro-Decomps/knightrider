// The step of the trail of an effect: a tube of strips of triangles along the way that its target went.
// CEffectTrail and NiTriStrips are the game's names (from its RTTI); members, functions and the other names are ours.

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator+(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkTriple3 operator*(float p_scale) const { return CUnkTriple3(m_x * p_scale, m_y * p_scale, m_z * p_scale); }
    void operator-=(const CUnkTriple3& p_other)
    {
        m_x -= p_other.m_x;
        m_y -= p_other.m_y;
        m_z -= p_other.m_z;
    }
    float Dot(const CUnkTriple3& p_other) const { return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z; }
    CUnkTriple3 Cross(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_y * p_other.m_z - m_z * p_other.m_y, m_z * p_other.m_x - m_x * p_other.m_z,
            m_x * p_other.m_y - m_y * p_other.m_x);
    }
    float LengthByDoubles() const
    {
        double z = m_z;
        double y = m_y;
        return static_cast<float>(sqrt(m_x * m_x + y * y + z * z));
    }
    // Makes the length one; a vector of almost nothing becomes zero.
    void Normalise()
    {
        float length = static_cast<float>(sqrt(m_x * m_x + m_y * m_y + m_z * m_z));
        if (length > 0.000001f) {
            float scale = g_unk0x0060e420 / length;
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
    // The same, only for the match: 0x004fa730 has the one form for one vector and the other form for the other. The two
    // doubles are as in audible_vehicle_collision.cpp.
    void NormaliseByDoubles()
    {
        float length = LengthByDoubles();
        if (length > 0.000001f) {
            float scale = g_unk0x0060e420 / length;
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

struct CUnkMatrix33 {
    float m_values[9];
};

extern CUnkTriple3 g_unk0x0065ce60;  // small_vectors.cpp: the zero point
extern CUnkMatrix33 g_unk0x0065cee0; // small_vectors.cpp: no rotation

struct CUnkShapePoint;

// The engine's own, as in constructors_with_steps.cpp.
class CUnkBound {
public:
    void Unk0x005b5e60(int p_count, const CUnkShapePoint* p_points); // the ball around these points
};

struct CUnkBall {
    CUnkTriple3 m_centre; // 0x00
    float m_radius;       // 0x0c
};

struct CUnkSkinTint {
    CUnkSkinTint(float p_r, float p_g, float p_b, float p_a) : m_r(p_r), m_g(p_g), m_b(p_b), m_a(p_a) {}

    float m_r; // 0x00
    float m_g; // 0x04
    float m_b; // 0x08
    float m_a; // 0x0c
};

struct CUnkSkinPlace {
    float m_u; // 0x00
    float m_v; // 0x04
};

struct CUnkPlacing {
    void SetScale(float p_scale) { m_scale = static_cast<float>(fabs(p_scale)); }

    CUnkMatrix33 m_turn; // 0x00
    CUnkTriple3 m_place; // 0x24
    float m_scale;       // 0x30
};

// A node of the scene.
class CUnkSceneParent {
public:
    virtual ~CUnkSceneParent();
    virtual void v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34(), v38();
    virtual void v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c();
    virtual void Update(float p_time, bool p_unk); // vtable+0x60
    virtual void v64(), v68(), v6c(), v70(), v74(), v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98();
    virtual void Attach(CUnkSceneParent* p_child, bool p_unk); // vtable+0x9c

    void SetPlace(const CUnkTriple3& p_place) { m_local.m_place = p_place; }
    void SetTurn(const CUnkMatrix33& p_turn) { m_local.m_turn = p_turn; }
    void SetScale(float p_scale) { m_local.SetScale(p_scale); }
    void Hide(bool p_hidden)
    {
        if (p_hidden) {
            m_flags |= 1;
        }
        else {
            m_flags &= ~1;
        }
    }

    char m_unk0x04[0x14 - 0x04];
    unsigned short m_flags;    // 0x14
    CUnkSceneParent* m_parent; // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CUnkPlacing m_local; // 0x2c
    CUnkPlacing m_world; // 0x60
};

// What the strips are made of: CUnkSkinMesh of bolt_effect.h, with more of its members.
struct CUnkTrailMesh {
    char m_unk0x00[0x0c];
    CUnkBall m_ball;       // 0x0c
    CUnkTriple3* m_places; // 0x1c
    char m_unk0x20[0x24 - 0x20];
    CUnkSkinTint* m_colours;   // 0x24
    CUnkSkinPlace* m_textures; // 0x28
    char m_unk0x2c[0x2e - 0x2c];
    unsigned short m_changed; // 0x2e
    char m_unk0x30[0x3c - 0x30];
    unsigned short* m_lengths; // 0x3c
    unsigned short* m_indices; // 0x40
};

class NiTriStrips : public CUnkSceneParent {
public:
    char m_unk0x94[0xe8 - 0x94];
    CUnkTrailMesh* m_mesh; // 0xe8
};

struct CUnkSceneHolder {
    char m_unk0x00[0x08];
    CUnkSceneParent* m_root; // 0x08
};

struct CUnkLevelScene {
    char m_unk0x00[0x60];
    CUnkSceneHolder* m_scene; // 0x60
};

struct CUnkStep {
    float Time() const { return m_time; }

    float m_unk0x00;
    float m_time; // 0x04
};

class CUnk0x004e99b0 {
public:
    void Unk0x004e99a0(); // small_forwards.cpp
};

// The names between quotes are the game's own for the settings: 0x004fa1d0 reads them (maker_factory_methods.cpp).
// m_target and m_strips are counted pointers in the game (effect_trail_destructors.cpp).
class CEffectTrail {
public:
    void Unk0x004fa320(); // effect_trail_strip_making.cpp: makes the strips
    void Unk0x004fa730(const CUnkStep* p_step);

    CUnkSceneParent* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x34];
    CUnkLevelScene* m_level; // 0x34
    char m_unk0x38[0x94 - 0x38];
    bool m_hasNode;          // 0x94
    CUnkSceneParent* m_node; // 0x98
    char m_unk0x9c[0xd8 - 0x9c];
    CUnkSceneParent* m_target; // 0xd8: the node that the trail follows
    float m_wait;              // 0xdc: the time until the next ring
    float m_interval;          // 0xe0: "Interval"
    float m_fadeSpeed;         // 0xe4: "FadeSpeed"
    NiTriStrips* m_strips;     // 0xe8
    int m_filled;              // 0xec: how many rings are filled so far
    int m_steps;               // 0xf0: "NrRings"
    int m_sides;               // 0xf4: "NrSides"
    int m_next;                // 0xf8: the ring that is filled next
    float m_radius;            // 0xfc: "Radius"
    CUnkTriple3 m_last;        // 0x100: where the target was at the last ring
    CUnkTriple3 m_side;        // 0x10c: a direction at right angles to the trail there
    CUnkTriple3* m_path;       // 0x118: the middle of each ring
};

// The corners are places in the world: the node of the trail is hung at the root of the scene without a placing of its own.
// In each step every corner loses a part of its colour's strength and goes the same part of the way to the middle of its
// ring, so that the trail fades and gets thinner. When it is time for it, a new ring is laid around the target, in the
// place of the oldest one. Its side direction is that of the last ring, made square to the new piece of the trail.
// A ring has one corner more than there are sides: the last one lies on the first, with another place in the texture. That
// place is the number divided by the number of corners, so it stays below 1, and the other one is the number of the ring.
// Each strip goes from the newest ring back. The strips are shown from three rings on.
// Found by trying: m_path[..] as a reference, SetScale() in two steps, the two forms of the length, and the way in which
// the two indices are numbered.
// Does not match yet, by two places. For up.m_x times the scaled cosine the original loads the cosine first (0x004fabe1).
// And the 1.0 that is divided by the number of corners, before the loop over them, is g_unk0x0060e420 there (0x004fab62).
// With that name instead of 1.0f the compiler does the division in the loop, and with the quotient in a variable of its own
// before the loop more of the code differs.
// FUNCTION: KNIGHTRIDER 0x004fa730
void CEffectTrail::Unk0x004fa730(const CUnkStep* p_step)
{
    if (m_target) {
        if (m_hasNode && m_node) {
            CUnkSceneParent* node = Node();
            CUnkSceneParent* root = m_level->m_scene->m_root;
            if (node->m_parent != root) {
                root->Attach(node, false);
                node->SetPlace(g_unk0x0065ce60);
                node->SetTurn(g_unk0x0065cee0);
                node->SetScale(1.0f);
                node->Update(-1.0f, true);
            }
        }
        if (!m_strips) {
            Unk0x004fa320();
        }
        int corners = m_sides + 1;
        int points = m_steps * corners;
        CUnkTrailMesh* mesh = m_strips->m_mesh;
        CUnkSkinTint* colours = mesh->m_colours;
        CUnkTriple3* places = mesh->m_places;
        CUnkSkinPlace* textures = mesh->m_textures;
        float fade = p_step->Time() * m_fadeSpeed;
        for (int i = 0; i < points; i++) {
            const CUnkTriple3& middle = m_path[i / corners];
            colours[i].m_a -= fade;
            places[i] = places[i] + (middle - places[i]) * fade;
        }
        mesh->m_changed = 0xffff;
        m_wait -= p_step->Time();
        if (m_wait <= 0.0f) {
            m_wait += m_interval;
            unsigned short* lengths = mesh->m_lengths;
            unsigned short* indices = mesh->m_indices;
            const CUnkTriple3& place = m_target->m_world.m_place;
            m_path[m_next] = place;
            CUnkTriple3 line = m_last - place;
            CUnkTriple3 side = m_side;
            line.Normalise();
            side -= line * line.Dot(side);
            side.NormaliseByDoubles();
            CUnkTriple3 up = side.Cross(line);
            m_side = side;
            m_last = place;
            int first = m_next * corners;
            for (int j = 0; j < corners; j++) {
                float angle = j * 6.2831855f / m_sides;
                places[first + j] = place + up * (static_cast<float>(cos(angle)) * m_radius) +
                                    side * (static_cast<float>(sin(angle)) * m_radius);
                colours[first + j] = CUnkSkinTint(1.0f, 1.0f, 1.0f, 1.0f);
                textures[first + j].m_u = j * (1.0f / corners);
                textures[first + j].m_v = static_cast<float>(m_next);
            }
            if (m_filled < m_steps) {
                m_filled++;
            }
            for (int k = 0; k < m_sides; k++) {
                lengths[k] = m_filled * 2;
                int index = lengths[k] * k;
                int row = m_next * corners;
                for (int n = 0; n < m_filled; n++) {
                    if (row < 0) {
                        row += points;
                    }
                    indices[index + n * 2] = row + k + 1;
                    indices[index + n * 2 + 1] = row + k;
                    row -= corners;
                }
            }
            m_next = (m_next + 1) % m_steps;
            if (m_filled > 2) {
                m_strips->Hide(false);
            }
            CUnkBall ball;
            ball.m_radius = 0.0f;
            mesh->m_changed = 0xffff;
            ball.m_centre = g_unk0x0065ce60;
            reinterpret_cast<CUnkBound&>(ball).Unk0x005b5e60(
                m_filled * corners, reinterpret_cast<const CUnkShapePoint*>(places));
            mesh->m_ball = ball;
            m_strips->Update(-1.0f, true);
        }
    }
    reinterpret_cast<CUnk0x004e99b0*>(this)->Unk0x004e99a0();
}
