// Small functions that had no stub yet: constructors and methods of small objects. The class names, member
// names and method names are ours unless a comment says otherwise.

#include "davi_string.h"

#include <math.h>

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

struct CUnkIds {
    CUnkIds();

    int m_ids[12];
    bool m_unk0x30;
    bool m_unk0x31;
    float m_unk0x34;
};

// FUNCTION: KNIGHTRIDER 0x00507800
CUnkIds::CUnkIds()
{
    m_ids[0] = -1;
    m_ids[1] = -1;
    m_ids[2] = -1;
    m_ids[3] = -1;
    m_ids[4] = -1;
    m_ids[5] = -1;
    m_ids[6] = -1;
    m_ids[7] = -1;
    m_ids[8] = -1;
    m_ids[9] = -1;
    m_ids[10] = -1;
    m_ids[11] = -1;
    m_unk0x34 = 1.0f;
    m_unk0x30 = false;
    m_unk0x31 = false;
}

struct CUnkTuning {
    CUnkTuning();

    int m_unk0x00;
    int m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
    float m_unk0x10;
    float m_unk0x14;
    float m_unk0x18;
    float m_unk0x1c;
    bool m_unk0x20;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0051eaf0
CUnkTuning::CUnkTuning()
    : m_unk0x00(15), m_unk0x04(10), m_unk0x08(0.6f), m_unk0x0c(0.6f), m_unk0x10(0.95f), m_unk0x14(0.95f),
      m_unk0x18(1.0f), m_unk0x1c(1.1f), m_unk0x20(false)
{
}

class CAIVehicleDriver {
public:
    CAIVehicleDriver(void* p_unk0, void* p_unk1, void* p_unk2);
    virtual ~CAIVehicleDriver();

    char m_unk0x04[0x174 - 0x04];
};

// STUB: KNIGHTRIDER 0x00519cc0
CAIVehicleDriver::CAIVehicleDriver(void* p_unk0, void* p_unk1, void* p_unk2)
{
}
#pragma auto_inline(on)

class CAppAIVehicleCollisionHandler {
public:
    CAppAIVehicleCollisionHandler(void* p_owner); // leaf_methods_three.cpp

    char m_unk0x00[0x20];
};

class CAppAIVehicleDriver : public CAIVehicleDriver {
public:
    CAppAIVehicleDriver(void* p_unk0, void* p_unk1, void* p_unk2, void* p_unk3);
    virtual ~CAppAIVehicleDriver();

    void* m_unk0x174;
    CUnkTuning m_tuning; // 0x178
    char m_unk0x19c[0x1a0 - 0x19c];
    int m_unk0x1a0;
    CAppAIVehicleCollisionHandler* m_handler; // 0x1a4
    bool m_unk0x1a8;
};

// FUNCTION: KNIGHTRIDER 0x0051e3e0
CAppAIVehicleDriver::CAppAIVehicleDriver(void* p_unk0, void* p_unk1, void* p_unk2, void* p_unk3)
    : CAIVehicleDriver(p_unk0, p_unk2, p_unk3), m_unk0x174(p_unk1), m_unk0x1a0(0), m_handler(0), m_unk0x1a8(false)
{
    m_handler = new CAppAIVehicleCollisionHandler(this);
}

struct CUnkImpact {
    CUnkImpact();

    int m_unk0x00[4];
    float m_unk0x10;
    int m_unk0x14;
    bool m_unk0x18;
    bool m_unk0x19;
    int m_unk0x1c[4];
    float m_unk0x2c[4];
};

// FUNCTION: KNIGHTRIDER 0x004c9650
CUnkImpact::CUnkImpact()
{
    m_unk0x00[0] = 0;
    m_unk0x00[1] = 0;
    m_unk0x00[2] = 0;
    m_unk0x00[3] = 0;
    m_unk0x10 = 1.0f;
    m_unk0x19 = false;
    m_unk0x18 = false;
    m_unk0x14 = 0;
    for (int i = 0; i < 4; i++) {
        m_unk0x1c[i] = 0;
        m_unk0x2c[i] = 0.25f;
    }
}

struct CUnkKeyed {
    char m_unk0x00[0x20];
    int m_key; // 0x20
};

class CUnkKeyedList {
public:
    CUnkKeyed* Unk0x00531ee0(int p_key);

    char m_unk0x00[0x08];
    CUnkKeyed** m_items; // 0x08
    int m_count;         // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00531ee0
CUnkKeyed* CUnkKeyedList::Unk0x00531ee0(int p_key)
{
    CUnkKeyed* found = 0;
    for (int i = 0; i < m_count; i++) {
        if (m_items[i]->m_key == p_key) {
            found = m_items[i];
            break;
        }
    }
    return found;
}

struct CUnkShape {
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
};

class CUnkShapeList {
public:
    void Unk0x00515c70(int p_index);

    char m_unk0x00[0x08];
    CUnkShape** m_items; // 0x08
    int m_count;         // 0x0c
    int m_unk0x10;
    int m_current; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x00515c70
void CUnkShapeList::Unk0x00515c70(int p_index)
{
    bool hide = p_index < m_current;
    for (int i = 0; i < m_count; i++) {
        CUnkShape* shape = m_items[i];
        if (hide) {
            shape->m_flags |= 1;
        }
        else {
            shape->m_flags &= ~1;
        }
    }
}

struct CUnkSwitches {
    char m_unk0x00[0x38];
    bool m_on; // 0x38
};

class CUnkMade {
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
    virtual int Unk0x60(int p_first, int p_second);

    void Unk0x0050fa00(int p_first, int p_second);

    char m_unk0x04[0x278 - 0x04];
    int m_made; // 0x278
};

// FUNCTION: KNIGHTRIDER 0x0050fa00
void CUnkMade::Unk0x0050fa00(int p_first, int p_second)
{
    if (reinterpret_cast<CUnkSwitches*>(g_unk0x0065b5f4)->m_on) {
        m_made = Unk0x60(p_first, p_second);
    }
    else {
        m_made = 0;
    }
}

struct CUnkMatrix {
    int m_values[9];
};

struct CUnkTurned {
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
    virtual void Unk0x60(float p_time, int p_unk);

    char m_unk0x04[0x2c - 0x04];
    CUnkMatrix m_matrix; // 0x2c
};

struct CUnkTurnedHolder {
    char m_unk0x00[0x08];
    CUnkTurned* m_turned; // 0x08
};

class CUnkTurner {
public:
    void Unk0x004bd9e0(const CUnkMatrix& p_matrix);

    char m_unk0x00[0xc8];
    CUnkTurnedHolder* m_holder; // 0xc8
};

// FUNCTION: KNIGHTRIDER 0x004bd9e0
void CUnkTurner::Unk0x004bd9e0(const CUnkMatrix& p_matrix)
{
    if (m_holder) {
        m_holder->m_turned->m_matrix = p_matrix;
        m_holder->m_turned->Unk0x60(-1.0f, 1);
    }
}

extern const float g_unk0x0060e420; // 1.0

class CUnkFraction {
public:
    void Unk0x00504dd0(float p_value);

    int m_unk0x00;
    float m_value; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x00504dd0
void CUnkFraction::Unk0x00504dd0(float p_value)
{
    m_value = p_value;
    if (p_value < 0.0f) {
        m_value = 0.0f;
    }
    if (m_value > g_unk0x0060e420) {
        m_value = 1.0f;
    }
}

class CUnkGoalTimer {
public:
    void Unk0x00522540(const float* p_time);

    char m_unk0x00[0x38];
    int m_unk0x38;
    int m_unk0x3c;
    float m_start; // 0x40
    int m_state;   // 0x44
};

// FUNCTION: KNIGHTRIDER 0x00522540
void CUnkGoalTimer::Unk0x00522540(const float* p_time)
{
    if (*p_time - m_start > 3.0f) {
        m_state = 1;
        m_unk0x3c = 0;
        m_unk0x38 = 0;
    }
    else {
        m_unk0x38 = 0;
        m_state = 1;
    }
}

struct CUnkRect {
    char m_unk0x00[0x154];
    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
};

class CUnkView {
public:
    void Unk0x00485480();

    char m_unk0x00[0x08];
    CUnkRect* m_rect; // 0x08
    float m_angleX;   // 0x0c
    float m_angleY;   // 0x10
};

// The angles of a view from the size of its rectangle.
// FUNCTION: KNIGHTRIDER 0x00485480
void CUnkView::Unk0x00485480()
{
    float* rect = &m_rect->m_left;
    m_angleX = static_cast<float>(atan2(fabs(rect[1] - rect[0]), 2.0)) * 114.591552734375f;
    m_angleY = static_cast<float>(atan2(fabs(rect[3] - rect[2]), 2.0)) * 114.591552734375f;
}

class CLeaf0x004c77b0 {
public:
    float Unk0x004c77b0(); // matched in leaf_getters_100d.cpp
};

class CUnkWheels {
public:
    bool Unk0x004c5d80();

    CLeaf0x004c77b0** m_items; // 0x00
    int m_count;               // 0x04
};

// Whether every one of them is above the limit.
// FUNCTION: KNIGHTRIDER 0x004c5d80
bool CUnkWheels::Unk0x004c5d80()
{
    int above = 0;
    int count = m_count;
    for (int i = 0; i < count; i++) {
        if (m_items[i]->Unk0x004c77b0() > 0.0010000000474974513f) {
            above++;
        }
    }
    return above == count;
}

// The steering angle goes through the slots at 0x4c and 0x50. STRONGLY SUPPORTED by CPhysicalRayController, whose slot
// at 0x4c (0x005f7210) turns the axles of a number of wheels with it, one by one.
struct CUnkSteeredWheels {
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
    virtual void Unk0x4c(float p_steering);
    virtual void Unk0x50(float p_steering);
};

class CUnkSteeredVehicle {
public:
    void Unk0x004ce420(float p_steering, bool p_unk);

    char m_unk0x00[0xc4];
    CUnkSteeredWheels* m_system; // 0xc4
    char m_unk0xc8[0x15c - 0xc8];
    float m_steering; // 0x15c
};

// FUNCTION: KNIGHTRIDER 0x004ce420
void CUnkSteeredVehicle::Unk0x004ce420(float p_steering, bool p_unk)
{
    m_steering = p_steering;
    m_system->Unk0x4c(p_steering);
    m_system->Unk0x50(m_steering);
    m_system->Unk0x3c();
}

struct CUnkPlayedSound {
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
    virtual void Unk0x30(int p_unk);
    virtual void Unk0x34();
    virtual void Unk0x38(int p_first, int p_second);
    virtual void Unk0x3c(int p_unk);
};

struct CUnkPlayedSounds {
    char m_unk0x00[0x1c];
    CUnkPlayedSound** m_sounds; // 0x1c
};

// CAudibleVehicleEngine is the game's name (from its RTTI).
class CAudibleVehicleEngine {
public:
    void Unk0x004fe650(int p_unk);
    void Unk0x004fe690(int p_unk);
    void Unk0x004fe6d0(int p_first, int p_second);

    char m_unk0x00[0x58];
    int* m_sounds; // 0x58
    int m_count;   // 0x5c
};

// FUNCTION: KNIGHTRIDER 0x004fe650
void CAudibleVehicleEngine::Unk0x004fe650(int p_unk)
{
    for (int i = 0; i < m_count; i++) {
        int sound = m_sounds[i];
        reinterpret_cast<CUnkPlayedSounds*>(g_unk0x0065b5f4)->m_sounds[sound]->Unk0x30(p_unk);
    }
}

// FUNCTION: KNIGHTRIDER 0x004fe690
void CAudibleVehicleEngine::Unk0x004fe690(int p_unk)
{
    for (int i = 0; i < m_count; i++) {
        int sound = m_sounds[i];
        reinterpret_cast<CUnkPlayedSounds*>(g_unk0x0065b5f4)->m_sounds[sound]->Unk0x3c(p_unk);
    }
}

// FUNCTION: KNIGHTRIDER 0x004fe6d0
void CAudibleVehicleEngine::Unk0x004fe6d0(int p_first, int p_second)
{
    for (int i = 0; i < m_count; i++) {
        int sound = m_sounds[i];
        reinterpret_cast<CUnkPlayedSounds*>(g_unk0x0065b5f4)->m_sounds[sound]->Unk0x38(p_first, p_second);
    }
}

class CUnkPhase {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();

    bool Unk0x00602190();

    int m_unk0x04;
    int m_phase; // 0x08
    char m_unk0x0c[0x10];
    float m_time; // 0x1c
    char m_unk0x20[0x0c];
    int m_unk0x2c;
    int m_unk0x30;
};

// FUNCTION: KNIGHTRIDER 0x00602190
bool CUnkPhase::Unk0x00602190()
{
    if (m_phase == 3 && m_time <= 0.0f) {
        m_unk0x30 = 0;
        m_unk0x2c = 0;
        m_phase = 0;
        m_time = 0.0f;
        Unk0x0c();
        return true;
    }
    m_phase = 3;
    return false;
}

// CDaviMenuControl is the game's name (from its RTTI); the slots are ours.
class CDaviMenuControl {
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
    virtual bool Unk0x58(int p_first, int p_second, int p_third); // name guessed
    virtual bool Unk0x5c(int p_first, int p_second, int p_third); // name guessed
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual bool Unk0x74(int p_first, int p_second);
    virtual bool Unk0x78(int p_first, int p_second);
    virtual CDaviMenuControl* Unk0x7c();

    bool Unk0x004921a0(int p_first, int p_second, int p_third); // name guessed
    bool Unk0x004921e0(int p_first, int p_second, int p_third); // name guessed
    bool Unk0x00492220(int p_first, int p_second);
    bool Unk0x00492260(int p_first, int p_second);
};

// FUNCTION: KNIGHTRIDER 0x004921a0
bool CDaviMenuControl::Unk0x004921a0(int p_first, int p_second, int p_third)
{
    if (Unk0x7c() && Unk0x7c() != this) {
        return Unk0x7c()->Unk0x58(p_first, p_second, p_third);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004921e0
bool CDaviMenuControl::Unk0x004921e0(int p_first, int p_second, int p_third)
{
    if (Unk0x7c() && Unk0x7c() != this) {
        return Unk0x7c()->Unk0x5c(p_first, p_second, p_third);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x00492220
bool CDaviMenuControl::Unk0x00492220(int p_first, int p_second)
{
    if (Unk0x7c() && Unk0x7c() != this) {
        return Unk0x7c()->Unk0x74(p_first, p_second);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x00492260
bool CDaviMenuControl::Unk0x00492260(int p_first, int p_second)
{
    if (Unk0x7c() && Unk0x7c() != this) {
        return Unk0x7c()->Unk0x78(p_first, p_second);
    }
    return false;
}

class CFormDifficulty {
private:
    friend class CUnkButtonForm;
    bool Unk0x0053e320(); // in form_windows.cpp
};

class CUnkButtonForm {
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
    virtual void Unk0xa0();
    virtual void Unk0xa4();
    virtual void Unk0xa8();
    virtual void Unk0xac();
    virtual void Unk0xb0();
    virtual void Unk0xb4();
    virtual void Unk0xb8();
    virtual void Unk0xbc();
    virtual void Unk0xc0();
    virtual void Unk0xc4();
    virtual void Unk0xc8();
    virtual void Unk0xcc();
    virtual void Unk0xd0();
    virtual void Unk0xd4();
    virtual void Unk0xd8();
    virtual void Unk0xdc();
    virtual void Unk0xe0();
    virtual void Unk0xe4();
    virtual void Unk0xe8();
    virtual void Unk0xec(int p_unk);

    bool Unk0x0053e820(int p_unk); // matched in form_button_texts.cpp
    bool Unk0x00541cb0();

    char m_unk0x04[0x284 - 0x04];
    int m_state; // 0x284
    int m_unk0x288;
    int m_unk0x28c;
};

// FUNCTION: KNIGHTRIDER 0x00541cb0
bool CUnkButtonForm::Unk0x00541cb0()
{
    if (Unk0x0053e820(1) && m_unk0x28c == 0) {
        Unk0xec(0);
        m_state = 3;
        reinterpret_cast<CFormDifficulty*>(this)->Unk0x0053e320();
    }
    return false;
}

// CDaviGameObjectType and CEffect are the game's names (from its RTTI); what is in them is not needed here.
class CDaviGameObjectType {
public:
    CDaviGameObjectType(const DaviString& p_name);
    virtual void Unk0x00();

    char m_unk0x04[0x34 - 0x04];
};

// VTABLE: KNIGHTRIDER 0x006147d8
class CUnkType0x004f9530 : public CDaviGameObjectType {
public:
    CUnkType0x004f9530();
    virtual void Unk0x00() {}

    int m_unk0x34;
};

// FUNCTION: KNIGHTRIDER 0x004f9530
CUnkType0x004f9530::CUnkType0x004f9530() : CDaviGameObjectType("EffectRealTimeEnvMap"), m_unk0x34(0)
{
}
