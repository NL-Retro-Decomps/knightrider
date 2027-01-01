// What a playing voice is told (volume, place and the like), and the sounds of a list. CVoice2d, CVoice3d and
// CSndSource3d are the game's names (from its RTTI); the other names and all members are ours. The sound library is
// reached through one pointer (deleting_destructors.cpp declares it); what it takes differs by call.

#include "davi_string.h"

#pragma auto_inline(off)

extern void(__stdcall* g_unk0x006adec0)(void*);

typedef void(__stdcall* CUnkSoundCall1)(int);
typedef void(__stdcall* CUnkSoundCall2)(int, int);
typedef void(__stdcall* CUnkSoundCallF)(int, float);
typedef void(__stdcall* CUnkSoundCall3)(int, int, int);
typedef void(__stdcall* CUnkSoundCallRange)(int, float, float);
typedef void(__stdcall* CUnkSoundCallVector)(int, int, int, int);
typedef void(__stdcall* CUnkSoundCallPlace)(int, float, float, float);
typedef int(__stdcall* CUnkSoundLoad1)(const char*);
typedef int(__stdcall* CUnkSoundLoad2)(const char*, int);

extern const float g_unk0x0060e420; // 1.0

#define SOUND_CALL(type) (reinterpret_cast<type>(g_unk0x006adec0))

struct CUnkTriple {
    int x;
    int y;
    int z;
};

struct CUnkFloatTriple {
    float x;
    float y;
    float z;
};

struct CUnkVoiceOwner {
    char m_unk0x00[0x1c];
    int m_rate; // 0x1c
};

class CUnkVoiceFactory {
public:
    void Unk0x004d7aa0(int p_handle);
    void Unk0x004d7ab0(int p_handle);
};

struct CUnkSoundBank;
CUnkSoundBank* Unk0x004d6cc0();

inline CUnkVoiceFactory* Voices()
{
    return reinterpret_cast<CUnkVoiceFactory*>(reinterpret_cast<char*>(Unk0x004d6cc0()) + 0x268);
}

class CUnkRankedList {
public:
    void* Unk0x004d7a20(int p_rank); // vehicle_noises.cpp
    void* Unk0x004d7a60(int p_priority, float p_time); // vehicle_noises.cpp
};

inline CUnkRankedList* Ranks()
{
    return reinterpret_cast<CUnkRankedList*>(reinterpret_cast<char*>(Unk0x004d6cc0()) + 0x268);
}

// The sound that a voice plays, as far as its samples are used here.
struct CUnkVoiceSample {
    char m_unk0x00[0x08];
    int m_data;     // 0x08
    char m_unk0x0c[4];
    int m_type;     // 0x10
    char m_unk0x14[4];
    int m_size;     // 0x18
};

typedef void(__stdcall* CUnkSoundCall5)(int, int, int, int, int);

class CVoiceMusic {
public:
    void Unk0x004d8760(bool p_loop);

    int m_unk0x00;
    CUnkVoiceSample* m_sample; // 0x04
    int m_rank;                // 0x08
    bool m_playing;            // 0x0c
    bool m_loop;               // 0x0d
    char m_unk0x0e[0x1c - 0x0e];
    int m_handle; // 0x1c
};

extern int(__stdcall* g_unk0x0060e1e4)(int);

class CVoice2d {
public:
    virtual ~CVoice2d();
    virtual void V04(); // vtable+0x04: the deleting destructor slot
    virtual void Unk0x004d8070(int p_value); // vtable+0x08
    virtual void Unk0x004d7fa0(bool p_loop); // vtable+0x0c
    virtual void Unk0x004d8090(int p_volume);
    virtual void Unk0x004d8030();            // vtable+0x14
    virtual void Unk0x004d80c0(int p_unk); // vtable+0x18

    CUnkVoiceOwner* m_owner; // 0x04
    int m_rank;      // 0x08
    bool m_playing; // 0x0c
    bool m_loop;    // 0x0d
    char m_unk0x0e[0x1c - 0x0e];
    int m_handle; // 0x1c
};

class CUnkCornerWatcher {
public:
    float Unk0x004d8420(); // corner_direction.cpp
};

class CUnkPlayingVoice {
public:
    void Unk0x004d7e70(int p_volume); // sound_sources_and_lookups.cpp
    void Unk0x004d7eb0(int p_volume); // sound_sources_and_lookups.cpp
};

// What the sound library wants to know of a sample. LIKELY: 0x004d81f0 hands it to a call with two arguments, and the
// program imports _AIL_set_3D_sample_info@8 from mss32.dll. The names of the members are SPECULATIVE.
struct CUnkSampleInfo {
    int m_format;     // 0x00
    int m_data;       // 0x04
    int m_length;     // 0x08
    int m_rate;       // 0x0c
    int m_bits;       // 0x10
    int m_channels;   // 0x14
    int m_samples;    // 0x18
    int m_blockSize;  // 0x1c
    int m_unk0x20;
};

struct CUnkVoiceSound {
    char m_unk0x00[0x08];
    int m_data; // 0x08
    char m_unk0x0c[0x18 - 0x0c];
    int m_length;   // 0x18
    int m_rate;     // 0x1c
    int m_bits;     // 0x20
    int m_channels; // 0x24
};

class CVoice3d {
public:
    float Distance() { return reinterpret_cast<CUnkCornerWatcher*>(this)->Unk0x004d8420(); }
    void TellAll()
    {
        reinterpret_cast<CUnkPlayingVoice*>(this)->Unk0x004d7e70(m_volume);
        Unk0x004d85b0(m_unk0x50, m_unk0x54);
        Unk0x004d85e0(m_unk0x20);
        Unk0x004d8620(m_place);
        reinterpret_cast<CUnkPlayingVoice*>(this)->Unk0x004d7eb0(m_unk0x18);
    }

    void Unk0x004d81f0(bool p_loop);
    void Unk0x004d8370();
    void Unk0x004d83b0(int p_value);
    void Unk0x004d83d0(int p_volume);
    void Unk0x004d8400(int p_volume);
    void Unk0x004d85b0(float p_min, float p_max);
    void Unk0x004d85e0(const CUnkTriple& p_value);
    void Unk0x004d8620(const CUnkFloatTriple& p_place);

    int m_unk0x00;
    CUnkVoiceOwner* m_owner; // 0x04
    int m_rank;     // 0x08
    bool m_playing; // 0x0c
    bool m_loop;    // 0x0d
    int m_volume;   // 0x10
    char m_unk0x14[4];
    int m_unk0x18;
    int m_handle; // 0x1c
    CUnkTriple m_unk0x20;
    CUnkFloatTriple m_place; // 0x2c
    char m_unk0x38[0x50 - 0x38];
    float m_unk0x50;
    float m_unk0x54;
    float m_distance; // 0x58
};

// FUNCTION: KNIGHTRIDER 0x004d7aa0
void CUnkVoiceFactory::Unk0x004d7aa0(int p_handle)
{
    SOUND_CALL(CUnkSoundCall1)(p_handle);
}

// FUNCTION: KNIGHTRIDER 0x004d7ab0
void CUnkVoiceFactory::Unk0x004d7ab0(int p_handle)
{
    SOUND_CALL(CUnkSoundCall1)(p_handle);
}

// FUNCTION: KNIGHTRIDER 0x004d8030
void CVoice2d::Unk0x004d8030()
{
    if (m_handle) {
        SOUND_CALL(CUnkSoundCall1)(m_handle);
        Voices()->Unk0x004d7aa0(m_handle);
        m_handle = 0;
    }
    m_playing = false;
}

// FUNCTION: KNIGHTRIDER 0x004d8070
void CVoice2d::Unk0x004d8070(int p_value)
{
    if (m_handle) {
        SOUND_CALL(CUnkSoundCall2)(m_handle, p_value);
    }
}

// FUNCTION: KNIGHTRIDER 0x004d8090
void CVoice2d::Unk0x004d8090(int p_volume)
{
    int handle = m_handle;
    if (handle) {
        SOUND_CALL(CUnkSoundCall2)(handle, static_cast<int>((p_volume * (1.0f / 127.0f) + g_unk0x0060e420) * m_owner->m_rate));
    }
}

// FUNCTION: KNIGHTRIDER 0x004d80c0 // name guessed
void CVoice2d::Unk0x004d80c0(int p_unk)
{
    if (m_playing) {
        int(__stdcall* status)(int) = g_unk0x0060e1e4;
        if (!m_handle || status(m_handle) != 4) {
            if (m_loop) {
                Unk0x004d7fa0(m_loop);
            }
            else {
                Unk0x004d8030();
            }
        }
        if (status(m_handle) == 2) {
            m_playing = false;
        }
    }
}

// Starts the sound when the listener is near enough.
// FUNCTION: KNIGHTRIDER 0x004d81f0
void CVoice3d::Unk0x004d81f0(bool p_loop)
{
    m_distance = Distance();
    if (!m_handle && m_distance < m_unk0x54) {
        m_handle = reinterpret_cast<int>(Ranks()->Unk0x004d7a60(m_rank, Distance()));
        if (m_handle) {
            const CUnkVoiceSound* sound = reinterpret_cast<const CUnkVoiceSound*>(m_owner);
            CUnkSampleInfo info;
            info.m_format = 1;
            info.m_data = sound->m_data;
            info.m_length = sound->m_length;
            info.m_rate = sound->m_rate;
            info.m_bits = sound->m_bits;
            info.m_channels = sound->m_channels;
            info.m_samples = 0;
            info.m_blockSize = 0;
            SOUND_CALL(CUnkSoundCall2)(m_handle, reinterpret_cast<int>(&info));
            SOUND_CALL(CUnkSoundCall2)(m_handle, !p_loop);
            TellAll();
            SOUND_CALL(CUnkSoundCall1)(m_handle);
        }
    }
    if (m_handle) {
        TellAll();
    }
    m_loop = p_loop;
    if ((p_loop || m_handle) && m_distance < m_unk0x54) {
        m_playing = true;
    }
    else {
        m_playing = false;
    }
}

// FUNCTION: KNIGHTRIDER 0x004d8370
void CVoice3d::Unk0x004d8370()
{
    if (m_handle) {
        SOUND_CALL(CUnkSoundCall1)(m_handle);
        Voices()->Unk0x004d7ab0(m_handle);
        m_handle = 0;
    }
    m_playing = false;
}

// FUNCTION: KNIGHTRIDER 0x004d83b0
void CVoice3d::Unk0x004d83b0(int p_value)
{
    if (m_handle) {
        SOUND_CALL(CUnkSoundCall2)(m_handle, p_value);
    }
}

// FUNCTION: KNIGHTRIDER 0x004d83d0
void CVoice3d::Unk0x004d83d0(int p_volume)
{
    int handle = m_handle;
    if (handle) {
        SOUND_CALL(CUnkSoundCall2)(handle, static_cast<int>((p_volume * (1.0f / 127.0f) + g_unk0x0060e420) * m_owner->m_rate));
    }
}

// FUNCTION: KNIGHTRIDER 0x004d8400
void CVoice3d::Unk0x004d8400(int p_volume)
{
    if (m_handle) {
        SOUND_CALL(CUnkSoundCallF)(m_handle, p_volume * (1.0f / 127.0f));
    }
}

// FUNCTION: KNIGHTRIDER 0x004d85b0
void CVoice3d::Unk0x004d85b0(float p_min, float p_max)
{
    m_unk0x50 = p_min;
    m_unk0x54 = p_max;
    if (m_handle) {
        SOUND_CALL(CUnkSoundCallRange)(m_handle, p_max, p_min);
    }
}

// FUNCTION: KNIGHTRIDER 0x004d85e0
void CVoice3d::Unk0x004d85e0(const CUnkTriple& p_value)
{
    if (m_handle) {
        SOUND_CALL(CUnkSoundCallVector)(m_handle, p_value.x, p_value.y, p_value.z);
    }
    m_unk0x20 = p_value;
}

// FUNCTION: KNIGHTRIDER 0x004d8620
void CVoice3d::Unk0x004d8620(const CUnkFloatTriple& p_place)
{
    if (m_handle) {
        SOUND_CALL(CUnkSoundCallPlace)(m_handle, p_place.x * 0.001f, p_place.y * 0.001f, p_place.z * 0.001f);
    }
    m_place = p_place;
}

class CUnkSoundPair {
public:
    void Unk0x004d9020();

    char m_unk0x00[8];
    int m_first; // 0x08
    DaviString m_name; // 0x0c
    char m_unk0x10[8];
    int m_second; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004d9020
void CUnkSoundPair::Unk0x004d9020()
{
    m_first = SOUND_CALL(CUnkSoundLoad2)(m_name.Text(), 0);
    m_second = SOUND_CALL(CUnkSoundLoad1)(m_name.Text());
}

class CSndSource3d {
public:
    void Unk0x004d4340(const CUnkTriple& p_value);
    void Unk0x004d43d0(const CUnkTriple& p_value);
    void Unk0x004d3c50();
    void Unk0x004d3fb0();

    char m_unk0x00[0x4c];
    CUnkTriple m_unk0x4c;
    char m_unk0x58[0x70 - 0x58];
    CUnkTriple m_unk0x70;
};

// STUB: KNIGHTRIDER 0x004d3c50
void CSndSource3d::Unk0x004d3c50()
{
}

// STUB: KNIGHTRIDER 0x004d3fb0
void CSndSource3d::Unk0x004d3fb0()
{
}

// FUNCTION: KNIGHTRIDER 0x004d4340
void CSndSource3d::Unk0x004d4340(const CUnkTriple& p_value)
{
    m_unk0x4c = p_value;
    Unk0x004d3c50();
}

// FUNCTION: KNIGHTRIDER 0x004d43d0
void CSndSource3d::Unk0x004d43d0(const CUnkTriple& p_value)
{
    m_unk0x70 = p_value;
    Unk0x004d3fb0();
}

class CUnkFormSound {
public:
    void Unk0x004d3590(int p_unk);
    void Unk0x004d3680(int p_unk);
    void Unk0x004d36b0();
};

struct CUnkPlayedSounds {
    char m_unk0x00[0x1c];
    CUnkFormSound** m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

inline CUnkFormSound* Sound(int p_index)
{
    return reinterpret_cast<CUnkPlayedSounds*>(g_unk0x0065b5f4)->m_sounds[p_index];
}

class CUnkBankUser {
public:
    bool Unk0x004d3700(); // leaf_methods_lookups.cpp
};

class CUnkListedSound {
public:
    void Unk0x004d5b20();
    void Unk0x004d5b60();
    void Unk0x004d5430(bool p_on);

    char m_unk0x00[0x18];
    int m_index;    // 0x18
    bool m_used;    // 0x1c
    bool m_started; // 0x1d
    char m_unk0x1e[2];
};

class CUnkPair0x004d35a0 {
public:
    void Unk0x004d35a0(); // tiny_calls2.cpp
};

// FUNCTION: KNIGHTRIDER 0x004d3590
void CUnkFormSound::Unk0x004d3590(int p_unk)
{
    reinterpret_cast<int*>(this)[0x38 / 4] = p_unk;
    reinterpret_cast<CUnkPair0x004d35a0*>(this)->Unk0x004d35a0();
}

// FUNCTION: KNIGHTRIDER 0x004d5430
void CUnkListedSound::Unk0x004d5430(bool p_on)
{
    if (!p_on) {
        bool started = m_started;
        Unk0x004d5b60();
        m_started = started;
    }
    else if (m_started && !reinterpret_cast<CUnkBankUser*>(Sound(m_index))->Unk0x004d3700()) {
        Unk0x004d5b20();
    }
}

// FUNCTION: KNIGHTRIDER 0x004d5b20
void CUnkListedSound::Unk0x004d5b20()
{
    if (m_used) {
        CUnkFormSound* sound = Sound(m_index);
        sound->Unk0x004d3590(0);
        sound->Unk0x004d3680(1);
    }
    m_started = true;
}

// FUNCTION: KNIGHTRIDER 0x004d5b60
void CUnkListedSound::Unk0x004d5b60()
{
    Sound(m_index)->Unk0x004d36b0();
    m_started = false;
}

class CUnkSoundList {
public:
    void Unk0x004d62d0();
    void Unk0x004d63b0(bool p_on);

    CUnkListedSound* m_items; // 0x00
    int m_count;              // 0x04
    char m_unk0x08[0x34 - 0x08];
    void* m_bank; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x004d62d0
void CUnkSoundList::Unk0x004d62d0()
{
    if (m_bank) {
        for (int i = 0; i < m_count; i++) {
            m_items[i].Unk0x004d5b20();
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x004d63b0
void CUnkSoundList::Unk0x004d63b0(bool p_on)
{
    if (m_bank) {
        for (int i = 0; i < m_count; i++) {
            m_items[i].Unk0x004d5430(p_on);
        }
    }
}

class CUnkPlayingPart {
public:
    virtual void V0();
    virtual void V1();
    virtual void SetVolume(int p_volume); // vtable+0x08

    void Unk0x004d7ec0();

    char m_unk0x04[0x18 - 4];
    int m_volume; // 0x18
};

class CUnkPlayingParts {
public:
    void Unk0x004d7d90(int p_value);

    char m_unk0x00[0x1c];
    CUnkPlayingPart** m_items; // 0x1c
    int m_count;               // 0x20
    int m_unk0x24;
    int m_value; // 0x28
};

// FUNCTION: KNIGHTRIDER 0x004d7ec0
void CUnkPlayingPart::Unk0x004d7ec0()
{
    int master = *reinterpret_cast<int*>(reinterpret_cast<char*>(Unk0x004d6cc0()) + 0x290);
    SetVolume(m_volume * master / 127);
}

// FUNCTION: KNIGHTRIDER 0x004d7d90
void CUnkPlayingParts::Unk0x004d7d90(int p_value)
{
    m_value = p_value;
    for (int i = 0; i < m_count; i++) {
        m_items[i]->Unk0x004d7ec0();
    }
}

void* Unk0x00480fc0(int p_unk0, int p_unk1, int p_unk2);

// STUB: KNIGHTRIDER 0x00480fc0
void* Unk0x00480fc0(int p_unk0, int p_unk1, int p_unk2)
{
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004d6b10
int __stdcall Unk0x004d6b10(int p_unk, void** p_made)
{
    *p_made = Unk0x00480fc0(p_unk, 0, -1);
    return 1;
}

// FUNCTION: KNIGHTRIDER 0x004d7fa0
void CVoice2d::Unk0x004d7fa0(bool p_loop)
{
    if (!m_handle) {
        m_handle = reinterpret_cast<int>(Ranks()->Unk0x004d7a20(m_rank));
        if (m_handle) {
            SOUND_CALL(CUnkSoundCall1)(m_handle);
            SOUND_CALL(CUnkSoundCall3)(m_handle, reinterpret_cast<CUnkVoiceSample*>(m_owner)->m_data, -1);
        }
    }
    if (m_handle) {
        SOUND_CALL(CUnkSoundCall2)(m_handle, p_loop == false);
        SOUND_CALL(CUnkSoundCall1)(m_handle);
    }
    m_loop = p_loop;
    if (!p_loop && !m_handle) {
        m_playing = false;
    }
    else {
        m_playing = true;
    }
}

// FUNCTION: KNIGHTRIDER 0x004d8760
void CVoiceMusic::Unk0x004d8760(bool p_loop)
{
    m_handle = reinterpret_cast<int>(Ranks()->Unk0x004d7a20(m_rank));
    if (m_handle) {
        SOUND_CALL(CUnkSoundCall1)(m_handle);
        SOUND_CALL(CUnkSoundCall5)(m_handle, m_sample->m_type + 6, m_sample->m_data, m_sample->m_size, 0);
        SOUND_CALL(CUnkSoundCall2)(m_handle, p_loop == false);
        SOUND_CALL(CUnkSoundCall1)(m_handle);
    }
    m_loop = p_loop;
    if (!p_loop && !m_handle) {
        m_playing = false;
    }
    else {
        m_playing = true;
    }
}
