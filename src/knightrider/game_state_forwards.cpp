// Passes an input event on to the game state of a window, with what a second method of the window gives. The
// names are ours, apart from CDaviGameState (the game's, from its RTTI).

#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

class CDaviGameState : public CDaviRC {
public:
    bool Unk0x004bec10(int p_unk0, int p_unk1, int p_unk2);
    bool Unk0x004bed80(int p_unk0, int p_unk1, int p_unk2);
    bool Unk0x004beef0(int p_unk0, int p_unk1, int p_unk2);
    bool Unk0x004bf070(int p_unk0, int p_unk1, int p_unk2);
    bool Unk0x004bf1f0(int p_unk0, int p_unk1, int p_unk2);
    bool Unk0x004bf370(int p_unk0, int p_unk1, int p_unk2, int p_unk3);
    bool Unk0x004bf4f0(int p_unk0, int p_unk1, int p_unk2, int p_unk3);
    bool Unk0x004bf670(int p_unk0, int p_unk1);
    bool Unk0x004bf7b0(int p_unk0, int p_unk1);
};

struct CUnkEventKind {
    char m_unk0x00[8];
    int m_code; // 0x08
};

struct CUnkEventRef {
    CUnkEventKind* m_kind;
};

class CAppGameStateMain : public CDaviGameState {
public:
    CAppGameStateMain(); // game_state_constructors.cpp

    char m_unk0x08[0x40 - 8];
};

class CUnkStateWindow {
public:
    int Unk0x0041a5b0(bool p_unk);
    CDaviGameState* Unk0x00419eb0();

    bool Unk0x0041a370(int p_unk0);
    bool Unk0x0041a3a0(int p_unk0);
    bool Unk0x0041ae00(int p_unk0, const CUnkEventRef& p_event);
    bool Unk0x0041ae50(int p_unk0, const CUnkEventRef& p_event);
    bool Unk0x00483d60(int p_unk0, const CUnkEventRef& p_event);
    bool Unk0x0041ae90(int p_unk0, int p_unk1);
    bool Unk0x0041aec0(int p_unk0, int p_unk1);
    bool Unk0x0041aef0(int p_unk0, int p_unk1);
    bool Unk0x0041af20(int p_unk0, int p_unk1, int p_unk2);
    bool Unk0x0041af60(int p_unk0, int p_unk1, int p_unk2);
    char m_unk0x00[0x3a8];
    CDaviRCPtr<CAppGameStateMain> m_state; // 0x3a8
};

// FUNCTION: KNIGHTRIDER 0x0041a370
bool CUnkStateWindow::Unk0x0041a370(int p_unk0)
{
    bool handled = false;
    if (Unk0x00419eb0()->Unk0x004bf670(p_unk0, Unk0x0041a5b0(false))) {
        handled = true;
    }
    return handled;
}

// FUNCTION: KNIGHTRIDER 0x0041a3a0
bool CUnkStateWindow::Unk0x0041a3a0(int p_unk0)
{
    return Unk0x00419eb0()->Unk0x004bf7b0(p_unk0, Unk0x0041a5b0(false));
}

// FUNCTION: KNIGHTRIDER 0x0041ae00
bool CUnkStateWindow::Unk0x0041ae00(int p_unk0, const CUnkEventRef& p_event)
{
    if (p_event.m_kind->m_code == 0x28) {
        return Unk0x00483d60(p_unk0, p_event);
    }
    Unk0x00419eb0()->Unk0x004bec10(p_unk0, reinterpret_cast<int>(&p_event), Unk0x0041a5b0(false));
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0041ae50
bool CUnkStateWindow::Unk0x0041ae50(int p_unk0, const CUnkEventRef& p_event)
{
    if (p_event.m_kind->m_code == 0x28) {
        return false;
    }
    Unk0x00419eb0()->Unk0x004bed80(p_unk0, reinterpret_cast<int>(&p_event), Unk0x0041a5b0(false));
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0041ae90
bool CUnkStateWindow::Unk0x0041ae90(int p_unk0, int p_unk1)
{
    return Unk0x00419eb0()->Unk0x004beef0(p_unk0, p_unk1, Unk0x0041a5b0(false)) ? true : false;
}

// FUNCTION: KNIGHTRIDER 0x0041aec0
bool CUnkStateWindow::Unk0x0041aec0(int p_unk0, int p_unk1)
{
    return Unk0x00419eb0()->Unk0x004bf070(p_unk0, p_unk1, Unk0x0041a5b0(false)) ? true : false;
}

// FUNCTION: KNIGHTRIDER 0x0041aef0
bool CUnkStateWindow::Unk0x0041aef0(int p_unk0, int p_unk1)
{
    return Unk0x00419eb0()->Unk0x004bf1f0(p_unk0, p_unk1, Unk0x0041a5b0(false)) ? true : false;
}

// FUNCTION: KNIGHTRIDER 0x0041af20
bool CUnkStateWindow::Unk0x0041af20(int p_unk0, int p_unk1, int p_unk2)
{
    return Unk0x00419eb0()->Unk0x004bf370(p_unk0, p_unk1, p_unk2, Unk0x0041a5b0(false)) ? true : false;
}

// FUNCTION: KNIGHTRIDER 0x0041af60
bool CUnkStateWindow::Unk0x0041af60(int p_unk0, int p_unk1, int p_unk2)
{
    return Unk0x00419eb0()->Unk0x004bf4f0(p_unk0, p_unk1, p_unk2, Unk0x0041a5b0(false)) ? true : false;
}

// FUNCTION: KNIGHTRIDER 0x00419eb0
CDaviGameState* CUnkStateWindow::Unk0x00419eb0()
{
    if (!m_state.Get()) {
        m_state = new CAppGameStateMain;
    }
    return m_state.Get();
}

// STUB: KNIGHTRIDER 0x0041a5b0
int CUnkStateWindow::Unk0x0041a5b0(bool p_unk)
{
    return 0;
}

// Not written yet; here so that the call above has its name.
#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00483d60
bool CUnkStateWindow::Unk0x00483d60(int p_unk0, const CUnkEventRef& p_event)
{
    return false;
}
#pragma auto_inline(on)
