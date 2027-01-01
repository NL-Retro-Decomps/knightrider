// The forces on the body of a cheap traffic vehicle. CCheapPhysicalVehicle is the game's name (from its RTTI), the others
// are ours. The body is cast to RealWheel for 0x004cd380 only because real_wheel.h declares that function there.

#include "davi_rc.h"
#include "cheap_traffic_parts.h"
#include "real_wheel.h"

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    void operator+=(const CUnkVector& p_other)
    {
        m_x += p_other.m_x;
        m_y += p_other.m_y;
        m_z += p_other.m_z;
    }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkTurn {
    float m_entry[3][3];
};

CUnkVector operator*(const CUnkVector& p_vector, const CUnkTurn& p_turn); // body_state_copying.cpp

struct CUnkVec0x00439850;
void Unk0x00527d00(CUnkVec0x00439850& p_vector, float p_longest); // small_vector_math.cpp: makes it no longer than that

class CUnkSpeedGiver {
public:
    CUnkVector Unk0x004cd0b0() const; // rotation_results.cpp: how fast it turns about each of its axes
};

class CUnkSlotTable {
public:
    // frame_steps_and_comparisons.cpp: a force on one of its points. p_value is the address of a vector; that file has
    // it as an int, and the types have to be the same for the calls to pair.
    void Unk0x004cd300(int p_value, int p_index);
};

struct CUnkEngineMass {
    char m_unk0x00[0x20];
    float m_mass; // 0x20
};

// That the mass is read through two functions, this one and the one of CUnkFollowedBody, only serves the match: with one
// of them, or none, 0x00527910 does not match.
struct CUnkEngineBody {
    float Mass() const { return m_core->m_mass; }

    char m_unk0x00[0x98];
    CUnkEngineMass* m_core; // 0x98
};

class CUnkFollowedBody {
public:
    void Unk0x004b9fd0(); // level_node_and_log_methods.cpp: brings it up to date

    float Mass() const { return m_engine->Mass(); }
    const CUnkTurn& Turn()
    {
        Unk0x004b9fd0();
        return m_turn;
    }
    const CUnkVector& Motion()
    {
        Unk0x004b9fd0();
        return m_motion;
    }

    char m_unk0x00[0x0c];
    CUnkEngineBody* m_engine; // 0x0c
    char m_unk0x10[0x68 - 0x10];
    CUnkTurn m_turn; // 0x68
    char m_unk0x8c[0x98 - 0x8c];
    CUnkVector m_motion; // 0x98
};

// Two forces, at the front and at the rear. They work against turning and against sliding sideways, and give what the
// driver asked: p_drive ahead on both, p_steering sideways, the other way round at the rear. On its side or its back the
// vehicle is not driven or steered: then a force against its motion takes the place of the one against sliding, and the
// one against turning stays. All of that only while 0x004cd380 gives true, which is while the counter at 0xb4 of the
// body is not 0. STRONGLY SUPPORTED: while it touches something, as 0x004cd480 and 0x004cd510, called when two things
// start and stop touching, raise and lower that counter (0x004cd350). LIKELY that is the ground.
// Always added is 5 times the mass downwards on both, LIKELY the weight. Neither force may be more than 30 times the mass.
// FUNCTION: KNIGHTRIDER 0x00527910
void CCheapPhysicalVehicle::Unk0x00527910(CUnkTrafficTick* p_tick, float p_drive, float p_steering)
{
    CUnkFollowedBody* body = reinterpret_cast<CUnkFollowedBody*>(m_body);
    CUnkVector front(0.0f, 0.0f, 0.0f);
    CUnkVector rear(0.0f, 0.0f, 0.0f);
    float mass = body->Mass();
    CUnkVector motion = body->Motion();
    CUnkTurn turn = body->Turn();
    CUnkVector local = motion * turn;
    bool upright = turn.m_entry[2][2] > 0.7f;
    bool touching = reinterpret_cast<RealWheel*>(body)->Unk0x004cd380();
    CUnkVector push; // one vector for two forces: found by searching, as is the order of the tests below
    if (touching) {
        CUnkVector spin = reinterpret_cast<CUnkSpeedGiver*>(body)->Unk0x004cd0b0();
        float force = (float) fabs(spin.m_z) * spin.m_z * mass * 3.0f;
        front += CUnkVector(force, 0.0f, 0.0f);
        rear += CUnkVector(-force, 0.0f, 0.0f);
    }
    if (upright) {
        if (touching) {
            float force = (float) fabs(local.m_x) * local.m_x * mass * -1.5f;
            front += CUnkVector(force, 0.0f, 0.0f);
            rear += CUnkVector(force, 0.0f, 0.0f);
        }
    }
    else {
        if (touching) {
            push = CUnkVector((float) fabs(motion.m_x) * motion.m_x * mass * -0.75f,
                                  (float) fabs(motion.m_y) * motion.m_y * mass * -0.75f, 0.0f)
                * turn;
            front += push;
            rear += push;
        }
    }
    if (upright && touching) {
        float force = mass * p_drive * 1.5f;
        front += CUnkVector(0.0f, force, 0.0f);
        rear += CUnkVector(0.0f, force, 0.0f);
    }
    if (upright && touching) {
        float force = mass * p_steering * -15.0f;
        front += CUnkVector(force, 0.0f, 0.0f);
        rear += CUnkVector(-force, 0.0f, 0.0f);
    }
    push = CUnkVector(0.0f, 0.0f, -(mass * 5.0f)) * turn;
    front += push;
    rear += push;
    float longest = mass * 30.0f;
    Unk0x00527d00(reinterpret_cast<CUnkVec0x00439850&>(front), longest);
    Unk0x00527d00(reinterpret_cast<CUnkVec0x00439850&>(rear), longest);
    reinterpret_cast<CUnkSlotTable*>(body)->Unk0x004cd300(reinterpret_cast<int>(&front), m_frontNumber);
    reinterpret_cast<CUnkSlotTable*>(body)->Unk0x004cd300(reinterpret_cast<int>(&rear), m_rearNumber);
    m_speed = local.m_y;
}
