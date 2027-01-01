#ifndef AUDIBLE_VEHICLE_H
#define AUDIBLE_VEHICLE_H

// The sounds of a vehicle. The names with CAudible, CVehicle and CDaviObjectWithRefProp are the game's (from its RTTI);
// members, functions and the other names are ours. audible_vehicle_update.cpp, audible_vehicle_end.cpp and
// sound_pause_and_blink.cpp describe the same object as far as they need it.

#include "davi_string.h"

class CDaviSettingList;
struct CUnkVehicleTick;

// The objects that make the sounds of one kind; all have the step in the same place of their table.
class CUnkVehicleSoundPart {
public:
    virtual ~CUnkVehicleSoundPart();
    virtual void V04();
    virtual void Step(const CUnkVehicleTick* p_tick); // vtable+0x08
};

class CAudibleVehicleEngine : public CUnkVehicleSoundPart {
public:
    CAudibleVehicleEngine(); // engine_fire_constructor.cpp

    char m_unk0x04[0x80 - 0x04];
};

struct CUnkQueueState {
    CUnkQueueState(); // tiny_methods2.cpp

    char m_unk0x00[0x40];
};

// A number that begins as -1. What is counted or chosen with it is not known.
class CLeaf0x004d3460 {
public:
    CLeaf0x004d3460* Unk0x004d3460(); // leaf_getters_100c.cpp: writes the -1

    int m_unk0x00;
};

struct CUnkUnsetNumber {
    CUnkUnsetNumber() { reinterpret_cast<CLeaf0x004d3460*>(this)->Unk0x004d3460(); }

    int m_unk0x00;
};

class CAudibleVehicleSkid {
public:
    CAudibleVehicleSkid(); // deleting_destructors2.cpp
    virtual ~CAudibleVehicleSkid();

    // Between 0 and 1.
    void SetLevel(float p_level);

    char m_unk0x04[0x0c - 0x04];
    float m_level; // 0x0c
    char m_unk0x10[0x28 - 0x10];
};

class CAudibleVehicleHorn : public CUnkVehicleSoundPart {
public:
    CAudibleVehicleHorn(); // leaf_methods_elements.cpp

    char m_unk0x04[0x1c - 0x04];
};

struct CUnkEventId;

// A sound, and from which damage on it is the one.
struct CUnkFireStep {
    CUnkFireStep(const CUnkEventId& p_sound, float p_damage, float p_volume); // leaf_getters_100c.cpp

    int m_sound;           // 0x00
    float m_minimalDamage; // 0x04
    float m_volume;        // 0x08
};

class CUnkFireSteps {
public:
    void Add(const CUnkFireStep& p_item); // audible_engine_fire_reading.cpp, which is the only one that uses it

    CUnkFireStep* m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

class CAudibleVehicleEngineOnFire : public CUnkVehicleSoundPart {
public:
    CAudibleVehicleEngineOnFire(); // engine_fire_constructor.cpp

    void Unk0x004fe940(CDaviSettingList* p_file, void** p_owner); // audible_engine_fire_reading.cpp

    char m_unk0x04[0x14 - 0x04];
    CUnkFireSteps m_steps; // 0x14
    int m_step;            // 0x20: the one that sounds, or -1 (0x004feb90)
    int m_unk0x24;
    bool m_loaded; // 0x28
};

class CAudibleVehicleTurbo : public CUnkVehicleSoundPart {
public:
    CAudibleVehicleTurbo(); // sibling_shapes.cpp

    char m_unk0x04[0x24 - 0x04];
};

// The CUnkShownWheel of wheel_state_copying.cpp.
struct CUnkSoundWheel {
    char m_unk0x00[0x38];
    float m_noise; // 0x38: the noise of the wheel, from 0x004ce370; 0x004fc730 takes the mean of the four for the skid
    char m_unk0x3c[0x40 - 0x3c];
};

struct CUnkSoundVehicle {
    char m_unk0x00[0xdc];
    float m_throttle; // 0xdc: as in engine_force_setting.cpp; 0x004fc730 tests whether it is above 0.01
    char m_unk0xe0[0xf8 - 0xe0];
    CUnkSoundWheel m_wheels[4]; // 0xf8
    char m_unk0x1f8[0x248 - 0x1f8];
    int m_gear;   // 0x248: 0x0050a670 copies it and the next from the drive train
    float m_revs; // 0x24c

    float Revs() const { return m_revs; }
};

// What stands for an object that can go: the game's CDaviObjectRefProp.
struct CUnkVehicleProxy {
    void* m_table;
    int m_refs;                  // 0x04
    CUnkSoundVehicle* m_vehicle; // 0x08
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp: makes the proxy when there is none

    CUnkVehicleProxy* Proxy()
    {
        Unk0x004da6b0();
        return m_proxy;
    }

    void* m_table;
    CUnkVehicleProxy* m_proxy; // 0x04
};

struct CUnkVehiclePointer {
    CUnkVehiclePointer(CDaviObjectWithRefProp* p_vehicle) : m_proxy(!p_vehicle ? 0 : p_vehicle->Proxy())
    {
        if (m_proxy) {
            m_proxy->m_refs++;
        }
    }

    CUnkSoundVehicle* Get() const { return !m_proxy ? 0 : m_proxy->m_vehicle; }

    CUnkVehicleProxy* m_proxy; // 0x00
};

// The sound of an event, or -1.
struct CUnkSoundNumber {
    CUnkSoundNumber() : m_id(-1) {}

    int m_id;
};

struct CUnkSoundPosition {
    float m_axis[3];
};

// The sounds of a collision with one kind of material: the game's CMaterialBasedDamageSndHandleGroup.
struct CUnkDamageSounds {
    void* m_table;
    int* m_sounds; // 0x04: one for each strength
    int m_slide;   // 0x08: "Slide" (0x004fc5c0), for a collision that goes along the surface
    int m_count;   // 0x0c: of m_sounds
};

struct CUnkDamageList {
    CUnkDamageList() : m_items(0), m_count(0), m_capacity(0) {}

    CUnkDamageSounds** m_items; // 0x00
    int m_count;                // 0x04
    int m_capacity;             // 0x08
};

class CAudibleVehicle {
public:
    CAudibleVehicle(CDaviObjectWithRefProp* p_vehicle);
    virtual ~CAudibleVehicle(); // audible_vehicle_end.cpp

    void Unk0x004fc730(const CUnkVehicleTick* p_tick);
    void Unk0x004fc960(void* p_contact);

    bool m_heard;                  // 0x04
    CUnkVehiclePointer m_vehicle;  // 0x08
    int m_impactCount;             // 0x0c
    int m_materialCount;           // 0x10: the constructor leaves it as it is
    CUnkDamageList m_damage;       // 0x14: for each material, the first for all others
    bool m_firstWanted;            // 0x20
    bool m_secondWanted;           // 0x21
    bool m_firstPlaying;           // 0x22
    bool m_secondPlaying;          // 0x23
    CUnkSoundNumber m_firstSound;  // 0x24
    CUnkSoundNumber m_secondSound; // 0x28
    float m_slide;                 // 0x2c: "SlideMaximumTreshold" (0x004fc320), between 0 and 1
    float* m_impacts;              // 0x30: the least speed for each strength
    float m_interval;              // 0x34: "MinimalTimeTreshold"
    bool m_grouped;                // 0x38
    CAudibleVehicleEngine m_engine; // 0x3c
    CUnkQueueState m_group;        // 0xbc
    DaviString m_name;             // 0xfc
    CUnkUnsetNumber m_unk0x100;    // 0x100
    CAudibleVehicleSkid m_skid;    // 0x104
    CAudibleVehicleHorn m_horn;    // 0x12c
    CAudibleVehicleEngineOnFire m_fire; // 0x148
    CAudibleVehicleTurbo m_turbo;  // 0x174
    bool m_on;                     // 0x198
    bool m_paused;                 // 0x199
    bool m_noTurbo;                // 0x19a
    bool m_noSkid;                 // 0x19b
    bool m_hasDamage;              // 0x19c
    bool m_hasRoad;                // 0x19d
    bool m_hasEngine;              // 0x19e
    bool m_hasSkid;                // 0x19f
    bool m_hasHorn;                // 0x1a0
    bool m_unk0x1a1;               // 0x1a1
    bool m_hasFire;                // 0x1a2
    bool m_hasTurbo;               // 0x1a3
    CUnkSoundNumber m_fixedGear;   // 0x1a4: -1, or what the engine's sound has to take for the gear
    CUnkSoundNumber m_fixedRevs;   // 0x1a8: the same for the revs
    bool m_always;                 // 0x1ac: the collisions of this vehicle do not wait for those of others
    CUnkSoundNumber m_collision;   // 0x1b0: the sound of the last collision, or -1
    float m_elapsed;               // 0x1b4
    CUnkSoundPosition m_position;  // 0x1b8
};

#endif
