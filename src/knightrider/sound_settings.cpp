// Functions of effects and sounds that read their settings from an ini file. The setting names are the
// program's texts; the names of the classes, functions and members are ours.

#include "davi_setting.h"
#include <stdlib.h>
#include "ini_file.h"

// An integer that the game keeps as a mark for "not set".
// GLOBAL: KNIGHTRIDER 0x0063b08c
int g_unk0x0063b08c = 0xabcdef;

// As in table_lookups.cpp.
class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value);

    void* m_unk0x00;
};

// What the sound bank gives for a name.
struct CUnkSoundHandle {
    CUnkSoundHandle() {}
    CUnkSoundHandle(const CUnkSoundHandle& p_other) : m_sound(p_other.m_sound) {}
    CUnkSoundHandle(int p_sound) : m_sound(reinterpret_cast<void*>(p_sound)) {}

    void* m_sound;
};

// As in small_calls.cpp.
class CUnk0x004d2870 {
public:
    CUnkSoundHandle Unk0x004d2b60(const DaviString& p_name, int p_unk1, int p_unk2);
    CUnkSoundHandle Unk0x004d2ba0(const DaviString& p_name, void* p_owner, int p_unk);
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

void Unk0x004b8070();
DaviString __cdecl Unk0x004e9190(void* p_unk);

static inline IniSection* Section(CDaviIniFile* p_file, const char* p_name)
{
    return reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210(p_name));
}

class CUnk0x004c0340 {
public:
    void Unk0x004c0340(CDaviIniFile* p_file);

    char m_unk0x00[8];
    bool m_enabled;              // 0x08
    bool m_debug;                // 0x09
    bool m_is3d;                 // 0x0a
    bool m_frameCalled;          // 0x0b
    DaviString m_type;           // 0x0c
    void* m_sound;               // 0x10
};

// FUNCTION: KNIGHTRIDER 0x004c0340
void CUnk0x004c0340::Unk0x004c0340(CDaviIniFile* p_file)
{
    IniSection* section = Section(p_file, "Sound");
    m_enabled = section->GetBoolOrAdd("enabled", false);
    m_debug = section->GetBoolOrAdd("debug", false);
    m_is3d = section->GetBoolOrAdd("3D", true);
    m_type = section->GetString("SoundType", "");
    m_frameCalled = section->GetBoolOrAdd("FrameCalled", true);
    if (m_enabled) {
        if (m_is3d) {
            CUnk0x004d2870* bank = g_unk0x0065b5f4;
            m_sound = bank->Unk0x004d2ba0(m_type, CUnk0x004cbf90(0).m_unk0x00, 0).m_sound;
        }
        else {
            m_sound = g_unk0x0065b5f4->Unk0x004d2b60(m_type, 0, 0).m_sound;
        }
    }
}

struct CUnkSkidOwner {
    void* m_unk0x00;
};

class CUnk0x004fefe0 {
public:
    void Unk0x004fefe0(CDaviIniFile* p_file, CUnkSkidOwner* p_owner);

    int m_unk0x00;
    void* m_sound;      // 0x04
    bool m_loaded;      // 0x08
    char m_unk0x09[7];
    float m_minVolume;  // 0x10
    float m_maxVolume;  // 0x14
    float m_minPitch;   // 0x18
    float m_maxPitch;   // 0x1c
    int m_unk0x20;
    float m_threshold;  // 0x24
};

// FUNCTION: KNIGHTRIDER 0x004fefe0
void CUnk0x004fefe0::Unk0x004fefe0(CDaviIniFile* p_file, CUnkSkidOwner* p_owner)
{
    IniSection* general = Section(p_file, "General");
    m_threshold = general->GetFloatOrAdd("SkidTreshold", 0.2f);
    IniSection* settings = Section(p_file, "SkidSettings");
    m_minVolume = settings->GetFloatOrAdd("SkidMinVolume", 0.0f);
    m_maxVolume = settings->GetFloatOrAdd("SkidMaxVolume", 100.0f);
    m_minPitch = settings->GetFloatOrAdd("SkidMinPitch", 0.0f);
    m_maxPitch = settings->GetFloatOrAdd("SkidMaxPitch", 100.0f);
    CDaviSettingCategory* sounds = reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("SkidSounds");
    CUnk0x004d2870* bank = g_unk0x0065b5f4;
    m_sound = bank->Unk0x004d2ba0(sounds->Unk0x004dca10("Skidding", "")->Unk0x004dd850(), p_owner->m_unk0x00, 0).m_sound;
    m_loaded = true;
}

class CUnk0x004b80d0 {
public:
    virtual void Unk0x00();
    virtual void Unk0x04(IniSection* p_section, void* p_unk);
    virtual void Unk0x08();

    void Unk0x004b80d0(IniSection* p_section, void* p_unk);

    char m_unk0x04[8];
    float m_duration;    // 0x0c
    bool m_interpolate;  // 0x10
    bool m_randomize;    // 0x11
    bool m_forward;      // 0x12
    bool m_active;       // 0x13
    int m_unk0x14;       // 0x14
    float m_startTime;   // 0x18
    int m_cycleType;     // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004b80d0
void CUnk0x004b80d0::Unk0x004b80d0(IniSection* p_section, void* p_unk)
{
    m_cycleType = p_section->GetInt("CycleType", m_cycleType);
    m_duration = p_section->GetFloat("Duration", m_duration);
    if (m_duration <= 0.01f) {
        m_duration = 5.0f;
    }
    m_startTime = p_section->GetFloat("StartTime", m_startTime);
    if (m_startTime < 0.0 || m_startTime > m_duration) {
        m_startTime = 0.0f;
    }
    m_randomize = p_section->GetBool("RandomizeStartTime", m_randomize);
    m_unk0x14 = g_unk0x0063b08c;
    m_interpolate = p_section->GetBool("Interpolate", m_interpolate);
    m_active = p_section->GetBool("Active", m_active);
    m_forward = p_section->GetBool("Forward", m_forward);
    Unk0x04(p_section, p_unk);
    Unk0x08();
}

// FUNCTION: KNIGHTRIDER 0x004e9570
void __cdecl Unk0x004e9570(void* p_unk, CDaviIniFile* p_file)
{
    IniSection* section = p_file->FindSection("Effect");
    if (section && section->GetBool("NewRandomSeed", false)) {
        Unk0x004b8070();
    }
}

class CUnk0x004e97d0 {
public:
    void Unk0x004e97d0(void* p_unk, CDaviIniFile* p_file);

    char m_unk0x00[0xc4];
    bool m_enabled;    // 0xc4
    DaviString m_name; // 0xc8
};

// FUNCTION: KNIGHTRIDER 0x004e97d0
void CUnk0x004e97d0::Unk0x004e97d0(void* p_unk, CDaviIniFile* p_file)
{
    m_enabled = reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("Effect"))
                    ->GetBool("InitiallyEnabled", m_enabled);
    m_name = Unk0x004e9190(p_unk);
}

#pragma auto_inline(off)

struct CUnkTextRecord;

struct CUnkSourceHandle {
    CUnkSourceHandle(int p_index) : m_index(p_index) {}

    int m_index;
};

class CUnkSources {
public:
    CUnkSourceHandle Unk0x004d2c10(const CUnkTextRecord& p_record, bool p_first, bool p_second); // list_makers_and_dispatch.cpp
    CUnkSourceHandle Unk0x004d2cf0(const CUnkTextRecord& p_record, int p_second, bool p_first);
};

struct CUnkNamedRecord;

class CUnkNamedRecords {
public:
    CUnkNamedRecord* Unk0x004d4480(const DaviString& p_name) const; // leaf_methods_three.cpp
};

inline const CUnkTextRecord& FindRecord(CUnk0x004d2870* p_system, const DaviString& p_name)
{
    return *reinterpret_cast<CUnkTextRecord*>(
        reinterpret_cast<CUnkNamedRecords*>(reinterpret_cast<char*>(p_system) + 4)->Unk0x004d4480(p_name));
}

// FUNCTION: KNIGHTRIDER 0x004d2b60
CUnkSoundHandle CUnk0x004d2870::Unk0x004d2b60(const DaviString& p_name, int p_unk1, int p_unk2)
{
    const CUnkTextRecord& record = FindRecord(this, p_name);
    return CUnkSoundHandle(
        reinterpret_cast<CUnkSources*>(this)->Unk0x004d2c10(record, reinterpret_cast<bool&>(p_unk1), reinterpret_cast<bool&>(p_unk2)).m_index);
}

// FUNCTION: KNIGHTRIDER 0x004d2ba0
CUnkSoundHandle CUnk0x004d2870::Unk0x004d2ba0(const DaviString& p_name, void* p_owner, int p_unk)
{
    const CUnkTextRecord& record = FindRecord(this, p_name);
    return CUnkSoundHandle(
        reinterpret_cast<CUnkSources*>(this)->Unk0x004d2cf0(record, reinterpret_cast<int>(p_owner), reinterpret_cast<bool&>(p_unk)).m_index);
}

// GLOBAL: KNIGHTRIDER 0x0063b090
int g_unk0x0063b090 = -1;

// GLOBAL: KNIGHTRIDER 0x0065acdc
int g_unk0x0065acdc[23];

// FUNCTION: KNIGHTRIDER 0x004b8070
void Unk0x004b8070()
{
    if (g_unk0x0063b090 == -1) {
        for (int i = 0; i < 23; i++) {
            g_unk0x0065acdc[i] = rand();
        }
    }
    if (++g_unk0x0063b090 >= 23) {
        g_unk0x0063b090 = 0;
    }
    g_unk0x0063b08c = g_unk0x0065acdc[g_unk0x0063b090];
}

DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default);

// FUNCTION: KNIGHTRIDER 0x004e9190
DaviString __cdecl Unk0x004e9190(void* p_unk)
{
    return Unk0x0048e3d0(p_unk, "Effect", "EffectName", "");
}
