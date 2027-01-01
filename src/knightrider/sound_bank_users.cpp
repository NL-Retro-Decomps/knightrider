// Functions that start sounds of the sound bank. Names with Unk in them, the members and the functions are ours.

#include "davi_string.h"

struct CUnkSoundHandle {
    int m_sound;

    CUnkSoundHandle() {}
    CUnkSoundHandle(const CUnkSoundHandle& p_other) : m_sound(p_other.m_sound) {}
    CUnkSoundHandle(int p_sound) : m_sound(p_sound) {}
};

class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value);

    void* m_unk0x00;
};

class CUnkFormSound {
public:
    void Unk0x004d3680(int p_unk);
};

class CUnk0x004d2870 {
public:
    CUnkSoundHandle Unk0x004d2b60(const DaviString& p_name, int p_loop, int p_unk); // sound_settings.cpp
    CUnkSoundHandle Unk0x004d2ba0(const DaviString& p_name, void* p_owner, int p_unk);
    CUnkSoundHandle Unk0x004d2be0(const DaviString& p_name);

    char m_unk0x00[0x1c];
    CUnkFormSound** m_sounds; // 0x1c
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

#pragma auto_inline(off)
struct CUnkTextRecord;

struct CUnkSoundNumber {
    CUnkSoundNumber(int p_value) : m_value(p_value) {}

    int m_value;
};

class CUnkMusicSources {
public:
    CUnkSoundNumber Unk0x004d2de0(const CUnkTextRecord& p_record); // sound_source_creator.cpp
};

struct CUnkNamedRecord;

class CUnkNamedRecords {
public:
    CUnkNamedRecord* Unk0x004d4480(const DaviString& p_name) const; // leaf_methods_three.cpp
};

// FUNCTION: KNIGHTRIDER 0x004d2be0
CUnkSoundHandle CUnk0x004d2870::Unk0x004d2be0(const DaviString& p_name)
{
    const CUnkTextRecord* record = reinterpret_cast<CUnkTextRecord*>(
        reinterpret_cast<CUnkNamedRecords*>(reinterpret_cast<char*>(this) + 4)->Unk0x004d4480(p_name));
    return CUnkSoundHandle(reinterpret_cast<CUnkMusicSources*>(this)->Unk0x004d2de0(*record).m_value);
}
#pragma auto_inline(on)

class CUnkSoundStarter {
public:
    CUnkSoundHandle Unk0x004e82e0(const DaviString& p_name, int p_kind);
    bool Unk0x004d5390(
        const DaviString& p_pcm, const DaviString& p_vag, int p_effects, bool p_flat, void** p_owner);

    char m_unk0x00[0x18];
    int m_sound; // 0x18
};

// Starts a sound of one of three kinds.
// Does not match yet: the handle is copied out through other registers.
// FUNCTION: KNIGHTRIDER 0x004e82e0
CUnkSoundHandle CUnkSoundStarter::Unk0x004e82e0(const DaviString& p_name, int p_kind)
{
    CUnkSoundHandle none;
    none.m_sound = -1;
    switch (p_kind) {
    case 2:
        return g_unk0x0065b5f4->Unk0x004d2be0(p_name);
    case 1: {
        CUnk0x004d2870* bank = g_unk0x0065b5f4;
        return bank->Unk0x004d2ba0(p_name, CUnk0x004cbf90(0).m_unk0x00, 0);
    }
    case 0:
        return g_unk0x0065b5f4->Unk0x004d2b60(p_name, 0, 0);
    }
    return none;
}

// Makes the sound of a layer of an engine: 0x004d5480 passes the values of "SoundNamePCM" and "SoundNameVAG".
// CONFIRMED: with p_flat it is a CSndSource2d (0x004d2b60, 0x004d2c10 and 0x004d3740, which writes the table 0x006139bc),
// else a CSndSource3d (0x004d2ba0, 0x004d2cf0 and 0x004d3a00, table 0x00613a24), which gets the owner.
// FUNCTION: KNIGHTRIDER 0x004d5390
bool CUnkSoundStarter::Unk0x004d5390(
    const DaviString& p_pcm, const DaviString& p_vag, int p_effects, bool p_flat, void** p_owner)
{
    DaviString name;
    // Only the low byte of the flag is tested; all of it is passed on.
    if (static_cast<char>(p_effects)) {
        name = p_pcm;
    }
    else {
        name = p_vag;
    }
    if (p_flat) {
        m_sound = g_unk0x0065b5f4->Unk0x004d2b60(name, p_effects, 0).m_sound;
        return true;
    }
    m_sound = g_unk0x0065b5f4->Unk0x004d2ba0(name, *p_owner, 0).m_sound;
    return true;
}

extern const float g_unk0x0060f548;

#define SOUND(index) g_unk0x0065b5f4->m_sounds[index]

class CUnkCountdownSounds {
public:
    void Unk0x004356b0();

    char m_unk0x00[0x38];
    float m_hurryFrom;  // 0x38
    float m_tickFrom;   // 0x3c
    char m_unk0x40[0x50 - 0x40];
    int m_tick;    // 0x50
    int m_hurryUp; // 0x54
    int m_time;    // 0x58
};

// The sounds of a countdown that is running out.
// Does not match yet: the last sound is read through other registers.
// FUNCTION: KNIGHTRIDER 0x004356b0
void CUnkCountdownSounds::Unk0x004356b0()
{
    float time = static_cast<float>(m_time);
    if (time < m_hurryFrom && time >= m_tickFrom) {
        if (m_hurryUp == -1) {
            m_hurryUp = g_unk0x0065b5f4->Unk0x004d2b60("HurryUp", 0, 0).m_sound;
        }
        SOUND(m_hurryUp)->Unk0x004d3680(0);
    }
    if (m_tickFrom < g_unk0x0060f548 && static_cast<int>(m_hurryFrom) != static_cast<int>(m_tickFrom)) {
        if (m_tick == -1) {
            m_tick = g_unk0x0065b5f4->Unk0x004d2b60("TimeTick", 0, 0).m_sound;
        }
        SOUND(m_tick)->Unk0x004d3680(0);
    }
}
