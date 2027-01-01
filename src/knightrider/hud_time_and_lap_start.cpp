// How the part of the screen that shows the time and the laps gets its texts. CAppCameraPropertyStaticTimeAndLapView is the
// game's name (from its RTTI) and the names of the settings are too; the other names are ours.

#include "hud_parts.h"

// camera_static_constructors.cpp has the constructor, holder_destructors.cpp the destructor.
class CAppCameraPropertyStaticTimeAndLapView : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticTimeAndLapView();
    virtual ~CAppCameraPropertyStaticTimeAndLapView();
    void Unk0x00434a90(const CUnkStepInfo* p_info);

    int m_unk0x0c;
    CDaviRCPtr<CUnkFontLine> m_label; // 0x10
    CDaviRCPtr<CUnkFontLine> m_value; // 0x14
    bool m_started;                   // 0x18
};

// The first time: reads from the section "HUD_TimeAndLapView" where the label and the value are, their colours and their
// fonts, and makes an empty text for each.
// FUNCTION: KNIGHTRIDER 0x00434a90
void CAppCameraPropertyStaticTimeAndLapView::Unk0x00434a90(const CUnkStepInfo* p_info)
{
    if (!m_started) {
        // Written out, and not with p_info->Settings(): found by trying, the helper exchanges two registers.
        CUnkMenuFonts* owner = p_info->m_application;
        CDaviSettingList* settings = reinterpret_cast<CUnk0x00483ec0*>(owner)->Unk0x00483ec0();
        CDaviSettingCategory* category = settings->Unk0x004dc210("HUD_TimeAndLapView");
        CDaviSettingInfo* position = category->Unk0x004dca10("LabelPosition", "0.75,0.99");
        CUnkPanelPoint labelPlace;
        labelPlace = CUnkPanelPoint(position->Unk0x004dd930(0).ToFloat(), position->Unk0x004dd930(1).ToFloat());
        position = category->Unk0x004dca10("ValuePosition", "0.75,0.99");
        CUnkPanelPoint valuePlace;
        valuePlace = CUnkPanelPoint(position->Unk0x004dd930(0).ToFloat(), position->Unk0x004dd930(1).ToFloat());
        CDaviSettingInfo* value = category->Unk0x004dca10("LabelTextColor", "0.1,0.8,0.1,0.7");
        CUnkColour labelColour(value->Unk0x004dd930(0).ToFloat(), value->Unk0x004dd930(1).ToFloat(),
            value->Unk0x004dd930(2).ToFloat(), value->Unk0x004dd930(3).ToFloat());
        value = category->Unk0x004dca10("ValueTextColor", "0.1,0.8,0.1,0.7");
        CUnkColour valueColour(value->Unk0x004dd930(0).ToFloat(), value->Unk0x004dd930(1).ToFloat(),
            value->Unk0x004dd930(2).ToFloat(), value->Unk0x004dd930(3).ToFloat());
        DaviString labelFontName = category->Unk0x004dca10("LabelFontName", "Atarian")->Unk0x004dd850();
        DaviString valueFontName = category->Unk0x004dca10("ValueFontName", "Atarian")->Unk0x004dd850();
        float labelSize = category->Unk0x004dca10("LabelFontSize", "1")->Unk0x004dd850().ToFloat();
        float valueSize = category->Unk0x004dca10("ValueFontSize", "1")->Unk0x004dd850().ToFloat();
        reinterpret_cast<CDaviIniDiskFile*>(settings)->Save();

        // As in the original, the font that 0x00486f70 gives is not used: it is looked up once more by its name.
        // 0x00406020 (hud_target_inspector_start.cpp) does use it.
        CDaviRCPtr<CUnkMenuFont> labelFont = p_info->Application()->Unk0x00484510(labelFontName);
        if (!labelFont.Get()) {
            CUnkMenuFonts* application = p_info->Application();
            application->m_rows.Unk0x00486f70(labelFontName + ".ini", application);
            labelFont = p_info->Application()->Unk0x00484510(labelFontName);
        }
        CDaviRCPtr<CUnkMenuFont> valueFont = p_info->Application()->Unk0x00484510(valueFontName);
        if (!valueFont.Get()) {
            CUnkMenuFonts* application = p_info->Application();
            application->m_rows.Unk0x00486f70(valueFontName + ".ini", application);
            valueFont = p_info->Application()->Unk0x00484510(valueFontName);
        }

        m_label = new CUnkFontLine(1);
        {
            DaviString text("");
            m_label->Text()->Unk0x004875f0(&text, reinterpret_cast<const CDaviRCPtr<CUnkPanelFont>&>(labelFont),
                labelPlace, 1, labelSize, CUnkPanelColor(1.0f, 1.0f, 1.0f, 1.0f), 0, CUnkPanelPoint(0.0f, 0.0f),
                CUnkPanelColor(0.0f, 1.0f, 1.0f, 0.0f), 0);
        }
        m_label->SetColour(labelColour);
        {
            DaviString text("");
            m_label->Text()->Unk0x00488630(&text);
        }
        m_value = new CUnkFontLine(1);
        {
            DaviString text("");
            m_value->Text()->Unk0x004875f0(&text, reinterpret_cast<const CDaviRCPtr<CUnkPanelFont>&>(valueFont),
                valuePlace, 1, valueSize, CUnkPanelColor(1.0f, 1.0f, 1.0f, 1.0f), 0, CUnkPanelPoint(0.0f, 0.0f),
                CUnkPanelColor(0.0f, 1.0f, 1.0f, 0.0f), 0);
        }
        m_value->SetColour(valueColour);
        {
            DaviString text("");
            m_value->Text()->Unk0x00488630(&text);
        }
        m_started = true;
    }
}
