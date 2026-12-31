// A sound is kept going for a number, on one of two voices. The names are ours.

struct CUnkVoiceColour {
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
};

class CLeaf0x006020e0 {
public:
    void Unk0x006020e0(int p_unk1, int p_unk2); // leaf_getters_100b.cpp
};

class CUnkVoice {
public:
    virtual void v00();
    virtual void v01();
    virtual void SetFlag(bool p_flag);

    void Flag(bool p_flag)
    {
        m_flag = p_flag;
        SetFlag(p_flag);
    }

    bool m_flag; // 0x04
    char m_unk0x05[0x34 - 5];
    int m_unk0x34;            // 0x34
    CUnkVoiceColour m_colour; // 0x38
};

struct CUnkVoiceSource {
    char m_unk0x00[8];
    void* m_unk0x08;
};

// The data of a source, or none.
static inline void* DataOf(CUnkVoiceSource* p_source)
{
    if (!p_source) {
        return 0;
    }
    return p_source->m_unk0x08;
}

class CUnkVoiceMaker {
public:
    CUnkVoice* Unk0x00605c80(void* p_sound, void* p_data);

    int m_time; // 0x00
};

struct CUnkVoiceSlot {
    CUnkVoice* m_voice; // 0x00
    int m_number;       // 0x04
    int m_time;         // 0x08
};

class CUnkTwoVoices {
public:
    void Unk0x004ba9d0(void* p_sound, int p_number);

    char m_unk0x00[0x0c];
    CUnkVoiceMaker* m_maker; // 0x0c
    char m_unk0x10[4];
    int m_unk0x14; // 0x14
    char m_unk0x18[0x20 - 0x18];
    int m_unk0x20;            // 0x20
    CUnkVoiceColour m_colour; // 0x24
    char m_unk0x34[2];
    bool m_flag; // 0x36
    char m_unk0x37[0x3c - 0x37];
    CUnkVoiceSlot m_slots[2];  // 0x3c
    char m_unk0x54[0x5c - 0x54];
    CUnkVoiceSource* m_source; // 0x5c
};

// FUNCTION: KNIGHTRIDER 0x004ba9d0
void CUnkTwoVoices::Unk0x004ba9d0(void* p_sound, int p_number)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (m_slots[i].m_number == p_number) {
            m_slots[i].m_time = m_maker->m_time;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        if (!m_slots[i].m_voice) {
            CUnkVoice* voice = m_maker->Unk0x00605c80(p_sound, DataOf(m_source));
            if (voice) {
                m_slots[i].m_voice = voice;
                m_slots[i].m_number = p_number;
                m_slots[i].m_time = m_maker->m_time;
                reinterpret_cast<CLeaf0x006020e0*>(m_slots[i].m_voice)
                    ->Unk0x006020e0(m_unk0x14, reinterpret_cast<int>(m_maker));
                m_slots[i].m_voice->m_colour = m_colour;
                m_slots[i].m_voice->m_unk0x34 = m_unk0x20;
                m_slots[i].m_voice->Flag(m_flag);
                return;
            }
        }
    }
}
