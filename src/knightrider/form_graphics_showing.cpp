// How the form with the graphics options shows the settings and takes over what was chosen. CFormOptionsGraphics is
// the game's name (from its RTTI); the other names are ours.

#include "davi_string.h"
#include "form_choice_controls.h"

int Unk0x00484500(); // trivial_methods.cpp: the application

struct CUnkDisplayVendor {
    char m_unk0x00[0x08];
    DaviString m_name; // 0x08
};

// The application, with the displays that it found, as in display_check.cpp.
struct CUnkDisplayOwner {
    const DaviString& Vendor(int p_index) const { return m_vendors[p_index]->m_name; }

    char m_unk0x00[0x380];
    CUnkDisplayVendor** m_vendors; // 0x380
    int m_count;                   // 0x384
};

static inline CUnkDisplayOwner* Application()
{
    return reinterpret_cast<CUnkDisplayOwner*>(Unk0x00484500());
}

class CUnkButtonForm {
public:
    void On0x0054c930(void* p_sender); // form_sound_texts.cpp
    void On0x0054ca70(void* p_sender); // form_sound_texts.cpp
    void On0x0054cbc0(void* p_sender); // form_sound_texts.cpp
    void On0x0054ccf0(void* p_sender); // form_sound_texts.cpp
};

class CUnk0x0054d670 {
public:
    int Unk0x0054ce60(int p_value); // control_casts.cpp
};

class CUnk0x0054d730 {
public:
    int Unk0x0054ce30(int p_value); // control_casts.cpp
};

class CUnk0x0054d8b0 {
public:
    int Unk0x0054ce10(int p_value); // control_casts.cpp
};

class CUnk0x00531570 {
public:
    void Unk0x00531570(const int& p_value); // small_methods.cpp
};

class CUnk0x005315b0 {
public:
    void Unk0x005315b0(const int& p_value); // small_methods.cpp
};

class CUnk0x005315d0 {
public:
    void Unk0x005315d0(const DaviString& p_value); // twin_copies.cpp
};

class CUnkPlayingName {
public:
    int Unk0x0052e0e0(); // display_choice_lookup.cpp
};

// The display that is asked for.
class CUnkStateLabel {
public:
    CUnkStateLabel(); // game_state_constructors.cpp

    DaviString m_text; // 0x00
    int m_unk0x04;     // 0x04: the number of the size, as in CUnkGraphicsSettings
    int m_unk0x08;     // 0x08
};

struct CUnkGraphicsSettings {
    void SetSize(const int& p_value)
    {
        reinterpret_cast<CUnk0x00531570*>(m_values)->Unk0x00531570(p_value);
    }

    void SetThird(const int& p_value)
    {
        reinterpret_cast<CUnk0x005315b0*>(m_values)->Unk0x005315b0(p_value);
    }

    void SetVendor(const DaviString& p_value)
    {
        reinterpret_cast<CUnk0x005315d0*>(m_values)->Unk0x005315d0(p_value);
    }

    char m_unk0x00[0xcc];
    // 0xcc: the object that takes the settings. The members below belong to it too: 0x00531570 writes m_size (its offset
    // 0xb8), 0x005315b0 m_unk0x18c (0xc0) and 0x005315d0 m_vendor (0xc4).
    char m_values[0x184 - 0xcc];
    int m_size;                  // 0x184: a number from the table at 0x00618478 (5, 7, 8, 10 or 11), not pixels
    int m_detail;                // 0x188
    int m_unk0x18c;              // 0x18c
    DaviString m_vendor;         // 0x190
};

class CFormOptionsGraphics : public CUnkFormSlots {
public:
    void Unk0x0054d150(int p_answer);
    void Unk0x0054d3a0();
    int Unk0x0054ce50(int p_index); // table_lookups.cpp

    int SizeRow(int p_value) { return reinterpret_cast<CUnk0x0054d730*>(this)->Unk0x0054ce30(p_value); }
    int ThirdRow(int p_value) { return reinterpret_cast<CUnk0x0054d8b0*>(this)->Unk0x0054ce10(p_value); }
    int DetailRow(int p_value) { return reinterpret_cast<CUnk0x0054d670*>(this)->Unk0x0054ce60(p_value); }
    CUnkButtonForm* Buttons() { return reinterpret_cast<CUnkButtonForm*>(this); }

    void ShowSize(int p_value)
    {
        CUnkCarousel* carousel = CastCarousel(m_sizes);
        carousel->Choose(SizeRow(p_value));
    }

    void ShowThird(int p_value)
    {
        CUnkCarousel* carousel = CastCarousel(m_thirds);
        carousel->Choose(ThirdRow(p_value));
    }

    void ShowDetail(int p_value)
    {
        CUnkCarousel* carousel = CastCarousel(m_details);
        carousel->ChooseHere(DetailRow(p_value));
    }

    // Takes the settings and not the size, for the registers of 0x0054d3a0; found by trying variants.
    int SizeRowIn(const CUnkGraphicsSettings* p_settings)
    {
        return reinterpret_cast<CUnk0x0054d730*>(this)->Unk0x0054ce30(p_settings->m_size);
    }

    char m_unk0x04[0x2c4 - 0x04];
    CUnkGraphicsSettings* m_settings; // 0x2c4
    char m_unk0x2c8[0x324 - 0x2c8];
    CDaviGameObject* m_details; // 0x324
    char m_unk0x328[0x338 - 0x328];
    CDaviGameObject* m_sizes; // 0x338
    char m_unk0x33c[0x34c - 0x33c];
    CDaviGameObject* m_vendors; // 0x34c
    char m_unk0x350[0x360 - 0x350];
    CDaviGameObject* m_thirds; // 0x360
    char m_unk0x364[0x3c0 - 0x364];
    int m_question; // 0x3c0
};

// What the form does with the answer to a message. 0x0054ce90 tries the chosen display and then shows a message
// (0x0053e420): with m_question 1 when that went well (LIKELY: keep this display?), and with 0 when it failed. With 1,
// answer 1 puts the chosen rows into the settings, and answer 2 shows the settings again and goes back to their display.
// Otherwise only answer 1 does something. The jump from case 0 into the default was found by trying variants:
// with one label for the two, or with a copy of the code in each, the compiler makes other tests.
// FUNCTION: KNIGHTRIDER 0x0054d150
void CFormOptionsGraphics::Unk0x0054d150(int p_answer)
{
    switch (m_question) {
    case 0:
        goto other;
    case 1:
        switch (p_answer) {
        case 1: {
            m_settings->SetThird(ThirdRow(CastCarouselByCall(m_thirds)->m_position.m_shown));
            int row = CastCarouselByCall(m_vendors)->m_position.m_shown;
            m_settings->SetVendor(Application()->Vendor(row));
            int chosen = CastCarouselByCall(m_sizes)->m_position.m_shown;
            m_settings->SetSize(Unk0x0054ce50(chosen));
            Unk0x8c(0);
            break;
        }
        case 2: {
            CUnkStateLabel display;
            int third = m_settings->m_unk0x18c;
            int size = m_settings->m_size;
            ShowSize(size);
            ShowThird(third);
            display.m_text = m_settings->m_vendor;
            display.m_unk0x04 = size;
            display.m_unk0x08 = third;
            reinterpret_cast<CUnkPlayingName*>(&display)->Unk0x0052e0e0();
            break;
        }
        }
        break;
    default:
    other:
        switch (p_answer) {
        case 1:
            Unk0x8c(0);
            break;
        }
        break;
    }
}

// Puts the four lists of the form on the rows that the settings name. A vendor that is not found gives the first row.
// FUNCTION: KNIGHTRIDER 0x0054d3a0
void CFormOptionsGraphics::Unk0x0054d3a0()
{
    int third = ThirdRow(m_settings->m_unk0x18c);
    CastCarouselByCall(m_thirds)->Choose(third);
    Buttons()->On0x0054ccf0(0);
    // With the local inside the loop the compiler reads the member once, before the loop, as the original does; found by
    // trying variants.
    int vendor = 0;
    int count = Application()->m_count;
    for (int i = 0; i < count; i++) {
        CUnkGraphicsSettings* settings = m_settings;
        if (Application()->Vendor(i).CompareNoCase(settings->m_vendor) == 0) {
            vendor = i;
            break;
        }
    }
    CastCarousel(m_vendors)->Choose(vendor);
    Buttons()->On0x0054cbc0(0);
    int size = SizeRowIn(m_settings);
    CastCarousel(m_sizes)->Choose(size);
    Buttons()->On0x0054ca70(0);
    ShowDetail(m_settings->m_detail);
    Buttons()->On0x0054c930(0);
}
