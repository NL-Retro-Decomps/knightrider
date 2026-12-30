// What an input device does each frame, and a few other short methods. The names of the device classes are the
// game's (from its RTTI); those of the methods and members are ours.

#include "davi_memory.h"

#pragma auto_inline(off)

class CUnkInput {
public:
    void Unk0x004c6790(float p_time);
    float Unk0x004c6670(int p_control, float p_value);
};

class CUnkJoystick {
public:
    void Unk0x004c79c0();
};

class CUnkKeyboard {
public:
    void Unk0x004c88c0();
};

class CUnkPad {
public:
    void Unk0x004c8d70();
};

class CDaviJoystickDevice : public CUnkInput {
public:
    void Unk0x004c7c80(float p_time);
    void Unk0x004c7c20();
    void Unk0x004c7b20();

    char m_unk0x00[0x84];
    int m_count; // 0x84
    char m_unk0x88[0xb8 - 0x88];
    unsigned char m_state[1]; // 0xb8
};

class CDaviKeyboardDevice : public CUnkInput {
public:
    void Unk0x004c8a90(float p_time);
    void Unk0x004c8920();
};

class CDaviMouseDevice : public CUnkInput {
public:
    void Unk0x004c9210(float p_time);
    void Unk0x004c91b0();
    void Unk0x004c8ed0();
    void Unk0x004c8f50();
    void Unk0x004c9120();

    char m_unk0x00[0x80];
    int m_count; // 0x80
    char m_unk0x84[0x90 - 0x84];
    int m_wheel;              // 0x90
    unsigned char m_state[1]; // 0x94
};

// GLOBAL: KNIGHTRIDER 0x0063c9ec
int g_unk0x0063c9ec[1];

// FUNCTION: KNIGHTRIDER 0x004c7c20
void CDaviJoystickDevice::Unk0x004c7c20()
{
    for (int i = 0; i < m_count; i++) {
        Unk0x004c6670(g_unk0x0063c9ec[i], (m_state[i] & 0x80) ? 1.0f : 0.0f);
    }
}

// GLOBAL: KNIGHTRIDER 0x0063ca98
int g_unk0x0063ca98[1];

// FUNCTION: KNIGHTRIDER 0x004c91b0
void CDaviMouseDevice::Unk0x004c91b0()
{
    for (int i = 0; i < m_count; i++) {
        Unk0x004c6670(g_unk0x0063ca98[i], (m_state[i] & 0x80) ? 1.0f : 0.0f);
    }
}

// STUB: KNIGHTRIDER 0x004c7b20
void CDaviJoystickDevice::Unk0x004c7b20()
{
}

// STUB: KNIGHTRIDER 0x004c8920
void CDaviKeyboardDevice::Unk0x004c8920()
{
}

// FUNCTION: KNIGHTRIDER 0x004c8ed0
void CDaviMouseDevice::Unk0x004c8ed0()
{
    float up;
    float down;
    float wheel = (float) m_wheel;
    if (wheel == 0.0f) {
        up = 0.0f;
        down = 0.0f;
    }
    else if (wheel < 0.0f) {
        down = 1.0f;
        up = 0.0f;
    }
    else {
        up = 1.0f;
        down = 0.0f;
    }
    Unk0x004c6670(8, up);
    Unk0x004c6670(9, down);
}

// STUB: KNIGHTRIDER 0x004c8f50
void CDaviMouseDevice::Unk0x004c8f50()
{
}

// STUB: KNIGHTRIDER 0x004c9120
void CDaviMouseDevice::Unk0x004c9120()
{
}

// FUNCTION: KNIGHTRIDER 0x004c7c80
void CDaviJoystickDevice::Unk0x004c7c80(float p_time)
{
    Unk0x004c6790(p_time);
    reinterpret_cast<CUnkJoystick*>(this)->Unk0x004c79c0();
    Unk0x004c7c20();
    Unk0x004c7b20();
}

// FUNCTION: KNIGHTRIDER 0x004c8a90
void CDaviKeyboardDevice::Unk0x004c8a90(float p_time)
{
    Unk0x004c6790(p_time);
    reinterpret_cast<CUnkKeyboard*>(this)->Unk0x004c88c0();
    Unk0x004c8920();
}

// FUNCTION: KNIGHTRIDER 0x004c9210
void CDaviMouseDevice::Unk0x004c9210(float p_time)
{
    Unk0x004c6790(p_time);
    reinterpret_cast<CUnkPad*>(this)->Unk0x004c8d70();
    Unk0x004c91b0();
    Unk0x004c8ed0();
    Unk0x004c8f50();
    Unk0x004c9120();
}

class CUnkPooledValue {
public:
    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    CUnkPooledValue(int p_value) : m_value(p_value), m_next(0) {}

    int m_value;
    int m_next;
};

// FUNCTION: KNIGHTRIDER 0x004c5b90
CUnkPooledValue* Unk0x004c5b90(int p_value)
{
    return new CUnkPooledValue(p_value);
}

class CUnk0x004c5e00 {
public:
    float Unk0x004c5e00();

    void* m_items; // 0x00
    int m_count;   // 0x04
    int m_unk0x08;
};

class CUnkGroupOfRows {
public:
    float Unk0x004c60d0();

    char m_unk0x00[0x10];
    CUnk0x004c5e00* m_rows; // 0x10
    int m_count;            // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004c60d0
float CUnkGroupOfRows::Unk0x004c60d0()
{
    float largest = 0.0f;
    int count = m_count;
    for (int i = 0; i < count; i++) {
        float value = m_rows[i].Unk0x004c5e00();
        if (value > largest) {
            largest = value;
        }
    }
    return largest;
}

// STUB: KNIGHTRIDER 0x004c6670
float CUnkInput::Unk0x004c6670(int p_control, float p_value)
{
    return 0.0f;
}
