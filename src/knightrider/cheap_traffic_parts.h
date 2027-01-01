#ifndef CHEAP_TRAFFIC_PARTS_H
#define CHEAP_TRAFFIC_PARTS_H

// What a vehicle of the cheap traffic works with: the tick, the level, the sounds and what is shown of it. The names are
// ours, but for CAICheapTrafficVehicleUpdateState (from the RTTI). As for cheap_traffic_vehicle.h, a file that includes
// this has a CDaviRC first. cheap_traffic_vehicle_steps.cpp and cheap_traffic_vehicle_setup.cpp are older and declare the
// parts they need themselves; what is here follows them.

#include "cheap_traffic_vehicle.h"

inline CUnkTriple3 operator-(const CUnkTriple3& a, const CUnkTriple3& b)
{
    return CUnkTriple3(a.m_x - b.m_x, a.m_y - b.m_y, a.m_z - b.m_z);
}

inline CUnkTriple3 operator*(const CUnkTriple3& a, float b)
{
    return CUnkTriple3(a.m_x * b, a.m_y * b, a.m_z * b);
}

class CUnkFormSound {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void SetPlace(const CUnkTriple3& p_place); // vtable+0x30
    virtual void V13();
    virtual void V14();
    virtual void SetVelocity(const CUnkTriple3& p_velocity); // vtable+0x3c

    void Unk0x004d3680(int p_unk); // leaf_methods_two.cpp
};

struct CUnkSoundList {
    char m_unk0x00[0x1c];
    CUnkFormSound** m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // small_calls.cpp

#define SOUND(p_index) (reinterpret_cast<CUnkSoundList*>(g_unk0x0065b5f4)->m_sounds[p_index])

struct CUnkTrafficScale {
    char m_unk0x00[0x28];
    float m_unitsPerMeter; // 0x28
};

struct CUnkTrafficRing {
    char m_unk0x00[0x0c];
    int m_count; // 0x0c
};

struct CUnkTrafficRoad {
    char m_unk0x00[0x14];
    CUnkTrafficRing* m_ring; // 0x14
};

// The time of day of a level, named as in loading_state.h; in the game it is a CTimeOfDaySettings.
class CUnkTimeOfDay {
public:
    char m_unk0x00[0x20];
    bool m_night; // 0x20: "NightTime" in the settings (0x004e8ba0)
};

struct CUnkTrafficLevel {
    // Only serves the match: with m_time itself 0x005218a0 does not match.
    float Time() const { return m_time; }

    char m_unk0x00[0x50];
    float m_time; // 0x50
    char m_unk0x54[0x60 - 0x54];
    CUnkTrafficScale* m_scale; // 0x60
    CUnkTrafficRoad* m_road;   // 0x64
    char m_unk0x68[0xac - 0x68];
    // 0xac: the constructor of CRaceGameLevel (0x004e7ba0) puts a new CTimeOfDaySettings here. STRONGLY SUPPORTED: that
    // the level of a vehicle is a CRaceGameLevel.
    CUnkTimeOfDay* m_timeOfDay;
};

class CUnkPlaces;

struct CUnkTrafficTick {
    // Only serves the match: through it the sums at the end of 0x005214a0 are in the order of the original.
    float Delta() const { return m_delta; }

    float m_time;  // 0x00
    float m_delta; // 0x04
    char m_unk0x08[0x0c - 0x08];
    CUnkTrafficLevel* m_level; // 0x0c
    char m_unk0x10[0x58 - 0x10];
    CUnkPlaces* m_places; // 0x58
};

// Which lamps of the vehicle are wanted; vehicle_lamp_switching.cpp describes them.
struct CUnkTrafficLamps {
    bool IsUnknown() const
    {
        return m_unk0x00 == -1 || m_brakelight == -1 || m_headlight == -1 || m_rearlight == -1 || m_reverse == -1
               || m_leftIndicator == -1 || m_rightIndicator == -1;
    }

    int m_unk0x00;
    int m_brakelight;     // 0x04
    int m_headlight;      // 0x08
    int m_rearlight;      // 0x0c
    int m_reverse;        // 0x10
    int m_leftIndicator;  // 0x14
    int m_rightIndicator; // 0x18
};

class CUnkCallee0x004ffad0 {
public:
    void Unk0x004ffad0(int p_index); // tree_and_type_steps.cpp
};

class CUnkTrafficShape : public CUnkCallee0x004ffad0 {
public:
    char m_unk0x00[0x174];
    CDaviGameState* m_node; // 0x174
    char m_unk0x178[0x230 - 0x178];
    CUnkTrafficLamps m_wanted; // 0x230
};

struct CUnkSeenNode;

// What m_state of the vehicle points to. vehicle_of_cheap_traffic_state.cpp has the constructor; the members of the base
// class are those that CVehicleUpdateState has in vehicle_state_update.cpp.
class CAICheapTrafficVehicleUpdateState {
public:
    bool Unk0x00521d80(const CUnkSeenNode* p_from, const CUnkSeenNode* p_to); // cheap_traffic_vehicle_update.cpp

    // As in vehicle_state_update.cpp: where a time is kept, the original copies it as a number.
    float Time() const { return m_time; }

    char m_unk0x00[0x20];
    int m_detail; // 0x20
    // STRONGLY SUPPORTED: a time and the step since the last one. 0x00521eae copies both into the first two words of a
    // step like CUnkTrafficTick, and 0x00521f5c multiplies the second by the speed. medium_passers.cpp calls the first
    // m_distance and has the second as an int.
    float m_time;  // 0x24
    float m_delta; // 0x28
    char m_unk0x2c[0x38 - 0x2c];
    CAICheapTrafficVehicle* m_cheapVehicle; // 0x38
    int m_unk0x3c;
    int m_unk0x40;   // 1 when the light is due
    float m_unk0x44; // when the light was done, -1 for never
    bool m_unk0x48;  // the node has to be updated
    bool m_unk0x49;  // the indicators have to be looked at
};

// The three numbers with the constructor that the original calls.
struct CUnkThree {
    operator const CUnkTriple3&() const { return *reinterpret_cast<const CUnkTriple3*>(this); }
    CUnkThree(float p_a, float p_b, float p_c); // tiny_methods.cpp

    float m_a;
    float m_b;
    float m_c;
};

inline CUnkThree Between(const CUnkTriple3& a, const CUnkTriple3& b)
{
    return CUnkThree(a.m_x - b.m_x, a.m_y - b.m_y, a.m_z - b.m_z);
}

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

class CLeaf0x004023f0 {
public:
    float Unk0x004023f0(); // leaf_getters_100c.cpp: the length
};

// Makes the length one, or makes it zero. Found by searching, for 0x00520f60: that y and z are read first.
inline void Normalize(CUnkTriple3& p_vector)
{
    float length = reinterpret_cast<CLeaf0x004023f0*>(&p_vector)->Unk0x004023f0();
    if (length > 0.000001f) {
        float scale = g_unk0x0060e420 / length;
        p_vector.m_x *= scale;
        float y = p_vector.m_y;
        p_vector.m_y = y * scale;
        float z = p_vector.m_z;
        p_vector.m_z = z * scale;
    }
    else {
        p_vector.m_x = 0.0f;
        p_vector.m_y = 0.0f;
        p_vector.m_z = 0.0f;
    }
}

#endif
