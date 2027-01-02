// Putting a vehicle of the cheap traffic on the road. CAICheapTrafficGenerator and CAICheapTrafficVehicle are the game's
// names (from its RTTI), the others are ours.

#pragma inline_depth(3)
#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "cheap_traffic_rows.h"
#include "cheap_traffic_waypoint.h"

struct CUnkGridOwner;
struct CUnkSpawnRequest;

int Unk0x004de960(int p_from, int p_to); // menu_pages_and_goal_steps.cpp: a number by chance

class CUnkPicker {
public:
    void Unk0x00520b10(); // menu_pages_and_goal_steps.cpp
};

class CUnk0x00520610 {
public:
    float Unk0x00520610(); // trivial_methods.cpp: the speed limit
};

class CUnk0x00520620 {
public:
    void Unk0x00520620(int p_unk); // trivial_methods.cpp
};

class CUnkRoadChooser {
public:
    int Unk0x00526e10(float p_limit, const CUnkGridOwner* p_owner); // road_side_choice.cpp: ahead or behind
};

class CUnkPointPicker {
public:
    CDaviGameObjectWaypoint* Unk0x005270c0(int p_mode, CUnkSpawnRequest* p_request); // spawn_point_choice.cpp
};

// A waypoint, with its three ways on.
struct CUnkSpawnPoint {
    CUnkSpawnPoint* Next() const
    {
        if (m_first) {
            return m_first;
        }
        if (m_second) {
            return m_second;
        }
        if (m_third) {
            return m_third;
        }
        return 0;
    }

    char m_unk0x00[0x0c];
    CUnkSpawnPoint* m_first;  // 0x0c
    CUnkSpawnPoint* m_third;  // 0x10
    CUnkSpawnPoint* m_second; // 0x14
    char m_unk0x18[0x20 - 0x18];
    int m_id;            // 0x20
    CUnkTriple3 m_place; // 0x24
};

class CUnkEntry;

void Unk0x0052ee80(
    CDaviRCPtr<CUnkEntry>* p_first, CDaviRCPtr<CUnkEntry>* p_last, CDaviRCPtr<CUnkEntry>* p_out); // leaf_methods_nine.cpp

// An item of a row as row_growth_and_walks.cpp has it, for its destructor.
struct CUnkHolderCounted {
    int m_unk0x00;
    int m_refs; // 0x04
};

class CUnkHolder {
public:
    virtual void Unk0x00(int p_flags);

    CUnkHolderCounted* m_unk0x04; // 0x04
};

class CUnkAttached {
public:
    virtual ~CUnkAttached();

    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs;           // 0x04
    CUnkHolder* m_holder; // 0x08
};

struct CUnkAttachedPtr {
    ~CUnkAttachedPtr()
    {
        if (m_object) {
            CUnkHolder* holder = m_object->m_holder;
            if (holder) {
                if (holder->m_unk0x04) {
                    if (holder->m_unk0x04->m_refs - 1 == 1) {
                        holder->Unk0x00(holder->m_unk0x04->m_refs - 1);
                    }
                }
            }
        }
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkAttached* m_object; // 0x00
};

// As in davi_array.h: that each step is a function of its own serves the match, with the limit for 0x0051f3f0 below.
static inline void Destroy(CUnkAttachedPtr* p_item)
{
    p_item->~CUnkAttachedPtr();
}

static inline void DestroyItems(CUnkAttachedPtr* p_first, CUnkAttachedPtr* p_end)
{
    for (; p_first != p_end; p_first++) {
        Destroy(p_first);
    }
}

static inline void TakeOut(CUnkHolderRow& p_row, int p_index)
{
    CDaviRCPtr<CUnkEntry>* to = reinterpret_cast<CDaviRCPtr<CUnkEntry>*>(p_row.m_items + p_index);
    CDaviRCPtr<CUnkEntry>* end = reinterpret_cast<CDaviRCPtr<CUnkEntry>*>(p_row.m_items + p_row.m_count);
    Unk0x0052ee80(reinterpret_cast<CDaviRCPtr<CUnkEntry>*>(p_row.m_items + p_index + 1), end, to);
    CUnkAttachedPtr* last = reinterpret_cast<CUnkAttachedPtr*>(p_row.m_items + p_row.m_count);
    DestroyItems(last - 1, last);
    p_row.m_count--;
}

// Takes one of the waiting vehicles by chance and puts it at the waypoint, facing the next one. Without a waypoint it
// looks for one itself. Gives the vehicle, or 0 when there are enough on the road, when none waits, when the waypoint is
// taken, or when there is none.
// FUNCTION: KNIGHTRIDER 0x0051f3f0
int CAICheapTrafficGenerator::Unk0x0051f3f0(int p_world, int p_most, int p_point)
{
    if (m_driving.m_count >= p_most) {
        return 0;
    }
    if (m_waiting.m_count <= 0) {
        return 0;
    }
    CUnkSpawnPoint* point = reinterpret_cast<CUnkSpawnPoint*>(p_point);
    if (point && !reinterpret_cast<CDaviGameObjectWaypoint*>(point)->Unk0x004ab890(0)) {
        return 0;
    }
    int count = m_waiting.m_count;
    int index = Unk0x004de960(0, count - 1);
    CUnkHolderUsed* vehicle = m_waiting[index].Get();
    reinterpret_cast<CUnkPicker*>(vehicle)->Unk0x00520b10();
    if (!point) {
        point = reinterpret_cast<CUnkSpawnPoint*>(reinterpret_cast<CUnkPointPicker*>(this)->Unk0x005270c0(
            reinterpret_cast<CUnkRoadChooser*>(this)->Unk0x00526e10(
                reinterpret_cast<CUnk0x00520610*>(vehicle)->Unk0x00520610(),
                reinterpret_cast<const CUnkGridOwner*>(p_world)),
            reinterpret_cast<CUnkSpawnRequest*>(p_world)));
        if (!point) {
            return 0;
        }
    }
    CUnkSpawnPoint* next = point->Next();
    if (!next) {
        return 0;
    }
    CUnkTriple3 place = point->m_place;
    place.m_z += m_height;
    reinterpret_cast<CUnk0x00520620*>(vehicle)->Unk0x00520620(point->m_id);
    reinterpret_cast<CAICheapTrafficVehicle*>(vehicle)->Unk0x005203c0(&place, &next->m_place);
    reinterpret_cast<CAICheapTrafficVehicle*>(vehicle)->m_last.Unk0x00516870(point);
    m_driving.Add(CUnkHolderRef(PropertyOf(reinterpret_cast<CDaviObjectWithRefProp*>(vehicle))).m_user);
    TakeOut(m_waiting, index);
    return reinterpret_cast<int>(vehicle);
}
