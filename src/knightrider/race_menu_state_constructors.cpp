// The constructors of the race menu's state window and requester. The two class names are the game's (from its
// RTTI); their base, its member names and the holder that is passed by value are ours.

#include "davi_rc.h"

class CRaceMenuState;

// Held by value and released by the base constructor.
struct CUnkElementHolder {
    __forceinline CUnkElementHolder(CDaviRC* p_object) : m_object(p_object) {}

    CDaviRC* m_object;
};

// Matched in small_methods2.cpp.
class CUnk0x0051da00 {
public:
    void Unk0x0051da00();
};

// What the state's elements share, as far as used here.
class CUnkRaceMenuStateElement {
public:
    CUnkRaceMenuStateElement(int p_unk0, CUnkElementHolder p_unk1);
    virtual ~CUnkRaceMenuStateElement();

    void Show()
    {
        unsigned int flags = m_flags | 1;
        m_flags = flags;
        m_flags = flags | 2;
    }

    char m_unk0x04[0x20];
    unsigned int m_flags; // 0x24
};

class CRaceMenuStateWindow : public CUnkRaceMenuStateElement {
public:
    CRaceMenuStateWindow(CRaceMenuState* p_state, int p_unk);

    void Unk0x0051d610();

    CRaceMenuState* m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
};

class CRaceMenuStateRequester : public CUnkRaceMenuStateElement {
public:
    CRaceMenuStateRequester(CRaceMenuStateWindow* p_window, int p_unk);

    CRaceMenuStateWindow* m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
};


// STUB: KNIGHTRIDER 0x0051d130
CUnkRaceMenuStateElement::CUnkRaceMenuStateElement(int p_unk0, CUnkElementHolder p_unk1)
{
}

// STUB: KNIGHTRIDER 0x0051d610
void CRaceMenuStateWindow::Unk0x0051d610()
{
}

// STUB: KNIGHTRIDER 0x0051d1b0
CRaceMenuStateRequester::CRaceMenuStateRequester(CRaceMenuStateWindow* p_window, int p_unk)
    : CUnkRaceMenuStateElement(0, 0), m_unk0x28(p_window), m_unk0x2c(0), m_unk0x30(p_unk)
{
    Show();
    reinterpret_cast<CUnk0x0051da00*>(this)->Unk0x0051da00();
}

// STUB: KNIGHTRIDER 0x0051d570
CRaceMenuStateWindow::CRaceMenuStateWindow(CRaceMenuState* p_state, int p_unk)
    : CUnkRaceMenuStateElement(0, 0), m_unk0x28(p_state), m_unk0x2c(p_unk), m_unk0x30(-1)
{
    reinterpret_cast<CRaceMenuStateWindow**>(p_unk)[0x288 / 4] = this;
    Show();
    Unk0x0051d610();
}
