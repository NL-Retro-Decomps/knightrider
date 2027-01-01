#ifndef VEHICLE_CONTROLLER_STRATEGY_H
#define VEHICLE_CONTROLLER_STRATEGY_H

// What the driver of a vehicle asks for, and the strategies that turn it into what the vehicle gets.
// The class names that end in Strategy are the game's (from its RTTI), the others are ours. Members that
// physvehicle_driving.cpp names have the same name here.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp: keeps a value between two limits

extern const float g_unk0x00614920; // -1
extern const float g_unk0x00614924; // 1
extern const float g_unk0x00614928; // 0
extern const float g_unk0x0061492c; // 1

// The first 0x1c bytes are the CUnkDriverInput of physvehicle_driving.cpp.
struct CUnkDriverInput {
    float m_steering; // 0x00
    float m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
    int m_gear; // 0x10
    bool m_unk0x14;
    bool m_unk0x15;
    float m_brake; // 0x18
    float m_force; // 0x1c: goes where 0x004ce210 finds m_force of CUnkImpact
    bool m_unk0x20;
    bool m_unk0x21;
};

// The same with its own value for each wheel. Not an impact: the name is the one of physvehicle_driving.cpp.
struct CUnkImpact {
    CUnkImpact(); // leaf_methods_five.cpp

    float Unk0x08() const { return m_unk0x08; }
    float Share(int p_wheel) const { return m_shares[p_wheel]; }
    void SetShare(int p_wheel, float p_share)
    {
        m_shares[p_wheel] = Unk0x004cbad0(p_share, g_unk0x00614928, g_unk0x0061492c);
    }

    float m_steering; // 0x00
    float m_force;    // 0x04
    float m_unk0x08;
    float m_unk0x0c;
    float m_unk0x10;
    int m_gear; // 0x14
    bool m_unk0x18;
    bool m_unk0x19;
    float m_brakes[4]; // 0x1c
    float m_shares[4]; // 0x2c: of the drive, for each wheel (0x0050a0a0)
};

// The state of a wheel that the vehicle keeps (wheel_state_copying.cpp).
struct CUnkShownWheel {
    char m_unk0x00[0x3c];
    float m_slip; // 0x3c: from -1 to 1 (0x004ce290)
};

// The driver of a vehicle (STRONGLY SUPPORTED: 0x0050b4b0 calls 0x0050e060, a method of a driver, on it).
struct CUnkVehicleDriver {
    char m_unk0x00[0xe0];
    int m_state; // 0xe0: LIKELY what the driver does now: 0x0050ddf0 keeps a number here and chooses one of five methods by it
};

// Keeps a value from -1 to 1.
static inline float Signed(float p_value)
{
    return Unk0x004cbad0(p_value, g_unk0x00614920, g_unk0x00614924);
}

// Keeps a value from 0 to 1.
static inline float Part(float p_value)
{
    return Unk0x004cbad0(p_value, g_unk0x00614928, g_unk0x0061492c);
}

struct CUnkDrivenCar {
    // As it was asked.
    void SetSteering(float p_value) { m_input.m_steering = p_value; }
    void SetForce(float p_value) { m_input.m_force = p_value; }
    void SetUnk0x08(float p_value) { m_input.m_unk0x08 = p_value; }
    void SetUnk0x0c(float p_value) { m_input.m_unk0x0c = p_value; }
    void SetBrake(float p_value) { m_input.m_brake = p_value; }

    // Kept within limits.
    void LimitSteering(const float& p_value) { m_impact.m_steering = Signed(p_value); }
    void LimitForce(const float& p_value) { m_impact.m_force = Signed(p_value); }
    void LimitUnk0x08(const float& p_value) { m_impact.m_unk0x08 = Part(p_value); }
    void LimitUnk0x0c(const float& p_value) { m_impact.m_unk0x0c = Part(p_value); }
    void LimitUnk0x10(const float& p_value) { m_impact.m_unk0x10 = Part(p_value); }
    void LimitBrakes(const float* p_brakes)
    {
        for (int i = 0; i < 4; i++) {
            m_impact.m_brakes[i] = Unk0x004cbad0(p_brakes[i], g_unk0x00614928, g_unk0x0061492c);
        }
    }
    void LimitShares(const float* p_shares)
    {
        for (int i = 0; i < 4; i++) {
            m_impact.m_shares[i] = Unk0x004cbad0(p_shares[i], g_unk0x00614928, g_unk0x0061492c);
        }
    }

    char m_unk0x00[0xd4];
    CUnkDriverInput m_input;    // 0xd4
    CUnkShownWheel m_wheels[4]; // 0xf8
    char m_unk0x1f8[0x240 - 0x1f8];
    float m_speed; // 0x240
    char m_unk0x244[4];
    int m_gear; // 0x248
    char m_unk0x24c[0x270 - 0x24c];
    CUnkVehicleDriver* m_driver; // 0x270
    char m_unk0x274[0x2a8 - 0x274];
    CUnkImpact m_impact; // 0x2a8
};

struct CUnkDrivenHolder {
    char m_unk0x00[8];
    CUnkDrivenCar* m_car; // 0x08
};

class CVehicleControllerStrategy;

// The four parts of the driving. Each has its step at vtable+0x04 and keeps the controller that made it.
class CSteeringStrategy : public CDaviRC {
public:
    virtual void Unk0x04(int p_unk);

    CVehicleControllerStrategy* m_controller; // 0x08
};

class CGearboxStrategy : public CDaviRC {
public:
    virtual void Unk0x04(int p_unk);

    CVehicleControllerStrategy* m_controller; // 0x08
};

class CBrakingStrategy : public CDaviRC {
public:
    virtual void Unk0x04(int p_unk);
    virtual bool Unk0x08(); // vtable+0x08: of CABSBrakingStrategy 0x004fb7d0

    CVehicleControllerStrategy* m_controller; // 0x08
};

class CDriveSystemStrategy : public CDaviRC {
public:
    virtual void Unk0x04(int p_unk);
    virtual bool Unk0x08(); // vtable+0x08: of CTCSDriveSystemStrategy 0x0050a090, which gives m_active

    CVehicleControllerStrategy* m_controller; // 0x08
    bool m_unk0x0c;
};

// The drive system with traction control.
class CTCSDriveSystemStrategy : public CDriveSystemStrategy {
public:
    CTCSDriveSystemStrategy(int p_controller); // leaf_getters_100c.cpp
    virtual void Unk0x04(int p_unk);           // 0x0050a0a0 (traction_control.cpp)
    virtual bool Unk0x08();                    // 0x0050a090 (trivial_methods.cpp)

    bool m_active; // 0x10: a wheel slips more than 0.25
    bool m_unk0x11;
};

class CVehicleControllerStrategy : public CDaviRC {
public:
    CVehicleControllerStrategy(int p_holder, int p_steering, int p_gearbox, int p_braking, int p_drive);
    virtual ~CVehicleControllerStrategy();             // deleting_destructors2.cpp
    virtual void Unk0x04(int p_unk);                   // vtable+0x04
    virtual void SetSteering(float p_steering);        // vtable+0x08: 0x004ca3c0
    virtual void SetForce(float p_force);              // vtable+0x0c: 0x004ca3d0
    virtual void SetUnk0x10(float p_value);            // vtable+0x10: 0x004ca3f0
    virtual void SetBrake(float p_brake);              // vtable+0x14: 0x0050c030
    virtual void SetUnk0x18(bool p_on);                // vtable+0x18: 0x0050c080
    virtual void SetUnk0x1c(float p_value);            // vtable+0x1c: 0x0050c090
    virtual void SetGear(int p_gear);                  // vtable+0x20: 0x0050c0a0
    virtual void SetUnk0x24(bool p_on);                // vtable+0x24: 0x0050c0b0
    virtual void SetUnk0x25(bool p_on);                // vtable+0x28: 0x0050c0c0
    virtual void SetUnk0x26(bool p_on);                // vtable+0x2c: 0x0050c0d0
    virtual bool Unk0x30();                            // vtable+0x30: false (0x0054d990)

    float m_steering; // 0x08
    float m_force;    // 0x0c
    float m_unk0x10;  // LIKELY the gas: 0x00509a90 changes gear when it is above 0.001
    float m_brake;    // 0x14
    bool m_unk0x18;
    float m_unk0x1c;
    int m_gear; // 0x20
    bool m_unk0x24;
    bool m_unk0x25;
    bool m_unk0x26;
    CUnkDrivenHolder* m_holder;           // 0x28
    CUnkImpact m_impact;                  // 0x2c
    CDaviRCPtr<CSteeringStrategy> m_steerer;      // 0x68
    CDaviRCPtr<CGearboxStrategy> m_gearbox;       // 0x6c
    CDaviRCPtr<CBrakingStrategy> m_braking;       // 0x70
    int m_drive;                                  // 0x74: the drive system in use
    CDaviRCPtr<CDriveSystemStrategy> m_drives[2]; // 0x78: the default one and the one with traction control
};

// SIZE 0xa0. Its constructor (0x00509990) is in engine_and_menu_constructors.cpp.
class CPlayerVehicleControllerStrategy : public CVehicleControllerStrategy {
public:
    virtual void Unk0x04(int p_unk);
    virtual bool Unk0x30(); // true (0x004d6df0)
    int Unk0x00509a40();
    void Unk0x00509a90(int p_way, int p_unk);

    bool m_starting; // 0x80: 0x00509cc0 sets it, and 0x00509c20 clears it when one of the next two has reached 1
    float m_first;   // 0x84: 0x00509c20 multiplies the gas by it
    float m_second;  // 0x88: 0x00509c20 gives it to SetUnk0x1c
    float m_unk0x8c;
    float m_unk0x90;
    float m_unk0x94;
    float m_unk0x98;
    bool m_unk0x9c;
};

#endif
