// The update of the sounds of a vehicle. CAudibleVehicle is the game's name (from its RTTI); the other names are ours.

#include "checked_list.h"
struct CUnkSoundPosition {
    float m_axis[3];
};

class CUnkPlayedSound {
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
    virtual void Unk0x30(const CUnkSoundPosition* p_position);
    virtual void V34();
    virtual void V38();
    virtual void Unk0x3c(int p_step);
};

struct CUnkPlayedSounds {
    char m_unk0x00[0x1c];
    CheckedList<CUnkPlayedSound*> m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // car_settings.cpp

class CUnkVehicleSoundPart {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void Unk0x0c(const CUnkSoundPosition* p_position);
    virtual void Unk0x10(int p_step);

    char m_unk0x04[0x1c - 4];
};

class CUnk0x004d6360 {
public:
    void Unk0x004d6360(int p_value); // voice_and_window_forwards.cpp

    char m_unk0x00[0x3c];
};

class CUnk0x004d6310 {
public:
    void Unk0x004d6310(int p_value); // leaf_methods_values.cpp
};

class CUnkSoundSlot {
public:
    void Unk0x004ff170(int p_unk); // leaf_methods_two.cpp
    void Unk0x004ff1a0(int p_unk); // leaf_methods_two.cpp

    int m_unk0x00[3];
};

class CAudibleVehicle {
public:
    void Unk0x004fcc20(const CUnkSoundPosition* p_position);
    void Unk0x004fcd80(int p_step);

    // Without the test of the index: with it, 0x004fcc20 does not match.
    void Place(int p_sound, const CUnkSoundPosition* p_position)
    {
        reinterpret_cast<CUnkPlayedSounds*>(g_unk0x0065b5f4)->m_sounds.m_items[p_sound]->Unk0x30(p_position);
    }

    void Play(int p_sound, int p_step)
    {
        reinterpret_cast<CUnkPlayedSounds*>(g_unk0x0065b5f4)->m_sounds[p_sound]->Unk0x3c(p_step);
    }

    char m_unk0x00[4];
    bool m_heard; // 0x04
    char m_unk0x05[0x24 - 5];
    int m_engine; // 0x24
    int m_road;   // 0x28
    char m_unk0x2c[0x38 - 0x2c];
    bool m_grouped; // 0x38
    char m_unk0x39[3];
    CUnkVehicleSoundPart m_single; // 0x3c
    char m_unk0x58[0xbc - 0x58];
    CUnk0x004d6360 m_group;           // 0xbc
    char m_unk0xf8[0x104 - 0xf8];     // 0xf8
    CUnkSoundSlot m_slot;             // 0x104
    char m_unk0x110[0x12c - 0x110];   // 0x110
    CUnkVehicleSoundPart m_first;     // 0x12c
    CUnkVehicleSoundPart m_second;    // 0x148
    char m_unk0x164[0x174 - 0x164];   // 0x164
    CUnkVehicleSoundPart m_third;     // 0x174
    char m_unk0x190[0x198 - 0x190];   // 0x190
    bool m_on;                        // 0x198
    bool m_paused;                    // 0x199
    bool m_quiet;                     // 0x19a
    bool m_slotOff;                   // 0x19b
    bool m_unk0x19c;                  // 0x19c
    bool m_hasRoad;                   // 0x19d
    bool m_hasDamage;                 // 0x19e
    bool m_hasSlot;                   // 0x19f
    bool m_hasFirst;                  // 0x1a0
    bool m_unk0x1a1;                  // 0x1a1
    bool m_hasSecond;                 // 0x1a2
    bool m_hasThird;                  // 0x1a3
    char m_unk0x1a4[0x1b0 - 0x1a4];   // 0x1a4
    int m_extra;                      // 0x1b0
    int m_unk0x1b4;                   // 0x1b4
    CUnkSoundPosition m_position;     // 0x1b8
};

// FUNCTION: KNIGHTRIDER 0x004fcc20
void CAudibleVehicle::Unk0x004fcc20(const CUnkSoundPosition* p_position)
{
    if (m_heard && m_on && !m_paused) {
        m_position = *p_position;
        if (m_extra != -1) {
            Place(m_extra, p_position);
        }
        if (m_extra != -1) {
            Place(m_extra, p_position);
        }
        if (m_hasRoad) {
            Place(m_road, p_position);
            Place(m_engine, p_position);
        }
        if (m_hasDamage) {
            if (m_grouped) {
                reinterpret_cast<CUnk0x004d6310*>(&m_group)->Unk0x004d6310(reinterpret_cast<int>(p_position));
            }
            else {
                m_single.Unk0x0c(p_position);
            }
        }
        if (!m_slotOff && m_hasSlot) {
            m_slot.Unk0x004ff170(reinterpret_cast<int>(p_position));
        }
        m_first.Unk0x0c(p_position);
        if (m_hasSecond) {
            m_second.Unk0x0c(p_position);
        }
        if (!m_quiet && m_hasThird) {
            m_third.Unk0x0c(p_position);
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x004fcd80
void CAudibleVehicle::Unk0x004fcd80(int p_step)
{
    if (m_heard && m_on && !m_paused) {
        if (m_extra != -1) {
            Play(m_extra, p_step);
        }
        if (m_hasRoad) {
            Play(m_road, p_step);
            Play(m_engine, p_step);
        }
        if (m_hasDamage) {
            if (m_grouped) {
                m_group.Unk0x004d6360(p_step);
            }
            else {
                m_single.Unk0x10(p_step);
            }
        }
        if (!m_slotOff && m_hasSlot) {
            m_slot.Unk0x004ff1a0(p_step);
        }
        if (m_hasFirst) {
            m_first.Unk0x10(p_step);
        }
        if (m_hasSecond) {
            m_second.Unk0x10(p_step);
        }
        if (!m_quiet && m_hasThird) {
            m_third.Unk0x10(p_step);
        }
    }
}
