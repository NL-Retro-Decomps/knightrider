// How a cheap traffic vehicle finds its way over the waypoints, and where its sounds are. CAICheapTrafficVehicle and
// CDaviGameObjectWaypoint are the game's names (from its RTTI); the other names are ours.

#include "davi_rc.h"
#include "cheap_traffic_vehicle.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

inline CUnkTriple3 operator-(const CUnkTriple3& a, const CUnkTriple3& b)
{
    return CUnkTriple3(a.m_x - b.m_x, a.m_y - b.m_y, a.m_z - b.m_z);
}

inline CUnkTriple3 operator*(const CUnkTriple3& a, float b)
{
    return CUnkTriple3(a.m_x * b, a.m_y * b, a.m_z * b);
}

// The sounds have the second and the third direction the other way round.
inline CUnkTriple3 ForSound(const CUnkTriple3& a, float b)
{
    return CUnkTriple3(a.m_x * b, a.m_z * b, a.m_y * b);
}

struct CUnkChoice;

class CUnkChoices {
public:
    CUnkChoice* Unk0x004abc20(const int* p_order, void* p_key, int p_bit) const; // small_fills.cpp
};

class CDaviGameObjectWaypoint {
public:
    bool Unk0x004ab890(int p_unk); // scene_object_casts.cpp
};

// A waypoint.
struct CUnkPlace {
    // The waypoint after this one for this vehicle.
    CUnkPlace* Next(const int* p_order, void* p_vehicle) const
    {
        return reinterpret_cast<CUnkPlace*>(
            reinterpret_cast<const CUnkChoices*>(this)->Unk0x004abc20(p_order, p_vehicle, 1));
    }
    bool IsFree(void* p_vehicle)
    {
        return reinterpret_cast<CDaviGameObjectWaypoint*>(this)->Unk0x004ab890(reinterpret_cast<int>(p_vehicle));
    }

    char m_unk0x00[0x24];
    CUnkTriple3 m_place; // 0x24
    char m_unk0x30[0x40 - 0x30];
    float m_speed; // 0x40
};

struct CUnkTrackPlace;

class CUnkPlaces {
public:
    CUnkPlace* Unk0x004b1690(const float* p_at, int p_kind) const; // leaf_methods_twelve.cpp
    CUnkPlace* Unk0x004b1710(const float* p_at, const CUnkTrackPlace* p_last, int p_kind); // near_track_point.cpp
};

class CLeaf0x005216d0 {
public:
    float Unk0x005216d0(float p_unk1, float p_unk2, float p_unk3); // leaf_getters_50e.cpp
};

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

struct CUnkTrafficLevel {
    char m_unk0x00[0x60];
    CUnkTrafficScale* m_scale; // 0x60
};

struct CUnkTrafficTick {
    char m_unk0x00[0x0c];
    CUnkTrafficLevel* m_level; // 0x0c
    char m_unk0x10[0x58 - 0x10];
    CUnkPlaces* m_places; // 0x58
};

inline CUnkVehicleLink& NextOf(CAICheapTrafficVehicle* p_vehicle)
{
    return reinterpret_cast<CUnkVehicleLink&>(p_vehicle->m_next);
}

// Takes the sound and the horn along with the vehicle.
// FUNCTION: KNIGHTRIDER 0x00520b40
void CAICheapTrafficVehicle::Unk0x00520b40(CUnkTrafficTick* p_tick)
{
    CUnkTriple3 place = m_place;
    CUnkTriple3 velocity = m_velocity;
    if (m_sound.m_index != -1) {
        float scale = g_unk0x0060e420 / p_tick->m_level->m_scale->m_unitsPerMeter;
        CUnkFormSound* sound = SOUND(m_sound.m_index);
        sound->SetPlace(ForSound(place, scale));
        sound->SetVelocity(ForSound(velocity, scale));
        if (m_horn.m_index != -1) {
            CUnkFormSound* horn = SOUND(m_horn.m_index);
            horn->SetPlace(ForSound(place, scale));
            horn->SetVelocity(ForSound(velocity, scale));
        }
        sound->Unk0x004d3680(1);
    }
}

// Finds the waypoint the vehicle is at, and the one after it.
// FUNCTION: KNIGHTRIDER 0x00520cf0
void CAICheapTrafficVehicle::Unk0x00520cf0(CUnkTrafficTick* p_tick)
{
    if (m_physics->m_body->m_moves) {
        CUnkPlaces* places = p_tick->m_places;
        CUnkTriple3 at = m_place;
        CUnkPlace* place;
        if (!m_last.m_target) {
            if (m_lane < 0) {
                place = places->Unk0x004b1690(&at.m_x, 0);
                CUnkPlace* other = places->Unk0x004b1690(&at.m_x, 1);
                float distance = (place->m_place - at).Length();
                float otherDistance = (other->m_place - at).Length();
                if (distance < otherDistance) {
                    m_lane = 0;
                }
                else {
                    place = other;
                    m_lane = 1;
                }
            }
            else {
                place = places->Unk0x004b1690(&at.m_x, m_lane);
            }
        }
        else {
            place = places->Unk0x004b1710(&at.m_x, static_cast<const CUnkTrackPlace*>(m_last.m_target), m_lane);
        }
        CUnkPlace* next = static_cast<CUnkPlace*>(NextOf(this).m_target);
        if (place != m_last.m_target || !next) {
            NextOf(this).Unk0x00516870(0);
            m_last.Unk0x00516870(place);
            next = place->Next(m_order.m_order, this);
        }
        if (next && !next->IsFree(this)) {
            next = 0;
        }
        NextOf(this).Unk0x00516870(next);
    }
}

// Looks ahead over a number of waypoints: gives the speed that lets the vehicle brake in time for each of them, and
// their middle, where the nearest count most.
// FUNCTION: KNIGHTRIDER 0x005216f0
float CAICheapTrafficVehicle::Unk0x005216f0(const CUnkPlace* p_from, int p_count, CUnkTriple3* p_middle)
{
    float lowest = 1000.0f;
    CUnkPlace* place = p_from->Next(m_order.m_order, this);
    *p_middle = p_from->m_place;
    float weight = 1.0f;
    float total = 1.0f;
    for (int i = 0; i < p_count && place; i++) {
        CUnkPlace* next = place->Next(m_order.m_order, this);
        float speed = 0.0f;
        if (next) {
            speed = (float) sqrt(place->m_speed) * 0.2f;
        }
        float allowed = reinterpret_cast<CLeaf0x005216d0*>(this)->Unk0x005216d0(
            speed, -0.5f, (p_from->m_place - place->m_place).Length());
        if (allowed < lowest) {
            lowest = allowed;
        }
        *p_middle += place->m_place * weight;
        total += weight;
        weight *= 0.8f;
        place = next;
    }
    *p_middle *= g_unk0x0060e420 / total;
    return lowest;
}
