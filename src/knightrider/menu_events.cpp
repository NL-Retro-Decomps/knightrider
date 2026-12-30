// Passing an event on to the open menu. CDaviMenuLevel is the game's name (from its RTTI).

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkMenuTarget : public CDaviRC {
public:
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c(const struct CUnkMenuEvent& p_event);

    char m_unk0x08[0x49 - 0x08];
    bool m_shown;  // 0x49
    bool m_active; // 0x4a
};

struct CUnkMenuEvent {
    CUnkMenuEvent(float p_x, float p_y, int p_unk0x08, CUnkMenuTarget* p_target, int p_unk0x10)
        : m_x(p_x), m_y(p_y), m_unk0x08(p_unk0x08), m_target(p_target), m_unk0x10(p_unk0x10)
    {
    }

    float m_x;
    float m_y;
    int m_unk0x08;
    CUnkMenuTarget* m_target;
    int m_unk0x10;
};

class CUnkGameLevelBase {
public:
    void Unk0x004b4ec0(int p_value); // effect_and_level_forwards.cpp
};

class CDaviMenuLevel {
public:
    void Unk0x0049efd0(const CUnkMenuEvent* p_event);

    char m_unk0x00[0x94];
    CDaviRCPtr<CUnkMenuTarget> m_menu; // 0x94
};

// FUNCTION: KNIGHTRIDER 0x0049efd0
void CDaviMenuLevel::Unk0x0049efd0(const CUnkMenuEvent* p_event)
{
    reinterpret_cast<CUnkGameLevelBase*>(this)->Unk0x004b4ec0(reinterpret_cast<int>(p_event));
    if (m_menu.Get() && m_menu->m_shown && m_menu->m_active) {
        CDaviRCPtr<CUnkMenuTarget> menu = m_menu;
        CUnkMenuEvent event(p_event->m_x, p_event->m_y, p_event->m_unk0x08, menu.Get(), p_event->m_unk0x10);
        m_menu->Unk0x0c(event);
    }
}
