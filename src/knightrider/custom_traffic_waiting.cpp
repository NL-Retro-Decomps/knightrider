// How a controller of traffic holds a car back and lets it go. CGOCustomTrafficController, CDaviGameObject,
// CDaviGameObjectVizInfo and CDaviRaceGameObjectVizInfo are the game's names (from its RTTI), the others are ours.

#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "read_value.h"

#include <stdlib.h>

class CDaviObjectRefProp;
class CDaviGameObject;
class CDaviGameState;
class CFixedProperty;
class CUnkMarked;

template <class T>
class CDaviObjectPtr;

// The release that the linker kept for all of these pointers (0x0043b940, ini_file_system.cpp).
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr(CFixedProperty* p_object) : m_object(p_object)
    {
        if (m_object) {
            reinterpret_cast<CDaviRC*>(m_object)->AddRef();
        }
    }
    ~CDaviRCPtr(); // 0x0043b940

    CFixedProperty* m_object; // 0x00
};

// What the look-up of the referred object gives.
template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr();

    CFixedProperty* m_object; // 0x00
};

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

// 0x004da710 is declared with another return type in object_ref_prop.cpp. Here the result is released by 0x0043b680,
// the destructor of a CDaviObjectPtr, so the call goes through a pointer to a member with that return type.
typedef CDaviObjectPtr<CDaviGameObject> (CDaviObjectWithRefProp::*CUnkGetRef)();

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

class CDaviGameObjectVizInfo {
public:
    virtual ~CDaviGameObjectVizInfo();
};

class CDaviRaceGameObjectVizInfo : public CDaviGameObjectVizInfo {
public:
    char m_unk0x04[0x08 - 0x04];
    int m_place; // 0x08: how far along the road (mine_states.cpp)
};

// A car, as far as the controller uses it.
struct CUnkTrafficCarState {
    char m_unk0x00[0x40];
    CDaviGameObjectVizInfo* m_info; // 0x40
    char m_unk0x44[0x270 - 0x44];
    int m_unk0x270; // 0x270: 0 as long as the controller holds the car, then 1
};

struct CUnkCarProxy {
    char m_unk0x00[0x08];
    CUnkTrafficCarState* m_car; // 0x08
};

// A weak pointer to a car: it holds what stands for the car.
struct CUnkCarHold {
    bool IsSet() const { return m_ref && m_ref->m_car; }
    CUnkTrafficCarState* operator->() const { return m_ref->m_car; }
    void Hold(CFixedProperty* p_value)
    {
        reinterpret_cast<CUnk0x004c5b50*>(this)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(p_value));
    }
    __forceinline void Set(CDaviObjectWithRefProp* p_car)
    {
        if (!p_car) {
            Hold(0);
        }
        else {
            CDaviRCPtr<CFixedProperty> found(
                (p_car->*reinterpret_cast<CUnkGetRef>(&CDaviObjectWithRefProp::Unk0x004da710))().m_object);
            Hold(found.m_object);
        }
    }
    __forceinline void Clear()
    {
        if (m_ref) {
            reinterpret_cast<CDaviRC*>(m_ref)->Release();
        }
        m_ref = 0;
    }

    CUnkCarProxy* m_ref; // 0x00
};

// The place on the road where the car is put.
struct CUnkPlace {
    char m_unk0x00[0x08];
    int m_index; // 0x08
};

class CAICheapTrafficGenerator {
public:
    int Unk0x0051f900(int p_unk0, int p_unk1); // small_passers.cpp: gives the car, or 0
};

struct CUnkTrafficLevel {
    char m_unk0x00[0xa4];
    CAICheapTrafficGenerator* m_maker; // 0xa4
};

struct CUnkTrafficContext {
    float m_time;  // 0x00
    float m_delta; // 0x04
    char m_unk0x08[0x0c - 0x08];
    CUnkTrafficLevel* m_level; // 0x0c

    // Only serves the match: through it the delta is loaded first, and then subtracted.
    float Delta() const { return m_delta; }
    CAICheapTrafficGenerator* Maker() const { return m_level->m_maker; }
};

struct CUnkCourse;

class CUnkCourseUser {
public:
    int Unk0x00422e30(int p_a, int p_b, CUnkCourse* p_course); // small_constructors.cpp: the shortest way
};

// camera_target_of_kitt.cpp has m_player as m_car, and m_waypoint as m_index: there, 0x00422e80 takes the car of the
// first driver of the level, LIKELY the player's. Here m_car is the one that the controller holds.
class CGOCustomTrafficController {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c(CUnkTrafficContext* p_context); // 0x00422e80, camera_target_of_kitt.cpp

    void Unk0x00422f50(CUnkTrafficContext* p_context); // vtable+0x04

    char m_unk0x04[0xc4 - 0x04];
    float m_delay;  // 0xc4: DriveDelay
    bool m_first;   // 0xc8
    bool m_waiting; // 0xc9
    char m_unk0xca[0xd8 - 0xca];
    float m_left;         // 0xd8: what is left of the delay
    int m_distance;       // 0xdc: TriggerDistance
    CUnkCarHold m_player; // 0xe0
    CUnkCarHold m_car;    // 0xe4
    int m_waypoint;       // 0xe8: Waypoint
    CUnkPlace* m_place;   // 0xec
};

// When the player is further from the place than m_distance, but less than 10 more, the controller gets a car: 0x0051f3f0
// takes one at random from those that are left, and puts it at the place. The member 0x270 of that car is 0 until the
// delay has passed, or until the player is no longer in those 10.
// The two ReadValue and the getter Maker were found by trying variants: they give the registers of the original.
// FUNCTION: KNIGHTRIDER 0x00422f50
void CGOCustomTrafficController::Unk0x00422f50(CUnkTrafficContext* p_context)
{
    if (m_first) {
        V3c(p_context);
        m_first = false;
    }
    if (m_player.IsSet() && m_place) {
        CDaviRaceGameObjectVizInfo* info = dynamic_cast<CDaviRaceGameObjectVizInfo*>(ReadValue(m_player->m_info));
        if (info) {
            int away = abs(reinterpret_cast<CUnkCourseUser*>(this)->Unk0x00422e30(
                ReadValue(m_place)->m_index, info->m_place, reinterpret_cast<CUnkCourse*>(p_context)));
            if (away > m_distance && away < m_distance + 10) {
                if (!m_waiting) {
                    m_car.Set(reinterpret_cast<CDaviObjectWithRefProp*>(p_context->Maker()->Unk0x0051f900(
                        reinterpret_cast<int>(p_context), reinterpret_cast<int>(m_place))));
                    if (m_car.IsSet()) {
                        m_car->m_unk0x270 = 0;
                        m_left = m_delay;
                        m_waiting = true;
                    }
                }
                else {
                    m_left -= p_context->Delta();
                    if (m_left <= 0.0f) {
                        m_left = 0.0f;
                        if (m_car.IsSet()) {
                            m_car->m_unk0x270 = 1;
                            m_car.Clear();
                        }
                    }
                }
            }
            else {
                m_waiting = false;
                if (m_car.IsSet()) {
                    m_car->m_unk0x270 = 1;
                    m_car.Clear();
                    m_left = 0.0f;
                }
            }
        }
    }
}
