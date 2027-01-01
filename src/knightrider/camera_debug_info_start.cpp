// How the camera that shows the number of the chunk (0x00404350) gets its font and its text. LIKELY it is for the makers of
// the game: CAppCameraPropertyStaticDebugInfo is the game's name (from its RTTI). The other names are ours.

#include "camera_property_static_base.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// The name of the font; its file has the same name with ".ini".
// GLOBAL: KNIGHTRIDER 0x00631d60
const char* g_debugInfoFont = "Atarian";

struct CUnkFloatPair {
    float m_a;
    float m_b;
};

struct CUnkFloatFour {
    float m_a;
    float m_b;
    float m_c;
    float m_d;
};

extern CUnkFloatPair g_unk0x00659180; // float_structs.cpp: 0, 0.19
extern CUnkFloatFour g_unk0x00659418; // float_structs.cpp: white

// A font.
class CUnkMenuFont : public CDaviRC {
public:
    // Put in place, all of it, as in the original.
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    DaviString m_name; // 0x08
};

class CUnkLoadedFont;

// What finds a font, and loads it where it is not there yet.
class CUnkFontRows {
public:
    CUnkLoadedFont* Unk0x00486f70(const DaviString& p_name, void* p_application); // font_row_finding.cpp
};

// The application, as far as it has to do with fonts.
class CUnkMenuFonts {
public:
    CDaviRCPtr<CUnkMenuFont> Unk0x00484510(const DaviString& p_name); // menu_settings.cpp

    char m_unk0x00[0xf0];
    CUnkFontRows m_rows; // 0xf0
};

struct CUnkPanelPoint {
    CUnkPanelPoint(float p_x, float p_y) : m_x(p_x), m_y(p_y) {}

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
    void Unk0x004875f0(const DaviString* p_text, const CDaviRCPtr<CUnkPanelFont>& p_font, const CUnkPanelPoint& p_place,
        int p_align, float p_size, CUnkPanelColor p_color, int p_unk0x28, const CUnkPanelPoint& p_offset,
        const CUnkPanelColor& p_second, int p_unk0x44); // string_holders.cpp
};

class CUnkColoured {
public:
    bool Unk0x004888b0(float p_a, float p_b, float p_c, float p_d); // leaf_methods_three.cpp
};

// The four numbers of a colour are passed as one value.
typedef bool (CUnkColoured::*CUnkSetColour)(CUnkFloatFour);

// A text on the screen; font_text_destructors.cpp describes it.
class CUnkFontLine : public CDaviRC {
public:
    CUnkFontLine(int p_unk); // 0x004870d0
    virtual ~CUnkFontLine();

    // Through a pointer, so that the deleting is a call, as in the original.
    void Release()
    {
        if (--m_refs == 0) {
            (this->*(&CDaviRC::DeleteThis))();
        }
    }
    void SetColour(const CUnkFloatFour& p_colour)
    {
        (reinterpret_cast<CUnkColoured*>(this)->*reinterpret_cast<CUnkSetColour>(&CUnkColoured::Unk0x004888b0))(
            p_colour);
    }

    char m_unk0x08[0x74 - 0x08];
};

struct CUnkStepInfo {
    CUnkMenuFonts* Application() const { return m_application; }

    char m_unk0x00[0x08];
    CUnkMenuFonts* m_application; // 0x08
};

// camera_static_constructors.cpp has the constructor; CUnkChunkView of camera_property_static.cpp is this class too.
class CAppCameraPropertyStaticDebugInfo : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticDebugInfo();
    virtual ~CAppCameraPropertyStaticDebugInfo();
    void Unk0x004040e0(const CUnkStepInfo* p_info); // vtable+0x04 of 0x0060e560

    int m_unk0x0c;
    CDaviRCPtr<CUnkFontLine> m_unk0x10; // 0x10: the text
    bool m_unk0x14;                     // 0x14: whether this was done
};

// The first time: finds the font, which is loaded from its file when the application does not have it, and makes an
// empty white text with it.
// FUNCTION: KNIGHTRIDER 0x004040e0
void CAppCameraPropertyStaticDebugInfo::Unk0x004040e0(const CUnkStepInfo* p_info)
{
    if (!m_unk0x14) {
        CDaviRCPtr<CUnkMenuFont> font = p_info->Application()->Unk0x00484510(g_debugInfoFont);
        if (!font.Get()) {
            CUnkMenuFonts* application = p_info->Application();
            application->m_rows.Unk0x00486f70(DaviString(g_debugInfoFont) + ".ini", application);
            font = p_info->Application()->Unk0x00484510(g_debugInfoFont);
        }
        m_unk0x10 = new CUnkFontLine(1);
        {
            DaviString text("");
            reinterpret_cast<CUnkCallee0x00488630*>(m_unk0x10.Get())->Unk0x004875f0(&text,
                reinterpret_cast<const CDaviRCPtr<CUnkPanelFont>&>(font),
                reinterpret_cast<const CUnkPanelPoint&>(g_unk0x00659180), 0, 1.0f,
                CUnkPanelColor(1.0f, 1.0f, 1.0f, 1.0f), 0, CUnkPanelPoint(0.0f, 0.0f),
                CUnkPanelColor(0.0f, 1.0f, 1.0f, 0.0f), 0);
        }
        m_unk0x10->SetColour(g_unk0x00659418);
        m_unk0x14 = true;
    }
}
