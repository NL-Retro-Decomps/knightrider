#ifndef CHEAP_TRAFFIC_VEHICLE_H
#define CHEAP_TRAFFIC_VEHICLE_H

// A vehicle of the cheap traffic. CAICheapTrafficVehicle, CAICheapTrafficVehicleUpdateState, CVehicleBase and
// CCheapPhysicalVehicle are the game's names (from its RTTI); the other names are ours. A file that includes this has a
// CDaviRC first: cheap_traffic_vehicle_setup.cpp needs one of its own.

#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <math.h>

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float Length() const { return (float) sqrt(m_x * m_x + m_y * m_y + m_z * m_z); }
    void operator+=(const CUnkTriple3& p_other)
    {
        m_x += p_other.m_x;
        m_y += p_other.m_y;
        m_z += p_other.m_z;
    }
    void operator*=(float p_factor)
    {
        m_x *= p_factor;
        m_y *= p_factor;
        m_z *= p_factor;
    }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkLinkHandle;

// A link from a vehicle to something else.
class CUnkVehicleLink {
public:
    void Unk0x005167b0(CUnkLinkHandle p_value); // vehicle_link_destructor.cpp
    void Unk0x00516870(void* p_target);         // vehicle_link_destructor.cpp

    void* m_object; // 0x00
    void* m_target; // 0x04
};

struct CUnkPair8 {
    CUnkPair8(); // static_arrays.cpp

    int m_unk0x00;
    int m_unk0x04;
};

struct CUnkTrafficBody {
    char m_unk0x00[0x2c];
    bool m_moves; // 0x2c
};

class CCheapPhysicalVehicle {
public:
    CCheapPhysicalVehicle(); // deleting_destructors3.cpp
    virtual ~CCheapPhysicalVehicle();

    char m_unk0x04[0x14 - 0x04];
    CUnkTrafficBody* m_body; // 0x14
    char m_unk0x18[0x3c - 0x18];
};

// The order in which a vehicle tries the ways on from a waypoint.
struct CUnkOrder {
    CUnkOrder()
    {
        m_order[0] = 0;
        m_order[1] = 1;
        m_order[2] = 2;
    }

    int m_order[3];
};

class CUnkTrafficShape;
class CDaviGameState;

class CVehicleBase {
public:
    CVehicleBase(void* p_unk, void* p_type); // constructors_with_steps.cpp
    virtual ~CVehicleBase();

    char m_unk0x004[0x94 - 0x04];
    bool m_hasNode;         // 0x94
    CDaviGameState* m_node; // 0x98: not to be used without m_hasNode
    char m_unk0x09c[0xc4 - 0x9c];
    CCheapPhysicalVehicle* m_physics; // 0xc4
    char m_unk0x0c8[0xd0 - 0xc8];
    CUnkTrafficShape* m_shape; // 0xd0
    char m_unk0x0d4[0x1f8 - 0xd4];
    CUnkTriple3 m_place; // 0x1f8
    char m_unk0x204[0x228 - 0x204];
    CUnkTriple3 m_velocity; // 0x228
    char m_unk0x234[0x250 - 0x234];
    CUnkVehicleLink m_last; // 0x250: to the waypoint it is at
    char m_unk0x258[0x270 - 0x258];
};

// What a counting pointer of its own kind points to: it deletes itself where it is released.
struct CUnkDrivenObject {
    virtual ~CUnkDrivenObject();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// An index into the sounds, -1 for none. That it is a class of its own was found by searching.
struct CUnkSoundIndex {
    CUnkSoundIndex() : m_index(-1) {}

    int m_index;
};

struct CUnkTrafficDescription;
class CUnkVehicleSet;
struct CUnkTrafficTick;
struct CUnkPlace;
class CAICheapTrafficVehicleType;
class CAICheapTrafficVehicleUpdateState;

class CAICheapTrafficVehicle : public CVehicleBase {
public:
    CAICheapTrafficVehicle(void* p_unk, CAICheapTrafficVehicleType* p_type); // vehicle_of_cheap_traffic.cpp
    virtual ~CAICheapTrafficVehicle();                                       // vehicle_destructors.cpp

    void Unk0x00520910(const CUnkTrafficDescription* p_description, CUnkVehicleSet* p_set);
    void Unk0x00520b40(CUnkTrafficTick* p_tick);
    void Unk0x00520cf0(CUnkTrafficTick* p_tick);
    float Unk0x005216f0(const CUnkPlace* p_from, int p_count, CUnkTriple3* p_middle);

    int m_unk0x270;
    int m_unk0x274;
    CUnkTriple3 m_unk0x278;
    float m_unk0x284;
    CUnkPair8 m_next;  // 0x288: a CUnkVehicleLink to the waypoint after it
    CUnkOrder m_order; // 0x290
    CDaviRCPtr<CUnkDrivenObject> m_unk0x29c;
    bool m_unk0x2a0;
    CUnkSoundIndex m_sound; // 0x2a4: "SoundName" in the settings (0x0051fb80)
    CUnkSoundIndex m_horn;  // 0x2a8: the sound "Horn" (0x0051fb80)
    int m_unk0x2ac;
    int m_unk0x2b0;
    bool m_unk0x2b4;
    int m_unk0x2b8;
    int m_unk0x2bc;
    int m_unk0x2c0;
    int m_unk0x2c4;
    int m_unk0x2c8;
    int m_lane; // 0x2cc: -1 when not chosen yet
    int m_unk0x2d0;
    float m_unk0x2d4;
    float m_unk0x2d8;
    bool m_unk0x2dc;
    bool m_unk0x2dd;
    bool m_unk0x2de;
    DaviString m_name; // 0x2e0
    int m_horns;       // 0x2e4: "MaximumNumberOfHorns" in the settings (0x0051fb80)
    int m_unk0x2e8;
    CDaviRCPtr<CDaviRC> m_state; // 0x2ec: a CAICheapTrafficVehicleUpdateState
};

#endif
