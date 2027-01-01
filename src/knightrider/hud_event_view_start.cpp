// How the part of the screen that shows the events gets its window of lines and its cursor.
// CAppCameraPropertyStaticEventView and CDaviNiTextWindow are the game's names (from its RTTI) and the names of the
// settings are too; the other names are ours.

#include "hud_parts.h"

// The window of lines, by the name that counted_constructors_two.cpp gives it with its constructor. 0x0048bad0 stores the
// vtable of CDaviNiTextWindow (0x00610f3c) in it.
class CUnkLazyPage : public CUnkInPlace {
public:
    CUnkLazyPage(int p_unk); // 0x0048bad0
    virtual ~CUnkLazyPage();

    char m_unk0x08[0xc0 - 0x08];
};

class CUnkScreen;
class CUnkFont;

// The same window; screen_bitmap_form.cpp has the functions and the members.
class CDaviNiTextWindow {
public:
    void Unk0x0048bc60(CUnkScreen* p_screen, const DaviString& p_bitmap, const CDaviRCPtr<CUnkFont>& p_font,
                       int p_shown, CUnkScreenRect p_rect, float p_size, bool p_scrolls);
    void Unk0x0048c980(CUnkColour p_colour);
};

// The same window again, by the name of camera_property_static.cpp.
class CUnkEventLines {
public:
    void Unk0x0048bf90(const DaviString& p_line); // camera_property_static.cpp: adds a line
};

// camera_static_constructors.cpp has the constructor, camera_property_static.cpp the step.
class CAppCameraPropertyStaticEventView : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticEventView();
    virtual ~CAppCameraPropertyStaticEventView();
    void Unk0x00403650(const CUnkStepInfo* p_info); // vtable+0x04 of 0x0060e444

    CDaviNiTextWindow* Window() const { return reinterpret_cast<CDaviNiTextWindow*>(m_window.Get()); }

    int m_unk0x0c;
    CDaviRCPtr<CUnkLazyPage> m_window; // 0x10: the lines
    CDaviRCPtr<CUnkFontLine> m_cursor; // 0x14: the line with the mark that blinks
    int m_shown;                       // 0x18
    DaviString m_line;                 // 0x1c
    float m_blink;                     // 0x20: how long the mark takes to go on and off (0x00403ca0)
    bool m_started;                    // 0x24
};

// The first time: reads the section "HUD_EventView", and makes the window, which it fills with empty lines, and the line
// of the cursor. The places are made 0.05 larger on every side. Of the place of the cursor only the left and the top
// count, and the cursor does not get the colour of the settings.
// FUNCTION: KNIGHTRIDER 0x00403650
void CAppCameraPropertyStaticEventView::Unk0x00403650(const CUnkStepInfo* p_info)
{
    if (!m_started) {
        CDaviSettingList* settings = p_info->Settings();
        CDaviSettingCategory* category = settings->Unk0x004dc210("HUD_EventView");
        CDaviSettingInfo* main = category->Unk0x004dca10("ViewPortMain", "0.01,0.30,0.39,0.19");
        CUnkScreenRect rect(main->Unk0x004dd930(0).ToFloat() - 0.05f, main->Unk0x004dd930(1).ToFloat() + 0.05f,
            main->Unk0x004dd930(2).ToFloat() + 0.05f, main->Unk0x004dd930(3).ToFloat() - 0.05f);
        CDaviSettingInfo* cursor = category->Unk0x004dca10("ViewPortCursor", "0.01,0.30,0.19,0.09");
        CUnkScreenRect cursorRect(cursor->Unk0x004dd930(0).ToFloat() - 0.05f,
            cursor->Unk0x004dd930(1).ToFloat() + 0.05f, cursor->Unk0x004dd930(2).ToFloat() + 0.05f,
            cursor->Unk0x004dd930(3).ToFloat() - 0.05f);
        CDaviSettingInfo* value = category->Unk0x004dca10("TextColor", "0.1,0.8,0.1,0.7");
        CUnkColour colour(value->Unk0x004dd930(0).ToFloat(), value->Unk0x004dd930(1).ToFloat(),
            value->Unk0x004dd930(2).ToFloat(), value->Unk0x004dd930(3).ToFloat());
        DaviString fontName = category->Unk0x004dca10("FontName", "Headache")->Unk0x004dd850();
        float size = category->Unk0x004dca10("FontSize", "1")->Unk0x004dd850().ToFloat();
        int lines = category->Unk0x004dca10("MaxLines", "7")->Unk0x004dd850().ToInt();
        m_blink = category->Unk0x004dca10("CursorBlinkPeriod", "0.5")->Unk0x004dd850().ToFloat();
        reinterpret_cast<CDaviIniDiskFile*>(settings)->Save();

        CDaviRCPtr<CUnkMenuFont> font = p_info->Application()->Unk0x00484510(fontName);
        if (!font.Get()) {
            CUnkMenuFonts* application = p_info->Application();
            application->m_rows.Unk0x00486f70(fontName + ".ini", application);
            font = p_info->Application()->Unk0x00484510(fontName);
        }
        m_window = new CUnkLazyPage(1);
        {
            DaviString bitmap("");
            Window()->Unk0x0048bc60(reinterpret_cast<CUnkScreen*>(p_info->Application()), bitmap,
                reinterpret_cast<const CDaviRCPtr<CUnkFont>&>(font), lines, rect, size, false);
        }
        Window()->Unk0x0048c980(colour);
        for (int i = 0; i < lines; i++) {
            DaviString line("");
            reinterpret_cast<CUnkEventLines*>(m_window.Get())->Unk0x0048bf90(line);
        }
        m_cursor = new CUnkFontLine(1);
        {
            DaviString text("");
            m_cursor->Text()->Unk0x004875f0(&text, reinterpret_cast<const CDaviRCPtr<CUnkPanelFont>&>(font),
                CUnkPanelPoint(cursorRect), 0, size, CUnkPanelColor(1.0f, 1.0f, 1.0f, 1.0f), 0,
                CUnkPanelPoint(0.0f, 0.0f), CUnkPanelColor(0.0f, 1.0f, 1.0f, 0.0f), 0);
        }
        m_cursor->SetColour(CUnkColour(0.1f, 0.8f, 0.1f, 0.7f));
        m_started = true;
    }
}
