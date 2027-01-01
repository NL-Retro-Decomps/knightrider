// How a menu level passes a command on. The names are ours. LIKELY StateTarget is the game's CDaviMenuLevel
// (menu_level_end.cpp): 0x0049fdf0 lies between the functions of that class.

#include "menu_edit_controls.h"
#include "menu_object_pointers.h"

// The same object as CUnkMenuCommandInfo of menu_edit_controls.h: what a command points to.
class CUnkWheelGroups {
public:
    int Unk0x004c6070(); // level_node_and_log_methods.cpp
    int Unk0x004c60a0(); // the same
};

// A control or a window (the game's CDaviMenuControl and CDaviMenuWindow). Their functions have the same numbers; +0x90
// and +0x94 are those of the window.
class CUnkCommandTarget {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c();
    virtual void V30(), V34(), V38(), V3c(), V40(), V44(), V48(), V4c(), V50(), V54(), V58(), V5c();
    virtual void V60(), V64(), V68(), V6c(), V70();
    virtual bool OnCommand(CUnkMenuCommand* p_command, int p_value);    // vtable+0x74
    virtual bool OnCommandEnd(CUnkMenuCommand* p_command, int p_value); // vtable+0x78
    virtual void V7c(), V80(), V84(), V88(), V8c();
    virtual bool Before(CUnkCommandTarget* p_control, CUnkMenuCommand* p_command, int p_value);    // vtable+0x90
    virtual bool BeforeEnd(CUnkCommandTarget* p_control, CUnkMenuCommand* p_command, int p_value); // vtable+0x94

    const CUnkMenuPtr<CUnkCommandTarget>& Focus() const { return m_focus; }

    char m_unk0x04[0x260 - 0x04];
    CUnkMenuPtr<CUnkCommandTarget> m_focus; // 0x260: of a window
};

class StateTarget {
public:
    bool Unk0x0049fdf0(int p_value); // the CUnkMenuCommand*; the files that call it declare it with an int

    CUnkMenuPtr<CUnkCommandTarget>& Top() { return m_windows[m_count - 1]; }

    char m_unk0x00[0x80];
    CUnkMenuPtr<CUnkCommandTarget>* m_windows; // 0x80: the open windows, the last one on top
    int m_count;                               // 0x84
    char m_unk0x88[0x90 - 0x88];
    int m_value; // 0x90: LIKELY the state of shift, 0x0049f770 sets it to 1 or 0 for some keys
};

static inline CUnkWheelGroups* KeysOf(CUnkMenuCommand* p_command)
{
    return reinterpret_cast<CUnkWheelGroups*>(p_command->m_info);
}

typedef CUnkMenuPtr<CUnkCommandTarget> CUnkTargetPtr;

// Offers the command to the top window first, and then to its control with the focus, or to the window itself when no
// control has it. That the first test is for a press and the second for a release is LIKELY: 0x004c6070 and 0x004c60a0
// each ask that one of two states is there and the other is not.
// Does not match yet: other registers from the end of the first two pointers on (0x0049fe47); the same work otherwise.
// FUNCTION: KNIGHTRIDER 0x0049fdf0
bool StateTarget::Unk0x0049fdf0(int p_value)
{
    bool handled = false;
    if (m_count > 0) {
        CUnkCommandTarget* target = CUnkMenuPtrCounting<CUnkCommandTarget>(CUnkTargetPtr(Top())->Focus()).Get();
        if (!target) {
            target = CUnkTargetPtr(Top()).Get();
        }
        CUnkMenuCommand* command = reinterpret_cast<CUnkMenuCommand*>(p_value);
        if (static_cast<char>(KeysOf(command)->Unk0x004c6070())) {
            bool taken = CUnkTargetPtr(Top())->Before(target, command, m_value);
            if (!taken) {
                return target->OnCommand(command, m_value);
            }
            return taken;
        }
        if (static_cast<char>(KeysOf(command)->Unk0x004c60a0())) {
            handled = static_cast<CUnkCommandTarget*>(CDaviObjectPtr<CDaviGameObject>(Top()).Object())
                          ->BeforeEnd(target, command, m_value);
            if (!handled) {
                return target->OnCommandEnd(command, m_value);
            }
        }
    }
    return handled;
}
