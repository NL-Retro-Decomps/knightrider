#ifndef WHEEL_FORCES_H
#define WHEEL_FORCES_H

// What the two systems that press a vehicle on the road know of it (vehicle_trail_wheel_forces.cpp,
// vehicle_turned_wheel_forces.cpp). CRayCastWheelInfo is the game's name (from its RTTI), the others are ours.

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

// What the car's solver keeps of a wheel: LIKELY the spring of physvehicle_rays.cpp, which has the same place (0x1c), size
// (0x8c) and number (4); the names of 0x38 and 0x78 come from there.
struct CUnkWheelShare {
    float Share() const { return m_length / (m_rest + m_unk0x24); }

    char m_unk0x00[0x24];
    float m_unk0x24; // 0x24
    char m_unk0x28[0x38 - 0x28];
    float m_rest; // 0x38
    char m_unk0x3c[0x78 - 0x3c];
    float m_length; // 0x78
    char m_unk0x7c[0x8c - 0x7c];
};

struct CUnkWheelShares {
    char m_unk0x00[0x1c];
    CUnkWheelShare m_wheels[4]; // 0x1c
};

struct CUnkWheelVehicle {
    char m_unk0x00[0xc4];
    CUnkWheelShares* m_shares; // 0xc4
};

class CRayCastWheelInfo {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual bool IsTouching(); // vtable+0x14
    float Share() const { return m_vehicle->m_shares->m_wheels[m_index].Share(); }

    CUnkWheelVehicle* m_vehicle; // 0x04
    int m_index;                 // 0x08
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
    char m_unk0xc4[0xd8 - 0xc4];
    CRayCastWheelInfo* m_wheels[4]; // 0xd8
    char m_unk0xe8[0x1b4 - 0xe8];
    int m_wheelCount; // 0x1b4
};

struct CUnkTrail {
    CUnkVector m_forces[14]; // 0x00
    bool m_used;             // 0xa8
};

#endif
