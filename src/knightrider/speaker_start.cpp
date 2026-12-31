// Letting the speaker of the scripts talk. All names are ours.

#include "read_value.h"

class CUnk0x00413ef0 {
public:
    char Unk0x00413ef0(); // trivial_methods.cpp
};

class CUnkScriptSpeaker {
public:
    CUnkScriptSpeaker();

    char m_unk0x00[0x50];
};

class CUnkVolumes {
public:
    void Unk0x004e8910(float p_time); // menu_sound_settings.cpp
};

class CUnkSpoken {
public:
    void Unk0x004d2fa0(int p_value); // tiny_calls2.cpp
};

typedef void (CUnkSpoken::*CUnkSpokenTime)(float); // how it is called here

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // small_calls.cpp
extern CUnkScriptSpeaker* g_unk0x0065bbf0;

struct CUnkSpokenLine {
    int m_unk0x00;
    float m_time; // 0x04
};

class CUnkSpeakerStart {
public:
    void Unk0x00413f10(const CUnkSpokenLine* p_line);
};

// FUNCTION: KNIGHTRIDER 0x00413f10
void CUnkSpeakerStart::Unk0x00413f10(const CUnkSpokenLine* p_line)
{
    if (reinterpret_cast<CUnk0x00413ef0*>(this)->Unk0x00413ef0()) {
        float time = p_line->m_time;
        if (!g_unk0x0065bbf0) {
            g_unk0x0065bbf0 = new CUnkScriptSpeaker;
        }
        reinterpret_cast<CUnkVolumes*>(g_unk0x0065bbf0)->Unk0x004e8910(time);
        (reinterpret_cast<CUnkSpoken*>(g_unk0x0065b5f4)
             ->*reinterpret_cast<CUnkSpokenTime>(&CUnkSpoken::Unk0x004d2fa0))(ReadValue(p_line->m_time));
    }
}
