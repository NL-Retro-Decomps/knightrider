// Taking the vehicles of the cheap traffic off the road again. CAICheapTrafficGenerator is the game's name (from its
// RTTI), the others are ours.

#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "cheap_traffic_parts.h"
#include "cheap_traffic_rows.h"

struct CUnkGridOwner;

class CUnkRoadChooser {
public:
    void* Unk0x00526f00(const CUnkGridOwner* p_owner, int p_index); // tiny_methods3.cpp
};

class CUnkAimer {
public:
    int Unk0x0050e020() const; // tiny_methods3.cpp
};

class CLeaf0x005207c0 {
public:
    int Unk0x005207c0(); // leaf_getters_100d.cpp: the number of the waypoint, -1 for none
};

int Unk0x0051e020(int p_to, int p_from, int p_turn); // how far two numbers of a ring are apart

class CUnkStarted {
public:
    void Unk0x00520580(); // leaf_methods_three.cpp: takes the vehicle off the road
};

// A vehicle goes from the road to the row of the waiting ones when it is m_farthest or more waypoints away, or when its
// m_unk0x2bc is above 6. One with m_unk0x2b4 set goes sooner: above 5 from a third of that distance, above 3 from half of
// it. The distance is that along the ring of waypoints, LIKELY to the player: 0x00526f00 takes the first of the list at
// 0x8c of the level, as 0x0051e070 does (ai_goal_driver.h), and 0x0050e020 gives the waypoint of its car. That the last
// test sets the same flag was found by searching.
// FUNCTION: KNIGHTRIDER 0x0051f660
void CAICheapTrafficGenerator::Unk0x0051f660(CUnkTrafficTick* p_tick)
{
    int own = reinterpret_cast<CUnkAimer*>(reinterpret_cast<CUnkRoadChooser*>(this)->Unk0x00526f00(
                                               reinterpret_cast<const CUnkGridOwner*>(p_tick), 0))
                  ->Unk0x0050e020();
    if (own == -1) {
        return;
    }
    int count = p_tick->m_level->m_road->m_ring->m_count;
    for (int i = 0; i < m_driving.m_count;) {
        CAICheapTrafficVehicle* vehicle = reinterpret_cast<CAICheapTrafficVehicle*>(m_driving[i].Get());
        bool remove = false;
        int away = abs(Unk0x0051e020(reinterpret_cast<CLeaf0x005207c0*>(vehicle)->Unk0x005207c0(), own, count));
        if ((vehicle->m_unk0x2b4 && vehicle->m_unk0x2bc > 5.0f && away >= m_farthest / 3)
            || (vehicle->m_unk0x2b4 && vehicle->m_unk0x2bc > 3.0f && away >= m_farthest / 2)) {
            remove = true;
        }
        if (vehicle->m_unk0x2bc > 6.0f || away >= m_farthest) {
            remove = true;
        }
        if (remove) {
            CUnkHolderUsed* retired = m_driving[i].Get();
            reinterpret_cast<CUnkStarted*>(retired)->Unk0x00520580();
            m_driving.Remove(i);
            CUnkHolderRef holder(PropertyOf(reinterpret_cast<CDaviObjectWithRefProp*>(retired)));
            m_waiting.Add(holder.m_user);
        }
        else {
            i++;
        }
    }
}
