// Test of the build server, never to be merged: push 3.
// Three functions that follow a value: the sound of a level, a point given in hundredths and a timer with a
// random start. The names are ours.

#include "checked_list.h"
#include <stdlib.h>

class CUnkFormSound {
public:
    void Unk0x004d3590(int p_unk); // voice_controls.cpp
};

struct CUnkSoundList {
    char m_unk0x00[0x1c];
    CheckedList<CUnkFormSound*> m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // car_settings.cpp

struct CUnkLevel {
    int m_sound;  // 0x00
    float m_from; // 0x04
    float m_volume;
};

class CUnkLevelSound {
public:
    void Unk0x004fec80(float p_value);

    char m_unk0x00[0x14];
    CUnkLevel* m_levels; // 0x14
    int m_levelCount;    // 0x18
    int m_unk0x1c;
    int m_level;   // 0x20
    float m_value; // 0x24
};

// Sets the volume of the sound that belongs to the highest level the value reaches.
// Does not match yet: the entry is read in another order.
// FUNCTION: KNIGHTRIDER 0x004fec80
void CUnkLevelSound::Unk0x004fec80(float p_value)
{
    if (m_value != p_value) {
        m_value = p_value;
        for (int i = m_levelCount - 1; i >= 0; i--) {
            if (p_value >= m_levels[i].m_from) {
                if (m_level != i) {
                    m_level = i;
                    reinterpret_cast<CUnkSoundList*>(g_unk0x0065b5f4)
                        ->m_sounds[m_levels[i].m_sound]
                        ->Unk0x004d3590(static_cast<int>(m_levels[i].m_volume));
                }
                return;
            }
        }
        m_level = -1;
    }
}

class CDaviSettingInfo {
public:
    unsigned int Unk0x004dd910(); // menu_settings.cpp
};

class CUnk0x004dd880 {
public:
    int Unk0x004dd8b0(int p_unk);
};

class CUnkScaledPoint {
public:
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void SetSize(float p_x, float p_y);

    void Unk0x004a1be0(CDaviSettingInfo* p_setting);

    char m_unk0x04[0x2c - 0x04];
    float m_sizes[6]; // 0x2c
};

// Does not match yet: the two values are kept in other places.
// FUNCTION: KNIGHTRIDER 0x004a1be0
void CUnkScaledPoint::Unk0x004a1be0(CDaviSettingInfo* p_setting)
{
    float x;
    float y;
    int count = p_setting->Unk0x004dd910();
    if (count > 0) {
        x = reinterpret_cast<CUnk0x004dd880*>(p_setting)->Unk0x004dd8b0(0) * 0.01f;
    }
    if (count > 1) {
        y = reinterpret_cast<CUnk0x004dd880*>(p_setting)->Unk0x004dd8b0(1) * 0.01f;
    }
    SetSize(x, y);
    m_sizes[0] = x;
    m_sizes[2] = x;
    m_sizes[4] = x;
    m_sizes[1] = y;
    m_sizes[3] = y;
    m_sizes[5] = y;
}

float Unk0x004de9a0(float p_from, float p_to);

struct CUnkTimerData {
    char m_unk0x00[0x0c];
    float m_length; // 0x0c
    char m_unk0x10;
    bool m_random; // 0x11
    char m_unk0x12; // 0x12
    char m_unk0x13; // 0x13
    int m_seed;     // 0x14
    float m_start;  // 0x18
};

class CUnkPowered {
public:
    void Unk0x004b83d0(float p_time); // effect_updates.cpp

    int m_unk0x00;
    int m_unk0x04;
    CUnkTimerData* m_data; // 0x08
    char m_unk0x0c[0x14 - 0x0c];
    float m_time; // 0x14
    char m_unk0x18;
    char m_unk0x19;
};

class CUnkPoweredTimer : public CUnkPowered {
public:
    void Unk0x004b8360();
};

// FUNCTION: KNIGHTRIDER 0x004b8360
void CUnkPoweredTimer::Unk0x004b8360()
{
    CUnkTimerData* data = m_data;
    m_unk0x19 = data->m_unk0x13;
    m_unk0x18 = data->m_unk0x12;
    float time = data->m_start;
    if (data->m_random) {
        srand(data->m_seed);
        time += Unk0x004de9a0(0.0f, data->m_length);
        while (time > data->m_length) {
            time -= data->m_length;
        }
    }
    m_time = time;
    Unk0x004b83d0(0.0f);
}
