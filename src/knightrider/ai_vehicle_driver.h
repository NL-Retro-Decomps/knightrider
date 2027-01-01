#ifndef AI_VEHICLE_DRIVER_H
#define AI_VEHICLE_DRIVER_H

// A computer driver itself, for the functions that read its settings and steer its car. CAIVehicleDriver and
// CAppAIVehicleDriver are the game's names (from its RTTI), the others are ours. The goals see the same
// driver as CUnkAIDriver (ai_goal_driver.h, where the car and the vectors come from). The descriptions are partial: they have
// only the members that 0x0051a140, 0x0051a6d0 and 0x0051e6d0 need, and leave out the base classes.
//
// These files describe the driver again, each with only what it needs of it: ai_braking_timer.cpp (where 0xdc is m_owner),
// ai_vehicle_driver_sub.cpp, array_destructors.cpp (with the vtable 0x006154c4), deleting_destructors2.cpp, goal_loading.cpp,
// leaf_methods_five.cpp, medium_passers.cpp (also as CUnkDriverSettings), method_forwards.cpp, small_leaves2.cpp and
// small_passers.cpp. CUnkDriveParser and CUnkSteps in leaf_methods_three.cpp are this object too.

#include "ai_goal_driver.h"
#include "davi_array.h"
#include "davi_string.h"
#include "human_vehicle_driver.h" // CUnkHumanOwner: what every driver has at 0x34

// What a driver has at 0x6c, as every game object (game_object_constructor.cpp).
struct CUnkDriverType {
    char m_unk0x00[0x18];
    char m_files[4]; // 0x18: a CUnkMemberSet, the ini files that were read
};

class CAIVehicleDriver {
public:
    void Unk0x0051a140(const DaviString& p_name); // ai_driver_settings.cpp
    // vtable+0x64 (V64 in ai_goal_driver.h), ai_driver_steering_plain.cpp
    void Unk0x0051a6d0(CUnkGoalTick* p_tick, const CUnkVector& p_place, const CUnkVector& p_ahead, float p_speed,
        float p_wanted, bool p_a, bool p_b);

    char m_unk0x00[0x34];
    // 0x34: LIKELY the level. Then m_options of it (0xac, the name in human_vehicle_driver.h) is the time of day, and the byte at
    // 0x20 there says whether it is night: 0x004e7ba0 puts a new CTimeOfDaySettings at 0xac of a CRaceGameLevel, and 0x004e8ba0
    // reads "NightTime" into its 0x20.
    CUnkHumanOwner* m_owner;
    char m_unk0x38[0x6c - 0x38];
    CUnkDriverType* m_type; // 0x6c
    char m_unk0x70[0xdc - 0x70];
    CUnkBodyHolder* m_holder; // 0xdc: the car; the functions that steer it take this object too
    char m_unk0xe0[0x118 - 0xe0];
    DaviArray<float> m_speeds; // 0x118: CurveSpeed0 and so on, in metres per second (read by 0x0051acd0)
    float m_maxRadius;         // 0x124: MaxCurveRadius
    float m_braking;           // 0x128: MaxDeceleration
    float m_dampingBack;       // 0x12c: DampingMinSpeedBackward
    float m_dampingAhead;      // 0x130: DampingMinSpeedForward
    int m_driveSystem;         // 0x134: DriveSystemType, 0 or 1
    int m_count;               // 0x138: WPLookAheadCount, how many waypoints to look ahead
    char m_unk0x13c[0x148 - 0x13c];
    bool m_handbrakeUsed;   // 0x148: 0x148 to 0x150 are the CUnkHandbrake of target_settings.cpp
    float m_handbrakeTime;  // 0x14c
    float m_handbrakeSpeed; // 0x150: the lowest speed for the handbrake
    char m_unk0x154[0x160 - 0x154];
    // 0x160: the name is that of ai_braking_timer.cpp, but it is the other way round: 0x0051a5a0 keeps it true while the time
    // still runs (or when there is none), and makes it false after the time at 0x158.
    bool m_done;
};

class CAppAIVehicleDriver : public CAIVehicleDriver {
public:
    // vtable+0x64 (V64 in ai_goal_driver.h), ai_driver_steering.cpp
    void Unk0x0051e6d0(CUnkGoalTick* p_tick, const CUnkVector& p_place, const CUnkVector& p_ahead, float p_speed,
        float p_wanted, bool p_a, bool p_b);
};

#endif
