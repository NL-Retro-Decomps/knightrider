// Starting the sounds, with one place in the world to begin with. The names are ours. A STUB is not written yet.

#include "davi_array.h"

struct CUnkTransform {
    CUnkTransform(); // tiny_methods2.cpp

    int m_unk0x00[12];
};

class CUnkProviders {
public:
    void Unk0x004d71e0(); // sound_providers.cpp
};

class CUnkProviderChoice {
public:
    bool Unk0x004d70a0(int p_index); // provider_choosing.cpp
};

class CUnkVoiceSlots {
public:
    void Unk0x004d7010(int p_voice); // effect_and_level_forwards.cpp
};

class CUnkRows0x004d8890 {
public:
    bool Unk0x004d8890(); // row_clearers.cpp
};

class CUnkThreeRows {
public:
    bool Unk0x004d7580(); // leaf_methods_four.cpp
};

class CLeaf0x004d73e0 {
public:
    void Unk0x004d72f0(int p_unk); // leaf_methods_three.cpp
};

extern void(__stdcall* g_unk0x006adec0)(void*); // deleting_destructors.cpp
extern "C" void Unk0x005cdcf0();

struct CUnkSoundBank {
    bool Unk0x004d6cf0(int p_quality);
    void Unk0x004d7270(int p_quality, int* p_rate, int* p_bits, int* p_channels); // small_lists.cpp

    bool m_ready; // 0x00
    char m_unk0x01[3];
    int m_quality; // 0x04: 0, 1 or 2; 0x004d7270 chooses the rate and the bits by it
    char m_unk0x08[8];
    int m_rate;     // 0x10
    int m_bits;     // 0x14
    int m_channels; // 0x18
    int m_driver;   // 0x1c
    char m_unk0x20[0x220 - 0x20];
    int m_open;  // 0x220
    int m_index; // 0x224
    char m_unk0x228[8];
    void* m_listener; // 0x230
    char m_unk0x234[0x268 - 0x234];
    char m_parts[0x294 - 0x268]; // 0x268
    char m_rows[4];              // 0x294
};

CUnkSoundBank* Unk0x004d6cc0(); // voice_factory.cpp

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004d6cf0
bool CUnkSoundBank::Unk0x004d6cf0(int p_quality)
{
    m_quality = p_quality;
    reinterpret_cast<void(__stdcall*)(const char*)>(g_unk0x006adec0)("redist\\");
    Unk0x005cdcf0();
    if (!reinterpret_cast<int(__stdcall*)()>(g_unk0x006adec0)()) {
        return false;
    }
    Unk0x004d7270(p_quality, &m_rate, &m_bits, &m_channels);
    m_driver = reinterpret_cast<int(__stdcall*)(int, int, int, int)>(g_unk0x006adec0)(m_rate, m_bits, m_channels, 0);
    if (!m_driver) {
        return false;
    }
    reinterpret_cast<CUnkProviders*>(this)->Unk0x004d71e0();
    int samples = 0x40;
    reinterpret_cast<void(__stdcall*)(int, const char*, int*)>(g_unk0x006adec0)(m_open, "Maximum supported samples",
                                                                               &samples);
    reinterpret_cast<CUnkProviderChoice*>(this)->Unk0x004d70a0(m_index);
    reinterpret_cast<CUnkVoiceSlots*>(this)->Unk0x004d7010(0);
    m_listener = reinterpret_cast<void*(__stdcall*)(int)>(g_unk0x006adec0)(m_open);
    reinterpret_cast<CLeaf0x004d73e0*>(this)->Unk0x004d72f0(0);
    m_ready = reinterpret_cast<CUnkRows0x004d8890*>(m_rows)->Unk0x004d8890() &&
              reinterpret_cast<CUnkThreeRows*>(m_parts)->Unk0x004d7580();
    return m_ready;
}
#pragma auto_inline(on)

// As the general one, with the growth of the callers that add one.
template <>
inline int DaviArray<CUnkTransform>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (extra < m_count ? m_count : extra);
    if (capacity > 0x02aaaaaa) {
        capacity = 0x02aaaaaa;
    }
    return capacity;
}

class CUnkSoundStart {
public:
    bool Unk0x004d2890(int p_quality, bool p_disabled);

    char m_unk0x00[0x28];
    DaviArray<CUnkTransform> m_places; // 0x28
    char m_unk0x34[0x38 - 0x34];
    bool m_hasSound; // 0x38
    char m_unk0x39[0x4c - 0x39];
    bool m_ready; // 0x4c
};

// FUNCTION: KNIGHTRIDER 0x004d2890
bool CUnkSoundStart::Unk0x004d2890(int p_quality, bool p_disabled)
{
    m_hasSound = !p_disabled;
    if (m_hasSound) {
        m_ready = Unk0x004d6cc0()->Unk0x004d6cf0(p_quality);
    }
    else {
        m_ready = true;
    }
    m_places.Add(CUnkTransform());
    return m_ready;
}
