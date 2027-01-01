#ifndef AI_GOAL_DRIVER_H
#define AI_GOAL_DRIVER_H

#include <math.h>

// What the goals of the computer drivers see of a driver, of the car it drives and of the other drivers. All names here
// are ours. By the RTTI the driver (CUnkAIDriver here) is a CAIVehicleDriver for the goals CAIGoalCutoff, CAIGoalHinder
// and CAIGoalBreakFree, and a CAppAIVehicleDriver, which derives from it, for CAIGoalBash, CAIGoalWithTarget and
// CAIGoalDriveWithCatchup.
//
// The goals themselves derive from CAIGoal (RTTI). The files of this family describe only what their own functions use,
// so most of them give the first 0x0c bytes as m_unk0x00: the vtable and the members of CAIGoal. The functions are
// virtual in the game (vtables 0x00615c18 to 0x00615db8): slot 0x0c gives how much a goal is wanted, and slot 0x24 does
// one step of it. The members that the ini file sets have the names of its keys, see ai_goal_settings.cpp.

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}
    float Dot(const CUnkVector& p_other) const { return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z; }
    float m_x, m_y, m_z;
};

inline CUnkVector operator+(const CUnkVector& a, const CUnkVector& b)
{
    return CUnkVector(a.m_x + b.m_x, a.m_y + b.m_y, a.m_z + b.m_z);
}

inline CUnkVector operator-(const CUnkVector& a, const CUnkVector& b)
{
    return CUnkVector(a.m_x - b.m_x, a.m_y - b.m_y, a.m_z - b.m_z);
}

struct CUnkTurn {
    CUnkVector Unk0x005b2e00(const CUnkVector& p_point) const;
    // The direction to the side, and the direction ahead.
    CUnkVector Side() const { return CUnkVector(m_entry[0][0], m_entry[1][0], m_entry[2][0]); }
    CUnkVector Ahead() const { return CUnkVector(m_entry[0][1], m_entry[1][1], m_entry[2][1]); }
    void SideColumn(CUnkVector& p_to) const
    {
        p_to.m_x = m_entry[0][0];
        p_to.m_y = m_entry[1][0];
        p_to.m_z = m_entry[2][0];
    }
    void Column(CUnkVector& p_to) const
    {
        p_to.m_x = m_entry[0][1];
        p_to.m_y = m_entry[1][1];
        p_to.m_z = m_entry[2][1];
    }
    float m_entry[3][3];
};

inline float Length(const CUnkVector& p_vector)
{
    return (float) sqrt(p_vector.m_x * p_vector.m_x + p_vector.m_y * p_vector.m_y + p_vector.m_z * p_vector.m_z);
}

// A waypoint, not a driver: the name is part of the symbol of 0x0051ab50, which physics_and_race_steps.cpp calls too.
class CUnkRivalDriver;

// The car.
class CUnkBody {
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
    // CVehicle has 0x00510330 here: puts the car on the road again, with -1 near the place where it is.
    virtual void V7c(int p_place, int p_forward, int p_first);

    float Speed() const { return m_speed; }

    char m_unk0x04[0x1f8 - 0x04];
    CUnkVector m_place; // 0x1f8
    CUnkTurn m_turn;    // 0x204
    char m_unk0x228[0x238 - 0x228];
    float m_unk0x238;
    char m_unk0x23c[0x240 - 0x23c];
    float m_speed; // 0x240
    char m_unk0x244[0x254 - 0x244];
    CUnkRivalDriver* m_waypoint; // 0x254: where it is on the road
};

struct CUnkBodyHolder {
    char m_unk0x00[8];
    CUnkBody* m_body; // 0x08
};

struct CUnkGoalTick;

class CUnkAIDriver {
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
    // Steers to a place, with the direction to have there, the speed there and the speed to drive.
    virtual void V64(CUnkGoalTick* p_tick, const CUnkVector& p_place, const CUnkVector& p_ahead, float p_speed,
        float p_wanted, bool p_a, bool p_b);

    CUnkBody* Body() const { return m_holder->m_body; }
    void Stop()
    {
        m_unk0xf4 = 0.0f;
        m_unk0xf0 = 0.0f;
    }

    char m_unk0x04[0xdc - 0x04];
    CUnkBodyHolder* m_holder; // 0xdc
    char m_unk0xe0[0xf0 - 0xe0];
    float m_unk0xf0;
    float m_unk0xf4;
    char m_unk0xf8[0x178 - 0xf8];
    int m_unk0x178; // from this lead on the player a driver catches up no more but drives on, see 0x00525840
    int m_unk0x17c; // the arrears at which it catches up as much as it can, see 0x00525840
    char m_unk0x180[0x1a0 - 0x180];
    CUnkAIDriver* m_target; // 0x1a0
};

// A counted reference to a driver: the lists of drivers have these.
struct CUnkGoalDriverRef {
    char m_unk0x00[8];
    CUnkAIDriver* m_driver; // 0x08
};

struct CUnkGoalDriverSlot {
    CUnkAIDriver* Object() const { return m_ref->m_driver; }
    CUnkAIDriver* Get() const { return !m_ref ? 0 : Object(); }

    CUnkGoalDriverRef* m_ref;
};

struct CUnkGoalDriverSlots {
    CUnkGoalDriverSlot* m_items; // 0x00
    int m_count;                 // 0x04
};

struct CUnkGoalScale {
    char m_unk0x00[0x28];
    float m_unitsPerMeter; // 0x28
};

struct CUnkGoalLevel {
    char m_unk0x00[0x60];
    CUnkGoalScale* m_scale; // 0x60
    char m_unk0x64[0x80 - 0x64];
    CUnkGoalDriverSlots m_drivers; // 0x80
};

struct CUnkGoalTick {
    float Now() const { return m_now; }
    float Step() const { return m_step; }

    float m_now;  // 0x00
    float m_step; // 0x04
    int m_unk0x08;
    CUnkGoalLevel* m_level; // 0x0c
};

// For the lead of a car on the player's. The level has its drivers at 0x80 (m_drivers) and the list with the player at
// 0x8c. That list is all that CUnkChain51e070 describes: it is the same object as CUnkGoalLevel.
struct CUnkChain51e070;

int Unk0x0051e060(void* p_driver);           // leaf_getters_50e.cpp: the car of a driver
int Unk0x0051e070(CUnkChain51e070* p_level); // small_passers.cpp: the player
// leaf_getters_50e.cpp: how far the first car is ahead of the second, in chunks (by the ini key RespawnChunksAhead)
int Unk0x0051e080(void* p_first, void* p_second);

float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp: keeps a value within limits

#endif
