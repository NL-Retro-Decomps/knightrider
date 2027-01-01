// How the part of the screen that shows the result of a mission gets its text. CAppCameraPropertyStaticMissionResultView
// is the game's name (from its RTTI) and the names of the settings are too; the other names are ours.

#include "hud_parts.h"

// camera_property_static.cpp has the constructor and the destructor.
class CAppCameraPropertyStaticMissionResultView : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticMissionResultView();
    virtual ~CAppCameraPropertyStaticMissionResultView();
    void Unk0x0040af90(const CUnkStepInfo* p_info); // vtable+0x04 of 0x0060e674

    CDaviRCPtr<CUnkFontLine> m_text; // 0x0c
    bool m_started;                  // 0x10
};

// The first time: reads from the section "HUD_MissionResultView" where the text is, its colour and its font, and makes an
// empty text with them. The original sets the empty text once more at the end.
// FUNCTION: KNIGHTRIDER 0x0040af90
void CAppCameraPropertyStaticMissionResultView::Unk0x0040af90(const CUnkStepInfo* p_info)
{
    if (!m_started) {
        CDaviSettingList* settings = p_info->Settings();
        CDaviSettingCategory* category = settings->Unk0x004dc210("HUD_MissionResultView");
        CDaviSettingInfo* position = category->Unk0x004dca10("ValuePosition", "0.25,0.50");
        CUnkPanelPoint place;
        place = CUnkPanelPoint(position->Unk0x004dd930(0).ToFloat(), position->Unk0x004dd930(1).ToFloat());
        CDaviSettingInfo* value = category->Unk0x004dca10("ValueTextColor", "0.1,0.8,0.1,0.7");
        CUnkColour colour(value->Unk0x004dd930(0).ToFloat(), value->Unk0x004dd930(1).ToFloat(),
            value->Unk0x004dd930(2).ToFloat(), value->Unk0x004dd930(3).ToFloat());
        DaviString fontName = category->Unk0x004dca10("ValueFontName", "Atarian")->Unk0x004dd850();
        float size = category->Unk0x004dca10("ValueFontSize", "1")->Unk0x004dd850().ToFloat();
        reinterpret_cast<CDaviIniDiskFile*>(settings)->Save();

        CDaviRCPtr<CUnkMenuFont> font = p_info->Application()->Unk0x00484510(fontName);
        if (!font.Get()) {
            CUnkMenuFonts* application = p_info->Application();
            application->m_rows.Unk0x00486f70(fontName + ".ini", application);
            font = p_info->Application()->Unk0x00484510(fontName);
        }
        m_text = new CUnkFontLine(1);
        {
            DaviString text("");
            m_text->Text()->Unk0x004875f0(&text, reinterpret_cast<const CDaviRCPtr<CUnkPanelFont>&>(font), place, 2, size,
                CUnkPanelColor(1.0f, 1.0f, 1.0f, 1.0f), 0, CUnkPanelPoint(0.0f, 0.0f),
                CUnkPanelColor(0.0f, 1.0f, 1.0f, 0.0f), 0);
        }
        m_text->SetColour(colour);
        {
            DaviString text("");
            m_text->Text()->Unk0x00488630(&text);
        }
        m_started = true;
    }
}
