// Sets up a DirectInput device, the axes of a window and the parts of a scene node. The names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

// The vtable of a DirectInput device, as far as it is used.
struct CUnkDeviceInterface {
    virtual int __stdcall Unk0x00(void* p_a, void* p_b) = 0;
    virtual int __stdcall AddRef() = 0;
    virtual int __stdcall Release() = 0;
    virtual int __stdcall GetCapabilities(void* p_caps) = 0;
    virtual int __stdcall EnumObjects(void* p_callback, void* p_ref, int p_flags) = 0;
    virtual int __stdcall GetProperty(int p_property, void* p_value) = 0;
    virtual int __stdcall SetProperty(int p_property, const void* p_value) = 0;
    virtual int __stdcall Acquire() = 0; // 0x1c
    virtual int __stdcall Unacquire() = 0;
    virtual int __stdcall GetDeviceState(int p_size, void* p_state) = 0;
    virtual int __stdcall GetDeviceData(int p_size, void* p_data, void* p_count, int p_flags) = 0;
    virtual int __stdcall SetDataFormat(const void* p_format) = 0; // 0x2c
    virtual int __stdcall SetEventNotification(void* p_event) = 0;
    virtual int __stdcall SetCooperativeLevel(void* p_window, int p_flags) = 0; // 0x34
};

class CDaviDirectInputDevice {
public:
    bool Unk0x004c61e0(int p_first, int p_second, int p_third, int p_fourth);
};

class CUnkEnumerated {
public:
    bool Unk0x004c63a0(int p_type, int p_flags, int p_which);
};

class CUnk0x004c62a0 {
public:
    int Unk0x004c62a0(); // trivial_methods.cpp
    void Unk0x004c9250();
};

class CUnkSettingAdder {
public:
    void Unk0x004c8d10();
    void Unk0x004c7960();
};

// The data format of the device.
// GLOBAL: KNIGHTRIDER 0x0061ba60
char g_unk0x0061ba60[0x18];

class CUnkJoystickDevice : public CUnk0x004c62a0 {
public:
    bool Unk0x004c9290(int p_first, void* p_window, int p_third, int p_which);

    CUnkDeviceInterface* Device() { return reinterpret_cast<CUnkDeviceInterface*>(Unk0x004c62a0()); }
};

// FUNCTION: KNIGHTRIDER 0x004c9290
bool CUnkJoystickDevice::Unk0x004c9290(int p_first, void* p_window, int p_third, int p_which)
{
    if (!reinterpret_cast<CDaviDirectInputDevice*>(this)->Unk0x004c61e0(
            p_first, reinterpret_cast<int>(p_window), p_third, p_which)) {
        return false;
    }
    if (!reinterpret_cast<CUnkEnumerated*>(this)->Unk0x004c63a0(2, 1, static_cast<short>(p_which))) {
        return false;
    }
    Device()->SetDataFormat(g_unk0x0061ba60);
    Device()->SetCooperativeLevel(p_window, 6);
    Unk0x004c9250();
    Device()->Acquire();
    reinterpret_cast<CUnkSettingAdder*>(this)->Unk0x004c8d10();
    return true;
}

// The data format of the other device.
// GLOBAL: KNIGHTRIDER 0x0061ba30
char g_unk0x0061ba30[0x18];

class CUnkDeviceSetup {
public:
    void Unk0x004c7d70(); // sibling_shapes.cpp
};

class CUnkDeadZoneDevice {
public:
    bool Unk0x004c7ec0(float p_zone); // input_dead_zone.cpp
};

class CUnkMouseDevice : public CUnk0x004c62a0 {
public:
    bool Unk0x004c7e00(int p_first, void* p_window, int p_third, int p_which);

    CUnkDeviceInterface* Device() { return reinterpret_cast<CUnkDeviceInterface*>(Unk0x004c62a0()); }

    char m_unk0x00[0x104];
    float m_deadZone; // 0x104
};

// FUNCTION: KNIGHTRIDER 0x004c7e00
bool CUnkMouseDevice::Unk0x004c7e00(int p_first, void* p_window, int p_third, int p_which)
{
    if (!reinterpret_cast<CDaviDirectInputDevice*>(this)->Unk0x004c61e0(
            p_first, reinterpret_cast<int>(p_window), p_third, p_which)) {
        return false;
    }
    if (!reinterpret_cast<CUnkEnumerated*>(this)->Unk0x004c63a0(4, 1, static_cast<short>(p_which))) {
        return false;
    }
    Device()->SetDataFormat(g_unk0x0061ba30);
    Device()->SetCooperativeLevel(p_window, 6);
    reinterpret_cast<CUnkDeviceSetup*>(this)->Unk0x004c7d70();
    reinterpret_cast<CUnkDeadZoneDevice*>(this)->Unk0x004c7ec0(m_deadZone);
    Device()->Acquire();
    reinterpret_cast<CUnkSettingAdder*>(this)->Unk0x004c7960();
    return true;
}

class CUnkRoundRobinOwner {
public:
    float Unk0x004c6610(int p_number, float p_value); // leaf_methods_three.cpp
};

class CUnkMouseInput {
public:
    void Unk0x004c8de0(float& p_value, float p_low, float p_high); // tiny_methods.cpp
};

struct CUnkWindowBounds {
    int m_left;   // 0x00
    int m_right;  // 0x04
    int m_top;    // 0x08
    int m_bottom; // 0x0c
};

class CUnkAxisWindow {
public:
    void Unk0x004c8e30(float p_x, float p_y);

    void Set(int p_axis, float* p_value)
    {
        reinterpret_cast<CUnkMouseInput*>(this)->Unk0x004c8de0(*p_value, -1.0f, 1.0f);
        reinterpret_cast<CUnkRoundRobinOwner*>(this)->Unk0x004c6610(p_axis, *p_value);
    }

    char m_unk0x00[0xa0];
    float m_x;                 // 0xa0
    float m_y;                 // 0xa4
    char m_unk0xa8[0xb0 - 0xa8];
    CUnkWindowBounds m_bounds; // 0xb0
};

// Turns a move of the mouse into the two axes, from the middle of the window.
// Does not match yet: one register is loaded again in the original.
// FUNCTION: KNIGHTRIDER 0x004c8e30
void CUnkAxisWindow::Unk0x004c8e30(float p_x, float p_y)
{
    int halfHeight = (m_bounds.m_bottom - m_bounds.m_top) / 2;
    int halfWidth = (m_bounds.m_right - m_bounds.m_left) / 2;
    m_x = p_x / halfWidth;
    Set(0, &m_x);
    m_y = -(p_y / halfHeight);
    Set(1, &m_y);
}

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // maker_factory_methods.cpp
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0();
    void Unk0x0056b5b0();
};

class CUnkHeardThing {
public:
    void Unk0x005711b0(int p_sound);
};

// A counted object whose release does not mark the count first, unlike CDaviRC.
class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkPartNode {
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
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94();
    virtual void Unk0x98();
    virtual void Unk0x9c();
    virtual CDaviRCPtr<CUnkPlainCounted> Detach(int p_child); // 0xa0
};

struct CUnkPartEntry {
    int m_sound; // 0x00
    int m_child; // 0x04
    int m_unk0x08;
};

class CUnkPartList {
public:
    void Unk0x004884f0();

    char m_unk0x00[0x08];
    CUnkHeardThing* m_sounds; // 0x08
    CUnkPartNode* m_node;     // 0x0c
    char m_unk0x10[0x5c - 0x10];
    CUnkPartEntry* m_entries; // 0x5c
    int m_count;              // 0x60
    char m_unk0x64[0x70 - 0x64];
    int m_kind; // 0x70
};

// Takes the parts off again: sounds are stopped and nodes are taken from the node.
// FUNCTION: KNIGHTRIDER 0x004884f0
void CUnkPartList::Unk0x004884f0()
{
    int count = m_count;
    for (int i = 0; i < count; i++) {
        switch (m_kind) {
        case 0:
            m_sounds->Unk0x005711b0(m_entries[i].m_sound);
            break;
        case 1:
            m_node->Detach(m_entries[i].m_child);
            break;
        }
    }
    if (m_kind == 1) {
        reinterpret_cast<CUnkSceneNode*>(m_node)->Unk0x0056af70(0.0f, true);
        reinterpret_cast<CUnkSceneNodeTimer*>(m_node)->Unk0x0056b1f0();
        reinterpret_cast<CUnkSceneNodeTimer*>(m_node)->Unk0x0056b5b0();
    }
}
