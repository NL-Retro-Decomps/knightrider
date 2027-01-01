// The window with the legal text connects its button and sets the text. The names are ours, except CDaviMenuEvent (from the
// RTTI).

#include "button_form.h"
#include "davi_string.h"

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065a9e0; // the type of the control with the text

class CUnkStringValue {
public:
    void Unk0x0043b5f0(DaviString p_value); // form_controls_texts.cpp: sets it
};

// The same control, as far as its table goes.
class CUnkLegalText : public CUnkControl {
public:
    virtual void v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c(), v70(), v74();
    virtual void v78(), v7c(), v80(), v84(), v88();
    virtual void Unk0x8c(int p_on);

    void SetText(const DaviString& p_text) { m_text.Unk0x0043b5f0(p_text); }

    char m_unk0x04[0x628 - 0x04];
    CUnkStringValue m_text; // 0x628
};

class CLeaf0x004196e0 {
public:
    void Unk0x004196e0(int p_unk); // leaf_getters_100.cpp
};

class CUnkLegalWindow : public CUnkButtonForm {
public:
    void Unk0x004195a0();

    CUnkControl* TextControl() { return *reinterpret_cast<CUnkControl**>(reinterpret_cast<char*>(this) + 0x2a0); }
    CUnkCallList* Calls() { return reinterpret_cast<CUnkCallList*>(reinterpret_cast<char*>(this) + 0x178); }
};

static inline CUnkLegalText* CastText(CUnkControl* p_control)
{
    return static_cast<CUnkLegalText*>(
        p_control ? (p_control->IsKindOf(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0)) ? p_control : 0) : 0);
}

// FUNCTION: KNIGHTRIDER 0x004195a0
void CUnkLegalWindow::Unk0x004195a0()
{
    Calls()->Add(new CDaviMenuEvent(this, reinterpret_cast<ButtonHandler>(static_cast<void (CLeaf0x004196e0::*)(int)>(&CLeaf0x004196e0::Unk0x004196e0))));
    CastText(TextControl())->SetText(DaviString::Format(
        "%c 2002 Davilex Games bv All rights reserved.~Published by Davilex Games bv under license~from Universal. Knight "
        "Rider is a trademark~and copyright of Universal Studios.~Licensed by Universal Studios Licensing LLLP.~All rights "
        "reserved.",
        0xa9));
    CastText(TextControl())->Unk0x0049b0e0();
    CastText(TextControl())->Unk0x8c(1);
}
