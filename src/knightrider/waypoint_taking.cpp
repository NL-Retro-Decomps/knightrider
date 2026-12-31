// Takes the waypoints that were read with a scene. CDaviWaypointSystem and CDaviMenuAnimationRef are the game's names
// (from its RTTI), the others are ours.

#include "davi_array.h"

class CDaviMenuAnimationRef;
CDaviMenuAnimationRef** CopyPointers(
    CDaviMenuAnimationRef** p_from, CDaviMenuAnimationRef** p_end, CDaviMenuAnimationRef** p_to); // davi_menu_animation.cpp

struct CUnkWaypointEntry;

class CUnkWaypointRow {
public:
    ~CUnkWaypointRow()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    __forceinline int NextCapacity() const
    {
        int extra = m_count > 1 ? m_count : 1;
        int capacity = m_count + extra;
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }

    __forceinline void Reserve(int p_capacity)
    {
        CUnkWaypointEntry** items = (CUnkWaypointEntry**) operator new(p_capacity * sizeof(CUnkWaypointEntry*));
        CopyPointers(reinterpret_cast<CDaviMenuAnimationRef**>(m_items),
                     reinterpret_cast<CDaviMenuAnimationRef**>(m_items + m_count),
                     reinterpret_cast<CDaviMenuAnimationRef**>(items));
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }

    __forceinline void Add(CUnkWaypointEntry* const& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity());
        }
        new (m_items + m_count) CUnkWaypointEntry*(p_item);
        m_count++;
    }

    CUnkWaypointEntry** m_items; // 0x00
    int m_count;                 // 0x04
    int m_capacity;              // 0x08
};

class CUnkWaypointNode;

class CUnkWaypointPointer {
public:
    ~CUnkWaypointPointer();

    CUnkWaypointNode* m_object;
};

class CUnkWaypointNode {
public:
    virtual ~CUnkWaypointNode();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual CUnkWaypointNode* Find(const char* p_name); // 0x50
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8c();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9c();
    virtual CUnkWaypointPointer Detach(CUnkWaypointNode* p_child); // 0xa0

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    CUnkWaypointNode* m_parent; // 0x18
    char m_unk0x1c[0xe0 - 0x1c];
    CUnkWaypointRow* m_waypoints; // 0xe0
};

inline CUnkWaypointPointer::~CUnkWaypointPointer()
{
    if (m_object) {
        m_object->Release();
    }
}

class CDaviWaypointSystem {
public:
    void Unk0x004b1320(CUnkWaypointNode* p_scene, bool p_detach);

    int m_unk0x00;
    int m_unk0x04;
    CUnkWaypointRow m_entries; // 0x08
};

// The name of the node that has the waypoints.
// GLOBAL: KNIGHTRIDER 0x0063a7d4
const char* g_unk0x0063a7d4 = "WaypointCollection";

// FUNCTION: KNIGHTRIDER 0x004b1320
void CDaviWaypointSystem::Unk0x004b1320(CUnkWaypointNode* p_scene, bool p_detach)
{
    CUnkWaypointNode* node = p_scene->Find(g_unk0x0063a7d4);
    CUnkWaypointRow* waypoints = node->m_waypoints;
    node->m_waypoints = 0;
    if (waypoints) {
        for (int i = 0; i < waypoints->m_count; i++) {
            m_entries.Add(waypoints->m_items[i]);
        }
        delete waypoints;
    }
    if (p_detach) {
        CUnkWaypointNode* parent = node->m_parent;
        if (parent) {
            parent->Detach(node);
        }
    }
}
