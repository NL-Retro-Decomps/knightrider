// Starting the voice of a sound source in space. The names are ours.

#include "davi_string.h"

struct CUnkPoint {
    float m_x;
    float m_y;
    float m_z;
};

class CVoice3d {
public:
    void Unk0x004d85b0(float p_min, float p_max); // voice_controls.cpp
};

class CUnkPooledItem;

template <int N>
class CUnkPooledList {
public:
    void Add(CUnkPooledItem* p_item, int p_unk); // pooled_rows.cpp
};

class CUnkVoiceFactory {
public:
    CVoice3d* Unk0x004d77e0(const DaviString& p_name, int p_voice, int p_a, int p_b, int p_definition, bool p_c);
};

struct CUnkSoundBank;

CUnkSoundBank* Unk0x004d6cc0(); // voice_factory.cpp

class CUnk0x004d3640 {
public:
    void Unk0x004d3640(int p_volume); // leaf_methods_settings.cpp
};

class CUnkFormSound {
public:
    void Unk0x004d3590(int p_unk); // voice_controls.cpp
};

class CUnkSpaceSource {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10(int p_value);
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30(const CUnkPoint& p_position);
    virtual void Unk0x34();
    virtual void Unk0x38(const CUnkPoint& p_front, const CUnkPoint& p_up);
    virtual void Unk0x3c(const CUnkPoint& p_velocity);

    void Unk0x004d3b90(int p_unk);

    float MinDistance() const { return m_minDistance; }
    float MaxDistance() const { return m_maxDistance; }

    char m_unk0x04[0x10 - 0x04];
    float m_minDistance; // 0x10
    float m_maxDistance; // 0x14
    char m_unk0x18[0x20 - 0x18];
    DaviString m_name; // 0x20
    char m_unk0x24[0x28 - 0x24];
    int m_first;  // 0x28
    int m_second; // 0x2c
    int m_third;  // 0x30
    char m_unk0x34[0x38 - 0x34];
    int m_unk0x38; // 0x38
    int m_volume;  // 0x3c
    int m_unk0x40; // 0x40
    char m_unk0x44[0x48 - 0x44];
    CVoice3d* m_voice;   // 0x48
    CUnkPoint m_position; // 0x4c
    CUnkPoint m_front;    // 0x58
    CUnkPoint m_up;       // 0x64
    CUnkPoint m_velocity; // 0x70
    char m_unk0x7c[0x80 - 0x7c];
    bool m_streamed; // 0x80
};

// Does not match yet: the three numbers land in other registers.
// FUNCTION: KNIGHTRIDER 0x004d3b90
void CUnkSpaceSource::Unk0x004d3b90(int p_unk)
{
    if (!m_voice) {
        int third = m_third;
        int second = m_second;
        int first = m_first;
        CUnkVoiceFactory* factory =
            reinterpret_cast<CUnkVoiceFactory*>(reinterpret_cast<char*>(Unk0x004d6cc0()) + 0x268);
        m_voice = factory->Unk0x004d77e0(m_name, first, second, third, 0, m_streamed);
    }
    reinterpret_cast<CUnk0x004d3640*>(this)->Unk0x004d3640(m_volume);
    Unk0x30(m_position);
    Unk0x3c(m_velocity);
    Unk0x38(m_front, m_up);
    reinterpret_cast<CUnkFormSound*>(this)->Unk0x004d3590(m_unk0x38);
    Unk0x10(m_unk0x40);
    m_voice->Unk0x004d85b0(MinDistance(), MaxDistance());
    CUnkPooledList<28>* voices =
        reinterpret_cast<CUnkPooledList<28>*>(reinterpret_cast<char*>(Unk0x004d6cc0()) + 0x268);
    voices->Add(reinterpret_cast<CUnkPooledItem*>(m_voice), p_unk);
}
