// Putting the sound of an effect where its node is. CEffectAnimatedSound is the game's name (from its RTTI); the
// others are ours.

#include "checked_list.h"
struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVector3 operator*(float p_scale) const { return CUnkVector3(m_x * p_scale, m_y * p_scale, m_z * p_scale); }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkSoundNode {
    char m_unk0x00[0x84];
    CUnkVector3 m_place; // 0x84: in the world
};

// The interface of CSndSource as far as it is needed here.
class CUnkPlacedSound {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30(const CUnkVector3& p_place);
};

struct CUnkPlacedSounds {
    char m_unk0x00[0x1c];
    CheckedList<CUnkPlacedSound*> m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // car_settings.cpp

static inline void Swap(float& p_a, float& p_b)
{
    float a = p_a;
    p_a = p_b;
    p_b = a;
}

// The sounds are in units ten times as large as those of the scene, and their second and third axis are the other way
// round.
static inline void PlaceSound(CUnkPlacedSound* p_sound, const CUnkVector3& p_place)
{
    CUnkVector3 place = p_place;
    Swap(place.m_z, place.m_y);
    place = place * 0.1f;
    p_sound->Unk0x30(place);
}

class CEffectAnimatedSound {
public:
    void Unk0x004ebba0();

    CUnkSoundNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x94];
    bool m_hasNode;        // 0x94
    CUnkSoundNode* m_node; // 0x98
    char m_unk0x9c[0xd4 - 0x9c];
    int m_sound; // 0xd4
};

// Without a node this reads from address 0x84, as the original does.
// FUNCTION: KNIGHTRIDER 0x004ebba0
void CEffectAnimatedSound::Unk0x004ebba0()
{
    if (m_sound != -1) {
        CUnkPlacedSound* sound = reinterpret_cast<CUnkPlacedSounds*>(g_unk0x0065b5f4)->m_sounds[m_sound];
        PlaceSound(sound, Node()->m_place);
    }
}
