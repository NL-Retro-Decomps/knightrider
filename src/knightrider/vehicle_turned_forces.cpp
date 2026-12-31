// The force that presses KITT on the road, in the axes of the vehicle. CKITTDownForceSystem is the game's name (from its RTTI),
// the others are ours.

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTurn {
    CUnkVector Unk0x005b2e00(const CUnkVector& p_point) const;
    CUnkTurn Unk0x005b3070() const; // rotation_results.cpp: the other way round

    float m_entry[3][3]; // 0x00
};

class CUnkFollowedBody {
public:
    void Unk0x004ccf60(); // body_refresh.cpp
};

struct CUnkBodyClock {
    char m_unk0x00[0x98];
    int m_tick; // 0x98
};

struct CUnkEngineCore {
    char m_unk0x00[0x20];
    float m_mass; // 0x20
};

struct CUnkEngineBody {
    char m_unk0x00[0x98];
    CUnkEngineCore* m_core; // 0x98
};

class CUnkForcedVehicle {
public:
    const CUnkTurn& Turn()
    {
        if (m_tick != m_clock->m_tick) {
            reinterpret_cast<CUnkFollowedBody*>(this)->Unk0x004ccf60();
        }
        return m_turn;
    }

    char m_unk0x00[0x0c];
    CUnkEngineBody* m_body; // 0x0c
    char m_unk0x10[0x68 - 0x10];
    CUnkTurn m_turn; // 0x68
    char m_unk0x8c[0xa4 - 0x8c];
    int m_tick; // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    CUnkBodyClock* m_clock; // 0xc0
    char m_unk0xc4[0x1b4 - 0xc4];
    int m_wheelCount; // 0x1b4
};

struct CUnkTrail {
    CUnkVector m_forces[14]; // 0x00
    bool m_used;             // 0xa8
};

class CKITTDownForceSystem {
public:
    virtual void V00();
    void Unk0x00427da0();

    CUnkForcedVehicle* m_car; // 0x04
    CUnkTrail* m_forces;      // 0x08
    char m_unk0x0c[0x2c - 0x0c];
    float m_strength; // 0x2c
};

// Which of the forces belongs to each wheel.
// GLOBAL: KNIGHTRIDER 0x0060e388
extern const int g_unk0x0060e388[4] = {0, 2, 6, 8};

// Presses each wheel down with a part of the vehicle's weight.
// FUNCTION: KNIGHTRIDER 0x00427da0
void CKITTDownForceSystem::Unk0x00427da0()
{
    if (m_strength != 0.0f) {
        m_forces->m_used = true;
        CUnkForcedVehicle* car = m_car;
        CUnkTurn back = car->Turn().Unk0x005b3070();
        CUnkVector force;
        force.m_x = 0.0f;
        force.m_y = 0.0f;
        force.m_z = -(car->m_body->m_core->m_mass * m_strength);
        force = back.Unk0x005b2e00(force);
        for (int i = 0; i < car->m_wheelCount; i++) {
            m_forces->m_forces[g_unk0x0060e388[i]] = force;
        }
    }
}
