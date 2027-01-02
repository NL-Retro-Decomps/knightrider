// The constructors of the race menu's states. The class names are the game's (from its RTTI); the member names
// and the helper names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CRaceMenuState;
class CUnkMadeForMenu;

// What a state holds on to, as in game_state_constructors.cpp.
class CUnkHeld : public CDaviRC {
public:
    CDaviRCPtr<CUnkHeld> m_next; // 0x08
};

// Matched in small_methods2.cpp.
class CUnk0x0051da00 {
public:
    void Unk0x0051da00();
};

// The flags of a state.
struct CUnkStateFlags {
    void Set(unsigned int p_flag) { m_bits |= p_flag; }

    unsigned int m_bits; // 0x00
};

class CDaviGameState : public CDaviRC {
public:
    CDaviGameState(int p_state, CDaviRCPtr<CUnkHeld> p_held); // game_state_constructors.cpp
    virtual ~CDaviGameState();

    char m_unk0x08[0x24 - 8];
    CUnkStateFlags m_flags; // 0x24
};

class CRaceMenuStateBase : public CDaviGameState {
public:
    CRaceMenuStateBase(int p_state, CDaviRCPtr<CUnkHeld> p_held);
    virtual ~CRaceMenuStateBase();

    void Show()
    {
        m_flags.Set(1);
        m_flags.Set(2);
    }
};

class CRaceMenuState : public CRaceMenuStateBase {
public:
    CRaceMenuState();
    virtual ~CRaceMenuState();

    CUnkMadeForMenu* m_unk0x28;
    int m_unk0x2c;
};

class CRaceMenuStateWindow : public CRaceMenuStateBase {
public:
    CRaceMenuStateWindow(CRaceMenuState* p_state, int p_unk);
    virtual ~CRaceMenuStateWindow();

    void Unk0x0051d610();

    CRaceMenuState* m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
};

// VTABLE: KNIGHTRIDER 0x00615750
class CRaceMenuStateRequester : public CRaceMenuStateBase {
public:
    CRaceMenuStateRequester(CRaceMenuStateWindow* p_window, int p_unk);
    virtual ~CRaceMenuStateRequester();

    CRaceMenuStateWindow* m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0051d130
CRaceMenuStateBase::CRaceMenuStateBase(int p_state, CDaviRCPtr<CUnkHeld> p_held) : CDaviGameState(p_state, p_held)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0051c960
CRaceMenuState::CRaceMenuState() : CRaceMenuStateBase(0, CDaviRCPtr<CUnkHeld>()), m_unk0x28(0), m_unk0x2c(0)
{
    Show();
    reinterpret_cast<CUnk0x0051da00*>(this)->Unk0x0051da00();
}

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // matched in small_methods2.cpp
};

// The window the state shows, as far as the call below shows it.
class CUnkShownWindow {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c();
    virtual void V30(), V34(), V38(), V3c(), V40(), V44(), V48(), V4c(), V50(), V54(), V58(), V5c();
    virtual void V60(), V64(), V68(), V6c(), V70(), V74(), V78(), V7c(), V80(), V84(), V88();
    virtual void V8c(int p_unk);
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0051d610
void CRaceMenuStateWindow::Unk0x0051d610()
{
    reinterpret_cast<CUnkShownWindow*>(m_unk0x2c)->V8c(1);
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(1, CDaviRCPtr<CUnkHeld>());
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0051d1b0
CRaceMenuStateRequester::CRaceMenuStateRequester(CRaceMenuStateWindow* p_window, int p_unk)
    : CRaceMenuStateBase(0, CDaviRCPtr<CUnkHeld>()), m_unk0x28(p_window), m_unk0x2c(0), m_unk0x30(p_unk)
{
    Show();
    reinterpret_cast<CUnk0x0051da00*>(this)->Unk0x0051da00();
}

// FUNCTION: KNIGHTRIDER 0x0051d570
CRaceMenuStateWindow::CRaceMenuStateWindow(CRaceMenuState* p_state, int p_unk)
    : CRaceMenuStateBase(0, CDaviRCPtr<CUnkHeld>()), m_unk0x28(p_state), m_unk0x2c(p_unk), m_unk0x30(-1)
{
    reinterpret_cast<CRaceMenuStateWindow**>(p_unk)[0x288 / 4] = this;
    Show();
    Unk0x0051d610();
}
