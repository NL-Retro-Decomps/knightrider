// Two readers of settings: the bend deformer and the thresholds of impact sounds. CEffectDeformerBend is the
// game's name (from its RTTI); the other names, the members and the functions are ours.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"
#include "read_value.h"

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

struct CUnkSoundHandle {
    int m_sound;
};

class CUnkVehicleSounds {
public:
    CUnkSoundHandle Unk0x004fc560(
        CDaviSettingCategory* p_category, const DaviString& p_key, void** p_owner); // sound_and_pad_settings.cpp
};

class CAudibleVehicle {
public:
    class CMaterialBasedDamageSndHandleGroup {
    public:
        CMaterialBasedDamageSndHandleGroup(int p_count); // deleting_destructors3.cpp
        virtual ~CMaterialBasedDamageSndHandleGroup();

        CUnkSoundHandle* m_handles; // 0x04
        CUnkSoundHandle m_slide;    // 0x08
        int m_count;                // 0x0c
    };
};

struct CUnkHandleGroupRow {
    void Add(int p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            int* items = (int*) operator new(capacity * 4);
            int* to = items;
            for (int* from = m_items; from != m_items + m_count; from++) {
                new (to) int(*from);
                to++;
            }
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) int(p_item);
        m_count++;
    }

    int* m_items;
    int m_count;
    int m_capacity;
};

class CUnkImpactSounds {
public:
    bool Unk0x004fc320(CDaviSettingList* p_file, void* p_unk);
    bool Unk0x004fc5c0(CDaviSettingList* p_file, const DaviString& p_name, void* p_unk);

    char m_unk0x00[0x0c];
    int m_impactCount;    // 0x0c
    int m_materialCount;  // 0x10
    CUnkHandleGroupRow m_groups; // 0x14
    char m_unk0x20[0x2c - 0x20];
    float m_slide;        // 0x2c
    float* m_impacts;     // 0x30
    float m_time;         // 0x34
    char m_unk0x38[0x1b4 - 0x38];
    float m_timeLeft;     // 0x1b4
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004fc5c0
bool CUnkImpactSounds::Unk0x004fc5c0(CDaviSettingList* p_file, const DaviString& p_name, void* p_unk)
{
    CDaviSettingCategory* category = p_file->Unk0x004dc210(p_name.Text());
    IniSection* section = reinterpret_cast<IniSection*>(category);
    if (section->GetIntOrAdd("COUNT", section->m_entries.Count()) != m_impactCount + 1) {
        return false;
    }
    CAudibleVehicle::CMaterialBasedDamageSndHandleGroup* group =
        new CAudibleVehicle::CMaterialBasedDamageSndHandleGroup(m_impactCount);
    CUnkVehicleSounds* sounds = reinterpret_cast<CUnkVehicleSounds*>(this);
    void** owner = reinterpret_cast<void**>(p_unk);
    for (int i = 0; i < m_impactCount; i++) {
        group->m_handles[i] = sounds->Unk0x004fc560(category, DaviString::Format("%d", i), owner);
    }
    {
        DaviString slide("Slide");
        group->m_slide = sounds->Unk0x004fc560(category, slide, owner);
    }
    m_groups.Add(reinterpret_cast<int>(group));
    return true;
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
        m_impacts[i] = reinterpret_cast<CDaviSettingInfo*>(ReadValue(impacts->m_entries[i]))->Unk0x004dd850().ToFloat();
    }

    if (!Unk0x004fc5c0(p_file, "Default", p_unk)) {
        return false;
    }
    IniSection* materials = SettingSection(p_file, "Materials");
    m_materialCount = materials->GetIntOrAdd("COUNT", materials->m_entries.Count());
    return true;
}
