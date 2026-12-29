// Two readers of settings: the bend deformer and the thresholds of impact sounds. CEffectDeformerBend is the
// game's name (from its RTTI); the other names, the members and the functions are ours.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

inline IniSection* SettingSection(CDaviSettingList* p_file, const char* p_name)
{
    return reinterpret_cast<IniSection*>(p_file->Unk0x004dc210(p_name));
}

class CEffectDeformerBend {
public:
    void Unk0x004ef160(void* p_unk, CDaviSettingList* p_file);

    char m_unk0x00[0x108];
    int m_axis;    // 0x108
    float m_angle; // 0x10c
};

// The angle is written in degrees and kept in radians.
// FUNCTION: KNIGHTRIDER 0x004ef160
void CEffectDeformerBend::Unk0x004ef160(void* p_unk, CDaviSettingList* p_file)
{
    IniSection* section = SettingSection(p_file, "DEFORMER");
    m_angle = section->GetFloat("Angle", m_angle) * 0.0174532925f;
    DaviString axis = section->ReadString("Axis", "X");
    if (_strcmpi(axis.Text(), "X") == 0) {
        m_axis = 0;
    }
    else if (_strcmpi(axis.Text(), "Y") == 0) {
        m_axis = 1;
    }
    else if (_strcmpi(axis.Text(), "Z") == 0) {
        m_axis = 2;
    }
}

class CUnkImpactSounds {
public:
    bool Unk0x004fc320(CDaviSettingList* p_file, void* p_unk);
    bool Unk0x004fc5c0(CDaviSettingList* p_file, const DaviString& p_name, void* p_unk);

    char m_unk0x00[0x0c];
    int m_impactCount;    // 0x0c
    int m_materialCount;  // 0x10
    char m_unk0x14[0x2c - 0x14];
    float m_slide;        // 0x2c
    float* m_impacts;     // 0x30
    float m_time;         // 0x34
    char m_unk0x38[0x1b4 - 0x38];
    float m_timeLeft;     // 0x1b4
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004fc5c0
bool CUnkImpactSounds::Unk0x004fc5c0(CDaviSettingList* p_file, const DaviString& p_name, void* p_unk)
{
    return false;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004fc320
bool CUnkImpactSounds::Unk0x004fc320(CDaviSettingList* p_file, void* p_unk)
{
    IniSection* section = SettingSection(p_file, "General");
    m_slide = section->GetFloatOrAdd("SlideMaximumTreshold", 0.2f);
    m_timeLeft = m_time = section->GetFloatOrAdd("MinimalTimeTreshold", 0.5f);

    IniSection* impacts = SettingSection(p_file, "DiscreteImpactTresholds");
    m_impactCount = impacts->GetIntOrAdd("COUNT", impacts->m_entries.Count());
    m_impacts = new float[m_impactCount];
    for (int i = 0; i < m_impactCount; i++) {
        m_impacts[i] = reinterpret_cast<CDaviSettingInfo*>(impacts->m_entries[i])->Unk0x004dd850().ToFloat();
    }

    if (!Unk0x004fc5c0(p_file, "Default", p_unk)) {
        return false;
    }
    IniSection* materials = SettingSection(p_file, "Materials");
    m_materialCount = materials->GetIntOrAdd("COUNT", materials->m_entries.Count());
    return true;
}
