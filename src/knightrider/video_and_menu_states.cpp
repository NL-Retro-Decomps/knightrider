// Game states that make the next one, and the menu state of a race. CDaviVideoGameState and CRaceMenuState are the
// game's names (from its RTTI), the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnkHeld : public CDaviRC {};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // small_methods2.cpp
};

class CDaviVideoGameState : public CUnkHeld {
public:
    CDaviVideoGameState(const DaviString& p_video); // game_state_constructors.cpp

    char m_unk0x08[0x34 - 0x08];
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

struct CUnkStateEvent {
    CUnk0x004844c0* Application() const { return m_application; }

    char m_unk0x00[8];
    CUnk0x004844c0* m_application; // 0x08
};

class CUnk0x00413f00 {
public:
    void Unk0x00413f00(char p_unk); // trivial_methods.cpp
};

class CUnkFixedName {
public:
    void Unk0x004151b0(); // small_passers.cpp
};

class CUnkStateOwner414420 {
private:
    void Unk0x004144a0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004144a0
void CUnkStateOwner414420::Unk0x004144a0(void* p_unk)
{
    reinterpret_cast<CUnk0x00413f00*>(this)->Unk0x00413f00(0);
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(
        8, new CDaviVideoGameState(static_cast<CUnkStateEvent*>(p_unk)->Application()->Unk0x004844c0("intro", "VideoLanguage")));
}

class CUnkTargetScreen {
public:
    void Unk0x00414360(void* p_event);
};

// FUNCTION: KNIGHTRIDER 0x00414360
void CUnkTargetScreen::Unk0x00414360(void* p_event)
{
    reinterpret_cast<CUnkFixedName*>(this)->Unk0x004151b0();
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(
        7, new CDaviVideoGameState(static_cast<CUnkStateEvent*>(p_event)->Application()->Unk0x004844c0("DaviLead", "Video")));
}

struct CUnkPointerPlace {
    float m_x;
    float m_y;
    int m_buttons; // 0x08
};

class CUnkStateWindow;

struct CUnkPointerEvent {
    CUnkPointerEvent(float p_x, float p_y, int p_buttons, CUnkStateWindow* p_window, void* p_state)
        : m_x(p_x), m_y(p_y), m_buttons(p_buttons), m_window(p_window), m_state(p_state)
    {
    }

    float m_x;
    float m_y;
    int m_buttons;             // 0x08
    CUnkStateWindow* m_window; // 0x0c
    void* m_state;             // 0x10
};

class CUnkStateWindow : public CDaviRC {
public:
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void Point(const CUnkPointerEvent* p_event, int p_unk); // vtable+0x10
};

struct CUnkStateMenu {
    int m_unk0x00;
    CDaviRCPtr<CUnkStateWindow> m_window; // 0x04
};

class CRaceMenuState {
public:
    virtual void Unk0x0051cb90(const CUnkPointerPlace* p_place, int p_unk);
    CDaviRCPtr<CUnkStateWindow> Window() const { return m_menu->m_window; }

    char m_unk0x04[0x10 - 0x04];
    int m_phase; // 0x10
    char m_unk0x14[0x28 - 0x14];
    CUnkStateMenu* m_menu; // 0x28
};

// FUNCTION: KNIGHTRIDER 0x0051cb90
void CRaceMenuState::Unk0x0051cb90(const CUnkPointerPlace* p_place, int p_unk)
{
    if (m_phase >= 3 && m_phase <= 4) {
        CUnkPointerEvent event(p_place->m_x, p_place->m_y, p_place->m_buttons, Window().Get(), this);
        Window()->Point(&event, p_unk);
    }
}
