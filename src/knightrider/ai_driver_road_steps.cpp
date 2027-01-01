// The waypoints that a computer driver takes next. CDaviGameObjectWaypoint is the game's name (from its RTTI), the others
// are ours.

#include "davi_array.h"

// What a waypoint is, and what a driver asks of it: bits in the same places.
struct CUnkWaypointFlags {
    bool Has(int p_bit) const { return (m_bits >> p_bit) & 1; }

    unsigned int m_bits;
};

// As the other files describe it, only with what is needed here.
class CDaviGameObjectWaypoint {
public:
    bool Unk0x004ab890(int p_unk); // scene_object_casts.cpp: whether it is free, or taken by this vehicle

    // Whether it has bits 0 and 1, as far as they are asked for.
    bool Fits(CUnkWaypointFlags p_asked) const
    {
        return (!p_asked.Has(0) || m_flags.Has(0)) && (!p_asked.Has(1) || m_flags.Has(1));
    }

    // The same, and it has bit 9 too. The copy of the bits serves the match.
    bool FitsNine(CUnkWaypointFlags p_asked) const
    {
        CUnkWaypointFlags flags = m_flags;
        return flags.Has(9) && (!p_asked.Has(0) || flags.Has(0)) && (!p_asked.Has(1) || flags.Has(1));
    }

    // The first way on, if it fits. Found by searching: with this function the tests of the row match, but for one.
    CDaviGameObjectWaypoint* Next(CUnkWaypointFlags p_asked) const
    {
        CDaviGameObjectWaypoint* next = m_first;
        if (next && next->Fits(p_asked)) {
            return next;
        }
        return 0;
    }

    char m_unk0x00[0x0c];
    // The ways on, named as in small_fills.cpp; leaf_methods_three.cpp (0x004ab8c0) calls 0x10 second and 0x14 third. The radii
    // below belong to them so: 0x40 to 0x0c, 0x44 to 0x14 and 0x48 to 0x10.
    CDaviGameObjectWaypoint* m_first;  // 0x0c
    CDaviGameObjectWaypoint* m_third;  // 0x10
    CDaviGameObjectWaypoint* m_second; // 0x14
    CDaviGameObjectWaypoint* m_from;   // 0x18
    CUnkWaypointFlags m_flags;         // 0x1c
    char m_unk0x20[0x40 - 0x20];
    // The radius of the corner for each way on. STRONGLY SUPPORTED: 0x004ab8c0 fills them with 0x004ab940, which gives the
    // radius of the circle through three points (here m_from, this one and the way on), or 100000 when they are in line. So a
    // larger one is a straighter way.
    float m_radius;       // 0x40
    float m_secondRadius; // 0x44
    float m_thirdRadius;  // 0x48
};

struct CUnkOffsetPoint; // a waypoint

// animation_ref_forwards.cpp: 0x004ab940 for the places of three waypoints
float Unk0x004abbf0(CUnkOffsetPoint* p_first, CUnkOffsetPoint* p_second, CUnkOffsetPoint* p_third);

// leaf_methods_three.cpp: whether the first is the better one: there is no second, or only the first is free, or its radius is
// clearly larger
bool Unk0x0051b580(CDaviGameObjectWaypoint* p_from, float p_distance, CDaviGameObjectWaypoint* p_to, float p_limit,
                  bool p_check, int p_id);

// One step along the road.
struct CUnkRoadStep {
    CUnkRoadStep(int p_kind, CDaviGameObjectWaypoint* p_waypoint, float p_radius)
        : m_kind(p_kind), m_waypoint(p_waypoint), m_radius(p_radius)
    {
    }

    // 0x00: 1, 2 or 3 for the first, second or third way on, 4 for several waypoints at once, 5 for one with bit 9
    int m_kind;
    CDaviGameObjectWaypoint* m_waypoint; // 0x04
    float m_radius;                      // 0x08
};

// The growth as the game writes it here.
template <>
inline int DaviArray<CUnkRoadStep>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > static_cast<int>(0x7fffffff / sizeof(CUnkRoadStep))) {
        capacity = static_cast<int>(0x7fffffff / sizeof(CUnkRoadStep));
    }
    return capacity;
}

// Adds the next steps of the road, as long as there are fewer than p_count and there is a way on. p_from is the waypoint to start at,
// p_flags what the driver asks of a waypoint, and p_id is the vehicle, for the waypoints that are taken (with p_check).
// The second way on is only looked at when the first one does not do, and the third when those two do not. With bit 9 in
// p_flags a third or second way on that has it goes before all that. With bit 4, a row of waypoints with bit 4 becomes one
// step, with the corner through the one before, the one halfway and the last; it counts for as many as it has.
// Quirks of the original: before the second and the third way it asks whether the best so far is free for vehicle 0, not for
// p_id. And every step takes its waypoints off p_count while it also makes the row longer, so about half of p_count is added.
// Does not match yet: the two places that set kind 5 share their end in the original, the original tests once more that the
// end of the row is there, and adding the step uses other registers.
// An own Add with a forced Reserve and CopyItems, as in shadow_skin_point_collecting.cpp and audible_engine_fire_reading.cpp,
// gives the same code as the Add of DaviArray, so the registers do not come from that.
// FUNCTION: KNIGHTRIDER 0x0051b5e0
void Unk0x0051b5e0(CDaviGameObjectWaypoint* p_from, DaviArray<CUnkRoadStep>* p_steps, int p_count,
    CUnkWaypointFlags p_flags, bool p_check, int p_id)
{
    while (p_steps->Count() < p_count) {
        int used = 0;
        int kind = 0;
        float radius = 0.0f;
        CDaviGameObjectWaypoint* best = 0;
        if (p_from->m_first) {
            CDaviGameObjectWaypoint* next = p_from->m_first;
            float nextRadius = p_from->m_radius;
            if (Unk0x0051b580(next, nextRadius, best, radius, p_check, p_id) && next->Fits(p_flags)) {
                best = next;
                radius = nextRadius;
                used = 1;
                kind = 1;
            }
        }
        if (!best || (p_check && !best->Unk0x004ab890(0))) {
            if (p_from->m_second) {
                CDaviGameObjectWaypoint* next = p_from->m_second;
                float nextRadius = p_from->m_secondRadius;
                if (Unk0x0051b580(next, nextRadius, best, radius, p_check, p_id) && next->Fits(p_flags)) {
                    best = next;
                    radius = nextRadius;
                    used = 1;
                    kind = 2;
                }
            }
        }
        if (!best || (p_check && !best->Unk0x004ab890(0))) {
            if (p_from->m_third) {
                CDaviGameObjectWaypoint* next = p_from->m_third;
                float nextRadius = p_from->m_thirdRadius;
                if (Unk0x0051b580(next, nextRadius, best, radius, p_check, p_id) && next->Fits(p_flags)) {
                    best = next;
                    radius = nextRadius;
                    used = 1;
                    kind = 3;
                }
            }
        }
        bool found = false;
        if (p_flags.Has(9)) {
            if (p_from->m_third && p_from->m_third->FitsNine(p_flags)) {
                best = p_from->m_third;
                radius = p_from->m_thirdRadius;
                used = 1;
                kind = 5;
                found = true;
            }
            else if (p_from->m_second && p_from->m_second->FitsNine(p_flags)) {
                best = p_from->m_second;
                radius = p_from->m_secondRadius;
                used = 1;
                kind = 5;
                found = true;
            }
        }
        if (!found && p_flags.Has(4) && p_from->m_flags.Has(4) && p_from->m_from) {
            CDaviGameObjectWaypoint* before = p_from->m_from;
            CDaviGameObjectWaypoint* end = p_from->Next(p_flags);
            if (end) {
                end = end->Next(p_flags);
            }
            if (end) {
                // The middle goes on once for every two that the end does.
                CDaviGameObjectWaypoint* middle = p_from;
                bool step = false;
                used = 1;
                for (;;) {
                    used++;
                    if (step) {
                        middle = middle->m_first;
                    }
                    if (!end->m_flags.Has(4) || !end->m_first || !end->m_first->Fits(p_flags)) {
                        break;
                    }
                    end = end->m_first;
                    step = !step;
                }
                best = end;
                // The radius of a whole row is halved.
                radius = Unk0x004abbf0(reinterpret_cast<CUnkOffsetPoint*>(before),
                             reinterpret_cast<CUnkOffsetPoint*>(middle), reinterpret_cast<CUnkOffsetPoint*>(end))
                    * 0.5f;
                kind = 4;
            }
        }
        if (!best) {
            break;
        }
        p_steps->Add(CUnkRoadStep(kind, best, radius));
        p_count -= used;
        p_from = best;
    }
}
