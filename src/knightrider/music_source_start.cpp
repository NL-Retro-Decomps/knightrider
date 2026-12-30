// Starting a source of music. CSndSourceMusic and CVoiceMusic are the game's names (from their RTTI); the other
// names and the parameter types are ours.

#include "davi_string.h"

class CVoiceMusic;

class CUnkVoiceFactory {
public:
    CVoiceMusic* Unk0x004d7760(const DaviString& p_name, int p_voice, int p_a, int p_b, int p_definition, bool p_c,
                               bool p_d); // voice_factory.cpp
};

struct CUnkSoundBank;
CUnkSoundBank* Unk0x004d6cc0(); // voice_factory.cpp

class CUnkPooledItem;

template <int N>
class CUnkPooledList {
public:
    void Add(CUnkPooledItem* p_item, int p_unk); // pooled_rows.cpp
};

class CUnkFormSound {
public:
    void Unk0x004d3590(int p_unk); // voice_controls.cpp
};

inline char* Unk0x004d6cc0Voices()
{
    return reinterpret_cast<char*>(Unk0x004d6cc0()) + 0x268;
}

class CSndSourceMusic {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void Unk0x10(int p_unk);

    void Unk0x004d3940(int p_unk);

    char m_unk0x04[0x20 - 0x04];
    DaviString m_name; // 0x20
    char m_unk0x24[0x28 - 0x24];
    int m_voiceIndex; // 0x28
    int m_first;      // 0x2c
    int m_second;     // 0x30
    char m_unk0x34[0x38 - 0x34];
    int m_volume; // 0x38
    char m_unk0x3c[0x40 - 0x3c];
    int m_unk0x40;
    char m_unk0x44[0x48 - 0x44];
    CVoiceMusic* m_voice; // 0x48
    char m_unk0x4c[0x50 - 0x4c];
    bool m_looped;   // 0x50
    bool m_streamed; // 0x51
};

// Does not match yet: the original uses other registers for the three numbers.
// FUNCTION: KNIGHTRIDER 0x004d3940
void CSndSourceMusic::Unk0x004d3940(int p_unk)
{
    if (!m_voice) {
        int first = m_first;
        int voiceIndex = m_voiceIndex;
        int second = m_second;
        m_voice = reinterpret_cast<CUnkVoiceFactory*>(Unk0x004d6cc0Voices())
                      ->Unk0x004d7760(m_name, voiceIndex, first, second, 0, m_looped, m_streamed);
        reinterpret_cast<CUnkFormSound*>(this)->Unk0x004d3590(m_volume);
        Unk0x10(m_unk0x40);
        reinterpret_cast<CUnkPooledList<4>*>(Unk0x004d6cc0Voices())
            ->Add(reinterpret_cast<CUnkPooledItem*>(m_voice), p_unk);
    }
}
