// A vehicle takes over the state of its body and its four wheels. CGeneralVehicle is the game's name; the other
// names are ours.

struct CUnkWheelPlace {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkWheelTurn {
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
    char m_unk0xe8[0x118 - 0xe8];
    CUnkDriveTrain* m_train; // 0x118
    char m_unk0x11c[4];
    float m_speed; // 0x120
    float m_slip;  // 0x124
    char m_unk0x128[0x1e0 - 0x128];
    float m_load[4];  // 0x1e0
    float m_grip[4];  // 0x1f0

    float Speed() const { return m_speed; }
    float Slip() const { return m_slip; }
    float Load(int p_wheel) const { return m_load[p_wheel]; }
    float Grip(int p_wheel) const { return m_grip[p_wheel]; }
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
    float m_grip;           // 0x38
    float m_load;           // 0x3c
};

class CUnkBodyCopier {
public:
    void Unk0x0050af70(); // body_state_copying.cpp
};

class CGeneralVehicle {
public:
    void Unk0x0050a670();

    char m_unk0x00[0xc4];
    CUnkSimHolder* m_holder; // 0xc4
    char m_unk0xc8[0xf8 - 0xc8];
    CUnkShownWheel m_wheels[4]; // 0xf8
    char m_unk0x1f8[0x240 - 0x1f8];
    float m_speed; // 0x240
    float m_slip;  // 0x244
    int m_gear;    // 0x248
    float m_revs;  // 0x24c
};

// FUNCTION: KNIGHTRIDER 0x0050a670
void CGeneralVehicle::Unk0x0050a670()
{
    reinterpret_cast<CUnkBodyCopier*>(this)->Unk0x0050af70();

    CUnkSimBody* body = m_holder->m_body;
    m_speed = body->Speed();
    m_slip = body->Slip();
    m_gear = body->m_train->m_gear;
    m_revs = body->m_train->Revs();

    for (int i = 0; i < 4; i++) {
        m_wheels[i].m_place = body->m_wheels[i]->Place();
        m_wheels[i].m_turn = body->m_wheels[i]->Turn();
        m_wheels[i].m_spin = body->m_wheels[i]->Spin();
        m_wheels[i].m_unk0x34 = 0;
        m_wheels[i].m_load = body->Load(i);
        m_wheels[i].m_grip = body->Grip(i);
    }
}
