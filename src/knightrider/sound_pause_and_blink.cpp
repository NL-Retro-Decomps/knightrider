// Pausing the sounds of a vehicle, a blinking light and a brightness from two directions. The names are ours.

#include <math.h>

#include "davi_setting.h"
#include "davi_string.h"

class CUnkFormSound {
public:
    void Unk0x004d36b0();         // window_button_handlers.cpp
    void Unk0x004d3680(int p_unk); // leaf_methods_lookups.cpp
};

class CUnkSoundList {
public:
    void Unk0x004d63b0(bool p_on);
};

class CUnkVehicleEngine {
public:
    void Unk0x004fe710(bool p_on);
};

class CUnkOneSound {
public:
    void Unk0x004ff1d0(bool p_on);
};

class CUnkPairedSounds {
public:
    void Unk0x004ff4d0(bool p_on);
};

class CUnkEngineFire {
public:
    void Unk0x004fed00(bool p_on);
};

class CUnk0x004d2870 {
public:
    char m_unk0x00[0x1c];
    CUnkFormSound** m_sounds; // 0x1c
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

class CUnkVehicleSounds {
public:
    void Unk0x004fd150(bool p_on);

    char m_unk0x00[0x38];
    bool m_usesList; // 0x38
    char m_unk0x39[0x3c - 0x39];
    CUnkVehicleEngine m_engine; // 0x3c
    char m_unk0x3d[0xbc - 0x3d];
    CUnkSoundList m_list; // 0xbc
    char m_unk0xbd[0x104 - 0xbd];
    CUnkOneSound m_one; // 0x104
    char m_unk0x105[0x148 - 0x105];
    CUnkEngineFire m_fire; // 0x148
    char m_unk0x149[0x174 - 0x149];
    CUnkPairedSounds m_pair; // 0x174
    char m_unk0x175[0x198 - 0x175];
    bool m_on;        // 0x198
    bool m_locked;    // 0x199
    bool m_noPair;    // 0x19a
    bool m_noOne;     // 0x19b
    char m_unk0x19c[0x19e - 0x19c];
    bool m_hasEngine; // 0x19e
    bool m_hasOne;    // 0x19f
    char m_unk0x1a0[0x1a2 - 0x1a0];
    bool m_hasFire;   // 0x1a2
    bool m_hasPair;   // 0x1a3
    char m_unk0x1a4[0x1b0 - 0x1a4];
    int m_voice; // 0x1b0
};

// FUNCTION: KNIGHTRIDER 0x004fd150
void CUnkVehicleSounds::Unk0x004fd150(bool p_on)
{
    if (m_locked || m_on == p_on) {
        return;
    }
    m_on = p_on;
    if (!p_on && m_voice != -1) {
        g_unk0x0065b5f4->m_sounds[m_voice]->Unk0x004d36b0();
    }
    if (m_hasEngine) {
        if (m_usesList) {
            m_list.Unk0x004d63b0(p_on);
        }
        else {
            m_engine.Unk0x004fe710(p_on);
        }
    }
    if (!m_noOne && m_hasOne) {
        m_one.Unk0x004ff1d0(p_on);
    }
    if (!m_noPair && m_hasPair) {
        m_pair.Unk0x004ff4d0(p_on);
    }
    if (m_hasFire) {
        m_fire.Unk0x004fed00(p_on);
    }
}

float Unk0x004de9a0(float p_from, float p_to); // a number between the two

struct CUnkBlinkLamp {
    char m_unk0x00[0x49];
    bool m_shown; // 0x49
};

struct CUnkBlinkSwitch {
    void Set(int p_state)
    {
        m_state = p_state;
        m_changed = 1;
    }

    int m_unk0x00;
    int m_changed; // 0x04
    int m_state;   // 0x08
};

struct CUnkBlinkStep {
    float Elapsed() const { return m_elapsed; }

    float m_time;
    float m_elapsed; // 0x04
};

class CUnkBlinker {
public:
    void Unk0x00520e90(const CUnkBlinkStep& p_step);

    char m_unk0x00[0xd0];
    char* m_model; // 0xd0
    char m_unk0xd4[0x2a8 - 0xd4];
    int m_voice; // 0x2a8
    char m_unk0x2ac[0x2d0 - 0x2ac];
    float m_left;  // 0x2d0
    float m_least; // 0x2d4
    float m_most;  // 0x2d8
    bool m_lit;    // 0x2dc
    char m_unk0x2dd;
    bool m_counted; // 0x2de
    char m_unk0x2df[0x2e4 - 0x2df];
    int m_limit; // 0x2e4
    int m_count; // 0x2e8
    CUnkBlinkLamp* m_lamp; // 0x2ec
};

// FUNCTION: KNIGHTRIDER 0x00520e90
void CUnkBlinker::Unk0x00520e90(const CUnkBlinkStep& p_step)
{
    m_lamp->m_shown = false;
    CUnkBlinkSwitch* light = reinterpret_cast<CUnkBlinkSwitch*>(m_model + 0x230);
    if (!(m_left > 0.0f)) {
        m_left = Unk0x004de9a0(m_least, m_most);
        if (m_counted) {
            if (m_count < m_limit) {
                m_count++;
                if (m_voice != -1) {
                    g_unk0x0065b5f4->m_sounds[m_voice]->Unk0x004d3680(0);
                }
            }
        }
        else {
            m_lit = !m_lit;
        }
    }
    else {
        m_left -= p_step.Elapsed();
    }
    light->Set(m_lit != 0);
}

struct CUnkVector3 {
    float m_x;
    float m_y;
    float m_z;

    float Dot(const CUnkVector3& p_other) const { return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z; }
};

struct CUnkPosition {
    float m_x;
    float m_y;
    float m_z;
};

class CUnkBody {
public:
    CUnkVector3 Unk0x004cc000() const;
};

class CUnkPositioned {
public:
    CUnkPosition Unk0x004cc050() const;
};

extern const float g_unk0x0060e420; // 1.0
extern const float g_unk0x0060f548; // 10.0

class CUnkShading {
public:
    void Unk0x00508850(void* p_object);

    char m_unk0x00[0x19a];
    bool m_shaded; // 0x19a
    float m_brightness; // 0x19c
};

// The brightness follows how straight the object faces its direction of travel.
// FUNCTION: KNIGHTRIDER 0x00508850
void CUnkShading::Unk0x00508850(void* p_object)
{
    reinterpret_cast<CDaviSettingInfo*>(this)->Unk0x004b9a60(*reinterpret_cast<const DaviString*>(p_object));
    CUnkVector3 front = reinterpret_cast<CUnkBody*>(p_object)->Unk0x004cc000();
    CUnkPosition other = reinterpret_cast<CUnkPositioned*>(p_object)->Unk0x004cc050();
    float facing = front.Dot(reinterpret_cast<const CUnkVector3&>(other));
    facing = static_cast<float>(fabs(facing));
    float brightness;
    if (facing < g_unk0x0060f548) {
        brightness = 0.1f;
    }
    else if (facing > 250.0f) {
        brightness = g_unk0x0060e420;
    }
    else {
        brightness = (facing - g_unk0x0060f548) * 0.0037499999f + 0.1f;
    }
    m_brightness = brightness;
    m_shaded = true;
}
