// Reading the settings of the lighting of a vehicle: those for the day or for the night of a race level, or else the
// common ones. CDaviGameLevel, CRaceGameLevel and CVehicleLighting are the game's names (from their RTTI); the rest is
// ours.

#include "davi_string.h"
#include "ini_file.h"
#include "vehicle_lighting.h"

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

class CUnk0x004dd880 {
public:
    float Unk0x004dd880(int p_unk); // small_families.cpp
};

// Does not match yet: the original has other registers, and the two numbers of a colour that are kept on the stack are in
// each other's places.
// FUNCTION: KNIGHTRIDER 0x00511580
void CVehicleLighting::Unk0x00511580(const CUnkLevelEvent* p_event, CDaviIniFile* p_file)
{
    IniSection* section = 0;
    CRaceGameLevel* level = dynamic_cast<CRaceGameLevel*>(p_event->m_level);
    if (level) {
        CUnkLevelEnvironment* environment = level->m_environment;
        DaviString name(environment->m_night ? "LightingNightTime" : "LightingDayTime");
        if (environment->m_night) {
            Unk0x005114f0();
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
        m_range.m_low = section->GetFloat("AmbientRangeFromMin", m_range.m_low);
        m_range.m_to = section->GetFloat("AmbientRangeToMax", m_range.m_to);
        int ambient = section->GetInt("AmbientEnabled", m_ambient);
        if (ambient < 0 || ambient >= 3) {
            ambient = 0;
        }
        m_ambient = ambient;
        m_multiply = section->GetFloat("DimmerMultiply", m_multiply);
        m_vertexColor = section->GetFloat("VertexColorMultiply", m_vertexColor);
        CUnk0x004dd880* fixed = reinterpret_cast<CUnk0x004dd880*>(section->FindEntry("FixedAmbient"));
        if (fixed) {
            m_fixed = CUnkTriple3(fixed->Unk0x004dd880(0), fixed->Unk0x004dd880(1), fixed->Unk0x004dd880(2));
        }
        CUnk0x004dd880* darkest = reinterpret_cast<CUnk0x004dd880*>(section->FindEntry("DarkestVertexColorRGB"));
        if (darkest) {
            CUnkTriple3 color(darkest->Unk0x004dd880(0), darkest->Unk0x004dd880(1), darkest->Unk0x004dd880(2));
            Unk0x005107e0(color);
        }
    }
}
