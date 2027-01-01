// A vehicle takes over the state of its body and its four wheels. CGeneralVehicle is the game's name; the other
// names are ours.

struct CUnkWheelPlace {
    CUnkWheelPlace() {}
    CUnkWheelPlace(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

inline CUnkWheelPlace operator+(const CUnkWheelPlace& p_a, const CUnkWheelPlace& p_b)
{
    return CUnkWheelPlace(p_a.m_x + p_b.m_x, p_a.m_y + p_b.m_y, p_a.m_z + p_b.m_z);
}

struct CUnkWheelTurn {
    CUnkWheelPlace Unk0x005b2e00(const CUnkWheelPlace& p_point) const; // the engine's: turns a point

    float m_entries[9];
};

class CUnkSimWheel {
public:
    virtual void v00();
    virtual const CUnkWheelPlace& Place();
    virtual const CUnkWheelTurn& Turn();
    virtual void v0c();
    virtual float Spin();
};

struct CUnkDriveTrain {
    char m_unk0x00[0x44];
    float m_revs; // 0x44
    char m_unk0x48[0xb0 - 0x48];
    int m_gear; // 0xb0

    float Revs() const { return m_revs; }
};

struct CUnkSimBody {
    char m_unk0x00[0xd8];
    CUnkSimWheel* m_wheels[4]; // 0xd8
    CUnkWheelPlace m_offsets[4]; // 0xe8: where the wheels are at rest
    CUnkDriveTrain* m_train; // 0x118
    char m_unk0x11c[4];
    float m_speed; // 0x120
    float m_topSpeed; // 0x124: as in down_force_system.cpp
    char m_unk0x128[0x1e0 - 0x128];
    float m_slip[4];  // 0x1e0: from -1 to 1 (0x004ce290)
    float m_noise[4]; // 0x1f0: as in vehicle_steps_two.cpp (0x004ce370)

    float Speed() const { return m_speed; }
    float TopSpeed() const { return m_topSpeed; }
    float Slip(int p_wheel) const { return m_slip[p_wheel]; }
    float Noise(int p_wheel) const { return m_noise[p_wheel]; }
};

struct CUnkSimHolder {
    char m_unk0x00[0x14];
    CUnkSimBody* m_body; // 0x14
};

struct CUnkShownWheel {
    CUnkWheelPlace m_place; // 0x00
    CUnkWheelTurn m_turn;   // 0x0c
    float m_spin;           // 0x30
    int m_unk0x34;          // 0x34
    float m_noise;          // 0x38
    float m_slip;           // 0x3c
};

class CUnkBodyCopier {
public:
    void Unk0x0050af70(); // body_state_copying.cpp
};

class CGeneralVehicle {
public:
    void Unk0x0050a670();
    void TakeState();

    char m_unk0x00[0xc4];
    CUnkSimHolder* m_holder; // 0xc4
    char m_unk0xc8[0xf8 - 0xc8];
    CUnkShownWheel m_wheels[4]; // 0xf8
    CUnkWheelPlace m_place; // 0x1f8
    CUnkWheelTurn m_turn;   // 0x204
    char m_unk0x228[0x240 - 0x228];
    float m_speed;    // 0x240
    float m_topSpeed; // 0x244
    int m_gear;       // 0x248
    float m_revs;     // 0x24c
};

// In place in the function of KITT below too (0x00430210). LIKELY the source calls 0x0050a670 of the base there and the compiler
// put it in place.
__forceinline void CGeneralVehicle::TakeState()
{
    reinterpret_cast<CUnkBodyCopier*>(this)->Unk0x0050af70();

    CUnkSimBody* body = m_holder->m_body;
    m_speed = body->Speed();
    m_topSpeed = body->TopSpeed();
    m_gear = body->m_train->m_gear;
    m_revs = body->m_train->Revs();

    for (int i = 0; i < 4; i++) {
        CUnkShownWheel& wheel = m_wheels[i]; // found by trying: it decides what the loop counts from
        wheel.m_place = body->m_wheels[i]->Place();
        wheel.m_turn = body->m_wheels[i]->Turn();
        wheel.m_spin = body->m_wheels[i]->Spin();
        wheel.m_unk0x34 = 0;
        wheel.m_slip = body->Slip(i);
        wheel.m_noise = body->Noise(i);
    }
}

// FUNCTION: KNIGHTRIDER 0x0050a670
void CGeneralVehicle::Unk0x0050a670()
{
    TakeState();
}

class CKittVehicle : public CGeneralVehicle {
public:
    void Unk0x00430210();

    char m_unk0x250[0x56c - 0x250];
    int m_unk0x56c; // 0x56c
};

// The same for KITT. While m_unk0x56c is set the wheels are shown where they are at rest, and not where the springs have them.
// FUNCTION: KNIGHTRIDER 0x00430210
void CKittVehicle::Unk0x00430210()
{
    TakeState();
    if (m_unk0x56c) {
        CUnkSimBody* body = m_holder->m_body;
        for (int i = 0; i < 4; i++) {
            CUnkWheelPlace offset = body->m_offsets[i];
            CUnkWheelPlace place = m_turn.Unk0x005b2e00(offset);
            m_wheels[i].m_place = place + m_place;
        }
    }
}
