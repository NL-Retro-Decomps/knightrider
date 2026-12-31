// Short methods around effects, race sounds and the settings of a level. The class names CRaceSoundManager,
// CAppGameLevel and CEffect are not declared here: the names below are ours.

#include <string.h>

#include "davi_array.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "effect_animation_controller.h"
#include "ini_file.h"

#pragma auto_inline(off)

struct CUnkSoundBank;
CUnkSoundBank* Unk0x004d6cc0();

class CLeaf0x004d7070 {
public:
    bool Unk0x004d7070(int p_unk);
};

extern void(__stdcall* g_unk0x006adec0)(void*);

class CUnkVoiceSlots {
public:
    void Unk0x004d7010(int p_voice);

    char m_unk0x00[8];
    int m_voice; // 0x08
    char m_unk0x0c[0x220 - 0x0c];
    void* m_handle; // 0x220
};

// FUNCTION: KNIGHTRIDER 0x004d7010
void CUnkVoiceSlots::Unk0x004d7010(int p_voice)
{
    int voice = p_voice;
    switch (voice) {
    case 0:
        p_voice = 0;
        break;
    case 1:
        p_voice = 3;
        break;
    case 2:
        p_voice = 1;
        break;
    case 3:
        p_voice = 2;
        break;
    }
    m_voice = voice;
    if (m_handle) {
        reinterpret_cast<void(__stdcall*)(void*, int)>(g_unk0x006adec0)(m_handle, p_voice);
    }
}

class CUnk0x004d2870 {
public:
    char m_unk0x00[0x38];
    bool m_on; // 0x38
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

class CUnkVolumes {
public:
    bool Unk0x004e86c0(int* p_voice);
};

// FUNCTION: KNIGHTRIDER 0x004e86c0
bool CUnkVolumes::Unk0x004e86c0(int* p_voice)
{
    if (!reinterpret_cast<CLeaf0x004d7070*>(Unk0x004d6cc0())->Unk0x004d7070(*p_voice)) {
        *p_voice = 0;
        return false;
    }
    int voice = *p_voice;
    if (g_unk0x0065b5f4->m_on) {
        reinterpret_cast<CUnkVoiceSlots*>(Unk0x004d6cc0())->Unk0x004d7010(voice);
    }
    return true;
}

class CUnkGameLevelBase {
public:
    void Unk0x004b4ec0(int p_value);
};

class CUnkLevelPart {
public:
    virtual void v00();
    virtual void Unk0x04(int p_value);
};

class CUnkGameLevel : public CUnkGameLevelBase {
public:
    void Unk0x004e7e50(int p_value);

    char m_unk0x00[0xa4];
    CUnkLevelPart* m_part; // 0xa4
};

// STUB: KNIGHTRIDER 0x004b4ec0
void CUnkGameLevelBase::Unk0x004b4ec0(int p_value)
{
}

// FUNCTION: KNIGHTRIDER 0x004e7e50
void CUnkGameLevel::Unk0x004e7e50(int p_value)
{
    Unk0x004b4ec0(p_value);
    if (m_part) {
        m_part->Unk0x04(p_value);
    }
}

// A table the speaker searches with a comparison of its own.
struct CUnkSpeakerRows {
    DaviArray<void*> m_rows; // 0x00
    char m_unk0x0c[0x18 - 0x0c];
};

// The destructor is not one of its virtual functions.
// VTABLE: KNIGHTRIDER 0x00614018
class CUnkScriptSpeaker {
public:
    ~CUnkScriptSpeaker();

    virtual void Unk0();

    void Unk0x004e83e0() throw(); // script_speaker_reset.cpp

    CUnkSpeakerRows m_sounds; // 0x04
    CUnkSpeakerRows m_paths;  // 0x1c
    char m_unk0x34[0x4c - 0x34];
    DaviString m_folder; // 0x4c
};

extern CUnkScriptSpeaker* g_unk0x0065bbf0;

// FUNCTION: KNIGHTRIDER 0x004e7f60
CUnkScriptSpeaker::~CUnkScriptSpeaker()
{
    Unk0x004e83e0();
}

// FUNCTION: KNIGHTRIDER 0x004e7fb0
void Unk0x004e7fb0()
{
    if (g_unk0x0065bbf0) {
        delete g_unk0x0065bbf0;
        g_unk0x0065bbf0 = 0;
    }
}

class CLeaf0x004e8a00 {
public:
    void Unk0x004e8a00();
};

class CUnkBatch {
public:
    void Unk0x004e8a10();
};

class CUnkBatchedSounds {
public:
    bool Unk0x004e8000(int p_unk0, int p_unk1, int p_unk2);
    bool Unk0x004e8030(int p_unk0, int p_unk1, int p_unk2);
};

// STUB: KNIGHTRIDER 0x004e8030
bool CUnkBatchedSounds::Unk0x004e8030(int p_unk0, int p_unk1, int p_unk2)
{
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004e8000
bool CUnkBatchedSounds::Unk0x004e8000(int p_unk0, int p_unk1, int p_unk2)
{
    reinterpret_cast<CLeaf0x004e8a00*>(this)->Unk0x004e8a00();
    bool result = Unk0x004e8030(p_unk0, p_unk1, p_unk2);
    reinterpret_cast<CUnkBatch*>(this)->Unk0x004e8a10();
    return result;
}

// A row of texts of which the first additions have the new capacity worked out in place.
class CUnkTextRow : public DaviArray<DaviString> {
public:
    // One function deeper than Clear: the end of a text stays a call here, see the end of this file.
    void Empty() { Clear(false); }

    void Push(const DaviString& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            Reserve(capacity);
        }
        new (m_items + m_count) DaviString(p_item);
        m_count++;
    }
};

class CUnkTimeOfDay {
public:
    void Unk0x004e8ba0(CDaviSettingList* p_settings);
    void Unk0x004e8bd0();

    char m_unk0x00[0x08];
    CUnkTextRow m_names;  // 0x08
    CUnkTextRow m_values; // 0x14
    bool m_night;                   // 0x20
};

// Fills the names that are replaced in a level's texts with whether it is night.
// FUNCTION: KNIGHTRIDER 0x004e8bd0
void CUnkTimeOfDay::Unk0x004e8bd0()
{
    m_names.Clear(false);
    m_values.Empty();
    m_names.Push("<<NightTime>>");
    m_values.Push(DaviString::Format("%d", m_night));
    m_names.Add("<<DayTime>>");
    m_values.Add(DaviString::Format("%d", !m_night));
}

// FUNCTION: KNIGHTRIDER 0x004e8ba0
void CUnkTimeOfDay::Unk0x004e8ba0(CDaviSettingList* p_settings)
{
    IniSection* section = reinterpret_cast<IniSection*>(p_settings->Unk0x004dc210("TimeOfDaySettings"));
    m_night = section->GetBoolOrAdd("NightTime", m_night);
    Unk0x004e8bd0();
}

DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default); // scene_node_texts.cpp

// FUNCTION: KNIGHTRIDER 0x004e9130
DaviString Unk0x004e9130(void* p_unk)
{
    return Unk0x0048e3d0(p_unk, "Effect", "TargetName", "");
}

// FUNCTION: KNIGHTRIDER 0x004e9160
DaviString Unk0x004e9160(void* p_unk)
{
    return Unk0x0048e3d0(p_unk, "Effect", "SourceName", "");
}

DaviString __cdecl Unk0x004e9190(void* p_unk);

// FUNCTION: KNIGHTRIDER 0x004e91c0
bool Unk0x004e91c0(void* p_unk, const DaviString& p_name)
{
    int order = _strcmpi(Unk0x004e9190(p_unk).Text(), p_name.Text());
    bool result = order == 0;
    return result;
}

void Unk0x004e95e0(void* p_unk, IniSection* p_section);

// STUB: KNIGHTRIDER 0x004e95e0
void Unk0x004e95e0(void* p_unk, IniSection* p_section)
{
}

// FUNCTION: KNIGHTRIDER 0x004e97a0
void Unk0x004e97a0(void* p_unk, CDaviIniFile* p_file)
{
    IniSection* section = p_file->FindSection("EffectNiProperties");
    if (section) {
        Unk0x004e95e0(p_unk, section);
    }
}

CDaviSettingCategory* __cdecl Unk0x004efb50(CDaviSettingList* p_list);
int Unk0x004efd10(void* p_properties, CDaviSettingCategory* p_category, void* p_unk);

class CUnkEffectProperties {
public:
    void Unk0x004e9930(void* p_unk, CDaviSettingList* p_list);

    char m_unk0x00[0xd0];
    int m_properties; // 0xd0
};

// FUNCTION: KNIGHTRIDER 0x004e9930
void CUnkEffectProperties::Unk0x004e9930(void* p_unk, CDaviSettingList* p_list)
{
    Unk0x004efd10(&m_properties, Unk0x004efb50(p_list), p_unk);
}

class CUnk0x004e99b0 {
public:
    void Unk0x004e99a0();
};

// STUB: KNIGHTRIDER 0x004ea810
void CEffectAnimationController::Unk0x004ea810(int p_value)
{
}

// FUNCTION: KNIGHTRIDER 0x004ea7e0
void CEffectAnimationController::Unk0x004ea7e0(int p_value)
{
    if (m_active) {
        Unk0x004ea810(p_value);
    }
    reinterpret_cast<CUnk0x004e99b0*>(this)->Unk0x004e99a0();
}

// At this depth the end of an item in a template (davi_array.h) stays a call of the deleting destructor. The compiler
// makes the templates at the end of the file, so that is where the depth counts.
#pragma inline_depth(4)
