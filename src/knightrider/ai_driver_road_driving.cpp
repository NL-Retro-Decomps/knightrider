// How a computer driver drives on along the road. CDaviGameObjectWaypoint is the game's name (from its RTTI), the
// others are ours.

#include "davi_array.h"

#include "ai_goal_driver.h"

struct CUnkWaypointFlags {
    bool Has(int p_bit) const { return (m_bits >> p_bit) & 1; }

    unsigned int m_bits;
};

// As the other files describe it, only with what is needed here.
class CDaviGameObjectWaypoint {
public:
    const CUnkVector& Place() const { return m_place; }

    char m_unk0x00[0x1c];
    CUnkWaypointFlags m_flags; // 0x1c
    int m_kind;                // 0x20
    CUnkVector m_place;        // 0x24
};

// One step along the road, see ai_driver_road_steps.cpp.
struct CUnkRoadStep {
    int m_kind;                          // 0x00
    CDaviGameObjectWaypoint* m_waypoint; // 0x04
    float m_radius;                      // 0x08
};

// ai_driver_road_steps.cpp: the next steps along the road
void Unk0x0051b5e0(CDaviGameObjectWaypoint* p_from, DaviArray<CUnkRoadStep>* p_steps, int p_count,
    CUnkWaypointFlags p_flags, bool p_check, int p_id);

int Unk0x0051ac70(float p_value, int p_count); // timed_places.cpp: how many steps to look ahead at this speed

struct CUnkPlace;
struct CUnkTrackPlace;

// The waypoints of a level.
class CUnkPlaces {
public:
    CUnkPlace* Unk0x004b1690(const float* p_at, int p_kind) const; // leaf_methods_twelve.cpp: the nearest one
    // near_track_point.cpp: the same, near the last one
    CUnkPlace* Unk0x004b1710(const float* p_at, const CUnkTrackPlace* p_last, int p_kind);

    CDaviGameObjectWaypoint* Nearest(const CUnkVector& p_at, int p_kind) const
    {
        return reinterpret_cast<CDaviGameObjectWaypoint*>(Unk0x004b1690(&p_at.m_x, p_kind));
    }
    CDaviGameObjectWaypoint* NearestFrom(const CUnkVector& p_at, const CDaviGameObjectWaypoint* p_last, int p_kind)
    {
        return reinterpret_cast<CDaviGameObjectWaypoint*>(
            Unk0x004b1710(&p_at.m_x, reinterpret_cast<const CUnkTrackPlace*>(p_last), p_kind));
    }
};

struct CUnkRoadLevel {
    char m_unk0x00[0x58];
    CUnkPlaces* m_places; // 0x58
};

class CUnkControls {
public:
    void Unk0x0050b850(); // leaf_methods_seven.cpp: puts every control back
};

class CUnk0x0050b8d0 {
public:
    void Unk0x0050b8d0(bool p_unk); // small_methods2.cpp
};

class CUnkCornerSpeeds {
public:
    float Unk0x0051acd0(float p_distance, int* p_index); // physics_and_race_steps.cpp: the speed for a corner
};

class CLeaf0x005216d0 {
public:
    // leaf_getters_50e.cpp: the speed now from which one can slow down to the first one within a distance
    float Unk0x005216d0(float p_unk1, float p_unk2, float p_unk3);
};

int CompareFloat(float p_a, const float& p_b); // compare_float.cpp

class CUnkNamedItem;
class DaviString;

template <class T, class K>
class DaviSortedArray {
public:
    int Search(const K& p_key, bool& p_found) const; // node_type_finding.cpp
};

// The bodies of index_load.cpp and ini_file.cpp, which the linker kept for all rows of this size.
template <>
class DaviArray<int> {
public:
    void Insert(int* p_where, int p_count, const int& p_item);
};

class IniEntry;
template <>
class DaviArray<IniEntry*> {
public:
    void Clear(bool p_free);
};

// A sorted row of speeds, as davi_sorted_array.h has it.
class CUnkSpeedRow {
public:
    typedef int (*Compare)(float p_item, const float& p_key);

    CUnkSpeedRow(Compare p_compare, bool p_unique)
        : m_items(0), m_count(0), m_capacity(0), m_descending(0), m_compare(p_compare), m_unique(p_unique)
    {
    }
    ~CUnkSpeedRow()
    {
        ::operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    int Count() const { return m_count; }
    float& operator[](int p_index) { return m_items[p_index]; }
    void Clear(bool p_free) { reinterpret_cast<DaviArray<IniEntry*>*>(this)->Clear(p_free); }
    int Search(const float& p_key, bool& p_found) const
    {
        return reinterpret_cast<const DaviSortedArray<CUnkNamedItem*, DaviString>*>(this)->Search(
            reinterpret_cast<const DaviString&>(p_key), p_found);
    }
    int Add(const float& p_item, const float& p_key)
    {
        bool found;
        int index = Search(p_key, found);
        if (m_unique && found) {
            return -1;
        }
        reinterpret_cast<DaviArray<int>*>(this)->Insert(
            reinterpret_cast<int*>(m_items + index), 1, reinterpret_cast<const int&>(p_item));
        return index;
    }

private:
    float* m_items;    // 0x00
    int m_count;       // 0x04
    int m_capacity;    // 0x08
    int m_descending;  // 0x0c
    Compare m_compare; // 0x10
    bool m_unique;     // 0x14
};

inline CUnkVector operator*(const CUnkVector& p_a, float p_scale)
{
    return CUnkVector(p_a.m_x * p_scale, p_a.m_y * p_scale, p_a.m_z * p_scale);
}

extern const float g_unk0x00613b5c; // -1.0

inline float Distance(const CUnkVector& p_to, const CUnkVector& p_from)
{
    double x = p_to.m_x - p_from.m_x;
    double y = p_to.m_y - p_from.m_y;
    double z = p_to.m_z - p_from.m_z;
    return static_cast<float>(sqrt((z * z + y * y) + x * x));
}

// Something that lasts a while, see ai_braking_timer.cpp for one like it.
struct CUnkRoadTimer {
    void Start()
    {
        SetLeft(m_length);
        m_end = g_unk0x00613b5c;
        m_scale = 1.0f;
        m_running = true;
    }
    void SetLeft(float p_left) { m_left = p_left; }
    bool Running() const { return m_running; }

    float m_length; // 0x00
    float m_speed;  // 0x04: only above this speed
    float m_left;   // 0x08
    float m_end;    // 0x0c
    float m_scale;  // 0x10
    bool m_running; // 0x14
};

struct CUnkDriverOptions {
    char m_unk0x00[0x20];
    bool m_unk0x20;
};

struct CUnkDriverOwner {
    char m_unk0x00[0xac];
    CUnkDriverOptions* m_options; // 0xac
};

// The driver. This name and those of the types of the parameters are wrong: they stay because the symbol has to be the
// same as in the files that call it, see ai_goal_breaking_free.cpp.
class CUnkEngineUser {
public:
    void Unk0x0051adf0(void* p_tick, void* p_kind, int p_flags, bool p_a, float p_corner, float p_speed, float p_limit,
        int p_check);

    CUnkBody* Body() const { return m_holder->m_body; }

    char m_unk0x00[0x34];
    CUnkDriverOwner* m_owner; // 0x34
    char m_unk0x38[0xdc - 0x38];
    CUnkBodyHolder* m_holder; // 0xdc
    char m_unk0xe0[0x128 - 0xe0];
    float m_braking; // 0x128
    char m_unk0x12c[0x138 - 0x12c];
    int m_stepsAhead; // 0x138
    char m_unk0x13c[0x148 - 0x13c];
    bool m_unk0x148;
    CUnkRoadTimer m_timer; // 0x14c
};

// Drives on along the road. p_kind is the kind of waypoint (any kind when there is none of this one), p_flags what the
// driver asks of a waypoint, p_corner tells how fast it takes the corners (0.5 to 2, where higher is faster), p_speed is
// a factor for the speed (0 to 2) and p_limit the highest speed.
// It looks some steps ahead, more when it drives faster, and works out for each corner how fast it may go now to be slow
// enough there. Of these speeds it takes the lowest, or the mean of the lowest few when p_corner is higher.
// Does not match yet: where the distance is worked out, the original loads the arguments of the next call later. The two
// rows (0x0065bd08 and 0x0065bd20) and the functions that free them (0x0051b560 and 0x0051b540) are in twin_copies.cpp,
// because reccmp does not pair them with a static in a function like this one.
// FUNCTION: KNIGHTRIDER 0x0051adf0
void CUnkEngineUser::Unk0x0051adf0(void* p_tick, void* p_kind, int p_flags, bool p_a, float p_corner, float p_speed,
    float p_limit, int p_check)
{
    p_corner = Unk0x004cbad0(p_corner, 0.5f, 2.0f);
    p_speed = Unk0x004cbad0(p_speed, 0.0f, 2.0f);
    if (!m_holder) {
        return;
    }
    CUnkBody* body = m_holder->m_body;
    reinterpret_cast<CUnkControls*>(m_holder)->Unk0x0050b850();
    reinterpret_cast<CUnk0x0050b8d0*>(m_holder)->Unk0x0050b8d0(m_owner->m_options->m_unk0x20);

    CUnkPlaces* places = reinterpret_cast<CUnkRoadLevel*>(static_cast<CUnkGoalTick*>(p_tick)->m_level)->m_places;
    int kind = reinterpret_cast<int>(p_kind);
    CDaviGameObjectWaypoint* from = reinterpret_cast<CDaviGameObjectWaypoint*>(body->m_waypoint);
    if (!from) {
        from = places->Nearest(Body()->m_place, kind);
        if (!from && kind != -1) {
            from = places->Nearest(Body()->m_place, -1);
        }
    }
    else if (from->m_kind != kind) {
        from = places->NearestFrom(Body()->m_place, from, kind);
        if (!from) {
            from = places->Nearest(Body()->m_place, kind);
            if (!from && kind != -1) {
                from = places->Nearest(Body()->m_place, -1);
            }
        }
    }
    if (!from) {
        return;
    }

    int count = Unk0x0051ac70(Body()->m_unk0x238, m_stepsAhead);
    static DaviArray<CUnkRoadStep> steps;
    steps.Clear(false);
    CUnkWaypointFlags flags;
    flags.m_bits = p_flags;
    Unk0x0051b5e0(from, &steps, count, flags, reinterpret_cast<bool&>(p_check), reinterpret_cast<int>(Body()));
    if (steps.Count() <= 0) {
        return;
    }

    CUnkVector place = steps[0].m_waypoint->m_place;
    CUnkVector ahead;
    CUnkVector first = steps[0].m_waypoint->m_place - Body()->m_place;
    if (steps.Count() > 1) {
        CUnkVector second = steps[1].m_waypoint->m_place - steps[0].m_waypoint->m_place;
        if (steps.Count() > 2) {
            CUnkVector third = steps[2].m_waypoint->m_place - steps[1].m_waypoint->m_place;
            ahead = first * 0.5f + second * 0.35f + third * 0.15f;
        }
        else {
            ahead = first * 0.6f + second * 0.4f;
        }
    }
    else {
        ahead = first;
    }

    if (flags.Has(6) && m_unk0x148 && from->m_flags.Has(6) && !m_timer.Running()
        && Body()->m_unk0x238 > m_timer.m_speed) {
        m_timer.Start();
    }

    float slowest = 80.0f;
    static CUnkSpeedRow speeds(CompareFloat, false);
    speeds.Clear(false);
    float distance = 0.0f;
    for (int i = 0; i < steps.Count(); i++) {
        int index = -1;
        float corner = reinterpret_cast<CUnkCornerSpeeds*>(this)->Unk0x0051acd0(steps[i].m_radius, &index);
        if (i == 0) {
            distance = Distance(steps[0].m_waypoint->m_place, Body()->m_place);
            float speed = reinterpret_cast<CLeaf0x005216d0*>(this)->Unk0x005216d0(corner, m_braking, distance);
            slowest = speed;
            speeds.Add(speed, speed);
        }
        else {
            distance += Distance(steps[i].m_waypoint->m_place, steps[i - 1].m_waypoint->m_place);
            float speed = reinterpret_cast<CLeaf0x005216d0*>(this)->Unk0x005216d0(corner, m_braking, distance);
            if (speed < slowest) {
                slowest = speed;
            }
            speeds.Add(speed, speed);
        }
    }

    float sum = 0.0f;
    float mean = slowest;
    int used = 0;
    int wanted = static_cast<int>((p_corner - 0.5f) * 2.0f + 1.01f);
    for (int j = 0; j < wanted && j < speeds.Count() / 2; j++) {
        sum += speeds[j];
        used++;
    }
    if (used > 0) {
        mean = sum / used;
    }
    reinterpret_cast<CUnkAIDriver*>(this)->V64(
        static_cast<CUnkGoalTick*>(p_tick), place, ahead, 0.0f, (mean < p_limit ? mean : p_limit) * p_speed, p_a, false);
}

// The guard byte of the two rows. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x0065bd38
// ?$S1@?BI@??Unk0x0051adf0@CUnkEngineUser@@QAEXPAX0H_NMMMH@Z@4EA
