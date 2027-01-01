// How far the road is below the four wheels while KITT jumps. CKITTTurboBoostSystem is the game's name (from its RTTI), the
// others are ours. That it is this class is CONFIRMED: its table 0x0060f628 holds 0x0042b840, which calls 0x0042b8f0, which calls
// 0x0042bca0 on the same object (0x0042b9b7).

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08

    CUnkVector& operator+=(const CUnkVector& p_other)
    {
        m_x += p_other.m_x;
        m_y += p_other.m_y;
        m_z += p_other.m_z;
        return *this;
    }
};

inline CUnkVector operator*(float p_scale, const CUnkVector& p_vector)
{
    return CUnkVector(p_scale * p_vector.m_x, p_scale * p_vector.m_y, p_scale * p_vector.m_z);
}

struct CUnkTurn {
    CUnkVector Unk0x005b2e00(const CUnkVector& p_point) const; // the engine's: turns a point

    float m_entries[9];
};

struct CUnkVector3;
void Unk0x004d0980(CUnkVector3& p_vector); // tiny_methods2.cpp

// The names of wheel_contact.cpp, which asks the same of a wheel.
struct RayCastPoint {
    RayCastPoint() {}
    void Set(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }

    float m_x, m_y, m_z, m_w;
};

class RayCastWheelLeaf {
public:
    void Unk0x00442c00(const RayCastPoint& p_place, RayCastPoint& p_speed); // wheel_contact.cpp: the speed of a place
};

struct CUnkRayPoint {
    void Set(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }

    float m_x, m_y, m_z, m_w;
};

struct CUnkRay {
    CUnkRayPoint m_start;     // 0x00
    CUnkRayPoint m_direction; // 0x10
    float m_length;           // 0x20
    int m_flags;              // 0x24
};

struct CUnkRayHit {
    CUnkRayPoint m_normal; // 0x00
    void* m_object;        // 0x10: null when the ray hits nothing
    int m_unk0x14[2];
    float m_distance; // 0x1c
};

struct CUnkRayWorld {
    char m_unk0x00[0xac];
    float m_step;        // 0xac
    float m_inverseStep; // 0xb0: LIKELY

    float Step() const { return m_step; }
    float InverseStep() const { return m_inverseStep; }
};

struct CUnkRayEvent {
    CUnkRayEvent(CUnkRayWorld* p_world)
    {
        m_world = p_world;
        m_step = p_world->Step();
        m_inverseStep = p_world->InverseStep();
    }

    float m_step;
    float m_inverseStep;
    CUnkRayWorld* m_world;
    int m_unk0x0c;
};

struct RayCastWheelNode {
    char m_unk0x00[0x18];
    CUnkRayWorld* m_world; // 0x18
    char m_unk0x1c[0x98 - 0x1c];
    RayCastWheelLeaf* m_unk0x98; // 0x98
};

class CUnkRayCaster {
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
    virtual void Cast(CUnkRayEvent* p_event, int p_count, CUnkRay* p_rays, CUnkRayHit* p_hits, float* p_frictions); // vtable+0x60
};

struct CUnkWorldState {
    char m_unk0x00[0x98];
    int m_step; // 0x98
};

// As in body_state_copying.cpp.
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
    const CUnkVector& Unk0x5c()
    {
        BringUpToDate();
        return m_unk0x5c;
    }
    const CUnkVector& Motion()
    {
        BringUpToDate();
        return m_motion;
    }

    char m_unk0x00[0x0c];
    RayCastWheelNode* m_node; // 0x0c
    char m_unk0x10[0x5c - 0x10];
    CUnkVector m_unk0x5c; // 0x5c: a place
    CUnkTurn m_turn;      // 0x68
    CUnkVector m_place;   // 0x8c
    CUnkVector m_motion;  // 0x98
    int m_step;           // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    CUnkWorldState* m_world; // 0xc0
    CUnkRayCaster* m_caster; // 0xc4
    char m_unk0xc8[0xe8 - 0xc8];
    CUnkVector m_offsets[4]; // 0xe8: where the wheels are
    char m_unk0x118[0x1b4 - 0x118];
    int m_wheelCount; // 0x1b4
};

class CKITTTurboBoostSystem {
public:
    void Unk0x0042bca0(float p_time, float* p_distances, float* p_speeds);

    int m_unk0x00;           // 0x00: the pointer to the table 0x0060f628
    CUnkFollowedBody* m_car; // 0x04
    char m_unk0x08[0x50 - 0x08];
    float m_unk0x50; // 0x50: added to the height of the wheels
    char m_unk0x54[0x60 - 0x54];
    float m_unk0x60; // 0x60: how far it looks
};

// Looks straight down from where the wheels are after p_time. For each wheel it gives the distance to the road, -1 when there
// is none within reach, and how fast the wheel goes up.
// The steps with from and at, and the references ray and hit, were found by trying.
// Does not match yet: only the register that steps through the offsets of the wheels (0x0042bee1) is edx here, not ecx.
// FUNCTION: KNIGHTRIDER 0x0042bca0
void CKITTTurboBoostSystem::Unk0x0042bca0(float p_time, float* p_distances, float* p_speeds)
{
    float length = m_unk0x60;
    CUnkRay rays[4];
    CUnkRayHit hits[4];
    float frictions[4];
    CUnkFollowedBody* car = m_car;
    CUnkRayCaster* caster = car->m_caster;
    RayCastWheelLeaf* core = car->m_node->m_unk0x98;
    CUnkRayWorld* world = car->m_node->m_world;
    int count = car->m_wheelCount;
    CUnkRayEvent event(world);
    int i;
    for (i = 0; i < count; i++) {
        CUnkTurn turn = m_car->Turn();
        CUnkVector place = m_car->Unk0x5c();
        CUnkVector offset = car->m_offsets[i];
        offset.m_z += m_unk0x50;
        Unk0x004d0980(reinterpret_cast<CUnkVector3&>(offset));
        CUnkVector start = turn.Unk0x005b2e00(offset);
        start += place;
        start += p_time * m_car->Motion();
        RayCastPoint from;
        from.Set(start.m_x, start.m_y, start.m_z);
        CUnkRay& ray = rays[i];
        ray.m_start.Set(from.m_x, from.m_y, from.m_z);
        ray.m_direction.Set(0.0f, 0.0f, -1.0f);
        ray.m_flags = 2;
        ray.m_length = length;
        RayCastPoint at;
        at.Set(from.m_x, from.m_y, from.m_z);
        RayCastPoint speed;
        core->Unk0x00442c00(at, speed);
        *p_speeds++ = speed.m_z;
    }
    caster->Cast(&event, count, rays, hits, frictions);
    for (i = 0; i < count; i++) {
        CUnkRayHit& hit = hits[i];
        if (hit.m_object) {
            *p_distances = hit.m_distance;
        }
        else {
            *p_distances = -1.0f;
        }
        p_distances++;
    }
}
