// The constructors of the race menu's states. The class names are the game's (from its RTTI); the member names
// and the helper names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CRaceMenuState;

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

class CDaviGameState : public CDaviRC {
public:
    CDaviGameState(int p_state, CDaviRCPtr<CUnkHeld> p_held); // game_state_constructors.cpp
    virtual ~CDaviGameState();

    char m_unk0x08[0x24 - 8];
    unsigned int m_flags; // 0x24
};

class CRaceMenuStateBase : public CDaviGameState {
public:
    CRaceMenuStateBase(int p_state, CDaviRCPtr<CUnkHeld> p_held);
    virtual ~CRaceMenuStateBase();

    void Show()
    {
        unsigned int flags = m_flags | 1;
        m_flags = flags;
        m_flags = flags | 2;
    }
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

// STUB: KNIGHTRIDER 0x0051d610
void CRaceMenuStateWindow::Unk0x0051d610()
{
}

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
