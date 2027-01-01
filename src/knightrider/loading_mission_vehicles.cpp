// Which vehicles a mission needs besides that of the player, for the state that loads it: 0x0040f920 takes the vehicle
// of the player from 0x20 in the row of the mission. Which names are the game's is in briefing_state.h.

#define DAVI_RC_CALLS_DELETE_THIS

#include "briefing_state.h"

class CDaviMenuAnimationRef;

// 0x0060a2f0: the copy of CopyItems for pointers, annotated in davi_menu_animation.cpp.
CDaviMenuAnimationRef** CopyPointers(
    CDaviMenuAnimationRef** p_from, CDaviMenuAnimationRef** p_end, CDaviMenuAnimationRef** p_to);

// A growing row of numbers, as DaviArray; here the growing is in place, with a call for the copy.
struct CUnkMissionVehicleRows {
    void Clear()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }
    int NextCapacity(int p_needed) const
    {
        int extra = p_needed - m_count;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }
    void Add(const int& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = NextCapacity(m_count + 1);
            int* items = static_cast<int*>(operator new(capacity * sizeof(int)));
            CopyPointers(
                reinterpret_cast<CDaviMenuAnimationRef**>(m_items),
                reinterpret_cast<CDaviMenuAnimationRef**>(m_items + m_count),
                reinterpret_cast<CDaviMenuAnimationRef**>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) int(p_item);
        m_count++;
    }
    int IndexOf(int p_item) const
    {
        int last = m_count - 1;
        for (int i = 0; i <= last; i++) {
            if (m_items[i] == p_item) {
                return i;
            }
        }
        return -1;
    }

    int* m_items;   // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// Gives the numbers of the rows of the vehicles that the parts of the mission name, each of them once.
// The variable for the list of parts was found by trying; without it the registers are others.
// FUNCTION: KNIGHTRIDER 0x00410040
void Unk0x00410040(CUnkMissionVehicleRows& p_rows, CUnkTables* p_tables, int p_mission)
{
    p_rows.Clear();
    CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(
        CUnkRowOf<CUnkPointerByDeleteThis>::Get(p_tables->m_missions, p_mission));
    for (int i = 0; i < static_cast<int>(mission->m_parts->Unk0x00556ea0()); i++) {
        CFixedPropIntList* parts = mission->m_parts;
        int id = parts->Unk0x0043f280(i);
        CUnkPartRow* part = static_cast<CUnkPartRow*>(
            CUnkRowOf<CUnkPointerByDeleteThis>::Get(p_tables->m_parts, id));
        for (int j = 0; j < static_cast<int>(part->m_vehicles->Unk0x00556ea0()); j++) {
            int vehicle = part->m_vehicles->Unk0x0043f280(j);
            if (p_rows.IndexOf(vehicle) == -1) {
                p_rows.Add(vehicle);
            }
        }
    }
}
