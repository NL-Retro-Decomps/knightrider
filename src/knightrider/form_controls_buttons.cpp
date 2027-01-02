// How the form with the controls connects its buttons, its list and its fourteen rows to its methods. CFormOptionsControls
// is the game's name (from its RTTI); the names here are ours. window_button_forms.cpp has the same step of other forms.

#include "button_form.h"

// The type records of two controls. name_links.cpp defines them.
class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065a898;
extern CUnk0x0051e0a0 g_unk0x0065aa78;

class CDaviGameObject {
public:
    bool IsKindOf(const CUnk0x0051e0a0* p_type) const; // form_controls_texts.cpp
};

class CUnkOptionsPage {
public:
    void Unk0x0054f790(int p_unk); // options_form_choices.cpp
};

class CUnkFormShow {
public:
    void Unk0x0054f750(int p_unused); // ref_setters.cpp
};

class CUnkPercentForm {
public:
    void Unk0x0054f810(int p_unused); // form_controls_texts.cpp
};

// A row that is picked. small_methods.cpp has the fourteen methods, each in a class of its own.
class CUnk0x0054f8e0 {
public:
    void Unk0x0054f8e0(int p_unused);
};
class CUnk0x0054f8f0 {
public:
    void Unk0x0054f8f0(int p_unused);
};
class CUnk0x0054f900 {
public:
    void Unk0x0054f900(int p_unused);
};
class CUnk0x0054f910 {
public:
    void Unk0x0054f910(int p_unused);
};
class CUnk0x0054f920 {
public:
    void Unk0x0054f920(int p_unused);
};
class CUnk0x0054f930 {
public:
    void Unk0x0054f930(int p_unused);
};
class CUnk0x0054f940 {
public:
    void Unk0x0054f940(int p_unused);
};
class CUnk0x0054f950 {
public:
    void Unk0x0054f950(int p_unused);
};
class CUnk0x0054f960 {
public:
    void Unk0x0054f960(int p_unused);
};
class CUnk0x0054f970 {
public:
    void Unk0x0054f970(int p_unused);
};
class CUnk0x0054f980 {
public:
    void Unk0x0054f980(int p_unused);
};
class CUnk0x0054f990 {
public:
    void Unk0x0054f990(int p_unused);
};
class CUnk0x0054f9a0 {
public:
    void Unk0x0054f9a0(int p_unused);
};
class CUnk0x0054f9b0 {
public:
    void Unk0x0054f9b0(int p_unused);
};

#define FORM_EVENT(type, method) new CDaviMenuEvent(this, reinterpret_cast<ButtonHandler>(&type::method))

class CFormOptionsControls : public CUnkButtonForm {
public:
    void Unk0x0054eab0();

    // The events of one row.
    CUnkCallList* RowList(int p_row, int p_list)
    {
        return reinterpret_cast<CUnkCallList*>(
            reinterpret_cast<char*>(CastControl(reinterpret_cast<CUnkTypeRecord*>(&g_unk0x0065a898), Control(p_row))) +
            p_list);
    }
    // The events of the list, LIKELY the same cast: the original calls the question here and has it in place for the rows.
    CUnkCallList* ChoiceList(int p_control, int p_list)
    {
        CUnkControl* control = Control(p_control);
        return reinterpret_cast<CUnkCallList*>(
            reinterpret_cast<char*>(
                control ? (reinterpret_cast<CDaviGameObject*>(control)->IsKindOf(&g_unk0x0065aa78) ? control : 0) : 0) +
            p_list);
    }
};

// Connects the three buttons, the list and the rows: picking a row calls its own method, and all rows share the method
// for the other event. Then it sets up and shows the form.
// FUNCTION: KNIGHTRIDER 0x0054eab0
void CFormOptionsControls::Unk0x0054eab0()
{
    CallList(0x178)->Add(FORM_EVENT(CUnkOptionsPage, Unk0x0054f790));
    CallList(0x190)->Add(FORM_EVENT(CUnkFormShow, Unk0x0054f750));
    CallList(0x184)->Add(FORM_EVENT(CUnkButtonForm, On0x0054c8d0));
    ChoiceList(0x2d4, 0x428)->Add(FORM_EVENT(CUnkPercentForm, Unk0x0054f810));
    RowList(0x2e8, 0x430)->Add(FORM_EVENT(CUnk0x0054f8e0, Unk0x0054f8e0));
    RowList(0x2fc, 0x430)->Add(FORM_EVENT(CUnk0x0054f8f0, Unk0x0054f8f0));
    RowList(0x310, 0x430)->Add(FORM_EVENT(CUnk0x0054f900, Unk0x0054f900));
    RowList(0x324, 0x430)->Add(FORM_EVENT(CUnk0x0054f910, Unk0x0054f910));
    RowList(0x338, 0x430)->Add(FORM_EVENT(CUnk0x0054f920, Unk0x0054f920));
    RowList(0x34c, 0x430)->Add(FORM_EVENT(CUnk0x0054f930, Unk0x0054f930));
    RowList(0x360, 0x430)->Add(FORM_EVENT(CUnk0x0054f940, Unk0x0054f940));
    RowList(0x374, 0x430)->Add(FORM_EVENT(CUnk0x0054f950, Unk0x0054f950));
    RowList(0x388, 0x430)->Add(FORM_EVENT(CUnk0x0054f960, Unk0x0054f960));
    RowList(0x39c, 0x430)->Add(FORM_EVENT(CUnk0x0054f970, Unk0x0054f970));
    RowList(0x3b0, 0x430)->Add(FORM_EVENT(CUnk0x0054f980, Unk0x0054f980));
    RowList(0x3c4, 0x430)->Add(FORM_EVENT(CUnk0x0054f990, Unk0x0054f990));
    RowList(0x3d8, 0x430)->Add(FORM_EVENT(CUnk0x0054f9a0, Unk0x0054f9a0));
    RowList(0x3ec, 0x430)->Add(FORM_EVENT(CUnk0x0054f9b0, Unk0x0054f9b0));
    RowList(0x2e8, 0x414)->Add(FORM_EVENT(CUnkButtonForm, On0x00549b00));
    RowList(0x2fc, 0x414)->Add(FORM_EVENT(CUnkButtonForm, On0x00549b00));
    RowList(0x310, 0x414)->Add(FORM_EVENT(CUnkButtonForm, On0x00549b00));
    RowList(0x324, 0x414)->Add(FORM_EVENT(CUnkButtonForm, On0x00549b00));
    RowList(0x338, 0x414)->Add(FORM_EVENT(CUnkButtonForm, On0x00549b00));
    RowList(0x34c, 0x414)->Add(FORM_EVENT(CUnkButtonForm, On0x00549b00));
    RowList(0x360, 0x414)->Add(FORM_EVENT(CUnkButtonForm, On0x00549b00));
    RowList(0x374, 0x414)->Add(FORM_EVENT(CUnkButtonForm, On0x00549b00));
    RowList(0x388, 0x414)->Add(FORM_EVENT(CUnkButtonForm, On0x00549b00));
    RowList(0x39c, 0x414)->Add(FORM_EVENT(CUnkButtonForm, On0x00549b00));
    RowList(0x3b0, 0x414)->Add(FORM_EVENT(CUnkButtonForm, On0x00549b00));
    RowList(0x3c4, 0x414)->Add(FORM_EVENT(CUnkButtonForm, On0x00549b00));
    RowList(0x3d8, 0x414)->Add(FORM_EVENT(CUnkButtonForm, On0x00549b00));
    RowList(0x3ec, 0x414)->Add(FORM_EVENT(CUnkButtonForm, On0x00549b00));
    Unk0x0053e5c0(1);
    Unk0x8c(0);
}
