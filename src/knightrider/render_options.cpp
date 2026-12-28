// Functions that read the render and fog options from a settings list. The setting names are the program's
// texts; the names of the classes, functions and members are ours.

#include "davi_setting.h"

int Unk0x00484500();

extern const float g_unk0x0060e420;

class CUnk0x004dd880 {
public:
    float Unk0x004dd880(int p_unk);
};

// The application, as far as these functions use it.
class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0();
};

// A macro, not a function: the arguments are prepared before the list is asked for.
#define SETTINGS reinterpret_cast<CUnk0x00483ec0*>(Unk0x00484500())->Unk0x00483ec0()

class CUnk0x004322b0 {
public:
    void Unk0x004322b0(CDaviSettingList* p_list);
    void Unk0x00432330(CDaviSettingList* p_list);

    bool m_mipMap;     // 0x00
    bool m_envMapping; // 0x01
    bool m_showDialog; // 0x02
};

// FUNCTION: KNIGHTRIDER 0x004322b0
void CUnk0x004322b0::Unk0x004322b0(CDaviSettingList* p_list)
{
    m_mipMap = p_list->Unk0x004dc210("RenderOptionsGeneral")->Unk0x004dca10("MipMapByDefault", "1")->Unk0x004dd850().ToBool();
}

// FUNCTION: KNIGHTRIDER 0x00432330
void CUnk0x004322b0::Unk0x00432330(CDaviSettingList* p_list)
{
    CDaviSettingCategory* category = p_list->Unk0x004dc210("RenderOptionsPC");
    m_envMapping = category->Unk0x004dca10("WorldSpaceEnvMapping", "1")->Unk0x004dd850().ToBool();
    m_showDialog = category->Unk0x004dca10("ShowDialog", "0")->Unk0x004dd850().ToBool();
}

// GLOBAL: KNIGHTRIDER 0x00659460
// g_unk0x00659460
bool g_unk0x00659460;

// GLOBAL: KNIGHTRIDER 0x00659461
// g_unk0x00659461
bool g_unk0x00659461;

// FUNCTION: KNIGHTRIDER 0x00432cd0
bool Unk0x00432cd0()
{
    if (!g_unk0x00659460) {
        g_unk0x00659460 = true;
        g_unk0x00659461 = SETTINGS->Unk0x004dc210("General")->Unk0x004dca10("OverrideTextureQualityLow", "0")->Unk0x004dd850().ToBool();
    }
    return g_unk0x00659461;
}

// GLOBAL: KNIGHTRIDER 0x0065945e
// g_unk0x0065945e
bool g_unk0x0065945e;

// GLOBAL: KNIGHTRIDER 0x0065945f
// g_unk0x0065945f
bool g_unk0x0065945f;

// FUNCTION: KNIGHTRIDER 0x00432d80
bool Unk0x00432d80()
{
    if (!g_unk0x0065945e) {
        g_unk0x0065945e = true;
        g_unk0x0065945f = SETTINGS->Unk0x004dc210("General")->Unk0x004dca10("OverrideTextureQualityNormal", "0")->Unk0x004dd850().ToBool();
    }
    return g_unk0x0065945f;
}

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x0041fe20
bool Unk0x0041fe20()
{
    return SETTINGS->Unk0x004dc210("General")->Unk0x004dca10("GlobalFogEnabledFlag", "1")->Unk0x004dd850().ToBool();
}

#pragma auto_inline(on)

class CUnk0x0041fd10 {
public:
    void Unk0x0041fd10(CDaviSettingList* p_list);

    bool m_enabled;    // 0x00
    float m_red;       // 0x04
    float m_green;     // 0x08
    float m_blue;      // 0x0c
    float m_intensity; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x0041fd10
void CUnk0x0041fd10::Unk0x0041fd10(CDaviSettingList* p_list)
{
    CDaviSettingCategory* category = p_list->Unk0x004dc210("Fog");
    m_enabled = category->Unk0x004dca10("FogEnabled", "0")->Unk0x004dd850().ToBool() && Unk0x0041fe20();
    CUnk0x004dd880* color = reinterpret_cast<CUnk0x004dd880*>(category->Unk0x004dca10("FogColorRGB", "255, 255, 255"));
    m_red = color->Unk0x004dd880(0) * (1.0f / 255.0f);
    m_green = color->Unk0x004dd880(1) * (1.0f / 255.0f);
    m_blue = color->Unk0x004dd880(2) * (1.0f / 255.0f);
    m_intensity = category->Unk0x004dca10("FogIntensity", "1")->Unk0x004dd850().ToFloat();
    if (m_intensity < 0.0f) {
        m_intensity = 0.0f;
    }
    if (m_intensity > g_unk0x0060e420) {
        m_intensity = 1.0f;
    }
}

#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00483ec0
CDaviSettingList* CUnk0x00483ec0::Unk0x00483ec0()
{
    return 0;
}
