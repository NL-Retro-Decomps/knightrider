// The waves of a piece of water. CDaviGameObjectWater is the game's name (from its RTTI); the other names are ours.

#include "davi_game_object_water.h"

#include <math.h>

// As the one in davi_array.h, with the larger of two taken by a choice: the original has that here.
template <>
inline int DaviArray<CUnkTriple>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    const int limit = static_cast<int>(0x7fffffff / sizeof(CUnkTriple));
    if (capacity > limit) {
        capacity = limit;
    }
    return capacity;
}

struct CUnkTurn {
    CUnkTriple Unk0x005b2e00(const CUnkTriple& p_point) const; // the engine's: turns a point

    float m_entry[3][3];
};

struct CUnkTriple3;
struct CUnkMatrix33;
extern CUnkTriple3 g_unk0x0065ce60;  // small_vectors.cpp: the zero vector
extern CUnkMatrix33 g_unk0x0065cee0; // small_vectors.cpp: no rotation
extern float g_unk0x0065bdc4[360];   // sine_table_and_controls.cpp: the sine of every degree

// The points of the shape.
class CUnkWaterMesh {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34(); // vtable+0x34: LIKELY works the normals out again

    char m_unk0x04[0x08 - 0x04];
    unsigned short m_count; // 0x08
    char m_unk0x0a[0x1c - 0x0a];
    CUnkTriple* m_places; // 0x1c
    void* m_normals;      // 0x20: LIKELY the normals
    char m_unk0x24[0x2e - 0x24];
    unsigned short m_changed; // 0x2e
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: release

    int m_unk0x00;
    int m_refs; // 0x04
};

struct CUnkWaterShape : public CUnkOwnCounted {
    char m_unk0x08[0x2c - 0x08];
    CUnkTurn m_turn;    // 0x2c
    CUnkTriple m_place; // 0x50
    char m_unk0x5c[0x60 - 0x5c];
    CUnkTurn m_worldTurn;    // 0x60
    CUnkTriple m_worldPlace; // 0x84
    char m_unk0x90[0xe8 - 0x90];
    CUnkWaterMesh* m_mesh; // 0xe8
};

// The pointer at 0xe0 as these functions use it: here its release is a call.
struct CUnkWaterShapePtr {
    void operator=(CUnkWaterShape* p_shape)
    {
        if (p_shape) {
            p_shape->m_refs++;
        }
        if (m_shape) {
            m_shape->Unk0x00403d90();
        }
        m_shape = p_shape;
    }
    CUnkWaterShape* operator->() const { return m_shape; }

    CUnkWaterShape* m_shape; // 0x00
};

struct CUnkWalked;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

struct CUnkShapeType;
extern CUnkShapeType g_unk0x0065ca88; // the type of a shape, of shape_triangles.cpp

// The nested choice makes the compiler test the result again, as the original does.
inline CUnkWaterShape* CastShape(const void* p_type, CUnkWalker* p_object)
{
    return reinterpret_cast<CUnkWaterShape*>(
        p_object ? (p_object->Unk0x0043abd0(static_cast<const CUnkWalked*>(p_type)) ? p_object : 0) : 0);
}

struct CUnkWaterNode {
    char m_unk0x00[0xe4];
    CUnkWalker** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
    unsigned int m_used; // 0xf0: how many slots are filled
};

// The node that every game object has.
struct CUnkWaterNodeRef {
    char m_unk0x00[0x94];
    bool m_hasNode;        // 0x94
    CUnkWaterNode* m_node; // 0x98

    CUnkWaterNode* Node() const { return m_hasNode ? m_node : 0; }
};

static inline CUnkWaterNode* NodeOf(const CDaviGameObjectWater* p_water)
{
    return reinterpret_cast<const CUnkWaterNodeRef*>(p_water)->Node();
}

static inline CUnkWaterShapePtr& ShapeOf(CDaviGameObjectWater* p_water)
{
    return reinterpret_cast<CUnkWaterShapePtr&>(p_water->m_shape);
}

// Takes the first shape of the node, keeps where its points are in the world, and puts the shape itself in the origin.
// Two quirks of the original. The loop runs to the number of filled slots (0xf0), not to the size of the array (0xec) as
// 0x00529c20 does: with an empty slot in between, the last children are left out. And when no shape is found, the
// pointer at 0xe0 is used without a test (0x0052c2d7).
// FUNCTION: KNIGHTRIDER 0x0052c260
void CDaviGameObjectWater::Unk0x0052c260()
{
    CUnkWaterShapePtr& shape = ShapeOf(this);
    for (unsigned int i = 0; i < NodeOf(this)->m_used; i++) {
        CUnkWaterShape* found = CastShape(&g_unk0x0065ca88, NodeOf(this)->m_children[i]);
        if (found) {
            shape = found;
            break;
        }
    }
    CUnkTriple* places = shape->m_mesh->m_places;
    CUnkTriple place = shape->m_worldPlace;
    CUnkTurn turn = shape->m_worldTurn;
    for (int j = 0; j < shape->m_mesh->m_count; j++) {
        m_rest.Add(place + turn.Unk0x005b2e00(places[j]));
    }
    shape->m_turn = reinterpret_cast<const CUnkTurn&>(g_unk0x0065cee0);
    shape->m_place = reinterpret_cast<const CUnkTriple&>(g_unk0x0065ce60);
}

// Moves every point up and down. The countdown goes round for ever and gives the angle in degrees; how far a point is
// along the two axes shifts it.
// FUNCTION: KNIGHTRIDER 0x0052c430
bool CDaviGameObjectWater::Unk0x0052c430(int p_unk0, int p_unk1)
{
    if (!m_countdown.Step(m_now)) {
        m_countdown.Start(m_waveTime);
    }
    // The order of these, the row outside the loop and the two products by themselves were found by trying forms.
    CUnkWaterMesh* mesh = ShapeOf(this)->m_mesh;
    CUnkTriple* places = mesh->m_places;
    int count = mesh->m_count;
    float level = -ShapeOf(this)->m_worldPlace.m_z;
    float angle = m_countdown.Left() * 360.0f;
    DaviArray<CUnkTriple>& row = m_rest;
    for (int i = 0; i < count; i++) {
        const CUnkTriple& rest = row[i];
        float y = rest.m_y * m_wavePeriodY;
        int along = static_cast<int>(fabs(y) + angle) % 360;
        float x = m_wavePeriodX * rest.m_x;
        int across = static_cast<int>(fabs(x) + angle) % 360;
        places[i].m_z = g_unk0x0065bdc4[along] * g_unk0x0065bdc4[across] * m_waveAmp + rest.m_z + level;
    }
    unsigned short changed = 1;
    if (mesh->m_normals) {
        mesh->V34();
        changed = 3;
    }
    mesh->m_changed |= changed;
    return true;
}
