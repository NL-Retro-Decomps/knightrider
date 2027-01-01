#ifndef MENU_EDIT_CONTROLS_H
#define MENU_EDIT_CONTROLS_H

// What the files about typing in a menu control and about its focus share: the base classes of the controls and of the
// animations, the window, and the properties. The controls themselves are in menu_edit_field.h (the edit control),
// menu_edit_grid_typing.cpp (the one with a grid) and menu_control_focus.cpp (check box and option). The names
// beginning with CDaviMenu, and CDaviRC, CDaviRCPtr and DaviString, are the game's (from its RTTI); members, functions
// and the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <ctype.h>

class CUnk0x0051e0a0 {
public:
    const char* m_name;
    const CUnk0x0051e0a0* m_parent; // 0x04
};

class CUnkKeyboard {
public:
    char Unk0x004c8bc0(int p_key); // axis_and_key_input.cpp: the character of a key
};

// The numbers of the keys are the game's own (LIKELY: 0x00496f90 takes the back space character for 13 and moves the
// focus for 14). That the last argument of OnKey is the shift key is LIKELY too: it turns the direction at 0x00497183.
enum {
    c_keyBackSpace = 13,
    c_keyTab = 14
};

struct CUnkMenuCommandInfo {
    char m_unk0x00[0x08];
    int m_key; // 0x08
    int m_id;  // 0x0c
};

struct CUnkMenuCommand {
    int Key() const { return m_info->m_key; }

    CUnkMenuCommandInfo* m_info; // 0x00
};

class CDaviMenuObject : public CDaviRC {
public:
    virtual void* Unk0x00490a70(); // vtable+0x04
};

class CDaviMenuAnimation;
class CDaviMenuAnimationManager;

// Its table, 0x00610fdc, has five functions. Make is LIKELY pure there: unrelated tables have the same 0x00557ade.
class CDaviMenuAnimationRef : public CDaviMenuObject {
public:
    CDaviMenuAnimationRef(bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e); // 0x00491130, member_only_constructors.cpp

    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual CDaviMenuAnimation* Make(); // vtable+0x10

    CDaviMenuAnimationManager* m_animation; // 0x08
    bool m_unk0x0c;                         // 0x0c
    bool m_unk0x0d;                         // 0x0d
    bool m_unk0x0e;                         // 0x0e
};

class CDaviMenuWindow;

// Its table, 0x00611060, ends at +0x8c.
class CDaviMenuControl {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual const CUnk0x0051e0a0* GetType() const; // vtable+0x3c
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual bool OnKey(CUnkKeyboard* p_keyboard, CUnkMenuCommand* p_command, int p_shift); // vtable+0x58
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual bool OnCommand(CUnkMenuCommand* p_command, int p_arg); // vtable+0x74
    virtual void Unk0x78();
    virtual CDaviMenuWindow* Window(); // vtable+0x7c
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();

    // This class's own OnCommand, the function at +0x74 of its table: passes a command on to the window. Declared a
    // second time, under the name that leaf_methods_five.cpp defines it with, for the direct calls of it.
    bool Unk0x00492220(int p_first, int p_second);

    bool IsKindOf(const CUnk0x0051e0a0* p_type) const
    {
        for (const CUnk0x0051e0a0* type = GetType(); type; type = type->m_parent) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
};

// What a pointer to a control holds: an object that knows whether the control is still there. CUnkPointedProxy and
// CUnkMenuPtr of menu_object_pointers.h are the same two things, for a pointer whose release is a call.
class CDaviRefProxy : public CDaviRC {
public:
    CDaviMenuControl* m_object; // 0x08
};

class CUnkControlPtr {
public:
    CDaviMenuControl* Get() const { return !m_proxy.Get() ? 0 : m_proxy->m_object; }
    CDaviMenuControl* operator->() const { return m_proxy->m_object; }

    CDaviRCPtr<CDaviRefProxy> m_proxy; // 0x00
};

class CUnkMethodCall : public CDaviRC {
public:
    void Unk0x0049dca0(int p_value); // animation_ref_forwards.cpp
};

// The calls to make when something changes.
class CUnkValueListeners {
public:
    void Unk0x0049dcc0(int p_value); // leaf_methods_eleven.cpp

    CDaviRCPtr<CUnkMethodCall>* m_items; // 0x00
    int m_count;                         // 0x04
    int m_capacity;                      // 0x08
};

class CDaviMenuWindow : public CDaviMenuControl {
public:
    void Unk0x004a5ed0(); // menu_window_focus.cpp: the six ways to move the focus
    void Unk0x004a6070();
    void Unk0x004a6210();
    void Unk0x004a63b0();
    void Unk0x004a6550();
    void Unk0x004a66f0();
    void Unk0x004a6890(CDaviMenuControl* p_control); // gives the focus to a control, or takes it away for 0

    char m_unk0x04[0x21c - 0x04];
    CUnkControlPtr* m_controls; // 0x21c
    int m_count;                // 0x220
    char m_unk0x224[0x260 - 0x224];
    CUnkControlPtr m_focus; // 0x260
    char m_unk0x264[0x278 - 0x264];
    CUnkValueListeners m_focusListeners; // 0x278
};

struct CUnkToggleOwner {
    char m_unk0x00[0x8c];
    bool m_frozen; // 0x8c
};

struct CUnkToggleParent {
    char m_unk0x00[0x34];
    CUnkToggleOwner* m_owner; // 0x34
};

class CUnkToggle {
public:
    void Unk0x004a71b0(bool p_value); // leaf_methods_eight.cpp
};

class CUnkAsked {
public:
    void Unk0x004a8960(char p_value); // tiny_calls2.cpp
};

// A property of one byte: a character or a yes or no.
template <class T>
class CUnkByteProperty {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual bool Accepts(T p_value);  // vtable+0x14
    virtual void Changed(T p_value);  // vtable+0x18
    virtual void Animate(T p_value);  // vtable+0x1c

    T Value() const { return m_value; }
    bool IsAnimated() const { return m_animated && !m_parent->m_owner->m_frozen; }

    __forceinline void Accept(T p_value)
    {
        if (Accepts(p_value)) {
            m_previous = m_target;
            m_target = p_value;
        }
    }

    // Gives the property another value, by an animation or at once.
    __forceinline void Set(T p_value)
    {
        if (p_value != m_value) {
            if (IsAnimated()) {
                Animate(p_value);
                Changed(p_value);
            }
            else {
                Accept(p_value);
                Changed(p_value);
            }
            m_value = p_value;
        }
    }

    // The same work as calls, where the original calls it: 0x004a8960 has the body of Accept and 0x004a71b0 that of
    // Set. Both are defined as methods of other classes, 0x004a71b0 with a bool; the casts are only for that.
    void AcceptByCall(T p_value) { reinterpret_cast<CUnkAsked*>(this)->Unk0x004a8960(p_value); }
    void SetByCall(T p_value) { reinterpret_cast<CUnkToggle*>(this)->Unk0x004a71b0(reinterpret_cast<bool&>(p_value)); }

    // Set, put in place with a call for Accept.
    __forceinline void SetAcceptingByCall(T p_value)
    {
        if (p_value != m_value) {
            if (IsAnimated()) {
                Animate(p_value);
                Changed(p_value);
            }
            else {
                AcceptByCall(p_value);
                Changed(p_value);
            }
            m_value = p_value;
        }
    }

    char m_unk0x04[0x08 - 0x04];
    CUnkToggleParent* m_parent; // 0x08
    char m_unk0x0c[0x10 - 0x0c];
    bool m_animated; // 0x10
    char m_unk0x11[0x2c - 0x11];
    T m_previous; // 0x2c
    T m_target;   // 0x2d
    T m_value;    // 0x2e
};

// A control that can have the focus. Its table, 0x00611318, adds +0x90 and +0x94 to that of CDaviMenuControl. The
// window has other functions in those places.
class CDaviMenuControlInteractive : public CDaviMenuControl {
public:
    virtual void Unk0x90(bool p_focus); // called when the control gets the focus or loses it
    virtual void Unk0x94(bool p_focus); // 0x0049a210: takes the focus or gives it up

    // This class's own OnCommand, 0x0049a050 (menu_control_keys.cpp), put in place.
    __forceinline bool OnCommandHere(CUnkMenuCommand* p_command, int p_arg)
    {
        switch (p_command->m_info->m_id) {
        case 1003:
            Window()->Unk0x004a6210();
            return true;
        case 1004:
            Window()->Unk0x004a63b0();
            return true;
        case 1001:
            Window()->Unk0x004a6550();
            return true;
        case 1002:
            Window()->Unk0x004a66f0();
            return true;
        default:
            return Unk0x00492220(reinterpret_cast<int>(p_command), p_arg);
        }
    }

    char m_unk0x04[0xc4 - 0x04];
    CDaviRCPtr<CDaviMenuAnimationManager> m_animations; // 0xc4: a member of CDaviMenuNode, a base of every control
    char m_unk0xc8[0x21c - 0xc8];
    CUnkByteProperty<bool> m_focused; // 0x21c: "Focussed" (0x004999d0)
};

// A property that is a number.
template <class T>
class CUnkNumberValue {
public:
    T Value() const { return m_value; }

    char m_unk0x00[0x34];
    T m_value; // 0x34
};

// A row of pointers.
template <class T>
class CUnkPointerRow {
public:
    T* At(int p_index) const { return m_items[p_index]; }
    int Count() const { return m_count; }

    T** m_items;    // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnkNames2c {
public:
    DaviString Unk0x004a7c90(int p_index) const; // tiny_calls2.cpp
};

class CUnkNames494 {
public:
    DaviString Unk0x00496930(int p_index) const; // tiny_calls2.cpp
};

class CUnkNames428 {
public:
    DaviString Unk0x004992a0(int p_index) const; // tiny_calls2.cpp
};

#endif
