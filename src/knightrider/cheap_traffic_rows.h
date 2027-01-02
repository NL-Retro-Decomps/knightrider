#ifndef CHEAP_TRAFFIC_ROWS_H
#define CHEAP_TRAFFIC_ROWS_H

// The rows of vehicles that the generator of the cheap traffic keeps. CAICheapTrafficGenerator, CDaviGameObject and
// CDaviObjectWithRefProp are the game's names (from its RTTI), the others are ours. movie_camera_trigger_type.cpp has the
// same kind of row, in one file only.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkHolderCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkHolderUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkHolderCount* m_uses; // 0x04
};

// The link that all weak references to one object share.
class CUnkHolderUser : public CDaviRC {
public:
    CUnkHolderUsed* m_used; // 0x08
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp: makes m_property

    int m_unk0x00;
    CUnkHolderUser* m_property; // 0x04
};

inline CUnkHolderUser* PropertyOf(CDaviObjectWithRefProp* p_object)
{
    if (!p_object) {
        return 0;
    }
    p_object->Unk0x004da6b0();
    return p_object->m_property;
}

struct CUnkHolderRef {
    CUnkHolderRef(CUnkHolderUser* p_user) : m_user(p_user) {}
    ~CUnkHolderRef()
    {
        CUnkHolderUser* user = m_user.Get();
        if (user && user->m_used && user->m_used->m_uses && user->m_used->m_uses->m_count - 1 == 1) {
            user->m_used->Unk0x00(user->m_used->m_uses->m_count - 1);
        }
    }

    CDaviRCPtr<CUnkHolderUser> m_user;
};

class CDaviGameState;

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp. The class is written out so that
// the copy is a call.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object; // 0x00
};

CDaviRCPtr<CDaviRC>* Unk0x0043c720(
    CDaviRCPtr<CDaviRC>* p_from, CDaviRCPtr<CDaviRC>* p_end, CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_three.cpp

class CDaviGameObject;

template <class T>
class CDaviObjectPtr;

template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr();

    void* m_proxy;
};

class CUnkEntryRef {
public:
    CUnkEntryRef& operator=(const CUnkEntryRef& p_other); // leaf_methods_thirteen.cpp
};

// One place in a row. That it is a class of its own, and the order of the test in Get(), follow from the code (0x0051f6c6).
struct CUnkHolderSlot {
    CUnkHolderUsed* Object() const { return m_user.Get()->m_used; }
    CUnkHolderUsed* Get() const { return !m_user.Get() ? 0 : Object(); }

    CDaviRCPtr<CUnkHolderUser> m_user;
};

// As DaviArray, with everything put in place.
struct CUnkHolderRow {
    CUnkHolderSlot& operator[](int p_index) { return m_items[p_index]; }

    void Add(const CDaviRCPtr<CUnkHolderUser>& p_user)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items = (CDaviRCPtr<CDaviRC>*) operator new(capacity * 4);
            Unk0x0043c720(reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items),
                reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items + m_count), items);
            operator delete(m_items);
            m_items = reinterpret_cast<CUnkHolderSlot*>(items);
            m_capacity = capacity;
        }
        new (m_items + m_count)
            CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_user));
        m_count++;
    }

    void Remove(int p_index)
    {
        CUnkEntryRef* items = reinterpret_cast<CUnkEntryRef*>(m_items);
        CUnkEntryRef* to = reinterpret_cast<CUnkEntryRef*>(m_items + p_index);
        CUnkEntryRef* end = reinterpret_cast<CUnkEntryRef*>(m_items + m_count);
        CUnkEntryRef* from = reinterpret_cast<CUnkEntryRef*>(m_items + p_index + 1);
        for (; from != end; from = reinterpret_cast<CUnkEntryRef*>(reinterpret_cast<void**>(from) + 1)) {
            *to = *from;
            to = reinterpret_cast<CUnkEntryRef*>(reinterpret_cast<void**>(to) + 1);
        }
        CDaviObjectPtr<CDaviGameObject>* last = reinterpret_cast<CDaviObjectPtr<CDaviGameObject>*>(m_items + m_count);
        for (CDaviObjectPtr<CDaviGameObject>* item = last - 1; item != last; item++) {
            item->~CDaviObjectPtr();
        }
        m_count--;
    }

    CUnkHolderSlot* m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
};

struct CUnkTrafficNames {
    DaviString m_name;  // 0x00
    DaviString m_model; // 0x04
};

// How many vehicles of a kind there are, and the limits between which the speed limit of each of them is chosen. That it
// is a speed limit is STRONGLY SUPPORTED: see 0x0051f1d0.
struct CUnkTrafficKind {
    float Span() const { return m_max - m_min; }

    CUnkTrafficNames m_names; // 0x00
    int m_count;              // 0x08
    float m_min;              // 0x0c: the lowest speed limit
    float m_max;              // 0x10: the highest speed limit
};

struct CUnkTrafficKinds {
    CUnkTrafficKind& operator[](int p_index) { return m_items[p_index]; }

    CUnkTrafficKind* m_items; // 0x00
    int m_count;              // 0x04
};

struct CUnkMakingWorld;
struct CUnkTrafficTick;

class CAICheapTrafficGenerator {
public:
    void* Unk0x0051f050(const CUnkTrafficNames* p_names, CUnkMakingWorld* p_world); // cheap_traffic_description.cpp
    void Unk0x0051f1d0(CUnkMakingWorld* p_world);                                   // vtable+0x0c
    int Unk0x0051f3f0(int p_world, int p_most, int p_point);                        // cheap_traffic_starting.cpp
    void Unk0x0051f660(CUnkTrafficTick* p_tick);                                    // vtable+0x14

    char m_unk0x00[0x0c];
    // 0x0c: how many waypoints away a vehicle is taken off the road (0x0051f660), and the far limit for putting one on it
    // (m_to in spawn_point_choice.cpp). Not the m_to of this class in sibling_shapes.cpp, which is at 0x18.
    int m_farthest;
    float m_height; // 0x10: how far above its waypoint a vehicle is put on the road (0x0051f3f0)
    char m_unk0x14[0x20 - 0x14];
    CUnkTrafficKinds m_kinds; // 0x20
    char m_unk0x28[0x34 - 0x28];
    // The vehicles on the road and those that are not: 0x0051f3f0 puts one of m_waiting on the road (0x005203c0) and moves
    // it to m_driving, and 0x0051f660 brings it back.
    CUnkHolderRow m_driving; // 0x34
    CUnkHolderRow m_waiting; // 0x40
    CDaviRCPtr<CDaviRC> m_unk0x4c;
};

#endif
