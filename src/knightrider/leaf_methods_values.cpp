// Small calculations and methods on numbers, strings and counted rows. The names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <math.h>

extern const float g_unk0x0060e420;

class CUnk0x00509280 {
public:
    void Unk0x00509280(float p_used);

    char m_unk0x00[0x60];
    float m_unk0x60;
    float m_unk0x64;
    char m_unk0x68[0x0c];
    float m_left; // 0x74
};

// FUNCTION: KNIGHTRIDER 0x00509280
void CUnk0x00509280::Unk0x00509280(float p_used)
{
    float left = m_left;
    left -= p_used / m_unk0x60 * m_unk0x64;
    if (left < 0.0f) {
        m_left = 0.0f;
    }
    else if (left > g_unk0x0060e420) {
        m_left = 1.0f;
    }
    else {
        m_left = left;
    }
}

// FUNCTION: KNIGHTRIDER 0x00405e10
void Unk0x00405e10(DaviString& p_text, int p_value)
{
    p_text = "";
    for (int digit = 1000; digit > 0; digit /= 10) {
        p_text += static_cast<char>('0' + p_value / digit % 10);
    }
}

inline const float& Larger(const float& p_first, const float& p_second)
{
    return p_first < p_second ? p_second : p_first;
}

// FUNCTION: KNIGHTRIDER 0x004825f0
int Unk0x004825f0(float p_first, float p_second, float p_part)
{
    float second = static_cast<float>(fabs(p_second * p_part));
    float first = static_cast<float>(fabs(p_first * p_part));
    float margin = Larger(second, first);
    return static_cast<float>(fabs(p_first - p_second)) < margin;
}

class CUnkCounted0x004cde30 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual bool Unk0x14();
};

class CUnk0x004cde30 {
public:
    void Unk0x004cde30();

    char m_unk0x00[0xd8];
    CUnkCounted0x004cde30* m_items[0x16]; // 0xd8
    int m_active;                         // 0x130
    char m_unk0x134[0x80];
    int m_count; // 0x1b4
};

// FUNCTION: KNIGHTRIDER 0x004cde30
void CUnk0x004cde30::Unk0x004cde30()
{
    m_active = 0;
    for (int i = 0; i < m_count; i++) {
        if (m_items[i]->Unk0x14()) {
            m_active++;
        }
    }
}

class CUnkVoiceHandle {
public:
    void Unk0x004d5ae0(int p_value);

    char m_unk0x00[0x20];
};

class CUnk0x004d6310 {
public:
    void Unk0x004d6310(int p_value);

    CUnkVoiceHandle* m_handles; // 0x00
    int m_count;                // 0x04
    char m_unk0x08[0x2c];
    int m_unk0x34;
    bool m_unk0x38;
};

// FUNCTION: KNIGHTRIDER 0x004d6310
void CUnk0x004d6310::Unk0x004d6310(int p_value)
{
    if (m_unk0x34 && !m_unk0x38) {
        for (int i = 0; i < m_count; i++) {
            m_handles[i].Unk0x004d5ae0(p_value);
        }
    }
}
