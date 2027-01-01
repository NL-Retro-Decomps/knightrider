// How the form with the players connects its buttons to its methods and puts its two lists on their first entry.
// CFormSelectPlayer and CDaviMenuEvent are the game's names (from its RTTI); the other names are ours.

#include "button_form.h"
#include "davi_setting.h"
#include "form_choice_controls.h"

class CUnkPickingForm {
public:
    void Unk0x00548d90(void* p_sender); // form_sound_texts.cpp
};

class CUnkMissionForm {
public:
    void Unk0x00548e10(int p_unused); // form_button_texts.cpp
};

// The handler that does nothing, as in window_button_forms.cpp.
#define NO_HANDLER reinterpret_cast<ButtonHandler>(&CDaviSettingInfo::Unk0x004b9a60)

class CUnkHistory {
public:
    void Unk0x00549a80(float p_value); // leaf_methods_two.cpp
};

// A time that a menu control holds: CUnkIntProperty with a float.
class CUnkFloatProperty {
public:
    virtual void V00(), V04(), V08(), V0c(), V10();
    virtual bool Accepts(float p_value);
    virtual void Changed(float p_value);
    virtual void Refused(float p_value);

    void Set(float p_value)
    {
        if (p_value != m_shown) {
            if (m_locked && !m_owner->m_data->m_unk0x8c) {
                Refused(p_value);
                Changed(p_value);
            }
            else {
                reinterpret_cast<CUnkHistory*>(this)->Unk0x00549a80(p_value);
                Changed(p_value);
            }
            m_shown = p_value;
        }
    }

    char m_unk0x04[0x08 - 0x04];
    CUnkSliderOwner* m_owner; // 0x08
    char m_unk0x0c[0x10 - 0x0c];
    bool m_locked; // 0x10
    char m_unk0x11[0x2c - 0x11];
    float m_previous; // 0x2c
    float m_value;    // 0x30
    float m_shown;    // 0x34
};

class CUnkPlayerCarousel : public CUnkCarousel {
public:
    char m_unk0x4b0[0x510 - 0x4b0];
    CUnkFloatProperty m_scrollTime; // 0x510: its name is in widget_control_constructors.cpp
};

static inline CUnkPlayerCarousel* CastPlayers(CDaviGameObject* p_object)
{
    return static_cast<CUnkPlayerCarousel*>(CastCarousel(p_object));
}

class CFormSelectPlayer : public CUnkButtonForm {
public:
    void Unk0x00548990();

    char m_unk0x04[0x324 - 0x04];
    CDaviGameObject* m_players; // 0x324
    char m_unk0x328[0x338 - 0x328];
    CDaviGameObject* m_others; // 0x338
};

// Connects the handlers, sets the scroll time of the second list to 0 and puts both lists on their first entry when they
// have one.
// FUNCTION: KNIGHTRIDER 0x00548990
void CFormSelectPlayer::Unk0x00548990()
{
    CallList(0x190)->Add(new CDaviMenuEvent(this, (ButtonHandler) &CUnkButtonForm::On0x00548c90));
    CallList(0x178)->Add(new CDaviMenuEvent(this, reinterpret_cast<ButtonHandler>(&CUnkPickingForm::Unk0x00548d90)));
    CallList(0x19c)->Add(new CDaviMenuEvent(this, NO_HANDLER));
    CallList(0x184)->Add(new CDaviMenuEvent(this, reinterpret_cast<ButtonHandler>(&CUnkMissionForm::Unk0x00548e10)));
    // 0x428 is offset 0x20 of m_position: the list of calls that its vtable+0x10 (0x004a7d60) makes, LIKELY after a change.
    reinterpret_cast<CUnkCallList*>(reinterpret_cast<char*>(CastCarousel(m_players)) + 0x428)
        ->Add(new CDaviMenuEvent(this, (ButtonHandler) &CUnkButtonForm::On0x00548e90));
    Unk0x0053e5c0(0);
    Unk0x8c(0);
    CastPlayers(m_others)->m_scrollTime.Set(0.0f);
    CastCarousel(m_others)->ChooseFirst();
    CastCarousel(m_players)->ChooseFirst();
}
