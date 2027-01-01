#ifndef DEDICATED_OBJECT_PARTS_H
#define DEDICATED_OBJECT_PARTS_H

// What the steps of an entity and of a dedicated object use. CDaviGameObjectPhysics, CDaviGameObjectEntity,
// CRaceGameObjectEntity and CAppGameObjectDedicated are the game's names (from its RTTI); members, functions and the
// other names are ours.

#include "stepped_countdown.h"

struct CUnkEntityPoint {
    CUnkEntityPoint() {}
    CUnkEntityPoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkEntityPoint operator*(float p_scale) const
    {
        return CUnkEntityPoint(m_x * p_scale, m_y * p_scale, m_z * p_scale);
    }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkEntityTurn {
    float m_values[9];
};

inline void Swap(float& p_a, float& p_b)
{
    float a = p_a;
    p_a = p_b;
    p_b = a;
}

// The sounds count in units ten times as large, and have the second and the third axis the other way round
// (effect_sound_placing.cpp has the same).
inline void ToSoundPlace(CUnkEntityPoint& p_place)
{
    Swap(p_place.m_z, p_place.m_y);
    p_place = p_place * 0.1f;
}

struct CUnkEntityWorld {
    char m_unk0x00[0x48];
    bool m_simulated; // 0x48: name guessed, 0x004b9d60 moves the node to the body only when it is set
};

// The same structure as CUnkMineEvent of mine_states.cpp.
struct CUnkEntityStep {
    float m_now; // 0x00
    char m_unk0x04[0x0c - 0x04];
    CUnkEntityWorld* m_world; // 0x0c
};

// The node that shows the entity.
class CUnkEntityNode {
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
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void Update(float p_time, int p_unk); // vtable+0x60

    char m_unk0x04[0x2c - 0x04];
    CUnkEntityTurn m_turn;       // 0x2c: relative to the parent
    CUnkEntityPoint m_place;     // 0x50
    char m_unk0x5c[0x60 - 0x5c];
    CUnkEntityTurn m_worldTurn;  // 0x60
    CUnkEntityPoint m_worldPlace; // 0x84
};

// As in list_member_owner.cpp.
struct CNode {
    int m_unk0x00;
    CNode* m_previous; // 0x04
    CNode* m_next;     // 0x08
};

class CLeaf0x004c5830 {
public:
    void Unk0x004c5830(CNode* p_node); // leaf_getters_100c.cpp: takes the node out
    void Put(CNode* p_node, bool p_add)
    {
        if (p_add) {
            if (!m_head) {
                p_node->m_previous = 0;
                p_node->m_next = 0;
                m_head = p_node;
            }
            else {
                p_node->m_previous = m_head;
                p_node->m_next = 0;
                m_head->m_next = p_node;
                m_head = p_node;
            }
        }
        else {
            Unk0x004c5830(p_node);
        }
    }

    CNode* m_head; // 0x00
};

struct CUnkEntityOwner {
    // The same as the one of the list. The original reaches the list of the one owner through the owner and that of the
    // other directly (0x004b9f28, 0x004b9f86); with one form for both the compiler joins the two.
    void Put(CNode* p_node, bool p_add)
    {
        if (p_add) {
            if (!m_members.m_head) {
                p_node->m_previous = 0;
                p_node->m_next = 0;
                m_members.m_head = p_node;
            }
            else {
                p_node->m_previous = m_members.m_head;
                p_node->m_next = 0;
                m_members.m_head->m_next = p_node;
                m_members.m_head = p_node;
            }
        }
        else {
            m_members.Unk0x004c5830(p_node);
        }
    }

    char m_unk0x00[0x30];
    CLeaf0x004c5830 m_members; // 0x30
};

struct CUnkEntityBodyWorld {
    char m_unk0x00[0x98];
    int m_step; // 0x98
};

// The functions of the body, with the class that body_refresh.cpp and level_node_and_log_methods.cpp give them.
class CUnkFollowedBody {
public:
    void Unk0x004ccf60(); // body_refresh.cpp
    void Unk0x004b9fd0(); // level_node_and_log_methods.cpp: brings it up to date

    const CUnkEntityPoint& Place()
    {
        Unk0x004b9fd0();
        return m_place;
    }
    const CUnkEntityTurn& Turn()
    {
        if (m_step != m_world->m_step) {
            Unk0x004ccf60();
        }
        return m_turn;
    }

    char m_unk0x00[0x2c];
    bool m_active; // 0x2c
    char m_unk0x2d[0x68 - 0x2d];
    CUnkEntityTurn m_turn;   // 0x68
    CUnkEntityPoint m_place; // 0x8c
    char m_unk0x98[0xa4 - 0x98];
    int m_step; // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    CUnkEntityBodyWorld* m_world; // 0xc0
};

class CDaviGameObjectPhysics {
public:
    virtual ~CDaviGameObjectPhysics();

    char m_unk0x04[0x14 - 0x04];
    CUnkFollowedBody* m_body; // 0x14
};

class CUnkEntitySound {
public:
    virtual void V00();
    virtual void V04();
    virtual void Step(const CUnkEntityStep* p_step);      // vtable+0x08
    virtual void SetPlace(const CUnkEntityPoint* p_place); // vtable+0x0c
    virtual void V10();
    virtual void V14();
    virtual bool NeedsPlace(); // vtable+0x18: name guessed
};

class CDaviGameObjectEntity;

// What is told of the entity when its node moves.
class CUnkEntitySink {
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
    virtual void Moved(CDaviGameObjectEntity* p_entity); // vtable+0x24
};

class CDaviGameObjectEntity {
public:
    virtual ~CDaviGameObjectEntity();
    virtual void Step(const CUnkEntityStep* p_step); // vtable+0x04: dedicated_entity_step.cpp, 0x004b9d60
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
    virtual void V34();
    virtual void V38();
    virtual bool WantsSteps(); // vtable+0x3c

    CUnkEntityNode* Node() const { return m_hasNode ? m_node : 0; }
    void SetListed(bool p_listed)
    {
        if (p_listed != m_listed) {
            m_listed = p_listed;
            if (m_owner) {
                m_owner->Put(&m_link, p_listed);
            }
            else if (m_fallback) {
                m_fallback->m_members.Put(&m_link, p_listed);
            }
        }
    }

    char m_unk0x04[0x34 - 0x04];
    CUnkEntityOwner* m_fallback; // 0x34
    CUnkEntitySink* m_sink;      // 0x38
    int m_kind;                  // 0x3c
    char m_unk0x40[0x48 - 0x40];
    CNode m_link; // 0x48
    char m_unk0x54[0x74 - 0x54];
    bool m_active; // 0x74
    char m_unk0x75[0x94 - 0x75];
    bool m_hasNode; // 0x94
    CUnkEntityNode* m_node; // 0x98
    char m_unk0x9c[0xa0 - 0x9c];
    CUnkEntityOwner* m_owner; // 0xa0
    char m_unk0xa4[0xac - 0xa4];
    bool m_listed; // 0xac
    char m_unk0xad[0xc4 - 0xad];
    CDaviGameObjectPhysics* m_physics; // 0xc4
    CUnkEntitySound* m_sound;          // 0xc8
};

// As in dedicated_object_constructor.cpp. It has the step of its base (slot 1 of its table, 0x00613fd4).
class CRaceGameObjectEntity : public CDaviGameObjectEntity {
public:
    virtual ~CRaceGameObjectEntity();

    int m_unk0xcc;
};

// The object that a counted pointer holds, which empties when the object goes.
struct CUnkPartProxy {
    char m_unk0x00[0x08];
    void* m_object; // 0x08
};

template <class T>
class CUnkDedicatedPtr {
public:
    T* Object() const { return static_cast<T*>(m_proxy->m_object); }
    // Two methods: with one, the compiler jumps past the test that follows, and the original does not.
    T* Get() const { return !m_proxy ? 0 : Object(); }

    CUnkPartProxy* m_proxy;
};

class CUnkMinePart;

// 0x0052a080 reads the block at 0xd4 from the settings with the names given here. 0x005282a0 makes the objects at 0xf4 to
// 0x100, under the names given here.
class CAppGameObjectDedicated : public CRaceGameObjectEntity {
public:
    virtual ~CAppGameObjectDedicated();
    virtual void Step(const CUnkEntityStep* p_step); // vtable+0x04: dedicated_object_step.cpp, 0x00529800

    void Unk0x00529640(const CUnkEntityStep* p_step);

    char m_unk0xd0[0xd8 - 0xd0];
    float m_maxTime;     // 0xd8: "MaxSimulationTime"
    float m_maxSinceHit; // 0xdc: "MaxTimeSinceFirstCollision"
    float m_delay;       // 0xe0: "DelayBeforeFade"
    float m_fadeTime;    // 0xe4: "FadeTime"
    char m_unk0xe8[0xf0 - 0xe8];
    int m_soundIndex;                           // 0xf0
    CUnkDedicatedPtr<CUnkMinePart> m_particles; // 0xf4: "ParticleSystem"
    CUnkDedicatedPtr<CUnkMinePart> m_water;     // 0xf8: "Water"
    CUnkDedicatedPtr<CUnkMinePart> m_trigger;   // 0xfc: "Trigger"
    CUnkDedicatedPtr<CUnkMinePart> m_animation; // 0x100: "GOTimeControllerAnimation"
    char m_unk0x104[0x110 - 0x104];
    float m_startTime; // 0x110: name guessed
    float m_firstHit;  // 0x114: name guessed
    char m_unk0x118[0x124 - 0x118];
    CUnkSteppedCountdown m_countdown; // 0x124
    int m_phase;                      // 0x134: 1 waits, 2 fades
};

#endif
