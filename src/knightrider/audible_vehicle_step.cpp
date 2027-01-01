// One step of the sounds of a vehicle.

#include "audible_vehicle.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

// GLOBAL: KNIGHTRIDER 0x0065bce0
int g_unk0x0065bce0; // how many sounds of collisions there are now, of all vehicles

class CUnkBankUser {
public:
    bool Unk0x004d3700(); // tiny_methods2.cpp: does it still sound
};

struct CUnkPlayedSounds {
    char m_unk0x00[0x1c];
    CUnkBankUser** m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // small_calls.cpp: the sounds

class CUnkSpeedSound {
public:
    void Unk0x004fd010(bool& p_playing, const bool& p_wanted, int p_sound); // vehicle_sound_switches.cpp
};

class CUnkFilterRows {
public:
    void Unk0x004d6240(int p_index, int p_value, bool p_up); // constructors_with_steps.cpp
};

class CUnkPager {
public:
    void Unk0x004fe590(int p_index); // leaf_methods_three.cpp
};

class CLeaf0x004fe600 {
public:
    void Unk0x004fe600(float p_unk); // leaf_getters_50.cpp
};

class CUnkLevelPair {
public:
    void Unk0x004ff0c0(int p_unused); // loop_sounds_and_steps.cpp
};

class CUnk0x0050a740 {
public:
    float Unk0x0050a760(); // driver_states.cpp: the damage, as a part of 1 (LIKELY, as in submission_steps.cpp)
};

class CUnkLevelSound {
public:
    void Unk0x004fec80(float p_value); // level_steps.cpp
};

inline void CAudibleVehicleSkid::SetLevel(float p_level)
{
    m_level = p_level;
    if (m_level < 0.0f) {
        m_level = 0.0f;
    }
    if (m_level > g_unk0x0060e420) {
        m_level = 1.0f;
    }
}

// FUNCTION: KNIGHTRIDER 0x004fc730
void CAudibleVehicle::Unk0x004fc730(const CUnkVehicleTick* p_tick)
{
    if (m_heard && m_on && !m_paused) {
        if (m_collision.m_id != -1
            && !reinterpret_cast<CUnkPlayedSounds*>(g_unk0x0065b5f4)->m_sounds[m_collision.m_id]->Unk0x004d3700()) {
            m_collision.m_id = -1;
            g_unk0x0065bce0--;
        }
        if (m_hasRoad) {
            reinterpret_cast<CUnkSpeedSound*>(this)->Unk0x004fd010(m_secondPlaying, m_secondWanted, m_secondSound.m_id);
            reinterpret_cast<CUnkSpeedSound*>(this)->Unk0x004fd010(m_firstPlaying, m_firstWanted, m_firstSound.m_id);
        }
        CUnkSoundVehicle* vehicle = m_vehicle.Get();
        if (m_hasEngine) {
            if (m_grouped) {
                bool throttle = vehicle->m_throttle > 0.01f;
                if (m_fixedGear.m_id == -1 && m_fixedRevs.m_id == -1) {
                    reinterpret_cast<CUnkFilterRows*>(&m_group)->Unk0x004d6240(
                        vehicle->m_gear, static_cast<int>(vehicle->m_revs), throttle);
                }
                else {
                    reinterpret_cast<CUnkFilterRows*>(&m_group)->Unk0x004d6240(m_fixedGear.m_id, m_fixedRevs.m_id, throttle);
                }
            }
            else {
                reinterpret_cast<CUnkPager*>(&m_engine)->Unk0x004fe590(vehicle->m_gear);
                reinterpret_cast<CLeaf0x004fe600*>(&m_engine)->Unk0x004fe600(vehicle->Revs());
                static_cast<CUnkVehicleSoundPart*>(&m_engine)->Step(p_tick);
            }
        }
        if (!m_noSkid && m_hasSkid) {
            float skid = 0.0f;
            for (int i = 0; i < 4; i++) {
                skid += vehicle->m_wheels[i].m_noise;
            }
            // The product in the same variable: found by trying.
            skid *= 0.25f;
            m_skid.SetLevel(skid);
            reinterpret_cast<CUnkLevelPair*>(&m_skid)->Unk0x004ff0c0(reinterpret_cast<int>(p_tick));
        }
        if (m_hasHorn) {
            static_cast<CUnkVehicleSoundPart*>(&m_horn)->Step(p_tick);
        }
        if (m_hasFire) {
            reinterpret_cast<CUnkLevelSound*>(&m_fire)->Unk0x004fec80(
                reinterpret_cast<CUnk0x0050a740*>(vehicle)->Unk0x0050a760());
            static_cast<CUnkVehicleSoundPart*>(&m_fire)->Step(p_tick);
        }
        if (!m_noTurbo && m_hasTurbo) {
            static_cast<CUnkVehicleSoundPart*>(&m_turbo)->Step(p_tick);
        }
    }
}
