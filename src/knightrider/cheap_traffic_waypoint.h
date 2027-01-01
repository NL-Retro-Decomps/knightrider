#ifndef CHEAP_TRAFFIC_WAYPOINT_H
#define CHEAP_TRAFFIC_WAYPOINT_H

// The waypoints, as the vehicles of the cheap traffic use them. CDaviGameObjectWaypoint is the game's name (from its
// RTTI); the other names are ours. As for cheap_traffic_vehicle.h, a file that includes this has a CDaviRC first.

#include "cheap_traffic_vehicle.h"

struct CUnkChoice;

class CUnkChoices {
public:
    CUnkChoice* Unk0x004abc20(const int* p_order, void* p_key, int p_bit) const; // small_fills.cpp
};

class CDaviGameObjectWaypoint {
public:
    bool Unk0x004ab890(int p_unk); // scene_object_casts.cpp
};

// A waypoint.
struct CUnkPlace {
    // The waypoint after this one for this vehicle.
    CUnkPlace* Next(const int* p_order, void* p_vehicle) const
    {
        return reinterpret_cast<CUnkPlace*>(
            reinterpret_cast<const CUnkChoices*>(this)->Unk0x004abc20(p_order, p_vehicle, 1));
    }
    bool IsFree(void* p_vehicle)
    {
        return reinterpret_cast<CDaviGameObjectWaypoint*>(this)->Unk0x004ab890(reinterpret_cast<int>(p_vehicle));
    }

    char m_unk0x00[0x0c];
    CUnkPlace* m_first; // 0x0c: the first of the ways on, named as in small_fills.cpp
    char m_unk0x10[0x24 - 0x10];
    CUnkTriple3 m_place; // 0x24
    char m_unk0x30[0x40 - 0x30];
    // 0x40: STRONGLY SUPPORTED: the radius of the corner for the first way on. 0x004ab8c0 fills it with 0x004ab940, see
    // ai_driver_road_steps.cpp.
    float m_radius;
};

inline CUnkVehicleLink& NextOf(CAICheapTrafficVehicle* p_vehicle)
{
    return reinterpret_cast<CUnkVehicleLink&>(p_vehicle->m_next);
}

#endif
