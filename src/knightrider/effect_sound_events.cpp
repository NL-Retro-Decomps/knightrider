// What two effects do when they are sent a word. CEffectAnimatedSound is the game's name (from its RTTI), the others
// are ours.

#include "davi_string.h"

#include <string.h>

bool Unk0x004b7ec0(bool p_value, const DaviString& p_word); // leaf_methods_three.cpp

class CUnkToggledParts {
public:
    const DaviString& Unk0x004e9960(int p_b);
};

class CEffect {
public:
    void Unk0x004e9050(bool p_on, bool p_children); // scene_object_casts.cpp
};

class CDaviGameObject {
public:
    void Unk0x004b7570(void* p_from, const DaviString& p_text); // scene_children.cpp
};

class CUnk0x004eaa50 {
public:
    void Unk0x004eaa50();
};

class CEffectAnimatedSound {
public:
    void Unk0x004ebba0(); // effect_sound_placing.cpp
    void Unk0x004ebcb0(void* p_from, int p_event);

    char m_unk0x00[0xc4];
    bool m_on; // 0xc4
    char m_unk0xc5[0xd4 - 0xc5];
    int m_sound; // 0xd4
    bool m_loop; // 0xd8
    int m_unk0xdc;
    float m_passed; // 0xe0
};

class CUnkFormSound {
public:
    void Unk0x004d3680(int p_unk);
    void Unk0x004d36b0(); // window_button_handlers.cpp
};

struct CUnkSoundList {
    char m_unk0x00[0x1c];
    CUnkFormSound** m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // car_settings.cpp

class CUnkSwitchedEffect {
public:
    void Unk0x004ea530(void* p_from, int p_event);

    char m_unk0x00[0xc4];
    bool m_on; // 0xc4
    char m_unk0xc5[0xe4 - 0xc5];
    int m_mode; // 0xe4
};

// FUNCTION: KNIGHTRIDER 0x004ea530
void CUnkSwitchedEffect::Unk0x004ea530(void* p_from, int p_event)
{
    const DaviString& word = reinterpret_cast<CUnkToggledParts*>(this)->Unk0x004e9960(p_event);
    bool on = (m_mode == 0 || m_mode == 1) && m_on;
    if (Unk0x004b7ec0(on, word)) {
        reinterpret_cast<CEffect*>(this)->Unk0x004e9050(!on, false);
    }
    else if (!_strcmpi(word.Text(), "RESET")) {
        reinterpret_cast<CUnk0x004eaa50*>(this)->Unk0x004eaa50();
    }
    reinterpret_cast<CDaviGameObject*>(this)->Unk0x004b7570(p_from, word);
}

// Does not match yet: the loop flag is pushed as a byte, so 0x004d3680 LIKELY takes a bool.
// FUNCTION: KNIGHTRIDER 0x004ebcb0
void CEffectAnimatedSound::Unk0x004ebcb0(void* p_from, int p_event)
{
    const DaviString& word = reinterpret_cast<CUnkToggledParts*>(this)->Unk0x004e9960(p_event);
    bool on = m_on;
    if (m_sound != -1 && Unk0x004b7ec0(on, word)) {
        CUnkFormSound* sound = reinterpret_cast<CUnkSoundList*>(g_unk0x0065b5f4)->m_sounds[m_sound];
        bool play = !on;
        if (play) {
            Unk0x004ebba0();
            sound->Unk0x004d3680(m_loop);
            m_passed = 0.0f;
        }
        else {
            sound->Unk0x004d36b0();
        }
        reinterpret_cast<CEffect*>(this)->Unk0x004e9050(play, false);
    }
    reinterpret_cast<CDaviGameObject*>(this)->Unk0x004b7570(p_from, word);
}
