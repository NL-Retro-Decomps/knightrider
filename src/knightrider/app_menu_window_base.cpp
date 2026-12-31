// The constructor of the window that most forms are based on. CAppMenuWindowBase, CRaceMenuWindow and CDaviMenuEvent
// are the game's names (from its RTTI), the others are ours.

// A pointer to a method takes two words here, as in button_form.h.
#pragma pointers_to_members(full_generality, multiple_inheritance)

#include "davi_rc.h"
#include "davi_string.h"
#include "form_bases.h"

// As in form_texts.h: what a form hands to the game to show a message.
class CUnkMessage {
public:
    int m_unk0x00;
    int m_unk0x04;
    int m_id; // 0x08
    DaviString m_unk0x0c;
    DaviString m_text; // 0x10
    int m_unk0x14;
};

class CUnkButtonForm {
public:
    CUnkMessage Unk0x0053e390(); // form_button_texts.cpp
};

typedef void (CUnkButtonForm::*ButtonHandler)();

class CDaviMenuEvent : public CDaviRC {
public:
    CDaviMenuEvent(CUnkButtonForm* p_form, ButtonHandler p_handler); // window_button_handlers.cpp

    ButtonHandler m_handler; // 0x08
    CUnkButtonForm* m_form;  // 0x10
    int m_unk0x14;
};

class CUnkCallList {
public:
    void Add(CDaviMenuEvent* p_call); // window_button_handlers.cpp

    char m_unk0x00[0x0c];
};

class CUnk0x0053e5d0 {
public:
    void Unk0x0053e5d0(int p_unk); // leaf_methods_one.cpp
};

// VTABLE: KNIGHTRIDER 0x00616e54
class CAppMenuWindowBase : public CRaceMenuWindow {
public:
    CAppMenuWindowBase(int p_unk0, int p_unk1);

    char m_unk0x288[8];     // of CRaceMenuWindow
    bool m_unk0x290;        // 0x290
    CUnkMessage m_message;  // 0x294
    int m_unk0x2ac;         // 0x2ac
    int m_unk0x2b0;         // 0x2b0
    DaviString m_texts[3];  // 0x2b4
    char m_unk0x2c0[0x4];
};

// FUNCTION: KNIGHTRIDER 0x0053e180
CAppMenuWindowBase::CAppMenuWindowBase(int p_unk0, int p_unk1)
    : CRaceMenuWindow(reinterpret_cast<void*>(p_unk0), reinterpret_cast<void*>(p_unk1)), m_unk0x2ac(0), m_unk0x2b0(0)
{
    m_unk0x284 = 2;
    reinterpret_cast<CUnkCallList*>(reinterpret_cast<char*>(this) + 0x278)
        ->Add(new CDaviMenuEvent(reinterpret_cast<CUnkButtonForm*>(this),
                                 reinterpret_cast<ButtonHandler>(&CUnk0x0053e5d0::Unk0x0053e5d0)));
    m_unk0x290 = false;
    m_message = reinterpret_cast<CUnkButtonForm*>(this)->Unk0x0053e390();
}
