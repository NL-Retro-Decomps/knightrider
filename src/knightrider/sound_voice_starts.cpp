// A 2D and a 3D sound source get their voice when they have none yet. The class names CSndSource2d and CSndSource3d
// are the game's (from its RTTI); the member names are ours.

#include "davi_string.h"

class CVoice2d;
class CVoice3d;

class CUnkVoiceFactory {
public:
    CVoice2d* Unk0x004d76e0(const DaviString& p_name, int p_voice, int p_a, int p_b, int p_definition, int p_c, int p_d);
    CVoice3d* Unk0x004d77e0(const DaviString& p_name, int p_voice, int p_a, int p_b, int p_definition, int p_c);
};

struct CUnkAudio {
    char m_unk0x00[0x268];
    CUnkVoiceFactory m_voices; // 0x268
};

struct CUnkSoundBank;
CUnkSoundBank* Unk0x004d6cc0();

inline CUnkAudio* Audio()
{
    return reinterpret_cast<CUnkAudio*>(Unk0x004d6cc0());
}

// The numbers are passed on by value: they are read before the audio state is asked for.
inline CVoice2d* StartVoice2d(const DaviString& p_name, int p_voice, int p_a, int p_b, const bool& p_c, const bool& p_d)
{
    return Audio()->m_voices.Unk0x004d76e0(p_name, p_voice, p_a, p_b, 1, p_c, p_d);
}

inline CVoice3d* StartVoice3d(const DaviString& p_name, int p_voice, int p_a, int p_b, const bool& p_c)
{
    return Audio()->m_voices.Unk0x004d77e0(p_name, p_voice, p_a, p_b, 1, p_c);
}

class CSndSource2d {
public:
    void Unk0x004d3880();

    char m_unk0x00[0x20];
    DaviString m_name; // 0x20
    char m_unk0x24[4];
    int m_voiceNumber; // 0x28
    int m_unk0x2c;
    int m_unk0x30;
    char m_unk0x34[0x14];
    CVoice2d* m_voice; // 0x48
    char m_unk0x4c[4];
    bool m_unk0x50;
    bool m_unk0x51;
};

// FUNCTION: KNIGHTRIDER 0x004d3880
void CSndSource2d::Unk0x004d3880()
{
    if (!m_voice) {
        m_voice = StartVoice2d(m_name, m_voiceNumber, m_unk0x2c, m_unk0x30, m_unk0x50, m_unk0x51);
    }
}

class CSndSource3d {
public:
    void Unk0x004d4300();

    char m_unk0x00[0x20];
    DaviString m_name; // 0x20
    char m_unk0x24[4];
    int m_voiceNumber; // 0x28
    int m_unk0x2c;
    int m_unk0x30;
    char m_unk0x34[0x14];
    CVoice3d* m_voice; // 0x48
    char m_unk0x4c[0x34];
    bool m_unk0x80;
};

// FUNCTION: KNIGHTRIDER 0x004d4300
void CSndSource3d::Unk0x004d4300()
{
    if (!m_voice) {
        m_voice = StartVoice3d(m_name, m_voiceNumber, m_unk0x2c, m_unk0x30, m_unk0x80);
    }
}
