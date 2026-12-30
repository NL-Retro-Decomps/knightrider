// Reading the lighting of a race level. CDaviGameLevel and CRaceGameLevel are the game's names (from their
// RTTI); the rest is ours.

#include "davi_string.h"
#include "ini_file.h"

class CDaviGameLevel {
public:
    virtual ~CDaviGameLevel();
};

struct CUnkLevelEnvironment {
    char m_unk0x00[0x20];
    bool m_night; // 0x20
};

class CRaceGameLevel : public CDaviGameLevel {
public:
    char m_unk0x04[0xac - 0x04];
    CUnkLevelEnvironment* m_environment; // 0xac
};

struct CUnkLevelEvent {
    char m_unk0x00[0x0c];
    CDaviGameLevel* m_level; // 0x0c
};

struct CUnkTriple {
    CUnkTriple() {}
    CUnkTriple(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

class CUnk0x004dd880 {
public:
    float Unk0x004dd880(int p_unk); // small_families.cpp
};

class CUnkRumble {
public:
    void Unk0x005114f0(); // small_fills.cpp
};

class CUnkSummed {
public:
    void Unk0x005107e0(const CUnkTriple& p_values); // tiny_methods3.cpp
};

class CUnkLightSettings {
public:
    void Unk0x00511580(const CUnkLevelEvent* p_event, CDaviIniFile* p_file);

    char m_unk0x00[0x60];
    float m_dimmer;    // 0x60
    float m_maxDimmer; // 0x64
    float m_multiply;  // 0x68
    float m_fadeTime;  // 0x6c
    char m_unk0x70[0x84 - 0x70];
    bool m_quadratic;     // 0x84
    int m_ambient;        // 0x88
    bool m_rangeInUse;    // 0x8c
    float m_rangeFromMin; // 0x90
    char m_unk0x94[0x9c - 0x94];
    float m_rangeToMax;    // 0x9c
    CUnkTriple m_fixed;    // 0xa0
    float m_vertexColor;   // 0xac
};

// FUNCTION: KNIGHTRIDER 0x00511580
void CUnkLightSettings::Unk0x00511580(const CUnkLevelEvent* p_event, CDaviIniFile* p_file)
{
    IniSection* section = 0;
    CRaceGameLevel* level = dynamic_cast<CRaceGameLevel*>(p_event->m_level);
    if (level) {
        CUnkLevelEnvironment* environment = level->m_environment;
        DaviString name(environment->m_night ? "LightingNightTime" : "LightingDayTime");
        if (environment->m_night) {
            reinterpret_cast<CUnkRumble*>(this)->Unk0x005114f0();
        }
        section = p_file->FindSection(name.Text());
    }
    if (!section) {
        section = p_file->FindSection("Lighting");
    }
    if (section) {
        m_dimmer = section->GetFloat("dimmerfixed", m_dimmer);
        m_maxDimmer = section->GetFloat("maxdimmer", m_maxDimmer);
        m_quadratic = section->GetBool("isquadratic", m_quadratic);
        m_fadeTime = section->GetFloat("fadetime", m_fadeTime);
        m_rangeInUse = section->GetBool("AmbientRangeInUse", m_rangeInUse);
        m_rangeFromMin = section->GetFloat("AmbientRangeFromMin", m_rangeFromMin);
        m_rangeToMax = section->GetFloat("AmbientRangeToMax", m_rangeToMax);
        int ambient = section->GetInt("AmbientEnabled", m_ambient);
        if (ambient < 0 || ambient >= 3) {
            ambient = 0;
        }
        m_ambient = ambient;
        m_multiply = section->GetFloat("DimmerMultiply", m_multiply);
        m_vertexColor = section->GetFloat("VertexColorMultiply", m_vertexColor);
        CUnk0x004dd880* fixed = reinterpret_cast<CUnk0x004dd880*>(section->FindEntry("FixedAmbient"));
        if (fixed) {
            m_fixed = CUnkTriple(fixed->Unk0x004dd880(0), fixed->Unk0x004dd880(1), fixed->Unk0x004dd880(2));
        }
        CUnk0x004dd880* darkest = reinterpret_cast<CUnk0x004dd880*>(section->FindEntry("DarkestVertexColorRGB"));
        if (darkest) {
            CUnkTriple color(darkest->Unk0x004dd880(0), darkest->Unk0x004dd880(1), darkest->Unk0x004dd880(2));
            reinterpret_cast<CUnkSummed*>(this)->Unk0x005107e0(color);
        }
    }
}
