// More small functions of one shape each. All names are ours. A STUB is not written yet.

#pragma auto_inline(off)

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0();
};

#include "davi_rc.h"
#include "davi_rc_ptr.h"

// A game state and the state above it (davi_rc.h counts the pointers). LIKELY CDaviGameState, as the walks of
// game_state_tree.cpp; the two names here are the ones the callers were matched with.
class CUnkHeld : public CDaviRC {
public:
    void Unk0x004be940(CDaviRCPtr<CUnkHeld> p_next);

    CDaviRCPtr<CUnkHeld> m_next; // 0x08
};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held);

    char m_unk0x00[0x0c];
    CDaviRCPtr<CUnkHeld> m_child; // 0x0c
    int m_unk0x10;                // 0x10
};

// As in trivial_methods.cpp: what the original calls to read a counted pointer.
class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10();
};

class CUnkObject0x004ab4e0 {
public:
    CUnkObject0x004ab4e0();

    char m_unk0x00[0x4c];
};

class CDaviKeyboardDevice {
public:
    CDaviKeyboardDevice();

    char m_unk0x00[0x188];
};

class CDaviMouseDevice {
public:
    CDaviMouseDevice();

    char m_unk0x00[0xc4];
};

class CDaviJoystickDevice {
public:
    CDaviJoystickDevice();

    char m_unk0x00[0x110];
};

class CUnkBase0x005f5db0 {
public:
    CUnkBase0x005f5db0();
};

class CPhysicalVehicle;

// VTABLE: KNIGHTRIDER 0x0061539c
class CUnkObject0x005168c0 {
public:
    CUnkObject0x005168c0();
    virtual ~CUnkObject0x005168c0();
    void Unk0x00516a00();

    int m_unk0x4;
    int m_unk0x8;
    int m_unk0xc;
    int m_unk0x10;
    bool m_unk0x14;
    char m_unk0x15[3];
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    char m_unk0x2c[0x34];
    int m_unk0x60;
    int m_unk0x64;
    int m_unk0x68;
    int m_unk0x6c;
    int m_unk0x70;
    char m_unk0x74[0x34];
    int m_unk0xa8;
    int m_unk0xac;
};

extern const float g_unk0x00614968;
extern const float g_unk0x0061496c;

class CUnkBase0x0050a2a0 {
public:
    CUnkBase0x0050a2a0() { Unk0x0050a2a0(); }

    void Unk0x0050a2a0();

    float m_unk0x00;
    float m_unk0x04;
};

class CUnkTable0x24 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void Unk0x24(int p_unk);
};

class CUnkTable0x28 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void Unk0x28(bool p_unk);
};

class CUnkTable0x08 {
public:
    virtual void V00();
    virtual void V01();
    virtual void Unk0x08(float p_steering);
};

class CUnkTable0x0c {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void Unk0x0c(int p_unk);
};

class CUnkTable0x10 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void Unk0x10(float p_gas);
};

class CUnkTable0x14 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void Unk0x14(float p_brake);
};

class CUnkTable0x18 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void Unk0x18(bool p_boosted);
};

class CUnkTable0x1c {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void Unk0x1c(int p_unk);
};

class CUnkTable0x20 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void Unk0x20(int p_unk);
};

class CUnkTable0x2c {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0a();
    virtual void Unk0x2c(int p_unk);
};

// The game calls it CAIGoalComposite (from its RTTI).
class CAIGoalComposite {
public:
    CAIGoalComposite();

    char m_unk0x00[0x1c];
};

class CUnkBase0x0052a040 {
public:
    CUnkBase0x0052a040() { Unk0x0052a040(); }

    void Unk0x0052a040();

    unsigned int m_flag : 7; // name guessed
    unsigned int m_unk0x00 : 25;
};

// FUNCTION: KNIGHTRIDER 0x0052a040
void CUnkBase0x0052a040::Unk0x0052a040()
{
    m_flag = 0;
}

// The class of the object that CMemoryCardGameState keeps at m_0x34. name guessed
// As in deleting_destructors2.cpp.
class CMemoryCardTarget {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08(int p_unk0, int p_unk1);
    void Unk0x004be9a0(int p_unk0, int p_unk1);
};

// FUNCTION: KNIGHTRIDER 0x004be8a0
void CUnkCallee0x004be8a0::Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held)
{
    if (m_child.Get()) {
        reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x004a6b10*>(&m_child)->Unk0x004a6b10())->Unk0x004be940(0);
    }
    m_child = p_held;
    m_unk0x10 = p_unk;
    if (m_child.Get()) {
        reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x004a6b10*>(&m_child)->Unk0x004a6b10())
            ->Unk0x004be940(reinterpret_cast<CUnkHeld*>(this));
    }
}

// FUNCTION: KNIGHTRIDER 0x004be940
void CUnkHeld::Unk0x004be940(CDaviRCPtr<CUnkHeld> p_next)
{
    m_next = p_next;
}

// FUNCTION: KNIGHTRIDER 0x004be9a0
void CMemoryCardTarget::Unk0x004be9a0(int p_unk0, int p_unk1)
{
    V08(p_unk0, p_unk1);
}

// STUB: KNIGHTRIDER 0x005f5db0
CUnkBase0x005f5db0::CUnkBase0x005f5db0()
{
}

// STUB: KNIGHTRIDER 0x00516a00
void CUnkObject0x005168c0::Unk0x00516a00()
{
}

// FUNCTION: KNIGHTRIDER 0x005168c0
CUnkObject0x005168c0::CUnkObject0x005168c0()
    : m_unk0x4(0), m_unk0x8(0), m_unk0xc(0), m_unk0x10(0), m_unk0x14(false), m_unk0x18(0), m_unk0x1c(0), m_unk0x20(0),
      m_unk0x24(0), m_unk0x28(0), m_unk0x60(0), m_unk0x64(0), m_unk0x68(0), m_unk0x6c(0), m_unk0x70(0), m_unk0xa8(0),
      m_unk0xac(0)
{
    Unk0x00516a00();
}

extern const float g_unk0x00614968; // float_constants.cpp
extern const float g_unk0x0061496c;

// FUNCTION: KNIGHTRIDER 0x0050a2a0
void CUnkBase0x0050a2a0::Unk0x0050a2a0()
{
    m_unk0x00 = g_unk0x00614968;
    m_unk0x04 = g_unk0x0061496c;
}

class CUnk0x0040c9b0 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x0040c9b0(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0040c9b0
void CUnk0x0040c9b0::Unk0x0040c9b0(int p_unused)
{
    Unk0x004be8a0(5, 0);
}

class CUnk0x00410f50 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x00410f50(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x00410f50
void CUnk0x00410f50::Unk0x00410f50(int p_unused)
{
    Unk0x004be8a0(7, 0);
}

class CUnk0x004110f0 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x004110f0(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x004110f0
void CUnk0x004110f0::Unk0x004110f0(int p_unused)
{
    Unk0x004be8a0(9, 0);
}

class CUnk0x00414ed0 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x00414ed0(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x00414ed0
void CUnk0x00414ed0::Unk0x00414ed0(int p_unused)
{
    Unk0x004be8a0(14, 0);
}

class CUnk0x004185c0 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x004185c0(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x004185c0
void CUnk0x004185c0::Unk0x004185c0(int p_unused)
{
    Unk0x004be8a0(6, 0);
}

class CUnk0x0041b5a0 {
public:
    void Unk0x0041b5a0(int p_unk1, int p_unk2);

    char m_unk0x00[0x304];
    int m_unk0x304;
    int m_unk0x308;
};

// FUNCTION: KNIGHTRIDER 0x0041b5a0
void CUnk0x0041b5a0::Unk0x0041b5a0(int p_unk1, int p_unk2)
{
    m_unk0x304 = p_unk1;
    m_unk0x308 = p_unk2;
}

class CUnk0x00435a40 {
public:
    void Unk0x00435a40(int p_unk1, int p_unk2);

    char m_unk0x00[0x44];
    int m_unk0x44;
    int m_unk0x48;
};

// FUNCTION: KNIGHTRIDER 0x00435a40
void CUnk0x00435a40::Unk0x00435a40(int p_unk1, int p_unk2)
{
    m_unk0x44 = p_unk1;
    m_unk0x48 = p_unk2;
}

CUnkObject0x004ab4e0* Unk0x004ab490();

// FUNCTION: KNIGHTRIDER 0x004ab490
CUnkObject0x004ab4e0* Unk0x004ab490()
{
    return new CUnkObject0x004ab4e0;
}

class CUnk0x004c5860 {
public:
    CUnk0x004c5860();

    int m_unk0x00;
};

// FUNCTION: KNIGHTRIDER 0x004c5860
CUnk0x004c5860::CUnk0x004c5860()
{
    m_unk0x00 = 0;
}

class CUnk0x004c7610 {
public:
    void Unk0x004c7610(int p_unk1, float p_unk2);

    char m_unk0x00[0x24];
    int m_unk0x24;
    float m_unk0x28;
};

// FUNCTION: KNIGHTRIDER 0x004c7610
void CUnk0x004c7610::Unk0x004c7610(int p_unk1, float p_unk2)
{
    m_unk0x24 = p_unk1;
    m_unk0x28 = p_unk2;
}

CDaviKeyboardDevice* Unk0x004c9380();

// FUNCTION: KNIGHTRIDER 0x004c9380
CDaviKeyboardDevice* Unk0x004c9380()
{
    return new CDaviKeyboardDevice;
}

CDaviMouseDevice* Unk0x004c93a0();

// FUNCTION: KNIGHTRIDER 0x004c93a0
CDaviMouseDevice* Unk0x004c93a0()
{
    return new CDaviMouseDevice;
}

CDaviJoystickDevice* Unk0x004c93c0();

// FUNCTION: KNIGHTRIDER 0x004c93c0
CDaviJoystickDevice* Unk0x004c93c0()
{
    return new CDaviJoystickDevice;
}

class CUnk0x004cc140 : public CUnkBase0x005f5db0 {
public:
    CUnk0x004cc140();
};

// FUNCTION: KNIGHTRIDER 0x004cc140
CUnk0x004cc140::CUnk0x004cc140()
{
}

// The vtable addresses below are the game's (data/classes.tsv: CPhysicalObject and CMapObject);
// the class and member names are ours. The sizes are what the program passes to operator new.
class CLeaf0x004cc740 {
public:
    void Unk0x004cc740(int p_unk); // leaf_getters_50.cpp
};

// Three numbers that start at nothing.
struct CUnkPhysicsVector {
    CUnkPhysicsVector() : x(0.0f), y(0.0f), z(0.0f) {}

    float x;
    float y;
    float z;
};

// Three numbers in the room of four.
struct CUnkPhysicsPoint {
    CUnkPhysicsPoint() {}
    CUnkPhysicsPoint(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
    float m_spare;
};

// VTABLE: KNIGHTRIDER 0x00613658
class CPhysicalObject {
public:
    CPhysicalObject();

    virtual ~CPhysicalObject();

    char m_unk0x004[0x008 - 0x004];
    int m_unk0x008;
    int m_unk0x00c;
    int m_unk0x010;
    CUnkPhysicsVector m_unk0x014;
    int m_unk0x020;
    int m_unk0x024;
    int m_unk0x028;
    bool m_unk0x02c;
    int m_unk0x030;
    CUnkPhysicsPoint m_unk0x034;
    CUnkPhysicsVector m_unk0x044;
    int m_unk0x050;
    int m_unk0x054;
    bool m_unk0x058;
    char m_unk0x059[0x0a4 - 0x059];
    int m_unk0x0a4;
    int m_unk0x0a8;
    int m_unk0x0ac;
    int m_unk0x0b0;
    int m_unk0x0b4;
    bool m_unk0x0b8;
    int m_unk0x0bc;
    int m_unk0x0c0; // the program allocates 0xc4 bytes for the object
};

// FUNCTION: KNIGHTRIDER 0x004cc580
CPhysicalObject::CPhysicalObject()
{
    m_unk0x0a4 = 0;
    reinterpret_cast<CLeaf0x004cc740*>(this)->Unk0x004cc740(0);
    m_unk0x0c0 = 0;
    m_unk0x034 = CUnkPhysicsPoint(0.0f, 0.0f, 0.0f);
    m_unk0x008 = 0;
    m_unk0x00c = 0;
    m_unk0x010 = 0;
    m_unk0x024 = 0;
    m_unk0x020 = 0;
    m_unk0x030 = 0;
    m_unk0x02c = false;
    m_unk0x028 = 0;
    m_unk0x050 = 0;
    m_unk0x054 = 0;
    m_unk0x058 = false;
    m_unk0x0a8 = 0;
    m_unk0x0ac = 0;
    m_unk0x0b0 = 0;
    m_unk0x0b4 = 0;
    m_unk0x0b8 = false;
    m_unk0x0bc = 0;
}

// VTABLE: KNIGHTRIDER 0x00613938
class CUnkObject0x004d2600 : public CPhysicalObject { // name guessed
public:
    CUnkObject0x004d2600() { }
};

// VTABLE: KNIGHTRIDER 0x00613958
class CUnkObject0x004d2630 : public CPhysicalObject { // name guessed
public:
    CUnkObject0x004d2630() { }
};

// FUNCTION: KNIGHTRIDER 0x004d2630
CUnkObject0x004d2630* Unk0x004d2630()
{
    return new CUnkObject0x004d2630;
}

// FUNCTION: KNIGHTRIDER 0x004d2600
CUnkObject0x004d2600* Unk0x004d2600()
{
    return new CUnkObject0x004d2600;
}

// Its constructor is at 0x004dedd0, in small_constructors.cpp.
class CDaviInterpolatedFormula {
public:
    CDaviInterpolatedFormula();

    char m_unk0x00[0x3c];
};

// The vehicle of the physics: CPhysicalVehicle is the game's name (from its RTTI), the member names are ours.
class CPhysicalVehicle : public CPhysicalObject {
public:
    CPhysicalVehicle();
    virtual ~CPhysicalVehicle();

    char m_unk0xc4[0x118 - 0xc4];
    int m_unk0x118;
    bool m_unk0x11c;
    char m_unk0x11d[0x130 - 0x11d];
    int m_unk0x130;
    char m_unk0x134[0x15c - 0x134];
    int m_unk0x15c;
    char m_unk0x160[0x1b4 - 0x160];
    int m_wheels; // 0x1b4
    int m_unk0x1b8;
    char m_unk0x1bc[0x1cc - 0x1bc];
    int m_unk0x1cc;
    int m_unk0x1d0;
    int m_unk0x1d4;
    int m_unk0x1d8;
    bool m_unk0x1dc[4];
    int m_unk0x1e0[4];
    int m_unk0x1f0[4];
    CDaviInterpolatedFormula m_unk0x200;
    CDaviInterpolatedFormula m_unk0x23c;
    float m_unk0x278[4];
    float m_unk0x288[4];
    float m_unk0x298[4];
    float m_unk0x2a8;
    float m_unk0x2ac;
    char m_unk0x2b0[0x2b8 - 0x2b0];
    int m_unk0x2b8;
    int m_unk0x2bc;
    int m_unk0x2c0;
    int m_unk0x2c4;
    int m_unk0x2c8;
    int m_unk0x2cc;
    int m_unk0x2d0;
    int m_unk0x2d4;
    char m_unk0x2d8[0x30c - 0x2d8];
    bool m_unk0x30c;
    char m_unk0x30d[0x338 - 0x30d];
};

// FUNCTION: KNIGHTRIDER 0x004cf1d0
CPhysicalVehicle::CPhysicalVehicle()
    : m_unk0x118(0), m_unk0x11c(false), m_unk0x130(0), m_unk0x15c(0), m_wheels(4), m_unk0x1b8(0), m_unk0x1cc(0),
      m_unk0x1d0(0), m_unk0x1d4(0), m_unk0x1d8(0), m_unk0x2b8(0), m_unk0x30c(false)
{
    int i;
    for (i = 0; i < m_wheels; i++) {
        m_unk0x1dc[i] = true;
        m_unk0x1e0[i] = 0;
        m_unk0x1f0[i] = 0;
    }
    m_unk0x2bc = 0;
    m_unk0x2c0 = 0;
    m_unk0x2c4 = 0;
    m_unk0x2cc = 0;
    m_unk0x2d0 = 0;
    int& value = m_unk0x2d4;
    value = 0;
    for (i = 0; i < m_wheels; i++) {
        m_unk0x278[i] = 15000.0f;
        m_unk0x288[i] = 8000.0f;
        m_unk0x298[i] = 1600.0f;
    }
    m_unk0x2a8 = 10000.0f;
    m_unk0x2ac = 10000.0f;
}

CPhysicalVehicle* Unk0x004d2660();

// FUNCTION: KNIGHTRIDER 0x004d2660
CPhysicalVehicle* Unk0x004d2660()
{
    return new CPhysicalVehicle;
}

CUnkObject0x005168c0* Unk0x005049d0();

// FUNCTION: KNIGHTRIDER 0x005049d0
CUnkObject0x005168c0* Unk0x005049d0()
{
    return new CUnkObject0x005168c0;
}

class CUnk0x0050a290 : public CUnkBase0x0050a2a0 {
public:
    CUnk0x0050a290();
};

// FUNCTION: KNIGHTRIDER 0x0050a290
CUnk0x0050a290::CUnk0x0050a290()
{
}

class CUnk0x0050b8b0 : public CUnk0x00530cd0 {
public:
    void Unk0x0050b8b0(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050b8b0
void CUnk0x0050b8b0::Unk0x0050b8b0(int p_unk)
{
    reinterpret_cast<CUnkTable0x24*>(Unk0x00530cd0())->Unk0x24(p_unk);
}

class CUnk0x0050b8d0 : public CUnk0x00530cd0 {
public:
    void Unk0x0050b8d0(bool p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050b8d0
void CUnk0x0050b8d0::Unk0x0050b8d0(bool p_unk)
{
    reinterpret_cast<CUnkTable0x28*>(Unk0x00530cd0())->Unk0x28(p_unk);
}

class CUnk0x0050b8f0 : public CUnk0x00530cd0 {
public:
    void Unk0x0050b8f0(float p_steering);
};

// FUNCTION: KNIGHTRIDER 0x0050b8f0
void CUnk0x0050b8f0::Unk0x0050b8f0(float p_steering)
{
    reinterpret_cast<CUnkTable0x08*>(Unk0x00530cd0())->Unk0x08(p_steering);
}

class CUnk0x0050b910 : public CUnk0x00530cd0 {
public:
    void Unk0x0050b910(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050b910
void CUnk0x0050b910::Unk0x0050b910(int p_unk)
{
    reinterpret_cast<CUnkTable0x0c*>(Unk0x00530cd0())->Unk0x0c(p_unk);
}

class CUnk0x0050b930 : public CUnk0x00530cd0 {
public:
    void Unk0x0050b930(float p_gas);
};

// FUNCTION: KNIGHTRIDER 0x0050b930
void CUnk0x0050b930::Unk0x0050b930(float p_gas)
{
    reinterpret_cast<CUnkTable0x10*>(Unk0x00530cd0())->Unk0x10(p_gas);
}

class CUnk0x0050b950 : public CUnk0x00530cd0 {
public:
    void Unk0x0050b950(float p_brake);
};

// FUNCTION: KNIGHTRIDER 0x0050b950
void CUnk0x0050b950::Unk0x0050b950(float p_brake)
{
    reinterpret_cast<CUnkTable0x14*>(Unk0x00530cd0())->Unk0x14(p_brake);
}

class CUnk0x0050b970 : public CUnk0x00530cd0 {
public:
    void Unk0x0050b970(bool p_boosted);
};

// FUNCTION: KNIGHTRIDER 0x0050b970
void CUnk0x0050b970::Unk0x0050b970(bool p_boosted)
{
    reinterpret_cast<CUnkTable0x18*>(Unk0x00530cd0())->Unk0x18(p_boosted);
}

class CUnk0x0050b990 : public CUnk0x00530cd0 {
public:
    void Unk0x0050b990(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050b990
void CUnk0x0050b990::Unk0x0050b990(int p_unk)
{
    reinterpret_cast<CUnkTable0x1c*>(Unk0x00530cd0())->Unk0x1c(p_unk);
}

class CUnk0x0050b9b0 : public CUnk0x00530cd0 {
public:
    void Unk0x0050b9b0(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050b9b0
void CUnk0x0050b9b0::Unk0x0050b9b0(int p_unk)
{
    reinterpret_cast<CUnkTable0x20*>(Unk0x00530cd0())->Unk0x20(p_unk);
}

class CUnk0x0050b9d0 : public CUnk0x00530cd0 {
public:
    void Unk0x0050b9d0(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050b9d0
void CUnk0x0050b9d0::Unk0x0050b9d0(int p_unk)
{
    reinterpret_cast<CUnkTable0x2c*>(Unk0x00530cd0())->Unk0x2c(p_unk);
}

CAIGoalComposite* Unk0x005194d0();

// FUNCTION: KNIGHTRIDER 0x005194d0
CAIGoalComposite* Unk0x005194d0()
{
    return new CAIGoalComposite;
}

class CUnk0x0051d270 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x0051d270(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0051d270
void CUnk0x0051d270::Unk0x0051d270(int p_unused)
{
    Unk0x004be8a0(3, 0);
}

class CUnk0x0051d640 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x0051d640(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0051d640
void CUnk0x0051d640::Unk0x0051d640(int p_unused)
{
    Unk0x004be8a0(2, 0);
}

class CUnk0x0051d690 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x0051d690(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0051d690
void CUnk0x0051d690::Unk0x0051d690(int p_unused)
{
    Unk0x004be8a0(4, 0);
}

class CUnk0x0051da00 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x0051da00();
};

// FUNCTION: KNIGHTRIDER 0x0051da00
void CUnk0x0051da00::Unk0x0051da00()
{
    Unk0x004be8a0(1, 0);
}

class CUnk0x0052a030 : public CUnkBase0x0052a040 {
public:
    CUnk0x0052a030();
};

// FUNCTION: KNIGHTRIDER 0x0052a030
CUnk0x0052a030::CUnk0x0052a030()
{
}

class CUnk0x005327f0 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x005327f0();
};

// FUNCTION: KNIGHTRIDER 0x005327f0
void CUnk0x005327f0::Unk0x005327f0()
{
    Unk0x004be8a0(0, 0);
}

class CUnk0x005337d0 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x005337d0();
};

// FUNCTION: KNIGHTRIDER 0x005337d0
void CUnk0x005337d0::Unk0x005337d0()
{
    Unk0x004be8a0(25, 0);
}

class CUnk0x005337f0 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x005337f0();
};

// FUNCTION: KNIGHTRIDER 0x005337f0
void CUnk0x005337f0::Unk0x005337f0()
{
    Unk0x004be8a0(8, 0);
}

class CUnk0x00533c20 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x00533c20();
};

// FUNCTION: KNIGHTRIDER 0x00533c20
void CUnk0x00533c20::Unk0x00533c20()
{
    Unk0x004be8a0(6, 0);
}

class CUnk0x00533da0 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x00533da0();
};

// FUNCTION: KNIGHTRIDER 0x00533da0
void CUnk0x00533da0::Unk0x00533da0()
{
    Unk0x004be8a0(24, 0);
}

class CUnk0x00533e50 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x00533e50();
};

// FUNCTION: KNIGHTRIDER 0x00533e50
void CUnk0x00533e50::Unk0x00533e50()
{
    Unk0x004be8a0(30, 0);
}

class CUnk0x00533ef0 : public CUnkCallee0x004be8a0 {
public:
    void Unk0x00533ef0();
};

// FUNCTION: KNIGHTRIDER 0x00533ef0
void CUnk0x00533ef0::Unk0x00533ef0()
{
    Unk0x004be8a0(33, 0);
}

// The level of the car's board: what 0x0042f4e0 switches.
class CUnkBoardDisplay {
public:
    char m_unk0x00[0xdc];
    CUnk0x0050b910* m_unk0xdc;
    char m_unk0xe0[0x198 - 0xe0];
    bool m_unk0x198;
    bool m_unk0x199;
};

struct CUnkBoardOptions {
    char m_unk0x00[0x16c];
    int m_unk0x16c;
};

struct CUnkBoardGame {
    char m_unk0x00[0x3ac];
    CUnkBoardOptions* m_unk0x3ac;
};

struct CUnkBoardSource {
    char m_unk0x00[0x08];
    CUnkBoardGame* m_game;
};

class CUnk0x0042f4e0 {
public:
    void Unk0x0042f4e0(CUnkBoardSource* p_source, bool p_off);

    char m_unk0x00[0x270];
    CUnkBoardDisplay* m_unk0x270;
};

// FUNCTION: KNIGHTRIDER 0x0042f4e0
void CUnk0x0042f4e0::Unk0x0042f4e0(CUnkBoardSource* p_source, bool p_off)
{
    CUnkBoardGame& game = *p_source->m_game;
    CUnkBoardDisplay* display = m_unk0x270;
    display->m_unk0x198 = !p_off;
    display->m_unk0x199 = !p_off && game.m_unk0x3ac->m_unk0x16c == 1;
    reinterpret_cast<CUnk0x0050b9d0*>(m_unk0x270->m_unk0xdc)->Unk0x0050b9d0(*reinterpret_cast<int*>(&p_off));
    float level = p_off ? 1.0f : 0.0f;
    reinterpret_cast<CUnk0x0050b950*>(m_unk0x270->m_unk0xdc)->Unk0x0050b950(level);
    reinterpret_cast<CUnk0x0050b930*>(m_unk0x270->m_unk0xdc)->Unk0x0050b930(0.0f);
    reinterpret_cast<CUnk0x0050b9b0*>(m_unk0x270->m_unk0xdc)->Unk0x0050b9b0(1);
}

struct CUnkCullPlane {
    float m_x;
    float m_y;
    float m_z;
    float m_distance;
};

// A rectangle with planes: whether a sphere can be seen through it.
class CUnk0x00482b70 {
public:
    bool Unk0x00482b70(const float* p_center, float p_radius);

    char m_unk0x00[0x08];
    float m_left;   // 0x08
    float m_right;  // 0x0c
    float m_bottom; // 0x10
    float m_top;    // 0x14
    CUnkCullPlane* m_planes; // 0x18
    int m_planeCount;        // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x00482b70
bool CUnk0x00482b70::Unk0x00482b70(const float* p_center, float p_radius)
{
    if (m_left - p_radius <= p_center[0] && m_bottom - p_radius <= p_center[1] && p_radius + m_right >= p_center[0]
        && p_radius + m_top >= p_center[1]) {
        for (int i = 0; i < m_planeCount; i++) {
            if (p_center[0] * m_planes[i].m_x + p_center[1] * m_planes[i].m_y + p_center[2] * m_planes[i].m_z
                    - m_planes[i].m_distance
                <= -p_radius) {
                return false;
            }
        }
        return true;
    }
    return false;
}

struct CUnkScaledPoint {
    CUnkScaledPoint() {}
    CUnkScaledPoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}
    CUnkScaledPoint Scaled(float p_factor)
    {
        return CUnkScaledPoint(m_x * p_factor, m_y * p_factor, m_z * p_factor);
    }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkPointHolder {
    char m_unk0x00[0x84];
    CUnkScaledPoint m_point; // 0x84
};

// A sound with a place.
class CUnkFormSound {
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
    virtual void SetPosition(CUnkScaledPoint* p_position); // 0x30

    void Unk0x004d3680(bool p_unk);
};

struct CUnkPlacedList {
    char m_unk0x00[0x1c];
    CUnkFormSound** m_objects; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

class CUnk0x0052ac20 {
public:
    void Unk0x0052ac20(int p_index);

    char m_unk0x00[0x94];
    bool m_unk0x94;
    CUnkPointHolder* m_unk0x98;
};

inline void SwapAxes(float& p_a, float& p_b)
{
    float a = p_a;
    p_a = p_b;
    p_b = a;
}

// The sounds count in units ten times as large, and have the second and the third axis the other way round
// (effect_sound_placing.cpp has the same).
inline void PlaceSound(CUnkFormSound* p_sound, const CUnkScaledPoint& p_place)
{
    CUnkScaledPoint place = p_place;
    SwapAxes(place.m_z, place.m_y);
    place = place.Scaled(0.1f);
    p_sound->SetPosition(&place);
}

// Plays one of the sounds where the holder is.
// FUNCTION: KNIGHTRIDER 0x0052ac20
void CUnk0x0052ac20::Unk0x0052ac20(int p_index)
{
    if (p_index != -1) {
        CUnkFormSound* object = reinterpret_cast<CUnkPlacedList*>(g_unk0x0065b5f4)->m_objects[p_index];
        CUnkPointHolder* holder = m_unk0x94 ? m_unk0x98 : 0;
        PlaceSound(object, holder->m_point);
        object->Unk0x004d3680(0);
    }
}
