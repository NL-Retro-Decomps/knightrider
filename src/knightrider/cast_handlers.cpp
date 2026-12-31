// Small functions that ask what class an object is of before they use it. The class names in the casts are the
// game's (from its RTTI); what is declared of the classes, and all other names, are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// GLOBAL: KNIGHTRIDER 0x006333c8
// ??_R0?AVCPlayerVehicle@@@8

// GLOBAL: KNIGHTRIDER 0x00636050
// ??_R0?AVCAppGameObjectDedicated@@@8

// GLOBAL: KNIGHTRIDER 0x006325a0
// ??_R0?AVCDaviGameObject@@@8

// GLOBAL: KNIGHTRIDER 0x00645e58
// ??_R0?AVCAppMenuWindowBase@@@8

// GLOBAL: KNIGHTRIDER 0x00642b20
// ??_R0?AVCRaceMenuWindow@@@8

// GLOBAL: KNIGHTRIDER 0x00632480
// ??_R0?AVCKittVehicle@@@8

// GLOBAL: KNIGHTRIDER 0x00632468
// ??_R0?AVCVehicle@@@8

// GLOBAL: KNIGHTRIDER 0x00633160
// ??_R0?AVCAppGameStateGame@@@8

// GLOBAL: KNIGHTRIDER 0x00632f98
// ??_R0?AVCDaviGameState@@@8

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CPlayerVehicle : public CDaviGameObject {
public:
    char m_unk0x04[0x314 - 0x04];
    bool m_unk0x314; // 0x314
};

class CUnkVehicleContact {
public:
    char m_unk0x00[0x30];
    CDaviGameObject* m_unk0x30; // 0x30
};

class CDaviGameObjectPlayerTrigger {
public:
    bool Unk0x0052eab0(CUnkVehicleContact* p_contact);
};

// FUNCTION: KNIGHTRIDER 0x0052eab0
bool CDaviGameObjectPlayerTrigger::Unk0x0052eab0(CUnkVehicleContact* p_contact)
{
    if (p_contact && p_contact->m_unk0x30) {
        CPlayerVehicle* vehicle = dynamic_cast<CPlayerVehicle*>(p_contact->m_unk0x30);
        if (vehicle && vehicle->m_unk0x314) {
            return true;
        }
    }
    return false;
}

class CGOSpecialZoneTrigger {
public:
    void Unk0x00426d60(CUnkVehicleContact* p_contact, int p_unk);

    char m_unk0x00[0x11c];
    bool m_unk0x11c; // 0x11c
    bool m_unk0x11d; // 0x11d
    char m_unk0x11e[0x128 - 0x11e];
    int m_unk0x128; // 0x128
    int m_unk0x12c; // 0x12c
};

// FUNCTION: KNIGHTRIDER 0x00426d60
void CGOSpecialZoneTrigger::Unk0x00426d60(CUnkVehicleContact* p_contact, int p_unk)
{
    if (m_unk0x11c && p_contact && dynamic_cast<CPlayerVehicle*>(p_contact->m_unk0x30)) {
        m_unk0x11d = false;
        m_unk0x128 = 0;
        m_unk0x12c = 0;
    }
}

class CVehicle {
public:
    virtual ~CVehicle();
};

class CKittVehicle : public CVehicle {
public:
    void Unk0x004305b0(int* p_first, int* p_second);
};

class CUnk0x004305f0 {
public:
    void Unk0x004305f0();
};

#pragma auto_inline(off)
struct CUnkThreeWords {
    int m_word[3];
};

struct CUnkNineWords {
    int m_word[9];
};

// FUNCTION: KNIGHTRIDER 0x004305b0
void CKittVehicle::Unk0x004305b0(int* p_first, int* p_second)
{
    char* base = reinterpret_cast<char*>(this);
    *reinterpret_cast<bool*>(base + 0x45d) = true;
    *reinterpret_cast<CUnkThreeWords*>(base + 0x460) = *reinterpret_cast<CUnkThreeWords*>(p_first);
    *reinterpret_cast<CUnkNineWords*>(base + 0x46c) = *reinterpret_cast<CUnkNineWords*>(p_second);
}
#pragma auto_inline(on)

class CGOSafepointTrigger {
public:
    void Unk0x004266c0(CVehicle* p_vehicle);

    char m_unk0x00[0xe8];
    bool m_unk0xe8; // 0xe8
    char m_unk0xe9[0xec - 0xe9];
    int m_unk0xec[3]; // 0xec
    int m_unk0xf8[3]; // 0xf8
};

// FUNCTION: KNIGHTRIDER 0x004266c0
void CGOSafepointTrigger::Unk0x004266c0(CVehicle* p_vehicle)
{
    CKittVehicle* kitt = dynamic_cast<CKittVehicle*>(p_vehicle);
    if (kitt) {
        if (!m_unk0xe8) {
            kitt->Unk0x004305b0(m_unk0xec, m_unk0xf8);
        }
        else {
            reinterpret_cast<CUnk0x004305f0*>(kitt)->Unk0x004305f0();
        }
    }
}

class CDaviGameState : public CDaviRC {};
class CAppGameStateGame : public CDaviGameState {};

class CUnkStateUserA {
public:
    CAppGameStateGame* Unk0x00411050();

    char m_unk0x00[0x8];
    CDaviRCPtr<CDaviGameState> m_unk0x08; // 0x08
    char m_unk0x0c[0x34 - 0x0c];
    CAppGameStateGame* m_unk0x34; // 0x34
};

class CUnkStateUserB {
public:
    CAppGameStateGame* Unk0x00415f00();

    char m_unk0x00[0x8];
    CDaviRCPtr<CDaviGameState> m_unk0x08; // 0x08
    char m_unk0x0c[0x30 - 0x0c];
    CAppGameStateGame* m_unk0x30; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x00411050
CAppGameStateGame* CUnkStateUserA::Unk0x00411050()
{
    if (!m_unk0x34) {
        CDaviRCPtr<CDaviGameState> state = m_unk0x08;
        m_unk0x34 = dynamic_cast<CAppGameStateGame*>(state.Get());
    }
    return m_unk0x34;
}

// FUNCTION: KNIGHTRIDER 0x00415f00
CAppGameStateGame* CUnkStateUserB::Unk0x00415f00()
{
    if (!m_unk0x30) {
        CDaviRCPtr<CDaviGameState> state = m_unk0x08;
        m_unk0x30 = dynamic_cast<CAppGameStateGame*>(state.Get());
    }
    return m_unk0x30;
}

class CRaceMenuWindow {
public:
    virtual ~CRaceMenuWindow();
};

class CAppMenuWindowBase;

class CUnk0x004a6b10 {
public:
    CUnk0x004a6b10(const CUnk0x004a6b10& p_other); // leaf_getters_100c.cpp

    void* m_object;
};

class CUnkSetMember {
public:
    void Unk0x004b72d0(CUnk0x004a6b10* p_place, CUnk0x004a6b10 p_next, int p_set); // kind_and_state_steps.cpp
};

// A pointer to a window that is passed as a value of a class.
class CUnkWindowRef {
public:
    CUnkWindowRef(CAppMenuWindowBase* p_window) : m_window(p_window) {}

    CAppMenuWindowBase* m_window; // 0x00
};

class CFormBaseRequester {
public:
    void Unk0x0053ec20(CRaceMenuWindow* p_window);
    void Unk0x0053ef10(CRaceMenuWindow* p_window);
    void Unk0x004b77c0(CUnkWindowRef p_window);
};

// What the window hands over to a requester, by value. The names are ours.
struct CUnkRequestData {
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    DaviString m_unk0x0c;
    DaviString m_unk0x10;
    int m_unk0x14;
};

// The requester's table, as far as the slot that takes the data.
class CUnkRequestTarget {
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
    virtual void Unk0xb4(CUnkRequestData p_data);
};

class CAppMenuWindowBase {
public:
    virtual ~CAppMenuWindowBase();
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
    virtual void Unk0xe0(int p_value); // vtable+0xe0

    void Unk0x0053e500(CFormBaseRequester* p_requester);
};

class CUnk0x0053ebc0 {
public:
    int Unk0x0053ebc0();
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0053e500
void CAppMenuWindowBase::Unk0x0053e500(CFormBaseRequester* p_requester)
{
    reinterpret_cast<CUnkRequestTarget*>(p_requester)->Unk0xb4(
        *reinterpret_cast<CUnkRequestData*>(reinterpret_cast<char*>(this) + 0x294));
}

// FUNCTION: KNIGHTRIDER 0x004b77c0
void CFormBaseRequester::Unk0x004b77c0(CUnkWindowRef p_window)
{
    reinterpret_cast<CUnkSetMember*>(this)->Unk0x004b72d0(
        reinterpret_cast<CUnk0x004a6b10*>(reinterpret_cast<char*>(this) + 0xb0),
        reinterpret_cast<CUnk0x004a6b10&>(p_window), 2);
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0053ec20
void CFormBaseRequester::Unk0x0053ec20(CRaceMenuWindow* p_window)
{
    CAppMenuWindowBase* window = dynamic_cast<CAppMenuWindowBase*>(p_window);
    if (window) {
        window->Unk0x0053e500(this);
        Unk0x004b77c0(window);
    }
}

// FUNCTION: KNIGHTRIDER 0x0053ef10
void CFormBaseRequester::Unk0x0053ef10(CRaceMenuWindow* p_window)
{
    CAppMenuWindowBase* window = dynamic_cast<CAppMenuWindowBase*>(p_window);
    if (window) {
        window->Unk0xe0(reinterpret_cast<CUnk0x0053ebc0*>(this)->Unk0x0053ebc0());
    }
}
