// The class name CRaceMenuState is the game's (from its RTTI). The other names are ours.

#include "race_menu_state_window_loader.h"

struct RaceMenuStateCounter {
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
};

struct RaceMenuStateLink {
    int m_unk0x00;
    int m_unk0x04;
    RaceMenuStateCounter* m_unk0x08;
};

struct RaceMenuStateOut {
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
};

class CRaceMenuStateWindow;
class CRaceMenuStateRequester;

class CRaceMenuState {
public:
    void Unk0x0051d0c0(RaceMenuStateOut* p_out);
    // name guessed
    CRaceMenuStateWindow* Unk0x0051cd40();
    // name guessed
    CRaceMenuStateWindowLoader* Unk0x0051cd70();

private:
    char m_unk0x04[0x24];
    RaceMenuStateLink* m_unk0x28;
    int m_unk0x2c;

public:
    virtual ~CRaceMenuState();
};

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x0051c9d0
CRaceMenuState::~CRaceMenuState()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0051c9b0
// CRaceMenuState::`scalar deleting destructor'

#pragma auto_inline(on)

// name guessed; the game's class, from its vtable 0x6157a4 (data/classes.tsv)
class CRaceMenuStateWindow {
public:
    // name guessed
    CRaceMenuStateWindow(CRaceMenuState* p_state, int p_unk);
    virtual ~CRaceMenuStateWindow();

    // name guessed; vtable slot 16 of the game's CRaceMenuStateWindow
    CRaceMenuStateRequester* Unk0x0051d710();

private:
    char m_unk0x04[0x20];
    int m_unk0x24;
    CRaceMenuState* m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
};

// name guessed; vtable slot 23 of the game's CRaceMenuState
// FUNCTION: KNIGHTRIDER 0x0051cd40
CRaceMenuStateWindow* CRaceMenuState::Unk0x0051cd40()
{
    return new CRaceMenuStateWindow(this, m_unk0x2c);
}

// name guessed; vtable slot 24 of the game's CRaceMenuState
// FUNCTION: KNIGHTRIDER 0x0051cd70
CRaceMenuStateWindowLoader* CRaceMenuState::Unk0x0051cd70()
{
    return new CRaceMenuStateWindowLoader(this);
}

// FUNCTION: KNIGHTRIDER 0x0051d0c0
void CRaceMenuState::Unk0x0051d0c0(RaceMenuStateOut* p_out)
{
    p_out->m_unk0x0c = m_unk0x28->m_unk0x08->m_unk0x04;
    p_out->m_unk0x10 = m_unk0x28->m_unk0x08->m_unk0x08;
}

// name guessed; the game's class, from its vtable 0x615750 (data/classes.tsv).
// A different translation unit owns another CRaceMenuStateRequester (deleting_destructors2.cpp); this one
// has no virtual functions, so it adds no symbols of its own.
class CRaceMenuStateRequester {
public:
    // name guessed
    CRaceMenuStateRequester(CRaceMenuStateWindow* p_window, int p_unk);

private:
    char m_unk0x00[0x24]; // 0x00: the real class stores its table there
    int m_unk0x24;
    CRaceMenuStateWindow* m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0051d1b0
CRaceMenuStateRequester::CRaceMenuStateRequester(CRaceMenuStateWindow* p_window, int p_unk)
{
}
#pragma auto_inline(on)

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0051d570
CRaceMenuStateWindow::CRaceMenuStateWindow(CRaceMenuState* p_state, int p_unk)
{
}
#pragma auto_inline(on)

// name guessed
// FUNCTION: KNIGHTRIDER 0x0051d710
CRaceMenuStateRequester* CRaceMenuStateWindow::Unk0x0051d710()
{
    return new CRaceMenuStateRequester(this, m_unk0x30);
}