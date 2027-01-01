// Functions that had no stub yet: constructors, game state handlers and small updates. The class names that
// start with C and no CUnk are the game's (from its RTTI); member names and method names are ours.

#include "countdown.h"
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "zeroed.h"

#include <math.h>
#include <string.h>

class CDaviGameObjectType {
public:
    CDaviGameObjectType(const DaviString& p_name);
    virtual ~CDaviGameObjectType();

    char m_unk0x04[0x34 - 0x04];
};

// VTABLE: KNIGHTRIDER 0x00614e2c
class CDaviGameObjectGraphicalVehicleType : public CDaviGameObjectType {
public:
    CDaviGameObjectGraphicalVehicleType();

    bool m_unk0x34;
    bool m_unk0x35;
    float m_unk0x38;
    float m_unk0x3c;
    DaviArray<CDaviRCPtr<CDaviRC> > m_unk0x40;
};

// SYNTHETIC: KNIGHTRIDER 0x00503530
// CDaviGameObjectGraphicalVehicleType::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x005034d0
CDaviGameObjectGraphicalVehicleType::CDaviGameObjectGraphicalVehicleType()
    : CDaviGameObjectType("GraphicVehicle"), m_unk0x34(false), m_unk0x35(true), m_unk0x38(100000.0f),
      m_unk0x3c(1.0f)
{
}

class CLeaf0x004bdf30 {
public:
    void Unk0x004bdf30(unsigned char p_unk); // matched in leaf_getters_50.cpp
};

// VTABLE: KNIGHTRIDER 0x00614cd8
class CDaviGameObjectSkidMarkType : public CDaviGameObjectType {
public:
    CDaviGameObjectSkidMarkType();

    CUnkZeroed<int> m_unk0x34;
    bool m_unk0x38;
    CUnkZeroed<int> m_unk0x3c;
    CUnkZeroed<int> m_unk0x40;
    CUnkZeroed<int> m_unk0x44;
    CUnkZeroed<int> m_unk0x48;
    CUnkZeroed<int> m_unk0x4c;
};

// FUNCTION: KNIGHTRIDER 0x004ffd60
CDaviGameObjectSkidMarkType::CDaviGameObjectSkidMarkType()
    : CDaviGameObjectType("SkidMarkType"), m_unk0x38(true)
{
    reinterpret_cast<CLeaf0x004bdf30*>(this)->Unk0x004bdf30(1);
}

struct CUnkTwoTexts {
    CUnkTwoTexts();

    bool m_unk0x00;
    DaviString m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18; // the constructor does not set it
    DaviString m_unk0x1c;
    DaviString m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
};

// FUNCTION: KNIGHTRIDER 0x004d4410
CUnkTwoTexts::CUnkTwoTexts()
    : m_unk0x00(false), m_unk0x04(""), m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(100), m_unk0x1c(""),
      m_unk0x20(""), m_unk0x24(0), m_unk0x28(-1), m_unk0x2c(-1)
{
}

class CUnkShownRows {
public:
    bool Unk0x004e72e0(const float* p_first, const float* p_second, float p_near);
};

// Whether two points are near each other along every axis.
// FUNCTION: KNIGHTRIDER 0x004e72e0
bool CUnkShownRows::Unk0x004e72e0(const float* p_first, const float* p_second, float p_near)
{
    if (static_cast<float>(fabs(p_second[0] - p_first[0])) > p_near) {
        return false;
    }
    if (static_cast<float>(fabs(p_second[1] - p_first[1])) > p_near) {
        return false;
    }
    if (static_cast<float>(fabs(p_second[2] - p_first[2])) > p_near) {
        return false;
    }
    return true;
}

float Unk0x004de9a0(float p_from, float p_to);

// A particle system (particle_system.h).
class CUnkDrawn {
public:
    void Unk0x004e7440();

    char m_unk0x00[0x134];
    CUnkCountdown m_life; // 0x134
    char m_unk0x144[0x14c - 0x144];
    float m_to;   // 0x14c
    float m_from; // 0x150
    char m_unk0x154[0x1e4 - 0x154];
    bool m_unk0x1e4;
    bool m_unk0x1e5;
    char m_unk0x1e6[0x26c - 0x1e6];
    float m_waited; // 0x26c: of the delay (0x004e711a, 0x004e7141)
};

// FUNCTION: KNIGHTRIDER 0x004e7440
void CUnkDrawn::Unk0x004e7440()
{
    m_life.Start(Unk0x004de9a0(m_from, m_to));
    m_unk0x1e4 = false;
    m_unk0x1e5 = true;
    m_waited = 0.0f;
}

// vehicle_making.h has the members.
class CVehicleType {
public:
    DaviString Unk0x0050ee70(int p_kind);
};

// The name of a level of detail, without using its object. CONFIRMED a method: 0x0050eed0 puts its own object in ecx for the
// call.
// FUNCTION: KNIGHTRIDER 0x0050ee70
DaviString CVehicleType::Unk0x0050ee70(int p_kind)
{
    DaviString name;
    switch (p_kind) {
    case 0:
        name = "low";
        break;
    case 1:
        name = "medium";
        break;
    case 2:
        name = "high";
        break;
    default:
        name = "high";
        break;
    }
    return name;
}

class CUnk0x004c62a0 {
public:
    int Unk0x004c62a0(); // matched in trivial_methods.cpp
};

// A DirectInput device, as far as these two call it.
struct CUnkInputDevice {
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
};

struct CUnkAxes {
    int m_x;
    int m_y;
    int m_z;
    int m_buttons;
};

struct CUnkKeys {
    char m_down[256];
};

class CUnkPad {
public:
    void Unk0x004c8d70();

    CUnkInputDevice* Device()
    {
        return reinterpret_cast<CUnkInputDevice*>(reinterpret_cast<CUnk0x004c62a0*>(this)->Unk0x004c62a0());
    }

    char m_unk0x00[0x88];
    CUnkAxes m_state; // 0x88
};

// FUNCTION: KNIGHTRIDER 0x004c8d70
void CUnkPad::Unk0x004c8d70()
{
    if (Device()->GetDeviceState(sizeof(m_state), &m_state)) {
        if (!Device()->Acquire()) {
            Device()->GetDeviceState(sizeof(m_state), &m_state);
        }
        else {
            CUnkAxes* state = &m_state;
            state->m_x = 0;
            state->m_y = 0;
            state->m_z = 0;
            state->m_buttons = 0;
        }
    }
}

class CUnkKeyboard {
public:
    void Unk0x004c88c0();

    CUnkInputDevice* Device()
    {
        return reinterpret_cast<CUnkInputDevice*>(reinterpret_cast<CUnk0x004c62a0*>(this)->Unk0x004c62a0());
    }

    char m_unk0x00[0x84];
    CUnkKeys m_state; // 0x84
};

// FUNCTION: KNIGHTRIDER 0x004c88c0
void CUnkKeyboard::Unk0x004c88c0()
{
    if (Device()->GetDeviceState(sizeof(m_state), &m_state)) {
        if (!Device()->Acquire()) {
            Device()->GetDeviceState(sizeof(m_state), &m_state);
        }
        else {
            memset(&m_state, 0, sizeof(m_state));
        }
    }
}

class CUnkHeld;

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // matched in small_methods2.cpp
};

class CUnkHeld : public CDaviRC {
};

struct CUnkVideoEventInfo {
    char m_unk0x00[0x08];
    int m_kind; // 0x08
};

// CDaviVideoGameState is the game's name.
class CDaviVideoGameState : public CUnkCallee0x004be8a0 {
public:
    bool Unk0x004e2320(int p_unk, CUnkVideoEventInfo** p_event, int p_unk2);
    bool Unk0x004e2380(int p_unk, int p_unk2, CUnkVideoEventInfo** p_event, int p_unk3);

    void Stop()
    {
        m_video = 0;
        m_done = true;
        Unk0x004be8a0(2, CDaviRCPtr<CUnkHeld>());
    }

    char m_unk0x00[0x14];
    bool m_done; // 0x14
    char m_unk0x15[0x30 - 0x15];
    CDaviRCPtr<CDaviRC> m_video; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004e2320
bool CDaviVideoGameState::Unk0x004e2320(int p_unk, CUnkVideoEventInfo** p_event, int p_unk2)
{
    if ((*p_event)->m_kind == 4) {
        Stop();
    }
    return true;
}

// FUNCTION: KNIGHTRIDER 0x004e2380
bool CDaviVideoGameState::Unk0x004e2380(int p_unk, int p_unk2, CUnkVideoEventInfo** p_event, int p_unk3)
{
    if ((*p_event)->m_kind == 7) {
        Stop();
    }
    return true;
}

class CUnkModeUser {
public:
    bool Unk0x004e9980() const; // matched in tiny_methods2.cpp
};

struct CUnkAmount {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual int Unk0x08();
};

struct CUnkAmountRef {
    CUnkAmount* Get() const { return m_amount; }

    char m_unk0x00[0x08];
    CUnkAmount* m_amount; // 0x08
};

extern const float g_unk0x0060e420; // 1.0

// CEffectAnimatedCorona and CEffectAnimatedLight are the game's names.
class CEffectAnimatedCorona {
public:
    int Unk0x004eaed0();

    char m_unk0x00[0xd4];
    CUnkAmountRef* m_amount; // 0xd4
    CUnkAmountRef* m_source; // 0xd8
};

// FUNCTION: KNIGHTRIDER 0x004eaed0
int CEffectAnimatedCorona::Unk0x004eaed0()
{
    if (reinterpret_cast<CUnkModeUser*>(this)->Unk0x004e9980()
        || (m_source && m_source->m_amount && m_amount && m_amount->Get()->Unk0x08() > g_unk0x0060e420)) {
        return 1;
    }
    return 0;
}

class CEffectAnimatedLight {
public:
    int Unk0x004eb920();

    char m_unk0x00[0xc4];
    bool m_unk0xc4;
    char m_unk0xc5[0xd4 - 0xc5];
    int m_unk0xd4;
    int m_unk0xd8;
};

// FUNCTION: KNIGHTRIDER 0x004eb920
int CEffectAnimatedLight::Unk0x004eb920()
{
    if (reinterpret_cast<CUnkModeUser*>(this)->Unk0x004e9980()
        || (m_unk0xc4 && (m_unk0xd8 || m_unk0xd4))) {
        return 1;
    }
    return 0;
}
