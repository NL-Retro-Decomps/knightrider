// The force that goes to the car system, by how many wheels touch the ground. The names are ours.

#include <math.h>

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float& operator[](int p_index) { return (&m_x)[p_index]; }
    CUnkVector operator*(const float& p_scale) const { return CUnkVector(p_scale * m_x, p_scale * m_y, p_scale * m_z); }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTurn {
    CUnkVector Unk0x005b2e00(const CUnkVector& p_point) const;
    CUnkTurn Unk0x005b3070() const; // rotation_results.cpp: the other way round

    float m_entry[3][3]; // 0x00
};

// How fast something turns, around each axis, and a fourth number.
struct CUnkSpin {
    CUnkSpin() {}
    CUnkSpin(const CUnkVector& p_axes) : m_x(p_axes.m_x), m_y(p_axes.m_y), m_z(p_axes.m_z) {}

    void SetAxes(const CUnkVector& p_axes)
    {
        m_x = p_axes.m_x;
        m_y = p_axes.m_y;
        m_z = p_axes.m_z;
    }
    float& operator[](int p_index) { return (&m_x)[p_index]; }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
    float m_w; // 0x0c
};

CUnkVector Unk0x004cbc90(const CUnkVector& p_point, const CUnkTurn& p_rotation); // rotation_results.cpp
// leaf_methods_eleven.cpp: -1, 0 or 1 for the second against the first, 0 when they differ less than the tolerance
int Unk0x004c5070(float p_first, float p_second, float p_tolerance, float* p_difference);

extern const float g_unk0x0061356c; // float_constants.cpp: 0.9

class CUnkSlotTable {
public:
    void Unk0x004cd300(int p_value, int p_index); // frame_steps_and_comparisons.cpp
};

class CUnkFollowedBody {
public:
    void Unk0x004ccf60(); // body_refresh.cpp
};

class CLeaf0x004cec70 {
public:
    float Unk0x004cec70(float p_unk); // leaf_getters_100c.cpp: from km/h to m/s
};

class CUnkTouchingWheel {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual bool Unk0x14(); // is it on the ground
};

class CUnkDrivenSystem {
public:
    virtual void Unk0x00();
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
    virtual void Unk0x2c(float p_force);
};

struct CUnkMassCore {
    char m_unk0x00[0x20];
    float m_mass; // 0x20
    char m_unk0x24[0xc0 - 0x24];
    CUnkSpin m_spin; // 0xc0

    float Mass() const { return m_mass; }
};

struct CUnkMassBody {
    char m_unk0x00[0x98];
    CUnkMassCore* m_core; // 0x98

    float Mass() const { return m_core->Mass(); }
};

struct CUnkBodyClock {
    char m_unk0x00[0x98];
    int m_tick; // 0x98
};

class CUnkTwoWays {
public:
    void Unk0x004ce7d0(int p_value);
    void Unk0x004cea20(int p_value);

    const CUnkTurn& Turn()
    {
        if (m_tick != m_clock->m_tick) {
            reinterpret_cast<CUnkFollowedBody*>(this)->Unk0x004ccf60();
        }
        return m_turn;
    }
    float Share(float p_topSpeed, float p_factor)
    {
        float over = static_cast<float>(fabs(m_speed / reinterpret_cast<CLeaf0x004cec70*>(this)->Unk0x004cec70(p_topSpeed))) * p_factor - 1.0f;
        // In steps: in one expression the compiler makes one subtraction of it.
        over = over * over;
        over = -over;
        over += 1.0f;
        return over;
    }

    char m_unk0x00[0x0c];
    CUnkMassBody* m_body; // 0x0c
    char m_unk0x10[0x68 - 0x10];
    CUnkTurn m_turn; // 0x68
    char m_unk0x8c[0xa4 - 0x8c];
    int m_tick; // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    CUnkBodyClock* m_clock;     // 0xc0
    CUnkDrivenSystem* m_system; // 0xc4
    char m_unk0xc8[0xd8 - 0xc8];
    CUnkTouchingWheel* m_wheels[4]; // 0xd8
    char m_unk0xe8[0x120 - 0xe8];
    float m_speed;    // 0x120
    float m_topSpeed; // 0x124
    char m_unk0x128[0x1b4 - 0x128];
    int m_wheelCount; // 0x1b4
    char m_unk0x1b8[0x2b0 - 0x1b8];
    float m_factor; // 0x2b0
    float m_push;   // 0x2b4
    char m_unk0x2b8[0x2cc - 0x2b8];
    CUnkSpin m_lastSpin;    // 0x2cc
    CUnkVector m_maxSpin;   // 0x2dc
    CUnkVector m_maxChange; // 0x2e8: in one second
};

// No wheel touches: no force, and a push of minus 5.4 times the mass (-6 times 0.9) along the turned third axis. Otherwise
// the force is a part of the mass that depends on the speed; with a negative m_push and a wheel in the air it grows with
// the wheels in the air.
// FUNCTION: KNIGHTRIDER 0x004ce7d0
void CUnkTwoWays::Unk0x004ce7d0(int p_value)
{
    float mass = m_body->Mass();
    float push = m_push;
    int touching = 0;
    for (int i = 0; i < m_wheelCount; i++) {
        if (m_wheels[i]->Unk0x14()) {
            touching++;
        }
    }
    if (touching == 0) {
        CUnkTurn back = Turn().Unk0x005b3070();
        m_system->Unk0x2c(0.0f);
        CUnkVector down;
        down.m_x = 0.0f;
        down.m_y = 0.0f;
        down.m_z = m_body->Mass() * -6.0f;
        down = back.Unk0x005b2e00(down);
        CUnkVector force = down * g_unk0x0061356c;
        reinterpret_cast<CUnkSlotTable*>(this)->Unk0x004cd300(reinterpret_cast<int>(&force), 0);
    }
    else if (push >= 0.0f) {
        m_system->Unk0x2c(Share(m_topSpeed, m_factor) * push * mass);
    }
    else {
        push = -push;
        if (touching == m_wheelCount) {
            m_system->Unk0x2c(Share(m_topSpeed, m_factor) * push * mass);
        }
        else {
            m_system->Unk0x2c((m_wheelCount - touching) * push * mass);
        }
    }
}

// Keeps the turning of the body within limits, as seen from the vehicle: around each axis it changes no more than so much
// in a second, and it is never faster than a largest value. p_value is the time of the step, a float.
// FUNCTION: KNIGHTRIDER 0x004cea20
void CUnkTwoWays::Unk0x004cea20(int p_value)
{
    CUnkSpin spin = m_body->m_core->m_spin;
    CUnkSpin last = m_lastSpin;
    CUnkTurn turn = Turn();
    CUnkTurn back = turn.Unk0x005b3070();
    CUnkVector axes(spin.m_x, spin.m_y, spin.m_z);
    axes = Unk0x004cbc90(axes, back);
    spin.SetAxes(axes);
    float time = reinterpret_cast<float&>(p_value);
    CUnkSpin change;
    change.m_x = time * m_maxChange.m_x;
    change.m_y = time * m_maxChange.m_y;
    change.m_z = time * m_maxChange.m_z;
    CUnkSpin most(m_maxSpin);
    float difference = 0.0f;
    for (int i = 0; i < 3; i++) {
        int side = Unk0x004c5070(spin[i], last[i], change[i], &difference);
        if (side) {
            spin[i] = side * change[i] + last[i];
        }
        if (spin[i] > most[i]) {
            spin[i] = most[i];
        }
        else if (-most[i] > spin[i]) {
            spin[i] = -most[i];
        }
    }
    m_lastSpin = spin;
    axes.m_x = spin.m_x;
    axes.m_y = spin.m_y;
    axes.m_z = spin.m_z;
    axes = Unk0x004cbc90(axes, turn);
    spin.SetAxes(axes);
    m_body->m_core->m_spin = spin;
}
