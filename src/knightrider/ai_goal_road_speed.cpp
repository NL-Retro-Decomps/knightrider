// The speed the road ahead allows a computer driver, and how much it wants to drive on. CAIGoalDriveWithCatchup and
// CAIGoalDrive are the game's names (from its RTTI), the others are ours; the members that the ini file sets are named
// after its keys (0x005254a0 and 0x00519550 in ai_goal_settings.cpp).

#include "ai_goal_driver.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

int Unk0x0051ac70(float p_value, int p_count); // timed_places.cpp

class CUnkCornerSpeeds {
public:
    float Unk0x0051acd0(float p_distance, int* p_index); // physics_and_race_steps.cpp
};

class CLeaf0x005216d0 {
public:
    // leaf_getters_50e.cpp: the speed from which the car can slow down to another over a distance
    float Unk0x005216d0(float p_unk1, float p_unk2, float p_unk3);
};

struct CUnkChoice;

class CUnkChoices {
public:
    CUnkChoice* Unk0x004abc20(const int* p_order, void* p_key, int p_bit) const; // small_fills.cpp
};

// A waypoint, in spite of its name (see ai_goal_driver.h). cheap_traffic_waypoint.h has the same object as CUnkPlace.
class CUnkRivalDriver {
public:
    CUnkRivalDriver* Next(const int* p_order, void* p_vehicle) const
    {
        return reinterpret_cast<CUnkRivalDriver*>(
            reinterpret_cast<const CUnkChoices*>(this)->Unk0x004abc20(p_order, p_vehicle, -1));
    }

    char m_unk0x00[0x24];
    CUnkVector m_place; // 0x24
    char m_unk0x30[0x40 - 0x30];
    // 0x40: STRONGLY SUPPORTED: the radius of the corner. 0x004ab8c0 fills it with 0x004ab940 (see
    // ai_driver_road_steps.cpp), and the speed for the corner goes with its square root (0x0051ad70, 0x005216f0).
    float m_radius;
};

// The driver (CUnkAIDriver), named like this in physics_and_race_steps.cpp too, which has the symbol of 0x0051ab50.
struct CUnkRivalGoal {
    float Unk0x0051ab50(CUnkRivalDriver* p_driver);
    // How many waypoints to look ahead at the speed of the car.
    int Count(const CUnkBody* p_body) const { return Unk0x0051ac70(p_body->m_unk0x238, m_count); }

    char m_unk0x00[0xdc];
    CUnkBodyHolder* m_rival; // 0xdc
    char m_unk0xe0[0x128 - 0xe0];
    float m_braking; // 0x128
    char m_unk0x12c[0x138 - 0x12c];
    int m_count;    // 0x138
    int m_order[1]; // 0x13c
};

// Looks ahead over the waypoints after this one: gives the speed that lets the car brake in time for each of them.
// FUNCTION: KNIGHTRIDER 0x0051ab50
float CUnkRivalGoal::Unk0x0051ab50(CUnkRivalDriver* p_driver)
{
    float lowest = 1000.0f;
    CUnkRivalDriver* place = p_driver->Next(m_order, m_rival->m_body);
    int count = Count(m_rival->m_body);
    for (int i = 0; i < count; i++) {
        int index = -1;
        if (!place) {
            break;
        }
        float radius = place->m_radius;
        float speed = reinterpret_cast<CUnkCornerSpeeds*>(this)->Unk0x0051acd0(radius, &index);
        float allowed = reinterpret_cast<CLeaf0x005216d0*>(this)->Unk0x005216d0(
            speed, m_braking, (float) fabs(Length(p_driver->m_place - place->m_place)));
        if (allowed < lowest) {
            lowest = allowed;
        }
        place = place->Next(m_order, m_rival->m_body);
    }
    return lowest;
}

// Only serves the match: with the call written out, 0x005198c0 and 0x00525840 do not match.
inline float AllowedSpeed(CUnkAIDriver* p_driver, CUnkRivalDriver* p_waypoint)
{
    return reinterpret_cast<CUnkRivalGoal*>(p_driver)->Unk0x0051ab50(p_waypoint);
}

class CAIGoalDriveWithCatchup {
public:
    float Unk0x00525840(CUnkGoalTick* p_tick); // vtable+0x0c

    int m_unk0x00[3];       // the vtable and CAIGoal, see ai_goal_driver.h
    CUnkAIDriver* m_driver; // 0x0c
    float m_minWeight;      // 0x10: MinWeight
    float m_maxWeight;      // 0x14: MaxWeight
    float m_maxDistance;    // 0x18: MaxDistanceToWaypoint
    float m_minCornerSpeed; // 0x1c: MinCornerSpeed
    float m_maxCornerSpeed; // 0x20: MaxCornerSpeed
    bool m_unk0x24[2];      // 0x24: UseOldCode and CheckAllowRacerFlag, not used here
    bool m_useCatchup;      // 0x26: UseCatchup
};

// How much the driver wants to drive on, from m_minWeight to m_maxWeight. The strongest of three reasons counts: its
// waypoint is far away, the road asks for a low speed, and (with m_useCatchup) its place in the race. The last one
// grows with the arrears on the player, is nothing with a small lead, and is at its highest again when the driver is
// far ahead: the original really has 1.0 for a lead above m_unk0x178 (0x00525942).
// Two quirks of the original: the distance to the waypoint is that in x only (one fsub at 0x00525867), and a car
// without a waypoint, which the first part allows for, still goes to 0x0051ab50, which reads from the null pointer (in
// 0x004abc20).
// FUNCTION: KNIGHTRIDER 0x00525840
float CAIGoalDriveWithCatchup::Unk0x00525840(CUnkGoalTick* p_tick)
{
    float wish = 0.0f;
    float off;
    CUnkBody* body = m_driver->m_holder->m_body;
    if (body->m_waypoint) {
        float part = (float) fabs(body->m_waypoint->m_place.m_x - body->m_place.m_x) / m_maxDistance;
        off = Unk0x004cbad0(part, 0.0f, 1.0f);
    }
    else {
        off = 0.0f;
    }
    float allowed = AllowedSpeed(m_driver, m_driver->m_holder->m_body->m_waypoint);
    float slow = g_unk0x0060e420
        - (Unk0x004cbad0(allowed, m_minCornerSpeed, m_maxCornerSpeed) - m_minCornerSpeed)
            / (m_maxCornerSpeed - m_minCornerSpeed);
    if (m_useCatchup) {
        CUnkAIDriver* driver = m_driver;
        int own = Unk0x0051e060(driver);
        CUnkChain51e070* chain = reinterpret_cast<CUnkChain51e070*>(p_tick->m_level); // the same object
        int other = Unk0x0051e060(reinterpret_cast<void*>(Unk0x0051e070(chain)));
        int lead = Unk0x0051e080(reinterpret_cast<void*>(own), reinterpret_cast<void*>(other));
        if (lead <= 0) {
            // The same formula as above with 0 as the low limit. This form was found by searching: it gives the
            // division of the original.
            wish = ((float) -lead - 0.0f) / ((float) m_driver->m_unk0x17c - 0.0f);
            wish = Unk0x004cbad0(wish, 0.0f, 1.0f);
        }
        else if (lead > m_driver->m_unk0x178) {
            wish = g_unk0x0060e420;
        }
        else {
            wish = 0.0f;
        }
    }
    if (off > slow) {
        if (off > wish) {
            wish = off;
        }
    }
    else if (slow > wish) {
        wish = slow;
    }
    return (m_maxWeight - m_minWeight) * wish + m_minWeight;
}

class CAIGoalDrive {
public:
    float Unk0x005198c0(CUnkGoalTick* p_tick); // vtable+0x0c

    int m_unk0x00[3];       // the vtable and CAIGoal, see ai_goal_driver.h
    CUnkAIDriver* m_driver; // 0x0c
    float m_minWeight;      // 0x10: MinWeight
    float m_maxWeight;      // 0x14: MaxWeight
    float m_maxDistance;    // 0x18: MaxDistanceToWaypoint
    float m_minCornerSpeed; // 0x1c: MinCornerSpeed
    float m_maxCornerSpeed; // 0x20: MaxCornerSpeed
};

// As 0x00525840 above, with the same two quirks, but without the place in the race: only the distance to the waypoint and
// the speed of the road count.
// FUNCTION: KNIGHTRIDER 0x005198c0
float CAIGoalDrive::Unk0x005198c0(CUnkGoalTick* p_tick)
{
    float off;
    CUnkBody* body = m_driver->m_holder->m_body;
    if (body->m_waypoint) {
        float part = (float) fabs(body->m_waypoint->m_place.m_x - body->m_place.m_x) / m_maxDistance;
        off = Unk0x004cbad0(part, 0.0f, 1.0f);
    }
    else {
        off = 0.0f;
    }
    float allowed = AllowedSpeed(m_driver, m_driver->m_holder->m_body->m_waypoint);
    float slow = g_unk0x0060e420
        - (Unk0x004cbad0(allowed, m_minCornerSpeed, m_maxCornerSpeed) - m_minCornerSpeed)
            / (m_maxCornerSpeed - m_minCornerSpeed);
    float wish;
    if (off > slow) {
        wish = off > 0.0f ? off : 0.0f;
    }
    else {
        wish = slow > 0.0f ? slow : 0.0f;
    }
    return (m_maxWeight - m_minWeight) * wish + m_minWeight;
}
