// Giving the focus of a menu window to a control. The names beginning with CDaviMenu are the game's (from its RTTI);
// members, functions and the other names are ours.

#include "menu_edit_controls.h"
#include "menu_object_pointers.h"

class CDaviObjectRefProp;

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp: what stands for the object
};

// 0x004da710 has another return type in object_ref_prop.cpp. Here the destructor of a CDaviObjectPtr (0x0043b680)
// releases the result, so the call goes through a pointer to a member with that return type.
typedef CDaviObjectPtr<CDaviGameObject> (CDaviObjectWithRefProp::*CUnkGetRef)();

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

// What the focus asks of a control and of all above it (menu_window_focus.cpp has more of them).
struct CUnkShownControl {
    CDaviObjectPtr<CDaviGameObject> Parent() const { return m_parent; }

    char m_unk0x00[0xd4];
    CUnkMenuPtr<CUnkShownControl> m_parent; // 0xd4
    char m_unk0xd8[0x116 - 0xd8];
    bool m_enabled; // 0x116: the value of the property "Enabled" at 0xe8 (widget_window_control_base.cpp)
    char m_unk0x117[0x176 - 0x117];
    bool m_visible; // 0x176: the value of the property "Visible" at 0x148
};

// Holds what stands for the control while the window takes it.
struct CUnkHeldControl {
    CUnkHeldControl(const CDaviObjectPtr<CDaviGameObject>& p_found)
    {
        CDaviRC* proxy = reinterpret_cast<CDaviRC*>(p_found.m_proxy);
        m_proxy.m_object = reinterpret_cast<CFixedProperty*>(proxy);
        if (proxy) {
            proxy->AddRef();
        }
    }

    CDaviRCPtr<CFixedProperty> m_proxy; // 0x00
};

static __forceinline void SetFocus(CUnkControlPtr* p_focus, CDaviMenuControl* p_control)
{
    if (!p_control) {
        // Passes p_control, which is 0 here, and not a 0: the original pushes its register (0x004a6979).
        reinterpret_cast<CUnk0x004c5b50*>(p_focus)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(p_control));
    }
    else {
        CUnkHeldControl held((reinterpret_cast<CDaviObjectWithRefProp*>(p_control)->*reinterpret_cast<CUnkGetRef>(
            &CDaviObjectWithRefProp::Unk0x004da710))());
        reinterpret_cast<CUnk0x004c5b50*>(p_focus)->Unk0x004c5b50(
            reinterpret_cast<CUnkMarked*>(held.m_proxy.m_object));
    }
}

// A copy of a call to make, which keeps it for as long as it runs.
struct CUnkHeldCall {
    CUnkHeldCall(const CDaviRCPtr<CUnkMethodCall>& p_call)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_call));
    }
    CUnkMethodCall* Get() const { return reinterpret_cast<CUnkMethodCall*>(m_call.m_object); }

    CDaviRCPtr<CFixedProperty> m_call; // 0x00
};

// Gives the focus to a control, or to none for 0, and tells the listeners. Nothing happens when the control has the
// focus already, or when the control or one above it is not visible or not enabled.
// FUNCTION: KNIGHTRIDER 0x004a6890
void CDaviMenuWindow::Unk0x004a6890(CDaviMenuControl* p_control)
{
    if (m_focus.Get() == p_control) {
        return;
    }
    CUnkShownControl* shown = reinterpret_cast<CUnkShownControl*>(p_control);
    while (shown) {
        if (!shown->m_visible || !shown->m_enabled) {
            return;
        }
        shown = static_cast<CUnkShownControl*>(shown->Parent().GetByCall());
    }
    if (m_focus.Get()) {
        static_cast<CDaviMenuControlInteractive*>(m_focus.operator->())->Unk0x90(false);
        static_cast<CDaviMenuControlInteractive*>(m_focus.operator->())->m_focused.Set(false);
    }
    SetFocus(&m_focus, p_control);
    if (m_focus.Get()) {
        static_cast<CDaviMenuControlInteractive*>(m_focus.operator->())->Unk0x90(true);
        static_cast<CDaviMenuControlInteractive*>(m_focus.operator->())->m_focused.Set(true);
    }
    for (int i = 0; i < m_focusListeners.m_count; i++) {
        CUnkHeldCall call(m_focusListeners.m_items[i]);
        if (call.Get()) {
            call.Get()->Unk0x0049dca0(reinterpret_cast<int>(this));
        }
    }
}
