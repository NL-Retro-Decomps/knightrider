// How the form with the sound options shows the settings. CFormOptionsSound is the game's name (from its RTTI); the
// other names are ours.

#include "form_choice_controls.h"

class CUnkButtonForm {
public:
    void On0x0054af80(void* p_sender); // form_sound_texts.cpp
    void On0x0054b0b0(void* p_sender); // form_sound_texts.cpp
    int Unk0x0054b730();               // window_button_handlers.cpp: the first slider, of a hundred
    int Unk0x0054b8d0();               // window_button_handlers.cpp: the second slider, of a hundred
};

class CUnkFormSlider {
public:
    void Unk0x0053baa0(float p_value); // mission_compiler.cpp
    void Unk0x0053baf0(float p_value); // mission_compiler.cpp
};

class CUnk0x0054ba70 {
public:
    int Unk0x0054b1e0(int p_value); // control_casts.cpp
};

class CUnk0x0054bb30 {
public:
    int Unk0x0054b240(int p_value); // control_casts.cpp
};

struct CUnkSoundSettings {
    char m_unk0x00[0x174];
    int m_music;  // 0x174: the volume, of a hundred
    int m_effect; // 0x178: the volume, of a hundred
    int m_second; // 0x17c
    int m_first;  // 0x180
};

class CFormOptionsSound : public CUnkButtonForm {
public:
    void Unk0x0054b270();

    void ShowFirst(int p_value)
    {
        CUnkCarousel* carousel = CastCarousel(m_firstList);
        carousel->ChooseHere(reinterpret_cast<CUnk0x0054ba70*>(this)->Unk0x0054b1e0(p_value));
    }

    void ShowSecond(int p_value)
    {
        CUnkCarousel* carousel = CastCarousel(m_secondList);
        carousel->ChooseHere(reinterpret_cast<CUnk0x0054bb30*>(this)->Unk0x0054b240(p_value));
    }

    char m_unk0x00[0x2c4];
    CUnkSoundSettings* m_settings; // 0x2c4
    CUnkFormSlider* m_sounds;      // 0x2c8
    char m_unk0x2cc[0x2d4 - 0x2cc];
    CDaviGameObject* m_firstSlider; // 0x2d4
    char m_unk0x2d8[0x2e8 - 0x2d8];
    CDaviGameObject* m_secondSlider; // 0x2e8
    char m_unk0x2ec[0x2fc - 0x2ec];
    CDaviGameObject* m_firstList; // 0x2fc
    char m_unk0x300[0x310 - 0x300];
    CDaviGameObject* m_secondList; // 0x310
};

// Puts the two sliders and the two lists of the form on what the settings say, and passes the two volumes on to the
// sound: 0x0053baa0 sets that of "MUSIC" (0x004e8820) and 0x0053baf0 that of "SFX" (0x004e87d0).
// FUNCTION: KNIGHTRIDER 0x0054b270
void CFormOptionsSound::Unk0x0054b270()
{
    // The locals here and below give the order in which the original reads the members; found by trying variants.
    CUnkSoundSettings* settings = m_settings;
    CUnkSlider* slider = CastSliderByCall(m_firstSlider);
    float fraction = settings->m_music * 0.01f;
    float place = fraction * slider->m_range + 0.5f;
    CastSliderByCall(m_firstSlider)->m_position.Unk0x004a6ff0(static_cast<int>(place));
    settings = m_settings;
    slider = CastSliderByCall(m_secondSlider);
    fraction = settings->m_effect * 0.01f;
    place = fraction * slider->m_range + 0.5f;
    CastSlider(m_secondSlider)->m_position.Unk0x004a6ff0(static_cast<int>(place));
    CUnkFormSlider* sounds = m_sounds;
    sounds->Unk0x0053baa0(static_cast<float>(Unk0x0054b730()));
    sounds = m_sounds;
    sounds->Unk0x0053baf0(static_cast<float>(Unk0x0054b8d0()));
    int first = m_settings->m_first;
    int second = m_settings->m_second;
    ShowFirst(first);
    On0x0054af80(0);
    ShowSecond(second);
    On0x0054b0b0(0);
}
