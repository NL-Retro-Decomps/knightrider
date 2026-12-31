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

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

// Set until the first step: the sum of the steps starts from the clock.
// GLOBAL: KNIGHTRIDER 0x00631d71
bool g_unk0x00631d71 = true;

// GLOBAL: KNIGHTRIDER 0x00659440
float g_unk0x00659440;

float Unk0x00568a50();

class CUnkClock {
public:
    void Unk0x004b44f0(); // leaf_methods_thirteen.cpp
};

class CUnk0x00483ec0 {
public:
    float Unk0x0041a520(); // application_settings.cpp: the lowest frame rate
};

struct CUnkFrameStep {
    void Set(float p_time, float p_delta)
    {
        m_time = p_time;
        m_delta = p_delta;
        m_unk0x0c = false;
    }

    float m_time;  // 0x00
    float m_delta; // 0x04
    char m_unk0x08[4];
    bool m_unk0x0c; // 0x0c
};

struct CUnkWindowSteps {
    char m_unk0x00[0x3b4];
    char m_clock[0x20]; // 0x3b4
    float m_time;       // 0x3d4
    float m_elapsed;    // 0x3d8
    char m_unk0x3dc[0x0c];
    CUnkFrameStep m_step; // 0x3e8
};

// The step is no longer than the lowest frame rate allows.
// FUNCTION: KNIGHTRIDER 0x0041a5b0
int CUnkStateWindow::Unk0x0041a5b0(bool p_unk)
{
    CUnkWindowSteps* window = reinterpret_cast<CUnkWindowSteps*>(this);
    if (p_unk) {
        reinterpret_cast<CUnkClock*>(window->m_clock)->Unk0x004b44f0();
        CUnk0x00483ec0* settings = reinterpret_cast<CUnk0x00483ec0*>(this);
        if (settings->Unk0x0041a520() > 0.0f) {
            float delta = g_unk0x0060e420 / settings->Unk0x0041a520();
            float elapsed = window->m_elapsed;
            if (elapsed < delta) {
                delta = elapsed;
            }
            if (g_unk0x00631d71) {
                g_unk0x00631d71 = false;
                g_unk0x00659440 = Unk0x00568a50();
            }
            else {
                g_unk0x00659440 += delta;
            }
            window->m_step.Set(g_unk0x00659440, delta);
        }
        else {
            window->m_step.Set(window->m_time, window->m_elapsed);
        }
    }
    return reinterpret_cast<int>(&window->m_step);
}

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00568a50
float Unk0x00568a50()
{
    return 0.0f;
}
#pragma auto_inline(on)

class CUnkManaged {
public:
    void AddRef() { m_refs++; }

    void* m_vtable;
    int m_refs; // 0x04
};

// As in management_state_naming.cpp: the function that gets it releases it.
class CUnkManagedPtr {
public:
    CUnkManagedPtr(CUnkManaged* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkManagedPtr();

    CUnkManaged* m_object; // 0x00
};

class CUnkStateNamer {
public:
    void Unk0x004840f0(CUnkManagedPtr p_object); // management_state_naming.cpp
};

class CUnk0x004d18a0 {
public:
    int Unk0x004d18a0(); // trivial_methods.cpp
};

class CUnkShooter {
public:
    void Unk0x00484600(); // ini_file_openers.cpp
};

class CUnkWindowCloser {
public:
    void Unk0x0047fa10(); // physics_and_race_steps.cpp
};

struct CUnkWindowSwitch {
    char m_unk0x00[0x68];
    bool m_on; // 0x68
};

struct CUnkWindowParts {
    char m_unk0x00[0x18];
    CUnkWindowCloser* m_closer; // 0x18
    char m_unk0x1c[0x104 - 0x1c];
    CUnkWindowSwitch* m_switch; // 0x104
};

// The keys that work in every window. Its callers call it, so it is kept out of line.
#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00483d60
bool CUnkStateWindow::Unk0x00483d60(int p_unk0, const CUnkEventRef& p_event)
{
    CUnkWindowParts* parts = reinterpret_cast<CUnkWindowParts*>(this);
    switch (p_event.m_kind->m_code) {
    case 0x28:
        if (parts->m_switch) {
            parts->m_switch->m_on = !parts->m_switch->m_on;
        }
        return true;
    case 0x2c:
        reinterpret_cast<CUnkStateNamer*>(this)->Unk0x004840f0(
            reinterpret_cast<CUnkManaged*>(reinterpret_cast<CUnk0x004d18a0*>(this)->Unk0x004d18a0()));
        return true;
    case 0x1e:
        reinterpret_cast<CUnkShooter*>(this)->Unk0x00484600();
        return true;
    case 0:
        parts->m_closer->Unk0x0047fa10();
        return true;
    }
    return false;
}
#pragma auto_inline(on)
