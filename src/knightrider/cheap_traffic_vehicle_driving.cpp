// Putting a cheap traffic vehicle on the road, one step of it, and its indicators. CAICheapTrafficVehicle and the class
// names without Unk or Leaf in them are the game's (from its RTTI); the other names are ours.

#include "davi_rc.h"
#include "cheap_traffic_parts.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0
extern CUnkTriple3 g_unk0x0065ce60; // small_vectors.cpp: the zero vector

struct CUnkTurnedBody;
struct CUnkTurnVector;
struct CUnkMovedThing;
struct CUnkPiece;
struct CUnkPlacedThing;

class CUnkTurningObject {
public:
    void Unk0x00520630(CUnkTurnedBody* p_body, const CUnkTurnVector& p_from,
        const CUnkTurnVector& p_to); // direction_turning.cpp: places the node and turns it
};

void Unk0x005204b0(CUnkMovedThing* p_thing);                             // small_vectors.cpp
void Unk0x00521650(CUnkPlacedThing* p_thing, const CUnkTriple3& p_from); // leaf_methods_three.cpp

class CUnk0x004bc640 {
public:
    void Unk0x004bc640(int p_unk); // small_leaves2.cpp
};

class CUnkListenedTo {
public:
    void Unk0x004b7d40(); // level_node_and_log_methods.cpp
};

// The next three are classes of the game, but not bases of the vehicle (its bases are in data/classes.tsv). The names come
// from the files that have these functions; the vehicle is cast to them so that the calls pair.
class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

class CAppGameObjectDedicated {
public:
    void Unk0x004b7b40(bool p_value); // small_defaults.cpp
};

class CDaviGameObjectGraphicalVehicle {
public:
    void Unk0x004b74a0(void* p_unk); // leaf_methods_three.cpp
};

class CUnk0x005161a0 {
public:
    void Unk0x005161a0(const float* p_point); // leaf_methods_one.cpp
};

class CUnkPieceSink {
public:
    void Unk0x004b6d90(CUnkPiece* p_piece); // tiny_calls2.cpp
};

struct CUnkPoint {
    bool Unk0x00521b10(const CUnkPoint& p_other) const; // leaf_methods_four.cpp: whether they are equal
};

class CLeaf0x004023f0 {
public:
    float Unk0x004023f0(); // leaf_getters_100c.cpp: the length
};

struct CUnkTurn {
    float m_values[9];
};

// The node of the vehicle in the scene.
struct CUnkShownNode {
    void Show() { m_flags &= ~1; }

    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
    char m_unk0x16[0x2c - 0x16];
    CUnkTurn m_turn;     // 0x2c
    CUnkTriple3 m_place; // 0x50
};

struct CUnkWorldState {
    char m_unk0x00[0x98];
    int m_step; // 0x98
};

class CUnkFollowedBody {
public:
    void Unk0x004ccf60(); // body_refresh.cpp

    void BringUpToDate()
    {
        if (m_step != m_world->m_step) {
            Unk0x004ccf60();
        }
    }
    const CUnkTurn& Turn()
    {
        BringUpToDate();
        return m_turn;
    }
    const CUnkTriple3& Place()
    {
        BringUpToDate();
        return m_place;
    }

    char m_unk0x00[0x68];
    CUnkTurn m_turn;     // 0x68
    CUnkTriple3 m_place; // 0x8c
    char m_unk0x98[0xa4 - 0x98];
    int m_step; // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    CUnkWorldState* m_world; // 0xc0
};

#define STATE() (reinterpret_cast<CAICheapTrafficVehicleUpdateState*>(m_state.Get()))

// Puts the vehicle on the road at the first point, turned towards the second one, shows it and sets it going.
// FUNCTION: KNIGHTRIDER 0x005203c0
void CAICheapTrafficVehicle::Unk0x005203c0(const CUnkTriple3* p_from, const CUnkTriple3* p_to)
{
    CDaviGameState* node = m_shape->m_node;
    reinterpret_cast<CUnkTurningObject*>(this)->Unk0x00520630(reinterpret_cast<CUnkTurnedBody*>(node),
        *reinterpret_cast<const CUnkTurnVector*>(p_from), *reinterpret_cast<const CUnkTurnVector*>(p_to));
    Unk0x005204b0(reinterpret_cast<CUnkMovedThing*>(node));
    STATE()->m_unk0x48 = true;
    reinterpret_cast<CUnkShownNode*>(node)->Show();
    reinterpret_cast<CUnk0x004bc640*>(m_physics)->Unk0x004bc640(1);
    reinterpret_cast<CUnkListenedTo*>(this)->Unk0x004b7d40();
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(this)->Unk0x004b7820(node, 1);
    if (m_sound.m_index != -1) {
        SOUND(m_sound.m_index)->Unk0x004d3680(1);
    }
    m_unk0x2a0 = true;
    m_unk0x2ac++;
    m_unk0x2b0 = 0.0f;
    m_unk0x2bc = 0.0f;
    m_unk0x2b8 = 0;
    m_unk0x2b4 = false;
    m_unk0x274 = 0;
    m_unk0x278 = g_unk0x0065ce60;
    m_unk0x284 = -1.0f;
    m_unk0x2c4 = 0.0f;
    m_unk0x2c8 = 0.0f;
    reinterpret_cast<CAppGameObjectDedicated*>(this)->Unk0x004b7b40(true);
}

// One step: takes over where the body is, has the driver choose where to go (0x00520f60), unless m_unk0x270 is 0, and lets
// the forces of that choice work on the body.
// FUNCTION: KNIGHTRIDER 0x005214a0
void CAICheapTrafficVehicle::Unk0x005214a0(CUnkTrafficTick* p_tick)
{
    reinterpret_cast<CUnk0x005161a0*>(m_state.Get())->Unk0x005161a0(&p_tick->m_time);
    reinterpret_cast<CDaviGameObjectGraphicalVehicle*>(this)->Unk0x004b74a0(p_tick);
    void* waypoint = m_last.m_target;
    Unk0x0050af30(reinterpret_cast<CUnkArgs0x0050af30*>(p_tick)); // the same step of CVehicleBase
    if (waypoint != m_last.m_target) {
        m_unk0x2bc = 0.0f;
    }
    else {
        m_unk0x2bc += p_tick->Delta();
    }
    Unk0x00520b40(p_tick);
    CUnkFollowedBody* body = reinterpret_cast<CUnkFollowedBody*>(m_physics->m_body);
    CUnkShownNode* node = reinterpret_cast<CUnkShownNode*>(Node());
    if (reinterpret_cast<CUnkTrafficBody*>(body)->m_moves) {
        CUnkTriple3 before = node->m_place;
        node->m_place = body->Place();
        node->m_turn = body->Turn();
        Unk0x00521650(reinterpret_cast<CUnkPlacedThing*>(node), before);
        STATE()->m_unk0x48 = true;
    }
    switch (m_unk0x270) {
    case 1:
        Unk0x00520f60(p_tick);
        break;
    case 0:
        m_unk0x2bc = 0.0f;
        break;
    }
    CCheapPhysicalVehicle* physics = dynamic_cast<CCheapPhysicalVehicle*>(m_physics);
    physics->Unk0x00527910(p_tick, m_unk0x2c4, m_unk0x2c8);
    m_unk0x2b0 += p_tick->Delta();
    if (m_sink) {
        m_sink->Unk0x004b6d90(reinterpret_cast<CUnkPiece*>(this));
        m_sink->Unk0x004b6d90(reinterpret_cast<CUnkPiece*>(m_shape));
    }
}

static inline void Normalize(CUnkTriple3& p_vector)
{
    float length = reinterpret_cast<CLeaf0x004023f0*>(&p_vector)->Unk0x004023f0();
    if (length > 0.000001f) {
        float scale = g_unk0x0060e420 / length;
        p_vector.m_x *= scale;
        p_vector.m_y *= scale;
        p_vector.m_z *= scale;
    }
    else {
        p_vector.m_x = 0.0f;
        p_vector.m_y = 0.0f;
        p_vector.m_z = 0.0f;
    }
}

static inline float Dot(const CUnkTriple3& a, const CUnkTriple3& b)
{
    return a.m_x * b.m_x + a.m_y * b.m_y + a.m_z * b.m_z;
}

static inline CUnkThree Cross(const CUnkTriple3& a, const CUnkTriple3& b)
{
    return CUnkThree(a.m_y * b.m_z - a.m_z * b.m_y, a.m_z * b.m_x - a.m_x * b.m_z, a.m_x * b.m_y - a.m_y * b.m_x);
}

// Lets the vehicle indicate when the way to m_unk0x278 (from 0x00520f60: the middle of the waypoints ahead) turns away
// from the way it moves: the cosine of the angle is below 0.98, which is some 11 degrees. The lamp is on for the
// first 0.4 of every 0.8 of m_time of the level, LIKELY seconds, counted from the moment that the side was chosen.
// FUNCTION: KNIGHTRIDER 0x005218a0
void CAICheapTrafficVehicle::Unk0x005218a0()
{
    int indicator = 0;
    if (!reinterpret_cast<CUnkPoint*>(&m_unk0x278)->Unk0x00521b10(reinterpret_cast<CUnkPoint&>(g_unk0x0065ce60))) {
        CUnkTriple3 way = m_velocity;
        Normalize(way);
        CUnkTriple3 wanted = m_unk0x278 - m_place;
        Normalize(wanted);
        if (Dot(way, wanted) < 0.98f) {
            CUnkTriple3 cross = Cross(wanted, way);
            if (cross.m_z < 0.0f) {
                indicator = 1;
            }
            else {
                indicator = 2;
            }
        }
    }
    if (indicator != m_unk0x274) {
        m_unk0x274 = indicator;
        if (indicator != 0) {
            m_unk0x284 = m_level->Time();
        }
    }
    CUnkTrafficLamps* lamps = &m_shape->m_wanted;
    if (m_unk0x274 == 0) {
        lamps->m_rightIndicator = 0;
        lamps->m_leftIndicator = 0;
    }
    else {
        bool on = static_cast<unsigned int>((m_level->m_time - m_unk0x284) * 100.0f) % 80 < 40;
        if (m_unk0x274 == 2) {
            lamps->m_leftIndicator = 0;
            lamps->m_rightIndicator = on ? 1 : 0;
        }
        else {
            lamps->m_leftIndicator = on ? 1 : 0;
            lamps->m_rightIndicator = 0;
        }
    }
}
