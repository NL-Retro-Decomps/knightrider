// The sounds of the menus by name: one that plays on, one for a click and how far a fade has come. The names are
// ours.

#include "checked_list.h"
#include "davi_string.h"

#include <string.h>

#pragma auto_inline(off)

class CUnkFormSound {
public:
    void Unk0x004d36b0();
    void Unk0x004d3680(bool p_unk);
};

struct CUnkFormSoundBank {
    char m_unk0x00[0x1c];
    CheckedList<CUnkFormSound*> m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

class CUnk0x004e8470 {
public:
    void* Unk0x004e8470(const DaviString& p_name); // name_lookups.cpp
};

struct CUnkNamedSound {
    int m_unk0x00;
    int m_index; // 0x04
};

class CUnkScriptSpeaker {
public:
    CUnkScriptSpeaker();

    char m_unk0x00[0x38];
    float m_fade; // 0x38
    char m_unk0x3c[0x50 - 0x3c];
};

extern CUnkScriptSpeaker* g_unk0x0065bbf0;

inline CUnkScriptSpeaker* Unk0x0065bbf0Speaker()
{
    if (!g_unk0x0065bbf0) {
        g_unk0x0065bbf0 = new CUnkScriptSpeaker;
    }
    return g_unk0x0065bbf0;
}

inline CUnkNamedSound* Unk0x0065bbf0Sound(const DaviString& p_name)
{
    return static_cast<CUnkNamedSound*>(
        reinterpret_cast<CUnk0x004e8470*>(Unk0x0065bbf0Speaker())->Unk0x004e8470(p_name));
}

inline CUnkFormSound* Unk0x0065b5f4Sound(int p_index)
{
    return reinterpret_cast<CUnkFormSoundBank*>(g_unk0x0065b5f4)->m_sounds[p_index];
}

struct CUnkWordText {
    unsigned short m_refs;
    unsigned short m_length; // 0x02
};

class CUnkMenuSounds {
public:
    bool Unk0x0053b7a0(const DaviString& p_name);
    bool Unk0x0053b820(const DaviString& p_name);
    void Unk0x0053b8a0(const DaviString& p_name);

    char m_unk0x00[0x08];
    DaviString m_played; // 0x08
    DaviString m_clicked; // 0x0c
};

struct CUnkTextRecord;

struct CUnkSourceHandle {
    CUnkSourceHandle(int p_index) : m_index(p_index) {}

    int m_index;
};

class CUnkSources {
public:
    CUnkSourceHandle Unk0x004d2c10(const CUnkTextRecord& p_record, bool p_first,
                                   bool p_second); // table_counts_and_sources.cpp
};

class CUnkSoundStarter {
public:
    CUnkSourceHandle Unk0x00415a60(const DaviString& p_name);
};

// Makes a source for the sound of that name; -1 when there is no such sound.
// Does not match yet: the original keeps the -1 in a register.
// FUNCTION: KNIGHTRIDER 0x00415a60
CUnkSourceHandle CUnkSoundStarter::Unk0x00415a60(const DaviString& p_name)
{
    CUnkSourceHandle none(-1);
    CUnkNamedSound* sound = Unk0x0065bbf0Sound(p_name);
    if (sound) {
        const char* entry = reinterpret_cast<const char*>(Unk0x0065b5f4Sound(sound->m_index));
        return reinterpret_cast<CUnkSources*>(g_unk0x0065b5f4)
            ->Unk0x004d2c10(*reinterpret_cast<const CUnkTextRecord*>(entry + 4), false, false);
    }
    return none;
}

// FUNCTION: KNIGHTRIDER 0x0053b7a0
bool CUnkMenuSounds::Unk0x0053b7a0(const DaviString& p_name)
{
    CUnkNamedSound* sound = Unk0x0065bbf0Sound(p_name);
    if (!sound) {
        return false;
    }
    int index = sound->m_index;
    Unk0x0065b5f4Sound(index)->Unk0x004d36b0();
    Unk0x0065b5f4Sound(index)->Unk0x004d3680(0);
    m_played = p_name;
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0053b820
bool CUnkMenuSounds::Unk0x0053b820(const DaviString& p_name)
{
    bool done = false;
    CUnkNamedSound* sound = Unk0x0065bbf0Sound(p_name);
    if (sound) {
        int index = sound->m_index;
        Unk0x0065b5f4Sound(index)->Unk0x004d36b0();
        Unk0x0065b5f4Sound(index)->Unk0x004d3680(1);
        m_clicked = p_name;
        done = true;
    }
    return done;
}

// FUNCTION: KNIGHTRIDER 0x0053b8a0
void CUnkMenuSounds::Unk0x0053b8a0(const DaviString& p_name)
{
    CUnkNamedSound* sound = Unk0x0065bbf0Sound(m_clicked);
    if (sound) {
        Unk0x0065b5f4Sound(sound->m_index)->Unk0x004d36b0();
    }
    m_clicked = "";
}

// The same object as CUnkMenuSounds, under the name the forms use.
class CUnkFormSlider {
public:
    const char* Unk0x0053b940(int p_sound);
    bool Unk0x0053b900(const DaviString& p_name);
    bool Unk0x0053ba40(int p_sound);
    bool Unk0x0053ba00(int p_unk);
    void Unk0x0053b9e0();
    void Unk0x0053baa0(float p_value); // method_forwards2.cpp

    char m_unk0x00[0x0c];
    DaviString m_clicked; // 0x0c
};

class CUnkFade {
public:
    float Unk0x0053bb40();
    void Unk0x0053bbe0(float p_to, float p_time, float p_duration);
    void Unk0x0053bc20(float p_time);

    char m_unk0x00[0x0c];
    CUnkWordText* m_name; // 0x0c
    float m_to;           // 0x10
    float m_from;         // 0x14
    float m_duration;     // 0x18
    bool m_fading;        // 0x1c
    float m_started;      // 0x20
};

// FUNCTION: KNIGHTRIDER 0x0053bb40
float CUnkFade::Unk0x0053bb40()
{
    return Unk0x0065bbf0Speaker()->m_fade;
}

// FUNCTION: KNIGHTRIDER 0x0053bbe0
void CUnkFade::Unk0x0053bbe0(float p_to, float p_time, float p_duration)
{
    if (m_name->m_length > 0) {
        m_to = p_to;
        m_from = Unk0x0053bb40();
        m_duration = p_duration;
        m_started = p_time;
        m_fading = true;
    }
}

// FUNCTION: KNIGHTRIDER 0x0053bc20
void CUnkFade::Unk0x0053bc20(float p_time)
{
    if (m_name->m_length > 0 && m_fading) {
        float passed = p_time - m_started;
        if (passed >= 0.0f) {
            if (passed > m_duration) {
                passed = m_duration;
                m_fading = false;
            }
            reinterpret_cast<CUnkFormSlider*>(this)->Unk0x0053baa0(passed / m_duration * (m_to - m_from) + m_from);
        }
    }
}

// The names of the menu sounds, in the order of their numbers.
// GLOBAL: KNIGHTRIDER 0x0064539c
const char* g_unk0x0064539c[16];

// FUNCTION: KNIGHTRIDER 0x0053b900
bool CUnkFormSlider::Unk0x0053b900(const DaviString& p_name)
{
    const char* text = p_name.Text();
    int order = _strcmpi(m_clicked.Text(), text);
    return order == 0 && m_clicked.Length() > order;
}

// An inline function, so that its static has a symbol reccmp can pair.
inline DaviString& LastName()
{
    static DaviString name;
    return name;
}

// The name that was asked for last and its guard.
// GLOBAL: KNIGHTRIDER 0x0065c3e4
// ?name@?1??LastName@@YAAAVDaviString@@XZ@4V2@A

// GLOBAL: KNIGHTRIDER 0x0065c3c8
// ??_B?1??LastName@@YAAAVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x0053b990
// ?name@?1??LastName@@YAAAVDaviString@@XZ@$AV1@A

// FUNCTION: KNIGHTRIDER 0x0053b940
const char* CUnkFormSlider::Unk0x0053b940(int p_sound)
{
    DaviString& name = LastName();
    name = g_unk0x0064539c[p_sound];
    return name.Text();
}

// FUNCTION: KNIGHTRIDER 0x0053b9e0
void CUnkFormSlider::Unk0x0053b9e0()
{
    reinterpret_cast<CUnkMenuSounds*>(this)->Unk0x0053b8a0(m_clicked);
}

// FUNCTION: KNIGHTRIDER 0x0053ba00
bool CUnkFormSlider::Unk0x0053ba00(int p_unk)
{
    return reinterpret_cast<CUnkMenuSounds*>(this)->Unk0x0053b820(Unk0x0053b940(0xd));
}

// FUNCTION: KNIGHTRIDER 0x0053ba40
bool CUnkFormSlider::Unk0x0053ba40(int p_sound)
{
    if (p_sound >= 0xc && p_sound <= 0xf) {
        p_sound = 0xd;
    }
    return Unk0x0053b900(Unk0x0053b940(p_sound));
}
