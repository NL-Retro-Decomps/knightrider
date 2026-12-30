// Starting the sounds, with one place in the world to begin with. The names are ours. A STUB is not written yet.

#include "davi_array.h"

struct CUnkTransform {
    CUnkTransform(); // tiny_methods2.cpp

    int m_unk0x00[12];
};

struct CUnkSoundBank {
    bool Unk0x004d6cf0(int p_window);
};

CUnkSoundBank* Unk0x004d6cc0(); // voice_factory.cpp

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004d6cf0
bool CUnkSoundBank::Unk0x004d6cf0(int p_window)
{
    return false;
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
    bool Unk0x004d2890(int p_window, bool p_sound);

    char m_unk0x00[0x28];
    DaviArray<CUnkTransform> m_places; // 0x28
    char m_unk0x34[0x38 - 0x34];
    bool m_silent; // 0x38
    char m_unk0x39[0x4c - 0x39];
    bool m_ready; // 0x4c
};

// FUNCTION: KNIGHTRIDER 0x004d2890
bool CUnkSoundStart::Unk0x004d2890(int p_window, bool p_sound)
{
    m_silent = !p_sound;
    if (m_silent) {
        m_ready = Unk0x004d6cc0()->Unk0x004d6cf0(p_window);
    }
    else {
        m_ready = true;
    }
    m_places.Add(CUnkTransform());
    return m_ready;
}
