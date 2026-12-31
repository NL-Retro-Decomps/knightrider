// What an input device does each frame, and a few other short methods. The names of the device classes are the
// game's (from its RTTI); those of the methods and members are ours.

#include "davi_array.h"
#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

CDaviRCPtr<CDaviRC>* Unk0x004c9460(
    CDaviRCPtr<CDaviRC>* p_first,
    CDaviRCPtr<CDaviRC>* p_last,
    CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

extern const float g_unk0x0060e420; // 1.0

class CUnkNumberedA : public CDaviRC {
public:
    float Unk0x004c7780(float p_value);
};

class CUnkRoundRobinOwner {
public:
    CDaviRCPtr<CUnkNumberedA> Unk0x004c68b0(int p_number); // round_robin_rows.cpp
    float Unk0x004c6610(int p_number, float p_value);      // leaf_methods_three.cpp
};

class CUnkWindowState {
public:
    int Unk0x004c7630() const;
    int Unk0x004c7660() const;
};

class CUnk0x004c7ad0 {
public:
    float Unk0x004c7ad0(float p_value);
};

class CUnkStickSender {
public:
    void Unk0x004c7a20();
};

// The row of the controls that moved, as DaviArray with everything put in place.
struct CUnkMovedRow {
    void Add(const CDaviRCPtr<CUnkNumberedA>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items = (CDaviRCPtr<CDaviRC>*) operator new(capacity * 4);
            Unk0x004c9460(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_capacity = capacity;
            m_items = items;
        }
        new (m_items + m_count) CDaviRCPtr<CUnkNumberedA>(p_item);
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items;
    int m_count;
    int m_capacity;
};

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

// The part of the joystick that its axes use.
struct CUnkStickAxes {
    char m_unk0x00[0x88];
    int m_rawX; // 0x88
    int m_rawY; // 0x8c
    int m_rawZ; // 0x90
    char m_unk0x94[0xd8 - 0x94];
    int m_minX; // 0xd8
    int m_maxX; // 0xdc
    int m_minY; // 0xe0
    int m_maxY; // 0xe4
    int m_minZ; // 0xe8
    int m_maxZ; // 0xec
    float m_x;  // 0xf0
    float m_y;  // 0xf4
    float m_z;  // 0xf8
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
    void Unk0x004c8920(); // keyboard_key_update.cpp
};

class CLeaf0x004c8e10 {
public:
    float Unk0x004c8e10(); // leaf_getters_100b.cpp
};

class CLeaf0x004c8dc0 {
public:
    void Unk0x004c8dc0(int* p_unk1, int p_unk2, int p_unk3); // leaf_getters_100b.cpp
};

class CUnkAxisWindow {
public:
    void Unk0x004c8e30(float p_x, float p_y); // device_and_part_steps.cpp
};

// Where the mouse keeps its pointer.
struct CUnkMousePointer {
    char m_unk0x00[0x88];
    int m_moveX; // 0x88
    int m_moveY; // 0x8c
    char m_unk0x90[8];
    int m_x; // 0x98
    int m_y; // 0x9c
    char m_unk0xa0[0xb0 - 0xa0];
    int m_minX; // 0xb0
    int m_maxX; // 0xb4
    int m_minY; // 0xb8
    int m_maxY; // 0xbc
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

// FUNCTION: KNIGHTRIDER 0x004c7b20
void CDaviJoystickDevice::Unk0x004c7b20()
{
    CUnkStickAxes* stick = reinterpret_cast<CUnkStickAxes*>(this);
    float halfX = static_cast<float>((stick->m_maxX - stick->m_minX) / 2);
    float x = stick->m_rawX / halfX - g_unk0x0060e420;
    stick->m_x = x;
    float halfY = static_cast<float>((stick->m_maxY - stick->m_minY) / 2);
    stick->m_y = g_unk0x0060e420 - stick->m_rawY / halfY;
    float halfZ = static_cast<float>((stick->m_maxZ - stick->m_minZ) / 2);
    stick->m_z = stick->m_rawZ / halfZ - g_unk0x0060e420;
    CUnk0x004c7ad0* curve = reinterpret_cast<CUnk0x004c7ad0*>(this);
    stick->m_x = curve->Unk0x004c7ad0(x);
    stick->m_y = curve->Unk0x004c7ad0(stick->m_y);
    CUnkRoundRobinOwner* owner = reinterpret_cast<CUnkRoundRobinOwner*>(this);
    owner->Unk0x004c6610(0, stick->m_x);
    owner->Unk0x004c6610(1, stick->m_y);
    owner->Unk0x004c6610(2, stick->m_z);
    reinterpret_cast<CUnkStickSender*>(this)->Unk0x004c7a20();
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

// FUNCTION: KNIGHTRIDER 0x004c8f50
void CDaviMouseDevice::Unk0x004c8f50()
{
    CUnkMousePointer* mouse = reinterpret_cast<CUnkMousePointer*>(this);
    float speed = reinterpret_cast<CLeaf0x004c8e10*>(this)->Unk0x004c8e10();
    mouse->m_x = static_cast<int>(mouse->m_moveX * speed + mouse->m_x);
    reinterpret_cast<CLeaf0x004c8dc0*>(this)->Unk0x004c8dc0(&mouse->m_x, mouse->m_minX, mouse->m_maxX);
    mouse->m_y = static_cast<int>(mouse->m_moveY * speed + mouse->m_y);
    reinterpret_cast<CLeaf0x004c8dc0*>(this)->Unk0x004c8dc0(&mouse->m_y, mouse->m_minY, mouse->m_maxY);
    reinterpret_cast<CUnkAxisWindow*>(this)->Unk0x004c8e30(static_cast<float>(mouse->m_x),
                                                           static_cast<float>(mouse->m_y));
}

struct CUnkMouseMoves {
    char m_unk0x00[0x88];
    int m_moveX; // 0x88
    int m_moveY; // 0x8c
    char m_unk0x90[0xb0 - 0x90];
    int m_minX; // 0xb0
    int m_maxX; // 0xb4
    int m_minY; // 0xb8
    int m_maxY; // 0xbc
};

class CUnkMouseInput {
public:
    void Unk0x004c8fe0(float p_x, float p_y); // mouse_axis_controls.cpp
    void Unk0x004c8de0(float& p_value, float p_low, float p_high); // tiny_methods.cpp
};

// FUNCTION: KNIGHTRIDER 0x004c9120
void CDaviMouseDevice::Unk0x004c9120()
{
    CUnkMouseMoves* moves = reinterpret_cast<CUnkMouseMoves*>(this);
    float speed = reinterpret_cast<CLeaf0x004c8e10*>(this)->Unk0x004c8e10();
    float x = moves->m_moveX * speed;
    reinterpret_cast<CUnkMouseInput*>(this)->Unk0x004c8de0(x, static_cast<float>(moves->m_minX),
                                                        static_cast<float>(moves->m_maxX));
    float y = moves->m_moveY * speed;
    reinterpret_cast<CUnkMouseInput*>(this)->Unk0x004c8de0(y, static_cast<float>(moves->m_minY),
                                                        static_cast<float>(moves->m_maxY));
    reinterpret_cast<CUnkMouseInput*>(this)->Unk0x004c8fe0(x, y);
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

struct CUnkInputRows {
    char m_unk0x00[0x3c];
    CUnkMovedRow m_moved; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x004c6670
float CUnkInput::Unk0x004c6670(int p_control, float p_value)
{
    CDaviRCPtr<CUnkNumberedA> item = reinterpret_cast<CUnkRoundRobinOwner*>(this)->Unk0x004c68b0(p_control);
    float result = item->Unk0x004c7780(p_value);
    // Matched elsewhere as returning int; here the caller takes a byte.
    typedef bool (CUnkWindowState::*Test)() const;
    Test held = reinterpret_cast<Test>(&CUnkWindowState::Unk0x004c7630);
    Test released = reinterpret_cast<Test>(&CUnkWindowState::Unk0x004c7660);
    if ((reinterpret_cast<CUnkWindowState*>(item.Get())->*held)() ||
        (reinterpret_cast<CUnkWindowState*>(item.Get())->*released)()) {
        reinterpret_cast<CUnkInputRows*>(this)->m_moved.Add(item);
    }
    return result;
}

