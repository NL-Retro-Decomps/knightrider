// Preparing the waypoints of a level: taking them from the scene, reading their settings and telling each of them about
// the level. CDaviWaypointSystem is the game's name (from its RTTI), the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviIniFile : public CDaviRC {};

// The engine counts the references of its objects itself.
class CUnkSystemNode {
public:
    virtual ~CUnkSystemNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkWaypoint {
public:
    virtual ~CUnkWaypoint();
    virtual void Prepare(void* p_level); // vtable+0x04

    int m_id;                 // 0x04
    int m_chunk;              // 0x08
    CUnkWaypoint* m_links[4]; // 0x0c: as in waypoints_stream_saving.cpp
    int m_unk0x1c;            // 0x1c
    int m_side;               // 0x20: a side of the road, as "FlipRoadSide" in the file changes it; -1 for none
};

class CUnkWaypointNode;

class CUnk0x004b12a0 {
public:
    void Unk0x004b12a0(CDaviRCPtr<CDaviIniFile> p_file); // settings_loaders.cpp
};

class CUnkNodeRow {
public:
    void Unk0x004b1480(); // node_relink.cpp: turns the links around
};

class CUnk0x004bb1e0 {
public:
    void Unk0x004bb1e0(int p_unk0, int p_unk1); // trivial_methods.cpp: empty
};

class CDaviWaypointSystem {
public:
    void Unk0x004b1320(CUnkWaypointNode* p_scene, bool p_detach); // waypoint_taking.cpp
    void Unk0x004b1590(
        void* p_level, CDaviRCPtr<CDaviIniFile> p_file, CDaviRCPtr<CUnkSystemNode> p_track, bool p_detach
    );

    int m_unk0x00;
    int m_unk0x04;
    CUnkWaypoint** m_items; // 0x08
    int m_count;            // 0x0c
    int m_capacity;         // 0x10
    bool m_british;         // 0x14: "BritishMode" in the file
    bool m_otherSide;       // 0x15: "FlipRoadSide" in the file
};

// The other one of two sides.
static inline int OtherSide(int p_side)
{
    if (p_side == -1) {
        return -1;
    }
    if (p_side == 0) {
        return 1;
    }
    return p_side == 1 ? 0 : -1;
}

// FUNCTION: KNIGHTRIDER 0x004b1590
void CDaviWaypointSystem::Unk0x004b1590(
    void* p_level, CDaviRCPtr<CDaviIniFile> p_file, CDaviRCPtr<CUnkSystemNode> p_track, bool p_detach
)
{
    Unk0x004b1320(reinterpret_cast<CUnkWaypointNode*>(p_track.Get()), p_detach);
    reinterpret_cast<CUnk0x004b12a0*>(this)->Unk0x004b12a0(p_file);
    int last = -1;
    for (int i = 0; i < m_count; i++) {
        if (last < m_items[i]->m_chunk) {
            last = m_items[i]->m_chunk;
        }
    }
    for (int j = 0; j < m_count; j++) {
        if (m_items[j]->m_id != -1) {
            m_items[j]->Prepare(p_level);
            reinterpret_cast<CUnk0x004bb1e0*>(this)->Unk0x004bb1e0(reinterpret_cast<int>(m_items[j]), last);
            if (m_otherSide) {
                m_items[j]->m_side = OtherSide(m_items[j]->m_side);
            }
        }
    }
    if (m_british) {
        reinterpret_cast<CUnkNodeRow*>(this)->Unk0x004b1480();
    }
}
