// Functions that read the settings of effects, wheels and the sky from an ini file. The setting names are
// the program's texts; the names of the classes, functions and members are ours.

#include "davi_setting.h"
#include "ini_file.h"

// As in table_lookups.cpp, sound_settings.cpp and small_methods.cpp.
class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value);

    void* m_unk0x00;
};

struct CUnkSoundHandle {
    CUnkSoundHandle() {}
    CUnkSoundHandle(const CUnkSoundHandle& p_other) : m_sound(p_other.m_sound) {}

    void* m_sound;
};

class CUnk0x004d2870 {
public:
    CUnkSoundHandle Unk0x004d2ba0(const DaviString& p_name, void* p_owner, int p_unk);
};

class CUnkCallee0x004f2a90 {
public:
    void Unk0x004f2a90(int p_unk);
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

class CUnk0x004f6ca0 {
public:
    void Unk0x004f6ca0(void* p_unk, CDaviIniFile* p_file);

    char m_unk0x00[0x18];
    float m_padSpeed;  // 0x18
    char m_unk0x1c[0x18];
    CUnkCallee0x004f2a90* m_skin; // 0x34
    int m_unk0x38;
    float m_startSize; // 0x3c
    float m_endSize;   // 0x40
    float m_minFactor; // 0x44
    float m_maxFactor; // 0x48
    float m_minLife;   // 0x4c
    float m_maxLife;   // 0x50
    float m_minSpeed;  // 0x54
    float m_maxSpeed;  // 0x58
    float m_gravity;   // 0x5c
    char m_unk0x60[0x10];
    bool m_autoDelete; // 0x70
    bool m_particles;  // 0x71
    bool m_trail;      // 0x72
};

// FUNCTION: KNIGHTRIDER 0x004f6ca0
void CUnk0x004f6ca0::Unk0x004f6ca0(void* p_unk, CDaviIniFile* p_file)
{
    IniSection* section = p_file->FindSection("ParticleSystem");
    if (section) {
        m_autoDelete = section->GetBool("AutoDelete", m_autoDelete);
        m_particles = section->GetBool("RenderParticles", m_particles);
        m_trail = section->GetBool("RenderTrail", m_trail);
    }
    section = p_file->FindSection("ParticleSkin");
    if (section) {
        m_skin->Unk0x004f2a90(reinterpret_cast<int>(section));
    }
    section = p_file->FindSection("ParticleLaunchSpeed");
    if (section) {
        m_padSpeed = section->GetFloat("PadSpeedMultiplier", m_padSpeed);
        m_minSpeed = section->GetFloat("MinSpeed", m_minSpeed);
        m_maxSpeed = section->GetFloat("MaxSpeed", m_maxSpeed);
        m_gravity = section->GetFloat("Gravity", m_gravity);
    }
    section = p_file->FindSection("ParticleSize");
    if (section) {
        m_startSize = section->GetFloat("StartSize", m_startSize);
        m_endSize = section->GetFloat("EndSize", m_endSize);
        m_minFactor = section->GetFloat("SizeVariationFactorMin", m_minFactor);
        m_maxFactor = section->GetFloat("SizeVariationFactorMax", m_maxFactor);
    }
    section = p_file->FindSection("ParticleLifeTime");
    if (section) {
        m_minLife = section->GetFloat("MinLifeTime", m_minLife);
        m_maxLife = section->GetFloat("MaxLifeTime", m_maxLife);
    }
}

class CUnk0x004f7b60 {
public:
    void Unk0x004f7b60(IniSection* p_section);

    char m_unk0x00[0x18];
    float m_interval; // 0x18
    float m_fadeSpeed; // 0x1c
    float m_widthHead; // 0x20
    float m_widthTail; // 0x24
    float m_alphaHead; // 0x28
    float m_alphaTail; // 0x2c
    float m_distance; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004f7b60
void CUnk0x004f7b60::Unk0x004f7b60(IniSection* p_section)
{
    m_interval = p_section->GetFloat("Interval", m_interval);
    m_fadeSpeed = p_section->GetFloat("FadeSpeed", m_fadeSpeed);
    m_widthHead = p_section->GetFloat("WidthHead", m_widthHead);
    m_widthTail = p_section->GetFloat("WidthTail", m_widthTail);
    m_alphaHead = p_section->GetFloat("AlphaMultiplyHead", m_alphaHead);
    m_alphaTail = p_section->GetFloat("AlphaMultiplyTail", m_alphaTail);
    m_distance = p_section->GetFloat("DistanceToParticle", m_distance);
}

class CUnk0x005052f0 {
public:
    void Unk0x005052f0(void* p_unk, CDaviIniFile* p_file);

    char m_unk0x00[0x188];
    float m_frontOffset; // 0x188
    float m_frontUp;     // 0x18c
    float m_frontDown;   // 0x190
    float m_backOffset;  // 0x194
    float m_backUp;      // 0x198
    float m_backDown;    // 0x19c
    float m_scale;       // 0x1a0
    float m_sizeFactor;  // 0x1a4
};

// FUNCTION: KNIGHTRIDER 0x005052f0
void CUnk0x005052f0::Unk0x005052f0(void* p_unk, CDaviIniFile* p_file)
{
    IniSection* section = p_file->FindSection("Wheels");
    if (section) {
        m_frontOffset = section->GetFloat("FrontOffset", 0.0f);
        m_backOffset = section->GetFloat("BackOffset", 0.0f);
        m_frontUp = section->GetFloat("FrontUpDeviation", 0.0f);
        m_frontDown = section->GetFloat("FrontDownDeviation", 0.0f);
        m_backUp = section->GetFloat("BackUpDeviation", 0.0f);
        m_backDown = section->GetFloat("BackDownDeviation", 0.0f);
        m_scale = section->GetFloat("Scale", 1.0f);
        m_sizeFactor = section->GetFloat("WheelSizeFactor", 1.0f);
    }
}

struct CUnkTriggerSounds {
    char m_unk0x00[0xf8];
    void* m_collision; // 0xf8
    void* m_trigger;   // 0xfc
};

class CUnk0x0052a6e0 {
public:
    void Unk0x0052a6e0(CUnkTriggerSounds* p_sounds, CDaviIniFile* p_file);
};

static inline void ReadSound(IniSection* p_section, void*& p_sound)
{
    DaviString type = p_section->GetString("SoundType", "");
    if (type.Length() != 0) {
        CUnk0x004d2870* bank = g_unk0x0065b5f4;
        p_sound = bank->Unk0x004d2ba0(type, CUnk0x004cbf90(0).m_unk0x00, 0).m_sound;
    }
}

// FUNCTION: KNIGHTRIDER 0x0052a6e0
void CUnk0x0052a6e0::Unk0x0052a6e0(CUnkTriggerSounds* p_sounds, CDaviIniFile* p_file)
{
    IniSection* section = p_file->FindSection("ColSound");
    if (section) {
        ReadSound(section, p_sounds->m_collision);
    }
    section = p_file->FindSection("TriggerSound");
    if (section) {
        ReadSound(section, p_sounds->m_trigger);
    }
}

class CUnk0x004f03d0 {
public:
    void Unk0x004f03d0(IniSection* p_section);

    float m_maxTime;      // 0x00
    float m_maxSinceHit;  // 0x04
    float m_delay;        // 0x08
    float m_fadeTime;     // 0x0c
    char m_unk0x10[0x0d];
    bool m_enabled;       // 0x1d
};

// FUNCTION: KNIGHTRIDER 0x004f03d0
void CUnk0x004f03d0::Unk0x004f03d0(IniSection* p_section)
{
    m_enabled = p_section->GetBool("Enabled", m_enabled);
    m_delay = p_section->GetFloat("DelayBeforeFade", m_delay);
    m_fadeTime = p_section->GetFloat("FadeTime", m_fadeTime);
    if (m_fadeTime < 0.0f) {
        m_fadeTime = 0.0f;
    }
    m_maxTime = p_section->GetFloat("MaxSimulationTime", m_maxTime);
    m_maxSinceHit = p_section->GetFloat("MaxTimeSinceFirstCollision", m_maxSinceHit);
}

class CUnk0x004bcf20 {
public:
    void Unk0x004bcf20(CDaviIniFile* p_file);

    float m_rotate;        // 0x00
    float m_height;        // 0x04
    DaviString m_filename; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004bcf20
void CUnk0x004bcf20::Unk0x004bcf20(CDaviIniFile* p_file)
{
    IniSection* section = reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("SkyBox"));
    m_height = section->GetFloat("Height", m_height);
    m_rotate = section->GetFloat("Rotate", m_rotate);
    m_filename = section->ReadString("Filename", m_filename);
}

class CUnk0x004f8c10 {
public:
    void Unk0x004f8c10(CDaviIniFile* p_file);
};

// FUNCTION: KNIGHTRIDER 0x004f8c10
void CUnk0x004f8c10::Unk0x004f8c10(CDaviIniFile* p_file)
{
    CDaviSettingCategory* category = reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("Effect");
    DaviString help(
        "The EffectName setting is the ID for (effect-related)nodes in general. It is used to reference 'targets' and 'materials'");
    category->Unk0x004dca10("EffectName", "")->Unk0x004b9a60(help);
}

// FUNCTION: KNIGHTRIDER 0x004efb50
CDaviSettingCategory* __cdecl Unk0x004efb50(CDaviSettingList* p_list)
{
    return p_list->Unk0x004dc210("EffectEvents");
}

// The setting names of static_members_401760.cpp.
struct CUnkStatics0x00401760 {
    static DaviString s_unk0x00659370;
};

class CUnk0x00403480 {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34(CDaviSettingCategory* p_category);

    void Unk0x00403480(CDaviSettingList* p_list);
};

// FUNCTION: KNIGHTRIDER 0x00403480
void CUnk0x00403480::Unk0x00403480(CDaviSettingList* p_list)
{
    Unk0x34(p_list->Unk0x004dc210(CUnkStatics0x00401760::s_unk0x00659370.Text()));
}

// As in settings_loaders.cpp.
class CUnk0x004abed0 {
public:
    void Unk0x004abed0(IniSection* p_section, bool p_use);
    void Unk0x004abf90(CDaviIniDiskFile* p_file, bool p_save);
};

// FUNCTION: KNIGHTRIDER 0x004abf90
void CUnk0x004abed0::Unk0x004abf90(CDaviIniDiskFile* p_file, bool p_save)
{
    IniSection* section =
        reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("MorphColor"));
    Unk0x004abed0(section, true);
    if (p_save) {
        p_file->Save();
    }
}

// The drivers of the computer give their settings file through a virtual function.

class CUnk0x00519f40 {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual CDaviSettingList* Unk0x5c();

    CDaviSettingCategory* Unk0x00519f40();
};

class CUnk0x0051e5a0 {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual CDaviSettingList* Unk0x5c();

    CDaviSettingCategory* Unk0x0051e5a0();
};

class CUnk0x005273d0 {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual CDaviSettingList* Unk0x5c();

    CDaviSettingCategory* Unk0x005273d0();
};

// FUNCTION: KNIGHTRIDER 0x00519f40
CDaviSettingCategory* CUnk0x00519f40::Unk0x00519f40()
{
    return Unk0x5c()->Unk0x004dc210("Goals");
}

// FUNCTION: KNIGHTRIDER 0x0051e5a0
CDaviSettingCategory* CUnk0x0051e5a0::Unk0x0051e5a0()
{
    return Unk0x5c()->Unk0x004dc210("GoalsOfDefaultDriver");
}

// FUNCTION: KNIGHTRIDER 0x005273d0
CDaviSettingCategory* CUnk0x005273d0::Unk0x005273d0()
{
    DaviString name("Goals");
    Unk0x5c();
    return Unk0x5c()->Unk0x004dc210(name.Text());
}
