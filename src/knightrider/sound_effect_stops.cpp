// Stopping an effect's sound and asking for a 3D sample. CEffectAnimatedSound is the game's name (from its
// RTTI); the rest is ours.

class CUnkTimedSound {
public:
    void Unk0x004ebba0(); // leaf_methods_three.cpp
};

class CUnkFormSound {
public:
    void Unk0x004d3680(int p_unk); // leaf_methods_two.cpp
};

typedef void (CUnkFormSound::*CUnkSoundSwitch)(bool); // how it is called here

class CUnk0x004d2870 {
public:
    char m_unk0x00[0x1c];
    CUnkFormSound** m_sounds; // 0x1c
};

extern CUnk0x004d2870* g_unk0x0065b5f4; // small_calls.cpp

class CEffectAnimatedSound {
public:
    void Unk0x004ebb50(bool p_stop);

    char m_unk0x00[0xd4];
    int m_sound;  // 0xd4
    bool m_loop;  // 0xd8
    char m_unk0xd9[0xe0 - 0xd9];
    int m_unk0xe0; // 0xe0
};

// FUNCTION: KNIGHTRIDER 0x004ebb50
void CEffectAnimatedSound::Unk0x004ebb50(bool p_stop)
{
    if (p_stop && m_sound != -1) {
        reinterpret_cast<CUnkTimedSound*>(this)->Unk0x004ebba0();
        (g_unk0x0065b5f4->m_sounds[m_sound]->*reinterpret_cast<CUnkSoundSwitch>(&CUnkFormSound::Unk0x004d3680))(m_loop);
        m_unk0xe0 = 0;
    }
}
