// Functions that had no stub yet: two camera properties, a settings reader, an input device and small
// methods. The class names that start with C and no CUnk are the game's (from its RTTI); member names and
// method names are ours.

#include "camera_property_static_base.h"
#include "davi_rc_ptr.h"
#include "ini_file.h"

#include <string.h>

// VTABLE: KNIGHTRIDER 0x0060e5ac
class CAppCameraPropertyStaticSuperPursuitMode : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticSuperPursuitMode();
    virtual ~CAppCameraPropertyStaticSuperPursuitMode();

    // Counted pointers: the destructor releases them (0x004057b0, held_member_destructors.cpp). The one at 0x0c also deletes
    // the object behind it when nothing else uses that: CUnkHeldRef there.
    CDaviRCPtr<CDaviRC> m_unk0x0c;
    float m_unk0x10;
    float m_unk0x14;
    float m_unk0x18;
    float m_unk0x1c;
    CDaviRCPtr<CDaviRC> m_unk0x20;
};

// FUNCTION: KNIGHTRIDER 0x00405730
CAppCameraPropertyStaticSuperPursuitMode::CAppCameraPropertyStaticSuperPursuitMode()
    : CDaviCameraPropertyStatic(""), m_unk0x10(80.0f), m_unk0x14(40.0f), m_unk0x18(130.0f), m_unk0x1c(0.3f)
{
}

// GLOBAL: KNIGHTRIDER 0x00659394
bool g_unk0x00659394;

// An object that counts the pointers to it and is deleted without a mark.
class CUnkViewCounted {
public:
    virtual ~CUnkViewCounted();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkViewCamera : public CUnkViewCounted {
public:
    CUnkViewCamera();

    char m_unk0x08[0x1b0 - 0x08];
    CDaviRCPtr<CUnkViewCounted> m_target; // 0x1b0
    char m_unk0x1b4[0x250 - 0x1b4];
};

struct CUnkViewGoal {
    char m_unk0x00[0x0c];
    CDaviRCPtr<CUnkViewCounted> m_object; // 0x0c
};

struct CUnkViewMission {
    char m_unk0x00[0x08];
    CUnkViewGoal* m_goal; // 0x08
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0056f120
CUnkViewCamera::CUnkViewCamera()
{
}
#pragma auto_inline()

// The camera view of a target, as far as its own camera is used.
class CUnkTargetViewCamera {
public:
    void Unk0x00407650(const CUnkViewMission* p_mission);

    char m_unk0x00[0x10];
    CDaviRCPtr<CUnkViewCamera> m_camera; // 0x10
};

// VTABLE: KNIGHTRIDER 0x0060e618
class CAppCameraPropertyStaticTargetView : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticTargetView();
    virtual ~CAppCameraPropertyStaticTargetView();

    // Counted pointers and a row of them: the destructor releases them (0x00407560, camera_row_destructors.cpp). The one at
    // 0x0c also deletes the object behind it when nothing else uses that: CUnkViewRef there.
    CDaviRCPtr<CDaviRC> m_unk0x0c;
    CDaviRCPtr<CDaviRC> m_unk0x10;
    DaviArray<void*> m_unk0x14;
    CDaviRCPtr<CDaviRC> m_unk0x20;
    CDaviRCPtr<CDaviRC> m_unk0x24;
    int m_unk0x28;
    float m_unk0x2c;
};

// FUNCTION: KNIGHTRIDER 0x004074e0
CAppCameraPropertyStaticTargetView::CAppCameraPropertyStaticTargetView()
    : CDaviCameraPropertyStatic(""), m_unk0x28(-1), m_unk0x2c(1.0f)
{
    g_unk0x00659394 = false;
}

class CLeaf0x004f79b0 {
public:
    void Unk0x004f79b0(); // matched in leaf_getters_50d.cpp
};

class CUnkOptimizer {
public:
    void Unk0x004f7b00(const IniSection* p_section);

    char m_unk0x00[0x08];
    float m_minDistance; // 0x08
    float m_unk0x0c;
    float m_maxAngle; // 0x10, in radians
    char m_unk0x14[0x34 - 0x14];
    bool m_optimize; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x004f7b00
void CUnkOptimizer::Unk0x004f7b00(const IniSection* p_section)
{
    m_optimize = p_section->GetBool("Optimize", m_optimize);
    m_minDistance = p_section->GetFloat("OptimizeMinDist", m_minDistance);
    // The file holds degrees.
    m_maxAngle = p_section->GetFloat("OptimizeMaxAngle", m_maxAngle * 57.2957763671875f) * 0.0174532924f;
    reinterpret_cast<CLeaf0x004f79b0*>(this)->Unk0x004f79b0();
}

class CUnk0x004c62a0 {
public:
    int Unk0x004c62a0(); // matched in trivial_methods.cpp
};

class CUnk0x004c62b0 {
public:
    int Unk0x004c62b0(); // matched in trivial_methods.cpp
};

struct CUnkJoystickDevice {
    virtual void __stdcall V00();
    virtual void __stdcall V04();
    virtual void __stdcall V08();
    virtual void __stdcall V0c();
    virtual void __stdcall V10();
    virtual void __stdcall V14();
    virtual void __stdcall V18();
    virtual long __stdcall Acquire();
    virtual void __stdcall V20();
    virtual long __stdcall GetDeviceState(int p_size, void* p_state);
    virtual void __stdcall V28();
    virtual void __stdcall V2c();
    virtual void __stdcall V30();
    virtual void __stdcall V34();
    virtual void __stdcall V38();
    virtual void __stdcall V3c();
    virtual void __stdcall V40();
    virtual void __stdcall V44();
    virtual void __stdcall V48();
    virtual void __stdcall V4c();
    virtual void __stdcall V50();
    virtual void __stdcall V54();
    virtual void __stdcall V58();
    virtual void __stdcall V5c();
    virtual void __stdcall V60();
    virtual long __stdcall Poll();
};

struct CUnkJoystickState {
    int m_values[20];
};

class CUnkJoystick {
public:
    void Unk0x004c79c0();

    CUnkJoystickDevice* Base()
    {
        return reinterpret_cast<CUnkJoystickDevice*>(reinterpret_cast<CUnk0x004c62a0*>(this)->Unk0x004c62a0());
    }
    CUnkJoystickDevice* Device()
    {
        return reinterpret_cast<CUnkJoystickDevice*>(reinterpret_cast<CUnk0x004c62b0*>(this)->Unk0x004c62b0());
    }

    char m_unk0x00[0x88];
    CUnkJoystickState m_state; // 0x88
};

// FUNCTION: KNIGHTRIDER 0x004c79c0
void CUnkJoystick::Unk0x004c79c0()
{
    Device()->Poll();
    if (Base()->GetDeviceState(sizeof(m_state), &m_state)) {
        if (!Device()->Acquire()) {
            Device()->GetDeviceState(sizeof(m_state), &m_state);
        }
        else {
            memset(&m_state, 0, sizeof(m_state));
        }
    }
}

class CUnk0x0050b8f0 {
public:
    void Unk0x0050b8f0(float p_steering);
};

class CUnk0x0050b910 {
public:
    void Unk0x0050b910(int p_unk);
};

class CUnk0x0050b930 {
public:
    void Unk0x0050b930(float p_gas);
};

class CUnk0x0050b950 {
public:
    void Unk0x0050b950(float p_brake);
};

class CUnk0x0050b970 {
public:
    void Unk0x0050b970(bool p_boosted);
};

class CUnk0x0050b990 {
public:
    void Unk0x0050b990(int p_unk);
};

class CUnk0x0050b9b0 {
public:
    void Unk0x0050b9b0(int p_unk);
};

class CUnk0x0050b8b0 {
public:
    void Unk0x0050b8b0(int p_unk);
};

class CUnk0x0050b9d0 {
public:
    void Unk0x0050b9d0(int p_unk);
};

class CUnkControls {
public:
    void Unk0x0050b850();

};

// Puts every control back.
// FUNCTION: KNIGHTRIDER 0x0050b850
void CUnkControls::Unk0x0050b850()
{
    reinterpret_cast<CUnk0x0050b8f0*>(this)->Unk0x0050b8f0(0.0f);
    reinterpret_cast<CUnk0x0050b910*>(this)->Unk0x0050b910(0);
    reinterpret_cast<CUnk0x0050b930*>(this)->Unk0x0050b930(0.0f);
    reinterpret_cast<CUnk0x0050b950*>(this)->Unk0x0050b950(0.0f);
    reinterpret_cast<CUnk0x0050b970*>(this)->Unk0x0050b970(false);
    reinterpret_cast<CUnk0x0050b990*>(this)->Unk0x0050b990(0x3f800000); // 1.0f
    reinterpret_cast<CUnk0x0050b9b0*>(this)->Unk0x0050b9b0(1);
    reinterpret_cast<CUnk0x0050b8b0*>(this)->Unk0x0050b8b0(0);
    reinterpret_cast<CUnk0x0050b9d0*>(this)->Unk0x0050b9d0(0);
}

class CUnkRevs {
public:
    void Unk0x004ca650(float p_unk, float p_value, float p_override, float p_step);
    void Unk0x004ca6b0(float p_first, float p_second); // matched in tiny_methods2.cpp

    int m_unk0x00;
    float m_unk0x04;
    float m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x004ca650
void CUnkRevs::Unk0x004ca650(float p_unk, float p_value, float p_override, float p_step)
{
    if (p_override == 0.0f) {
        Unk0x004ca6b0(p_value, p_step);
    }
    else if (p_unk != 1.0f) {
        Unk0x004ca6b0((1.0f - p_unk) * p_value, p_step);
    }
    else {
        m_unk0x04 = m_unk0x08;
    }
}

struct CUnkMessageInfo {
    char m_unk0x00[0x0c];
    int m_kind; // 0x0c
};

struct CUnkMessage {
    CUnkMessageInfo* m_info;
};

// CDaviMenuControlButton is the game's name; the slots are ours.
class CDaviMenuControlButton {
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
    virtual bool Unk0x78(CUnkMessage* p_message, int p_unk);
    virtual CDaviMenuControlButton* Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94();
    virtual void Unk0x98(int p_unk);

    bool Unk0x00492c30(CUnkMessage* p_message, int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00492c30
bool CDaviMenuControlButton::Unk0x00492c30(CUnkMessage* p_message, int p_unk)
{
    if (p_message->m_info->m_kind != 0x3ed) {
        if (Unk0x7c() && Unk0x7c() != this) {
            return Unk0x7c()->Unk0x78(p_message, p_unk);
        }
        return false;
    }
    Unk0x98(0);
    return true;
}

class CUnkNumberedA : public CDaviRC {
};

class CUnkRoundRobinOwner {
public:
    CDaviRCPtr<CUnkNumberedA> Unk0x004c68b0(int p_number);
};

class CLeaf0x004c77b0 {
public:
    float Unk0x004c77b0(); // matched in leaf_getters_100d.cpp
};

class CUnkWindowState {
public:
    int Unk0x004c7630() const; // matched in tiny_methods.cpp
};

class CUnkNumberedOwner : public CUnkRoundRobinOwner {
public:
    float Unk0x004c6980(int p_number);
    bool Unk0x004c69e0(int p_number);
};

// FUNCTION: KNIGHTRIDER 0x004c6980
float CUnkNumberedOwner::Unk0x004c6980(int p_number)
{
    CDaviRCPtr<CUnkNumberedA> found = Unk0x004c68b0(p_number);
    if (found.Get()) {
        return reinterpret_cast<CLeaf0x004c77b0*>(found.Get())->Unk0x004c77b0();
    }
    return 0.0f;
}

// FUNCTION: KNIGHTRIDER 0x004c69e0
bool CUnkNumberedOwner::Unk0x004c69e0(int p_number)
{
    CDaviRCPtr<CUnkNumberedA> found = Unk0x004c68b0(p_number);
    if (found.Get()) {
        // Matched elsewhere as returning int; here the caller takes a byte.
        typedef bool (CUnkWindowState::*Test)() const;
        Test test = reinterpret_cast<Test>(&CUnkWindowState::Unk0x004c7630);
        return (reinterpret_cast<CUnkWindowState*>(found.Get())->*test)();
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x00407650
void CUnkTargetViewCamera::Unk0x00407650(const CUnkViewMission* p_mission)
{
    if (!m_camera.Get()) {
        m_camera = new CUnkViewCamera;
        m_camera->m_target = p_mission->m_goal->m_object.Get();
    }
}
