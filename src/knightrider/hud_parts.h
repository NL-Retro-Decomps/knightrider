#ifndef HUD_PARTS_H
#define HUD_PARTS_H

// What the parts of the screen while driving need when they start and in each step: a font and the renderer of the
// application, what a step is given, and a text on the screen. The names of this file are ours.
// camera_debug_info_start.cpp makes its text in the same way.

#include "camera_property_static_base.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "screen_bitmap.h"

// The counting of a CDaviRC, with the deleting in place, as the original has it for most objects of these functions.
class CUnkInPlace : public CDaviRC {
public:
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
};

// A font.
class CUnkMenuFont : public CUnkInPlace {
public:
    DaviString m_name; // 0x08
};

class CUnkLoadedFont;

// What finds a font, and loads it where it is not there yet.
class CUnkFontRows {
public:
    CUnkLoadedFont* Unk0x00486f70(const DaviString& p_name, void* p_application); // font_row_finding.cpp
};

// What draws on the screen, the engine's. That these two are its size is LIKELY: 0x00407970 divides the size of a picture
// by them. application_renderer_start.cpp, video_state_step.cpp and camera_director_type_constructor.cpp call this same
// object, at 0x0c of the application, CUnkPixelTexture.
class CUnkHudRenderer {
public:
    virtual ~CUnkHudRenderer();
    virtual void V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c(), V30(), V34(), V38(), V3c(),
        V40(), V44(), V48(), V4c(), V50();
    virtual unsigned int Width();  // vtable+0x54
    virtual unsigned int Height(); // vtable+0x58

    void AddRef() { m_refs++; }

    int m_refs; // 0x04
};

// The application, as far as it has to do with fonts and with drawing.
class CUnkMenuFonts {
public:
    CDaviRCPtr<CUnkMenuFont> Unk0x00484510(const DaviString& p_name); // menu_settings.cpp

    char m_unk0x00[0x0c];
    CUnkHudRenderer* m_renderer; // 0x0c
    char m_unk0x10[0xf0 - 0x10];
    CUnkFontRows m_rows;         // 0xf0
};

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // hundred_byte_methods.cpp: the settings of the application
};

// An ini file on the disk, which is what the settings are.
class CDaviIniDiskFile {
public:
    bool Save(); // ini_file.cpp
};

// What a part of the screen is given when it starts and in each step. LIKELY CUnkFrameStep of application_object.h, which
// has the same members.
struct CUnkStepInfo {
    CUnkMenuFonts* Application() const { return m_application; }
    CDaviSettingList* Settings() const { return reinterpret_cast<CUnk0x00483ec0*>(m_application)->Unk0x00483ec0(); }

    char m_unk0x00[0x04];
    float m_delta;                // 0x04: LIKELY the time since the last step (0x00407970 adds it up)
    CUnkMenuFonts* m_application; // 0x08
};

struct CUnkPanelPoint {
    CUnkPanelPoint() {}
    CUnkPanelPoint(float p_x, float p_y) : m_x(p_x), m_y(p_y) {}
    // The corner at the left and the top. The assignments were found by trying: 0x00403650 copies the two numbers as whole
    // numbers, and with the constructor above the compiler copies them as floats.
    CUnkPanelPoint(const CUnkScreenRect& p_rect)
    {
        m_x = p_rect.m_left;
        m_y = p_rect.m_top;
    }

    float m_x;
    float m_y;
};

struct CUnkPanelColor {
    CUnkPanelColor(float p_r, float p_g, float p_b, float p_a) : m_r(p_r), m_g(p_g), m_b(p_b), m_a(p_a) {}

    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

class CUnkPanelFont;

class CUnkCallee0x00488630 {
public:
    bool Unk0x00488630(const DaviString* p_text); // leaf_methods_three.cpp: sets the text
    void Unk0x004875f0(const DaviString* p_text, const CDaviRCPtr<CUnkPanelFont>& p_font, const CUnkPanelPoint& p_place,
        int p_align, float p_size, CUnkPanelColor p_color, int p_unk0x28, const CUnkPanelPoint& p_offset,
        const CUnkPanelColor& p_second, int p_unk0x44); // string_holders.cpp
};

class CUnkColoured {
public:
    bool Unk0x004888b0(float p_a, float p_b, float p_c, float p_d); // leaf_methods_three.cpp
};

// The four numbers of a colour are passed as one value.
typedef bool (CUnkColoured::*CUnkSetColour)(CUnkColour);

// A text on the screen; font_text_destructors.cpp describes it.
class CUnkFontLine : public CUnkInPlace {
public:
    CUnkFontLine(int p_unk); // 0x004870d0
    virtual ~CUnkFontLine();

    CUnkCallee0x00488630* Text() { return reinterpret_cast<CUnkCallee0x00488630*>(this); }
    void SetColour(const CUnkColour& p_colour)
    {
        (reinterpret_cast<CUnkColoured*>(this)->*reinterpret_cast<CUnkSetColour>(&CUnkColoured::Unk0x004888b0))(
            p_colour);
    }

    char m_unk0x08[0x74 - 0x08];
};

#endif
