// Keys, commands and typed characters in an edit control. The names beginning with CDaviMenu are the game's (from its
// RTTI); members, functions and the other names are ours.

#define DAVI_RC_CALLS_RELEASE
#include "menu_edit_field.h"

// GLOBAL: KNIGHTRIDER 0x00639790
// ??_R0?AVCDaviMenuControlLabel@@@8

class CDaviGameState;

// The linker kept this copy constructor for all counting pointers (game_state_tree.cpp). The destructor is put in place
// on purpose: 0x004974f0 calls Release (0x00401c40) itself, where the edit grid calls the destructor at 0x0043b940.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkMethodCall* m_object; // 0x00
};

class CUnkStringValue {
public:
    void Unk0x0043b5f0(DaviString p_value); // form_controls_texts.cpp
};

class CUnkShownThing {
public:
    void Unk0x0049aeb0(); // text_style_apply.cpp: shows the text of a label
};

class CDaviMenuControlLabel : public CDaviMenuControl {
public:
    char m_unk0x04[0x628 - 0x04];
    CUnkNames2c m_text; // 0x628
};

class CLeaf0x004a1f60 {
public:
    int Unk0x004a1f60(int p_unk); // leaf_getters_100c.cpp: the control of a link
};

// The work of 0x0049dcc0, put in place.
static inline void CallAll(CUnkValueListeners* p_listeners, CDaviMenuControl* p_control)
{
    for (int i = 0; i < p_listeners->m_count; i++) {
        CDaviRCPtr<CDaviGameState> call(reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(p_listeners->m_items)[i]);
        if (call.m_object) {
            call.m_object->Unk0x0049dca0(reinterpret_cast<int>(p_control));
        }
    }
}

// Shows and types the character of a key when it is one of the characters to choose from. Other keys go to the window,
// except the tab key, which moves the focus. The original looks the character up twice, LIKELY because showing it was a
// function with a check of its own.
// FUNCTION: KNIGHTRIDER 0x00496f90
bool CDaviMenuControlEdit::OnKey(CUnkKeyboard* p_keyboard, CUnkMenuCommand* p_command, int p_shift)
{
    char character = p_keyboard->Unk0x004c8bc0(p_command->Key());
    if (p_command->Key() == c_keyBackSpace) {
        character = m_backSpace.Value();
    }
    if (IndexOfHere(character) != -1) {
        if (IndexOfHere(character) != -1) {
            m_current.SetAcceptingByCall(character);
        }
        Unk0x004974f0(character);
        return true;
    }
    if (p_command->Key() != c_keyTab) {
        if (Window() && (void*) Window() != this) {
            return Window()->OnKey(p_keyboard, p_command, p_shift);
        }
        return false;
    }
    if (p_shift) {
        Window()->Unk0x004a6070();
        return true;
    }
    Window()->Unk0x004a5ed0();
    return true;
}

// Goes to the next or the previous character, or types the one that is shown. The handlers go first: a command that one
// of them takes ends here.
// FUNCTION: KNIGHTRIDER 0x004971c0
bool CDaviMenuControlEdit::OnCommand(CUnkMenuCommand* p_command, int p_arg)
{
    bool handled = false;
    for (int i = 0; i < m_handlers.Count(); i++) {
        CUnkEditHandler* handler = m_handlers.At(i);
        if (handler->m_id == p_command->m_info->m_id && handler->Handle(this)) {
            handled = true;
        }
    }
    if (handled) {
        return true;
    }
    int index = IndexOfHere(m_current.Value());
    switch (p_command->m_info->m_id) {
    case 1005:
        Unk0x004974f0(m_current.Value());
        return true;
    case 1002: {
        index++;
        if (index >= CountHere()) {
            if (m_looping) {
                index = 0;
            }
            else {
                index = CountHere() - 1;
            }
        }
        char character = Item(index);
        if (IndexOf(character) != -1) {
            m_current.SetByCall(character);
        }
        return true;
    }
    case 1001: {
        index--;
        if (index < 0) {
            if (m_looping) {
                index += CountHere();
            }
            else {
                index = 0;
            }
        }
        char character = ItemHere(index);
        if (IndexOf(character) != -1) {
            m_current.SetByCall(character);
        }
        return true;
    }
    default:
        return OnCommandHere(p_command, p_arg);
    }
}

// Adds a character to the text of the label, or takes the last one away for the back space character.
// FUNCTION: KNIGHTRIDER 0x004974f0
void CDaviMenuControlEdit::Unk0x004974f0(char p_character)
{
    if (IsHandled(p_character)) {
        return;
    }
    if (IndexOf(p_character) == -1) {
        return;
    }
    m_typed = ItemHere(IndexOfHere(p_character));
    CallAll(&m_listeners, this);
    // From here the same again, LIKELY because a listener may have changed the character. Only the test looks at the
    // character as it is now: the original looks p_character itself up.
    char typed = m_typed;
    if (IndexOf(typed) == -1) {
        return;
    }
    m_typed = Item(IndexOfThrough(p_character));
    CDaviMenuControlLabel* label = dynamic_cast<CDaviMenuControlLabel*>(
        reinterpret_cast<CDaviMenuControl*>(reinterpret_cast<CLeaf0x004a1f60*>(m_label)->Unk0x004a1f60(2)));
    if (label) {
        CUnkNames2c* value = &label->m_text;
        DaviString text(value->Unk0x004a7c90(2));
        if (p_character == m_backSpace.Value()) {
            if (text.Length() > 0) {
                text.Remove(text.Length() - 1, 1);
            }
        }
        else {
            text += p_character;
        }
        reinterpret_cast<CUnkStringValue*>(value)->Unk0x0043b5f0(text);
        reinterpret_cast<CUnkShownThing*>(label)->Unk0x0049aeb0();
    }
}
