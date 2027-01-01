// How a planetoid is drawn to its target. CEffectPlanetoid is the game's name (from its RTTI); the others are ours.

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

class CLeaf0x004023f0 {
public:
    float Unk0x004023f0(); // leaf_getters_100c.cpp: the length
};

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVector3 operator-(const CUnkVector3& p_other) const
    {
        return CUnkVector3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkVector3 operator*(float p_scale) const { return CUnkVector3(m_x * p_scale, m_y * p_scale, m_z * p_scale); }
    void operator+=(const CUnkVector3& p_other)
    {
        m_x += p_other.m_x;
        m_y += p_other.m_y;
        m_z += p_other.m_z;
    }
    void operator*=(float p_scale)
    {
        m_x *= p_scale;
        m_y *= p_scale;
        m_z *= p_scale;
    }
    // Makes the length 1 and gives what it was.
    float Normalise()
    {
        float length = reinterpret_cast<CLeaf0x004023f0*>(this)->Unk0x004023f0();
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
            length = 0.0f;
        }
        return length;
    }

    float m_x;
    float m_y;
    float m_z;
};

// The same three numbers, with the constructor that the original calls.
struct CUnkThree : public CUnkVector3 {
    CUnkThree(float p_x, float p_y, float p_z); // 0x0041fcd0, tiny_methods.cpp
};

struct CUnkPlacing {
    float m_turn[9];     // 0x00
    CUnkVector3 m_place; // 0x24
    float m_scale;       // 0x30
};

// A node of the scene.
class CUnkSceneParent {
public:
    virtual ~CUnkSceneParent();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Update(float p_time, bool p_unk); // 0x60
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94();
    virtual void Unk0x98();
    virtual void Attach(void* p_child, bool p_unk); // 0x9c

    char m_unk0x04[0x18 - 0x04];
    CUnkSceneParent* m_parent; // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CUnkPlacing m_local; // 0x2c
    CUnkPlacing m_world; // 0x60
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

// Its constructor is in object_constructors.cpp, where it has its base class CEffect and m_target is a counted pointer.
// The base is left out here; the function is in the second place of the table at 0x00614780.
class CEffectPlanetoid {
public:
    void Unk0x004f92a0(const CUnkStep* p_step); // vtable+0x04

    CUnkSceneParent* Node() const { return m_hasNode ? m_node : 0; }
    void SetPlace(const CUnkVector3& p_place) { Node()->m_local.m_place = p_place; }

    char m_unk0x00[0x34];
    CUnkLevelScene* m_level; // 0x34
    char m_unk0x38[0x94 - 0x38];
    bool m_hasNode;          // 0x94
    CUnkSceneParent* m_node; // 0x98
    char m_unk0x9c[0xd4 - 0x9c];
    CUnkSceneParent* m_target; // 0xd4
    CUnkVector3 m_speed;       // 0xd8
};

// The node is first taken out of its group and put at the root of the scene. Its placing in the world becomes its own
// placing, so it stays at the same place only when the root has no placing itself. Then its speed turns little by little
// towards 35000 units a second in the direction of the target; within 150 units of it that turning gets weaker, in
// proportion to the distance.
// Only the first part checks for a missing node. After that Node() can give 0 (0x004f9326), which is used all the same:
// that is the original's.
// The small functions of the vector and SetPlace LIKELY only serve the match in this form.
// FUNCTION: KNIGHTRIDER 0x004f92a0
void CEffectPlanetoid::Unk0x004f92a0(const CUnkStep* p_step)
{
    if (m_target) {
        if (m_hasNode && m_node) {
            CUnkSceneParent* node = Node();
            CUnkSceneParent* root = m_level->m_scene->m_root;
            if (node->m_parent != root) {
                CUnkPlacing placing = node->m_world;
                root->Attach(node, false);
                // By way of a reference, which was found by trying: it puts the copy before the call.
                CUnkPlacing& local = node->m_local;
                local = placing;
                node->Update(-1.0f, true);
            }
        }
        CUnkSceneParent* node = Node();
        CUnkVector3 way = m_target->m_world.m_place - node->m_local.m_place;
        float length = way.Normalise();
        way *= 35000.0f;
        float factor = p_step->Time() * 0.1f;
        if (length < 150.0f) {
            factor = factor * length / 150.0f;
        }
        m_speed += (way - m_speed) * factor;
        CUnkVector3 move = m_speed * p_step->Time();
        SetPlace(CUnkThree(node->m_local.m_place.m_x + move.m_x, node->m_local.m_place.m_y + move.m_y,
            node->m_local.m_place.m_z + move.m_z));
        Node()->Update(-1.0f, true);
    }
    reinterpret_cast<CUnk0x004e99b0*>(this)->Unk0x004e99a0();
}
