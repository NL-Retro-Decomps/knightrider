#ifndef MENU_EDIT_FIELD_H
#define MENU_EDIT_FIELD_H

// The control in which a text is typed by choosing characters. That it shows them on a wheel is LIKELY: the constructor
// at 0x00496970 calls the property at 0x400 "Carousel". The names beginning with CDaviMenu are the game's (from its
// RTTI); members, functions and the other names are ours. For the properties of the control, the comments give the
// names that its constructor gives them.

#include "menu_edit_controls.h"

class CUnkControl497470 {
public:
    int Unk0x00497470(char p_char); // name_and_character_searches.cpp
};

// Something that may take a command or a character before the control does.
class CUnkEditHandler {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual bool Handle(CDaviMenuControl* p_control); // vtable+0x0c

    int m_unk0x04;
    char m_character; // 0x08
    int m_id;         // 0x0c: the number of the command
};

class CDaviMenuControlEdit : public CDaviMenuControlInteractive {
public:
    virtual bool OnKey(CUnkKeyboard* p_keyboard, CUnkMenuCommand* p_command, int p_shift);
    virtual bool OnCommand(CUnkMenuCommand* p_command, int p_arg);

    void Unk0x004974f0(char p_character);

    // The characters to choose from, as the function at 0x00496930 gives them and as the property does.
    int Count() const { return reinterpret_cast<const CUnkNames494*>(this)->Unk0x00496930(2).Length(); }
    char Item(int p_index) const { return reinterpret_cast<const CUnkNames494*>(this)->Unk0x00496930(2).At(p_index); }
    DaviString ItemsHere() const { return m_items.Unk0x004a7c90(2); }
    int CountHere() const { return ItemsHere().Length(); }
    char ItemHere(int p_index) const { return ItemsHere().At(p_index); }

    // Where a character stands among them, without regard to case, or -1: the function at 0x00497470, and the same put
    // in place.
    int IndexOf(char p_character) { return reinterpret_cast<CUnkControl497470*>(this)->Unk0x00497470(p_character); }
    __forceinline int IndexOfHere(char p_character) const
    {
        DaviString items(m_items.Unk0x004a7c90(2));
        for (unsigned int i = 0; i < items.Length(); i++) {
            if (toupper(p_character) == toupper(items.At(i))) {
                return i;
            }
        }
        return -1;
    }
    __forceinline int IndexOfThrough(char p_character) const
    {
        DaviString items(reinterpret_cast<const CUnkNames494*>(this)->Unk0x00496930(2));
        for (unsigned int i = 0; i < items.Length(); i++) {
            if (toupper(p_character) == toupper(items.At(i))) {
                return i;
            }
        }
        return -1;
    }

    // Lets the handlers take a character. True when one did.
    bool IsHandled(char p_character)
    {
        bool handled = false;
        for (int i = 0; i < m_handlers.Count(); i++) {
            if (toupper(m_handlers.At(i)->m_character) == toupper(p_character) && m_handlers.At(i)->Handle(this)) {
                handled = true;
            }
        }
        return handled;
    }

    // In two steps, because the original copies the number through the floating point unit at 0x004968ae.
    float ScrollTime() const { return m_scrollTime.Value(); }

    char m_unk0x24c[0x3d0 - 0x24c];
    CUnkByteProperty<char> m_backSpace; // 0x3d0: "BackSpace"
    char m_unk0x400[0x438 - 0x400];     // 0x400: "Carousel"
    CUnkByteProperty<char> m_current;   // 0x438: "CurrentItem", the character that is shown
    CUnkNames2c m_items;                // 0x468: "Items", the characters to choose from
    char m_unk0x469[0x4a0 - 0x469];
    char m_label[0x4d8 - 0x4a0]; // 0x4a0: "Label", the label that shows the text
    char m_unk0x4d8[0x506 - 0x4d8];
    bool m_looping; // 0x506: the value of "Looping"
    char m_unk0x507[0x538 - 0x507];
    CUnkNumberValue<float> m_scrollTime; // 0x538: "ScrollTime"
    char m_typed;                        // 0x570: the character that was typed last
    CUnkValueListeners m_listeners;      // 0x574
    CUnkPointerRow<CUnkEditHandler> m_handlers; // 0x580
};

#endif
