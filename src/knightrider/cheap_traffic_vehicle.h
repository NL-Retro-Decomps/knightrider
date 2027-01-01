#ifndef CHEAP_TRAFFIC_VEHICLE_H
#define CHEAP_TRAFFIC_VEHICLE_H

// A vehicle of the cheap traffic. CAICheapTrafficVehicle, CAICheapTrafficVehicleUpdateState, CVehicleBase,
// CDaviGameObjectPhysics and CCheapPhysicalVehicle are the game's names (from its RTTI); the other names are ours. A file
// that includes this has a CDaviRC first: cheap_traffic_vehicle_setup.cpp needs one of its own.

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

// How the vehicle is turned: the columns are the directions to the side, ahead and up.
struct CUnkVehicleTurn {
    float m_entry[3][3];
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

struct CUnkTrafficTick;

struct CUnkTrafficBody {
    char m_unk0x00[0x2c];
    bool m_moves; // 0x2c
};

// deleting_destructors3.cpp has all members. Of the virtual functions only the destructor is declared, as there.
class CDaviGameObjectPhysics {
public:
    virtual ~CDaviGameObjectPhysics();

    char m_unk0x04[0x14 - 0x04];
    CUnkTrafficBody* m_body; // 0x14
};

class CCheapPhysicalVehicle : public CDaviGameObjectPhysics {
public:
    CCheapPhysicalVehicle(); // deleting_destructors3.cpp
    virtual ~CCheapPhysicalVehicle();

    void Unk0x00527910(CUnkTrafficTick* p_tick, float p_drive, float p_steering); // cheap_traffic_forces.cpp

    // Only serves the match: through it 0x00521d80 loads the speed first, and then multiplies it.
    float Speed() const { return m_speed; }

    char m_unk0x18[0x30 - 0x18];
    // The points of the body that the two forces of 0x00527910 work on. Which is which is STRONGLY SUPPORTED: 0x005207e0
    // (traffic_settings.cpp) reads the keys "front" and "rear" and gives them in that order to 0x00527880, which puts the
    // number for the first at 0x34 and for the second at 0x30 (constructors_with_steps.cpp, does not match yet).
    int m_rearNumber;  // 0x30
    int m_frontNumber; // 0x34
    float m_speed;     // 0x38: along the vehicle (0x00527910)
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
class CDaviGameObjectVizInfo;
class CUnkPieceSink;
struct CUnkArgs0x0050af30;
struct CUnkTrafficLevel;

class CVehicleBase {
public:
    CVehicleBase(void* p_unk, void* p_type); // constructors_with_steps.cpp
    virtual ~CVehicleBase();

    // leaf_constructors_sounds.cpp. It is slot 1 of the table, which 0x005214a0 overrides; not declared virtual, because
    // 0x005214a0 calls it directly. What it gets is the tick (CUnkTrafficTick): its m_flags at 0x0c is m_level there.
    void Unk0x0050af30(CUnkArgs0x0050af30* p_args);

    CDaviGameState* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x004[0x34 - 0x04];
    CUnkTrafficLevel* m_level; // 0x34
    CUnkPieceSink* m_sink;     // 0x38
    char m_unk0x03c[0x40 - 0x3c];
    CDaviGameObjectVizInfo* m_info; // 0x40
    char m_unk0x044[0x94 - 0x44];
    bool m_hasNode;         // 0x94
    CDaviGameState* m_node; // 0x98: not to be used without m_hasNode
    char m_unk0x09c[0xc4 - 0x9c];
    CDaviGameObjectPhysics* m_physics; // 0xc4: for the cheap traffic a CCheapPhysicalVehicle (0x005201a0)
    char m_unk0x0c8[0xd0 - 0xc8];
    CUnkTrafficShape* m_shape; // 0xd0
    char m_unk0x0d4[0x1f8 - 0xd4];
    CUnkTriple3 m_place; // 0x1f8
    CUnkVehicleTurn m_turn; // 0x204
    CUnkTriple3 m_velocity; // 0x228
    CUnkTriple3 m_localMotion; // 0x234: m_velocity in the directions of m_turn, as in body_state_copying.cpp
    char m_unk0x240[0x250 - 0x240];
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
struct CUnkPlace;
class CAICheapTrafficVehicleType;
class CAICheapTrafficVehicleUpdateState;

class CAICheapTrafficVehicle : public CVehicleBase {
public:
    CAICheapTrafficVehicle(void* p_unk, CAICheapTrafficVehicleType* p_type); // vehicle_of_cheap_traffic.cpp
    virtual ~CAICheapTrafficVehicle();                                       // vehicle_destructors.cpp

    void Unk0x005203c0(const CUnkTriple3* p_from, const CUnkTriple3* p_to);
    void Unk0x00520910(const CUnkTrafficDescription* p_description, CUnkVehicleSet* p_set);
    void Unk0x00520b40(CUnkTrafficTick* p_tick);
    void Unk0x00520cf0(CUnkTrafficTick* p_tick);
    void Unk0x00520f60(CUnkTrafficTick* p_tick); // cheap_traffic_vehicle_steering.cpp: where to drive to
    void Unk0x005214a0(CUnkTrafficTick* p_tick); // vtable+0x04
    float Unk0x005216f0(const CUnkPlace* p_from, int p_count, CUnkTriple3* p_middle);
    void Unk0x005218a0();

    int m_unk0x270;         // 0 as long as a controller holds the vehicle, then 1 (custom_traffic_waiting.cpp)
    // 0x274: which indicator is on: 0 for none, 1 for left, 2 for right (0x005218a0). Left and right are those of the
    // lamps at 0x14 and 0x18 of CUnkTrafficLamps, which vehicle_lamp_switching.cpp names after the texts it looks for.
    int m_unk0x274;
    CUnkTriple3 m_unk0x278; // the middle of the waypoints ahead (0x00520f60)
    float m_unk0x284;       // when that indicator was chosen (0x005218a0)
    CUnkPair8 m_next;  // 0x288: a CUnkVehicleLink to the waypoint after it
    CUnkOrder m_order; // 0x290
    CDaviRCPtr<CUnkDrivenObject> m_unk0x29c;
    bool m_unk0x2a0;
    CUnkSoundIndex m_sound; // 0x2a4: "SoundName" in the settings (0x0051fb80)
    CUnkSoundIndex m_horn;  // 0x2a8: the sound "Horn" (0x0051fb80)
    int m_unk0x2ac;
    float m_unk0x2b0; // the time since it was put on the road (0x005203c0, 0x005214a0)
    bool m_unk0x2b4;
    int m_unk0x2b8;
    // 0x2bc: the time since it passed a waypoint (0x005214a0) or was seen (0x00521d80). It also stays 0 while m_unk0x270
    // is 0 (0x005215df).
    float m_unk0x2bc;
    float m_unk0x2c0; // STRONGLY SUPPORTED: its speed limit, for 0x00520f60 caps the wanted speed with it (0x005212df)
    float m_unk0x2c4; // how much it drives, from -1 to 1 (0x00520f60)
    float m_unk0x2c8; // how much it steers, from -1 to 1 (0x00520f60)
    int m_lane; // 0x2cc: -1 when not chosen yet
    int m_unk0x2d0;
    float m_unk0x2d4;
    float m_unk0x2d8;
    bool m_unk0x2dc;
    bool m_unk0x2dd; // it stops for a waypoint that another has taken (0x00520f60)
    bool m_unk0x2de; // whether it then sounds the horn (0x00520e90): 0x00520f60 draws lots
    DaviString m_name; // 0x2e0
    int m_horns;       // 0x2e4: "MaximumNumberOfHorns" in the settings (0x0051fb80)
    int m_unk0x2e8;
    CDaviRCPtr<CDaviRC> m_state; // 0x2ec: a CAICheapTrafficVehicleUpdateState
};

#endif
