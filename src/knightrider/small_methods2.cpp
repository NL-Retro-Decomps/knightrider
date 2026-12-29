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

class CUnkObject0x004c8c70 {
public:
    CUnkObject0x004c8c70();

    char m_unk0x00[0xc4];
};

class CUnkObject0x004c78a0 {
public:
    CUnkObject0x004c78a0();

    char m_unk0x00[0x110];
};

class CUnkBase0x005f5db0 {
public:
    CUnkBase0x005f5db0();
};

class CUnkObject0x004cf1d0 {
public:
    CUnkObject0x004cf1d0();

    char m_unk0x00[0x338];
};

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
    CUnkBase0x0050a2a0();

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
    virtual void Unk0x28(int p_unk);
};

class CUnkTable0x08 {
public:
    virtual void V00();
    virtual void V01();
    virtual void Unk0x08(int p_unk);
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
    virtual void Unk0x10(int p_unk);
};

class CUnkTable0x14 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void Unk0x14(int p_unk);
};

class CUnkTable0x18 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void Unk0x18(int p_unk);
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

class CUnkObject0x00519350 {
public:
    CUnkObject0x00519350();

    char m_unk0x00[0x1c];
};

class CUnkBase0x0052a040 {
public:
    CUnkBase0x0052a040();
};

// STUB: KNIGHTRIDER 0x0052a040
CUnkBase0x0052a040::CUnkBase0x0052a040()
{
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

// STUB: KNIGHTRIDER 0x004c8c70
CUnkObject0x004c8c70::CUnkObject0x004c8c70()
{
}

// STUB: KNIGHTRIDER 0x004c78a0
CUnkObject0x004c78a0::CUnkObject0x004c78a0()
{
}

// STUB: KNIGHTRIDER 0x005f5db0
CUnkBase0x005f5db0::CUnkBase0x005f5db0()
{
}

// STUB: KNIGHTRIDER 0x004cf1d0
CUnkObject0x004cf1d0::CUnkObject0x004cf1d0()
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

// STUB: KNIGHTRIDER 0x0050a2a0
CUnkBase0x0050a2a0::CUnkBase0x0050a2a0()
{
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
    void Unk0x004c7610(int p_unk1, int p_unk2);

    char m_unk0x00[0x24];
    int m_unk0x24;
    int m_unk0x28;
};

// FUNCTION: KNIGHTRIDER 0x004c7610
void CUnk0x004c7610::Unk0x004c7610(int p_unk1, int p_unk2)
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

CUnkObject0x004c8c70* Unk0x004c93a0();

// FUNCTION: KNIGHTRIDER 0x004c93a0
CUnkObject0x004c8c70* Unk0x004c93a0()
{
    return new CUnkObject0x004c8c70;
}

CUnkObject0x004c78a0* Unk0x004c93c0();

// FUNCTION: KNIGHTRIDER 0x004c93c0
CUnkObject0x004c78a0* Unk0x004c93c0()
{
    return new CUnkObject0x004c78a0;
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
// VTABLE: KNIGHTRIDER 0x00613658
class CUnk0x004cc580 { // name guessed
public:
    CUnk0x004cc580();

    virtual ~CUnk0x004cc580() { }

    char m_unk0x004[0xc0]; // the program allocates 0xc4 bytes for the object
};

// STUB: KNIGHTRIDER 0x004cc580
CUnk0x004cc580::CUnk0x004cc580()
{
}

// VTABLE: KNIGHTRIDER 0x00613938
class CUnkObject0x004d2600 : public CUnk0x004cc580 { // name guessed
public:
    CUnkObject0x004d2600() { }
};

// VTABLE: KNIGHTRIDER 0x00613958
class CUnkObject0x004d2630 : public CUnk0x004cc580 { // name guessed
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

CUnkObject0x004cf1d0* Unk0x004d2660();

// FUNCTION: KNIGHTRIDER 0x004d2660
CUnkObject0x004cf1d0* Unk0x004d2660()
{
    return new CUnkObject0x004cf1d0;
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
    void Unk0x0050b8d0(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050b8d0
void CUnk0x0050b8d0::Unk0x0050b8d0(int p_unk)
{
    reinterpret_cast<CUnkTable0x28*>(Unk0x00530cd0())->Unk0x28(p_unk);
}

class CUnk0x0050b8f0 : public CUnk0x00530cd0 {
public:
    void Unk0x0050b8f0(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050b8f0
void CUnk0x0050b8f0::Unk0x0050b8f0(int p_unk)
{
    reinterpret_cast<CUnkTable0x08*>(Unk0x00530cd0())->Unk0x08(p_unk);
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
    void Unk0x0050b930(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050b930
void CUnk0x0050b930::Unk0x0050b930(int p_unk)
{
    reinterpret_cast<CUnkTable0x10*>(Unk0x00530cd0())->Unk0x10(p_unk);
}

class CUnk0x0050b950 : public CUnk0x00530cd0 {
public:
    void Unk0x0050b950(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050b950
void CUnk0x0050b950::Unk0x0050b950(int p_unk)
{
    reinterpret_cast<CUnkTable0x14*>(Unk0x00530cd0())->Unk0x14(p_unk);
}

class CUnk0x0050b970 : public CUnk0x00530cd0 {
public:
    void Unk0x0050b970(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050b970
void CUnk0x0050b970::Unk0x0050b970(int p_unk)
{
    reinterpret_cast<CUnkTable0x18*>(Unk0x00530cd0())->Unk0x18(p_unk);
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

CUnkObject0x00519350* Unk0x005194d0();

// FUNCTION: KNIGHTRIDER 0x005194d0
CUnkObject0x00519350* Unk0x005194d0()
{
    return new CUnkObject0x00519350;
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
