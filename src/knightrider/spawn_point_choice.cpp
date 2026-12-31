// Choosing a free point of the road, ahead of the player or behind, to put traffic on. The names are ours.

struct CUnkGridOwner;
struct CUnkRingOwner;
class CUnkWaypointList;
class CDaviGameObjectWaypoint;

CDaviGameObjectWaypoint* Unk0x00526590(CUnkWaypointList* p_list, int p_id); // scene_object_casts.cpp
int Unk0x004de960(int p_from, int p_to);                                    // menu_pages_and_goal_steps.cpp

class CUnkRoadChooser {
public:
    void* Unk0x00526f00(const CUnkGridOwner* p_owner, int p_index); // tiny_methods3.cpp
    bool Unk0x00527260(const CUnkRingOwner* p_owner, int p_index);  // tiny_methods3.cpp
};

class CUnkAimer {
public:
    int Unk0x0050e020() const; // tiny_methods3.cpp
};

struct CUnkRoadRing {
    char m_unk0x00[0x08];
    CUnkWaypointList** m_points; // 0x08
    int m_count;                 // 0x0c
};

struct CUnkRoad {
    char m_unk0x00[0x14];
    CUnkRoadRing* m_ring; // 0x14
};

struct CUnkRaceRules {
    char m_unk0x00[0x15];
    bool m_reversed; // 0x15
};

struct CUnkRoadWorld {
    char m_unk0x00[0x58];
    CUnkRaceRules* m_rules; // 0x58
    char m_unk0x5c[0x64 - 0x5c];
    CUnkRoad* m_road; // 0x64
};

struct CUnkSpawnRequest {
    char m_unk0x00[0x0c];
    CUnkRoadWorld* m_world; // 0x0c
};

class CUnkPointPicker {
public:
    CDaviGameObjectWaypoint* Unk0x005270c0(int p_mode, CUnkSpawnRequest* p_request);

    char m_unk0x00[0x08];
    int m_from; // 0x08
    int m_to;   // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x005270c0
CDaviGameObjectWaypoint* CUnkPointPicker::Unk0x005270c0(int p_mode, CUnkSpawnRequest* p_request)
{
    CUnkRoadWorld* world = p_request->m_world;
    int count = world->m_road->m_ring->m_count;
    int start = static_cast<CUnkAimer*>(reinterpret_cast<CUnkRoadChooser*>(this)->Unk0x00526f00(
                                            reinterpret_cast<const CUnkGridOwner*>(p_request), 0))
                    ->Unk0x0050e020();
    int index = 0;
    bool forward = p_mode == 2 || p_mode == 0;
    bool both = p_mode == 2 || p_mode == 3;
    int step = both ? 1 : 0;
    bool ahead = p_request->m_world->m_rules->m_reversed == false ? forward : !forward;
    for (int i = m_from; i < m_to; i++) {
        if (ahead) {
            index = start + Unk0x004de960(m_from, m_to);
            if (index >= count) {
                index -= count;
            }
        }
        else {
            index = start - Unk0x004de960(m_from, m_to);
            if (index < 0) {
                index += count;
            }
        }
        if (reinterpret_cast<CUnkRoadChooser*>(this)->Unk0x00527260(
                reinterpret_cast<const CUnkRingOwner*>(world), index)) {
            break;
        }
    }
    if (!reinterpret_cast<CUnkRoadChooser*>(this)->Unk0x00527260(
                reinterpret_cast<const CUnkRingOwner*>(world), index)) {
        return 0;
    }
    CUnkWaypointList* list = world->m_road->m_ring->m_points[index];
    return Unk0x00526590(list, step);
}
