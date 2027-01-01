// Giving a menu control the focus and taking it away, and choosing one option of a group. The names beginning with
// CDaviMenu are the game's (from its RTTI); members, functions and the other names are ours.

#define DAVI_RC_CALLS_RELEASE
#include "menu_edit_controls.h"

// Takes the focus away from the control that has it and tells the listeners. LIKELY 0x004a6890 for no control, put in
// place: that function does the same for 0.
static __forceinline void DropFocus(CDaviMenuWindow* p_window)
{
    if (p_window->m_focus.Get()) {
        static_cast<CDaviMenuControlInteractive*>(p_window->m_focus.operator->())->Unk0x90(false);
        static_cast<CDaviMenuControlInteractive*>(p_window->m_focus.operator->())->m_focused.Set(false);
    }
    p_window->m_focus.m_proxy = 0;
    for (int i = 0; i < p_window->m_focusListeners.m_count; i++) {
        CDaviRCPtr<CUnkMethodCall> call = p_window->m_focusListeners.m_items[i];
        if (call.Get()) {
            call->Unk0x0049dca0(reinterpret_cast<int>(p_window));
        }
    }
}

// Takes the focus, or gives it up when the control has it.
// FUNCTION: KNIGHTRIDER 0x0049a210
void CDaviMenuControlInteractive::Unk0x94(bool p_focus)
{
    if (Window()) {
        if (p_focus) {
            Window()->Unk0x004a6890(this);
        }
        else {
            CDaviMenuWindow* window = Window();
            if (window->m_focus.Get() == this) {
                DropFocus(window);
            }
        }
    }
}

extern CUnk0x0051e0a0 g_unk0x0065a8c8; // name_links.cpp: the type record of CDaviMenuControlOption

// Its table, 0x006117b0, adds +0x98 to that of CDaviMenuControlInteractive.
class CDaviMenuControlCheckBox : public CDaviMenuControlInteractive {
public:
    virtual void Select(bool p_select); // vtable+0x98

    char m_unk0x24c[0x3cc - 0x24c];
    CUnkByteProperty<bool> m_checked; // 0x3cc: "Checked" (widget_z_check_box_factory.cpp)
};

class CDaviMenuControlOption : public CDaviMenuControlCheckBox {
public:
    virtual void Select(bool p_select);

    char m_unk0x3fc[0x460 - 0x3fc];
    int m_group; // 0x460: the value of "Group" (0x0049b530)
};

static inline CDaviMenuControlOption* AsOption(CDaviMenuControl* p_control)
{
    return static_cast<CDaviMenuControlOption*>(
        p_control ? (p_control->IsKindOf(&g_unk0x0065a8c8) ? p_control : 0) : 0);
}

// Chooses the option or not. Choosing it first ends the choice of every option of its group in the window.
// FUNCTION: KNIGHTRIDER 0x0049b930
void CDaviMenuControlOption::Select(bool p_select)
{
    if (p_select) {
        CDaviMenuWindow* window = Window();
        if (window) {
            for (int i = 0; i < window->m_count; i++) {
                CDaviMenuControlOption* option = AsOption(window->m_controls[i].operator->());
                if (option && option->m_group == m_group) {
                    option->Select(false);
                }
            }
        }
    }
    m_checked.Set(p_select);
}
