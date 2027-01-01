#ifndef HUMAN_VEHICLE_DRIVER_H
#define HUMAN_VEHICLE_DRIVER_H

// A driver whose car follows the controls of the player. CHumanVehicleDriver, CVehicle, CPlayerVehicle and
// CPhysicalVehicle are the game's names (from its RTTI), the others are ours. All descriptions here are partial: they
// have only the members that 0x00507a60, 0x00508490 and 0x005089a0 need, and leave out the base classes.
//
// These files describe the driver again, each with only what it needs of it: ai_braking_timer.cpp,
// camera_target_of_kitt.cpp, cast_getters.cpp, driver_and_wheel_methods.cpp (CUnkHumanDriver),
// driver_settings_setting.cpp, driver_states.cpp, driver_states_and_adapters.cpp, effect_settings_object.cpp (the
// constructor 0x005078c0),
// leaf_methods_choosing.cpp, leaf_methods_two.cpp, leaf_methods_updates.cpp, list_makers_and_dispatch.cpp,
// presence_wheel_and_score_constructors.cpp, row_measures_and_search.cpp, sibling_shapes.cpp, small_fills.cpp,
// sound_pause_and_blink.cpp, string_value_and_zone.cpp and vehicle_driver_wrappers.cpp.
// The CUnkHuman.. structs below are described as CUnkDriver.. in driver_and_wheel_methods.cpp and ai_braking_timer.cpp,
// with other members.

// The part of a car that steers, drives and brakes. STRONGLY SUPPORTED that it is this class: 0x004cf3e0 of
// CPhysicalVehicle fills 0x134 to 0x158, and 0x004cdb00 is in the same place of its vtable (0x00613740).
// The names of those members are the keys that 0x004c38e0 reads for them (CONFIRMED). What is said of their use is our
// reading of 0x005087f0, 0x00508490 and 0x005089a0.
class CPhysicalVehicle {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    // vtable+0x0c, vehicle_forwards.cpp: switches the physics body and its wheels on or off
    virtual void Unk0x004cdb00(bool p_on);

    char m_unk0x04[0x2c - 0x04];
    bool m_on; // 0x2c: what 0x004cdb00 was last given (0x004cd160 stores it)
    char m_unk0x2d[0x134 - 0x2d];
    float m_maxSteerLo;      // 0x134: how long a key takes to turn the wheels at full speed, from the middle
    float m_maxSteerHi;      // 0x138: how fast the keys turn the wheels
    float m_maxSteerAngleLo; // 0x13c: how far the wheels turn, for a standing car
    float m_maxSteerAngleHi; // 0x140: the same where SpeedPart is 1
    float m_minSteerAngleLo; // 0x144: where the keys begin, for a standing car
    float m_minSteerAngleHi; // 0x148: the same where SpeedPart is 1
    float m_steeringParamA;  // 0x14c: how fast 0x005089a0 turns the wheels further
    float m_steeringParamB;  // 0x150: the power of the curve between the stick and the wheels
    float m_steeringParamC;  // 0x154: the turning is (speed + this) / speed times as fast, at most 20 times
    float m_steeringParamD;  // 0x158: how fast 0x005089a0 turns the wheels back
    float m_steering;        // 0x15c: how far the wheels are turned now, with the other sign (0x004ce420 sets it)
};

struct CUnkHumanDrive {
    char m_unk0x00[0x14];
    CPhysicalVehicle* m_physical; // 0x14
};

class CVehicle {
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
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void Unk0x7c(int p_place, bool p_forward, bool p_first); // 0x00510330: puts the car on the road again

    // A quirk of the original: this divides metres per second by kilometres per hour, without the factor 3.6 that
    // 0x004281b0 and 0x004295a0 use. So it is only about 0.28 at the top speed, and the values "Hi" are never reached.
    float SpeedPart() const { return m_speed / m_topSpeed; }

    char m_unk0x04[0xc4 - 0x04];
    CUnkHumanDrive* m_drive; // 0xc4
    char m_unk0xc8[0x240 - 0xc8];
    float m_speed;    // 0x240: in metres per second
    float m_topSpeed; // 0x244: in kilometres per hour
    char m_unk0x248[0x324 - 0x248];
};

class CPlayerVehicle : public CVehicle {
public:
    char m_raceInfo[0x74]; // 0x324: a CPlayerRaceInfo
    float m_turbo;         // 0x398: what is left of something that 0x00509280 uses up, LIKELY the turbo
};

struct CUnkHumanCar {
    char m_unk0x00[0x08];
    CVehicle* m_body; // 0x08
};

struct CUnkHumanOptions {
    char m_unk0x00[0x20];
    bool m_unk0x20; // 0x20
};

struct CUnkHumanOwner {
    char m_unk0x00[0xac];
    CUnkHumanOptions* m_options; // 0xac
};

struct CUnkHumanWorld {
    char m_unk0x00[0x7c];
    char m_actions[4]; // 0x7c: the bound actions (m_sounds in driver_and_wheel_methods.cpp)
};

struct CUnkHumanLevel {
    char m_unk0x00[0xa8];
    int m_unk0xa8;
};

struct CUnkHumanStep {
    float Delta() const { return m_delta; }

    int m_unk0x00;
    float m_delta;           // 0x04
    CUnkHumanWorld* m_world; // 0x08
    CUnkHumanLevel* m_level; // 0x0c
};

class CHumanVehicleDriver {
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
    virtual float Unk0x00508490(const CUnkHumanStep* p_step, bool p_left, bool p_right); // vtable+0x54
    virtual void Unk0x00507a60(CUnkHumanStep* p_step);                                   // vtable+0x58

    void Unk0x005089a0(const CUnkHumanStep* p_step);

    float GasRange() const { return m_gasRange; }
    CPhysicalVehicle* Physical() const { return m_car->m_body->m_drive->m_physical; }

    char m_unk0x04[0x34 - 0x04];
    CUnkHumanOwner* m_owner; // 0x34
    char m_unk0x38[0xdc - 0x38];
    CUnkHumanCar* m_car; // 0xdc
    char m_unk0xe0[0x108 - 0xe0];
    bool m_turboOn;   // 0x108: LIKELY: 0x00507a60 sets it while m_turbo is on and CPlayerVehicle+0x398 is above 0
    float m_turnTime; // 0x10c: how long a key has been turning the wheels
    float m_backTime; // 0x110: how long the wheels have been turning back
    char m_unk0x114[0x134 - 0x114];
    float m_steering; // 0x134: how far the wheels have to be turned, below 0 to the left
    char m_unk0x138[0x140 - 0x138];
    float m_turnFrom;  // 0x140: where the wheels were when the turning began
    int m_turnWay;     // 0x144: 0 no key, 1 left, 2 right
    float m_brakeTime; // 0x148
    float m_gasTime;   // 0x14c
    bool m_turnsBack;  // 0x150: the key turns the wheels from the other side
    float m_waiting;   // 0x154: LIKELY the time that the car is still held after it was put back, -1 before that begins
    bool m_putBack;    // 0x158: LIKELY that the car was put back: 0x00507a60 sets it after CVehicle+0x7c
    char m_hornOn;     // 0x159: m_horn came on in the last step. A bool, but 0x004c6070 is declared as int
    float m_lastStick; // 0x15c: where the stick was when it was last within 0.25 of the middle (0x005089a0)

    // The numbers of the actions. 0x00410280 gives 3 to 10, and 0x004190a0 binds 3 to 7 to these texts (CONFIRMED).
    int m_left;     // 0x160: 3, "LEFT"
    int m_right;    // 0x164: 4, "RIGHT"
    int m_throttle; // 0x168: 5, "THROTTLE"
    int m_brake;    // 0x16c: 6, "BRAKE"
    int m_reset;    // 0x170: 7, "RESET"
    int m_unk0x174; // 0x174: 8, without a text: asked for, but nothing is done with the answer
    int m_turbo;    // 0x178: 10, without a text: LIKELY the turbo, because it uses up CPlayerVehicle+0x398
    int m_horn;     // 0x17c: 9, without a text: LIKELY the horn, because 0x0050a770 plays a CAudibleVehicleHorn
    char m_unk0x180[0x190 - 0x180];

    // LIKELY, from what 0x00507a60 does with them: whether a control is followed as far as it is pushed. 0x00410280
    // gives true, false and false, so a driver that it makes steers with 0x005089a0, with the keys too. For KITT they are
    // true, false and true (0x004297f0 passes the first one again as the third), but its own step, 0x00429af0, does not
    // read them.
    bool m_analogSteering; // 0x190
    bool m_analogGas;      // 0x191
    bool m_analogBrake;    // 0x192
    float m_gasRange;      // 0x194: LIKELY how far to push for full gas: 0x00507a60 divides the gas by it
};

#endif
