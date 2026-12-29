// Functions that read the settings of an object from an ini file, and add the lines that are missing.
// The setting names are the program's texts; the names of the classes, functions and members are ours.

#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "ini_file.h"

extern const float g_unk0x0060e420;
extern const float g_unk0x00614968;
extern const float g_unk0x0061496c;
extern float g_unk0x0065bc9c;
extern float g_unk0x0065bcb4;
extern float g_unk0x0065bc88;
extern float g_unk0x0065bc54;

// As in small_families.cpp.
class CUnk0x004dd880 {
public:
    float Unk0x004dd880(int p_unk);
};

static inline IniSection* Section(CDaviIniFile* p_file, const char* p_name)
{
    return reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210(p_name));
}

class CUnk0x00485860 {
public:
    void Unk0x00485860(IniSection* p_section);

    float m_unk0x00;
    float m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x00485860
void CUnk0x00485860::Unk0x00485860(IniSection* p_section)
{
    m_unk0x04 = p_section->GetFloatOrAdd("FarPlane", m_unk0x04);
    m_unk0x00 = p_section->GetFloatOrAdd("NearPlane", m_unk0x00);
    m_unk0x08 = p_section->GetFloatOrAdd("AspectRatio", m_unk0x08);
    m_unk0x0c = p_section->GetFloatOrAdd("FOV", m_unk0x0c);
    m_unk0x00 = 1.0f;
}

class CUnk0x004b12a0 {
public:
    void Unk0x004b12a0(CDaviRCPtr<CDaviIniFile> p_file);

    char m_unk0x00[0x14];
    bool m_unk0x14; // 0x14
    bool m_unk0x15; // 0x15
    int m_unk0x18;  // 0x18
    bool m_unk0x1c; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004b12a0
void CUnk0x004b12a0::Unk0x004b12a0(CDaviRCPtr<CDaviIniFile> p_file)
{
    IniSection* section = Section(p_file.Get(), "WaypointSystem");
    m_unk0x14 = section->GetBoolOrAdd("BritishMode", false);
    m_unk0x15 = section->GetBoolOrAdd("FlipRoadSide", false);
    section->GetIntOrAdd("HideWaypoints", 1);
    m_unk0x18 = 2;
    m_unk0x1c = false;
}

class CUnk0x0050a2c0 {
public:
    void Unk0x0050a2c0(CDaviIniFile* p_file);

    float m_width;  // 0x00
    float m_radius; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x0050a2c0
void CUnk0x0050a2c0::Unk0x0050a2c0(CDaviIniFile* p_file)
{
    IniSection* section = Section(p_file, "TireSettings");
    m_width = section->GetFloatOrAdd("Width", g_unk0x00614968);
    if (m_width < g_unk0x0065bc9c || m_width > g_unk0x0065bcb4) {
        m_width = g_unk0x00614968;
    }
    m_radius = section->GetFloatOrAdd("Radius", g_unk0x0061496c);
    if (m_radius < g_unk0x0065bc88 || m_radius > g_unk0x0065bc54) {
        m_radius = g_unk0x0061496c;
    }
}

// An object that counts its users as NetImmerse does: the count is not set to -1 before the delete.
class CUnkRefObject {
public:
    virtual ~CUnkRefObject();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnk0x00501b00 {
public:
    void Unk0x00501b00(CDaviRCPtr<CUnkRefObject> p_unk, CDaviIniFile* p_file);

    int m_order;                       // 0x00
    DaviString m_car;                  // 0x04
    CDaviRCPtr<CUnkRefObject> m_unk0x08; // 0x08
    int m_unk0x0c;                     // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00501b00
void CUnk0x00501b00::Unk0x00501b00(CDaviRCPtr<CUnkRefObject> p_unk, CDaviIniFile* p_file)
{
    IniSection* section = Section(p_file, "playerstart");
    m_order = section->GetIntOrAdd("startorder", 1);
    m_car = section->GetString("carname", "traffic");
    if (m_car.Length() == 0) {
        m_car = "racer04";
    }
    m_unk0x08 = p_unk;
    m_unk0x0c = 0;
}

class CUnk0x004abed0 {
public:
    void Unk0x004abed0(IniSection* p_section, bool p_use);

    float m_red;      // 0x00
    float m_green;    // 0x04
    float m_blue;     // 0x08
    float m_alpha;    // 0x0c
    bool m_used;      // 0x10
    bool m_overLight; // 0x11
    float m_value;    // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004abed0
void CUnk0x004abed0::Unk0x004abed0(IniSection* p_section, bool p_use)
{
    CUnk0x004dd880* color = reinterpret_cast<CUnk0x004dd880*>(
        reinterpret_cast<CDaviSettingCategory*>(p_section)->Unk0x004dca10("MorphColorRGB", "255, 255, 255"));
    m_red = color->Unk0x004dd880(0) * (1.0f / 255.0f);
    m_green = color->Unk0x004dd880(1) * (1.0f / 255.0f);
    m_blue = color->Unk0x004dd880(2) * (1.0f / 255.0f);
    m_alpha = 1.0f;
    m_used = p_section->GetBoolOrAdd(p_use ? "Use" : "MorphUsed", m_used);
    m_overLight = p_section->GetBoolOrAdd("MorphOverLightingAllowed", m_overLight);
    m_value = p_section->GetFloatOrAdd(p_use ? "CurrentValue" : "MorphCurrentValue", m_value);
}

class CUnk0x004aa1c0 {
public:
    void Unk0x004aa1c0(CDaviIniFile* p_file);

    bool m_useBatching; // 0x00
    bool m_useMerge;    // 0x01
    bool m_aggressive;  // 0x02
    bool m_debugMerge;  // 0x03
    bool m_renderSmart; // 0x04
    bool m_hide;        // 0x05
    bool m_separate;    // 0x06
    bool m_stripify;    // 0x07
    int m_combine;      // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004aa1c0
void CUnk0x004aa1c0::Unk0x004aa1c0(CDaviIniFile* p_file)
{
    IniSection* section = Section(p_file, "ChunkBatching");
    m_aggressive = section->GetBoolOrAdd("AggressiveMerge", m_aggressive);
    IniEntry* combine = section->FindOrAddInt("CombineChunks", m_combine);
    m_combine = reinterpret_cast<CDaviSettingInfo*>(combine)->Unk0x004dd850().ToInt();
    if (m_combine <= 0 || m_combine > 100) {
        m_combine = 4;
        combine->SetValue(DaviString::Format("%d", 4));
    }
    m_hide = section->GetBoolOrAdd("HideBatches", m_hide);
    m_debugMerge = section->GetBoolOrAdd("DebugMerge", m_debugMerge);
    m_separate = section->GetBoolOrAdd("RenderBatchesSeparately", m_separate);
    m_renderSmart = section->GetBoolOrAdd("RenderSmart", m_renderSmart);
    m_useBatching = section->GetBoolOrAdd("UseBatching", m_useBatching);
    m_useMerge = section->GetBoolOrAdd("UseMerge", m_useMerge);
    m_stripify = section->GetBoolOrAdd("Stripify", m_stripify);
}

class CUnk0x00502b50 {
public:
    void Unk0x00502b50(CDaviIniDiskFile* p_file);

    bool m_recalcNormals; // 0x00
    bool m_lights; // 0x01
    bool m_particles; // 0x02
    bool m_morphing; // 0x03
    bool m_shadows; // 0x04
    bool m_physicsSkin; // 0x05
    bool m_dumpSG; // 0x06
    bool m_skipCulling; // 0x07
    bool m_cheapUpdate; // 0x08
    bool m_damageModel; // 0x09
    bool m_envMaps; // 0x0a
    bool m_surfaces; // 0x0b
    int m_scratchCount;      // 0x0c
    DaviString m_scratchIni; // 0x10
    float m_morphDelay;      // 0x14
};

// FUNCTION: KNIGHTRIDER 0x00502b50
void CUnk0x00502b50::Unk0x00502b50(CDaviIniDiskFile* p_file)
{
    IniSection* section = Section(p_file, "GlobalVehicleOptions");
    m_lights = section->GetBoolOrAdd("VehicleLights", m_lights);
    m_recalcNormals = section->GetBoolOrAdd("RecalcNormalsAfterDamage", m_recalcNormals);
    m_particles = section->GetBoolOrAdd("ParticleSystems", m_particles);
    m_morphing = section->GetBoolOrAdd("Morphing", m_morphing);
    m_morphDelay = section->GetFloatOrAdd("GlobalMorphDelay", m_morphDelay);
    m_damageModel = section->GetBoolOrAdd("m_UseDamageModel", m_damageModel);
    m_shadows = section->GetBoolOrAdd("Shadows", m_shadows);
    m_physicsSkin = section->GetBoolOrAdd("UsePhysicsSkin", m_physicsSkin);
    m_dumpSG = section->GetBoolOrAdd("DumpSG", m_dumpSG);
    m_skipCulling = section->GetBoolOrAdd("SkipCulling", m_skipCulling);
    m_cheapUpdate = section->GetBoolOrAdd("m_UseCheapNodeUpdate", m_cheapUpdate);
    m_envMaps = section->GetBoolOrAdd("UseTrackSpecificEnvMaps", m_envMaps);
    m_scratchCount = section->GetIntOrAdd("ScratchParticleSystemCount", m_scratchCount);
    m_scratchIni = section->GetString("ScratchParticleSystemIniFileName", m_scratchIni);
    m_surfaces = section->GetBoolOrAdd("SurfaceDetection", m_surfaces);
    p_file->Save();
}

// What the handler of collisions keeps about one of them.
struct CUnkCollisionData {
    struct CUnkCollisionOwner* m_owner; // 0x00
    float m_minImpulse;                 // 0x04
    float m_maxImpulse;                 // 0x08
    int m_unk0x0c;                      // 0x0c
    float m_minTime;                    // 0x10
    float m_multiplier;                 // 0x14
    bool m_useSections;                 // 0x18
    float m_frontLine;                  // 0x1c
    float m_backLine;                   // 0x20
    float m_frontFactor;                // 0x24
    float m_middleFactor;               // 0x28
    float m_backFactor;                 // 0x2c
};

struct CUnkCollisionSettings {
    char m_unk0x00[0x14];
    bool m_unk0x14; // 0x14
};

struct CUnkCollisionOwner {
    char m_unk0x00[8];
    bool m_unk0x08; // 0x08
    char m_unk0x09[0x63];
    CUnkCollisionSettings* m_unk0x6c; // 0x6c
};

class CUnkCollisionList {
public:
    void Unk0x0050c4e0(CUnkCollisionData* p_data);

    void* m_head;
};

class CUnk0x0050b5c0 {
public:
    void Unk0x0050b5c0(CDaviIniFile* p_file, int p_kind);

    int m_unk0x00;
    CUnkCollisionOwner* m_owner; // 0x04
    CUnkCollisionData m_data;    // 0x08
    CUnkCollisionList m_list;    // 0x38
    bool m_unk0x3c;              // 0x3c
    char m_unk0x3d[0x21f];
    float m_damageScale; // 0x25c
};

// FUNCTION: KNIGHTRIDER 0x0050b5c0
void CUnk0x0050b5c0::Unk0x0050b5c0(CDaviIniFile* p_file, int p_kind)
{
    IniSection* section = Section(p_file, "DamageRegistration");
    char key[] = "MaxDamage";
    float damage = section->GetFloatOrAdd(key, -1.0f);
    if (damage <= 0.0f) {
        damage = 10.0f;
    }
    char aiKey[] = "MaxAIDamage";
    float aiDamage = section->GetFloatOrAdd(aiKey, damage);
    if (aiDamage <= 0.0f) {
        aiDamage = damage;
    }
    if (p_kind == 3) {
        m_damageScale = g_unk0x0060e420 / aiDamage;
    }
    else {
        m_damageScale = g_unk0x0060e420 / damage;
    }
    float minImpulse = section->GetFloatOrAdd("MinImpulse", 0.0f);
    float maxImpulse = section->GetFloatOrAdd("MaxImpulse", 0.0f);
    float minTime = section->GetFloatOrAdd("MinTimeBetweenCollisions", 0.0f);
    m_data.m_multiplier = section->GetFloatOrAdd("DamageMultiplier", 0.1f);
    m_data.m_owner = m_owner;
    m_data.m_minImpulse = minImpulse;
    m_data.m_maxImpulse = maxImpulse;
    m_data.m_minTime = minTime;
    m_data.m_useSections = section->GetBoolOrAdd("UseDamageSection", false);
    if (m_data.m_useSections) {
        float frontLine = section->GetFloatOrAdd("FrontLine", 0.0f);
        float backLine = section->GetFloatOrAdd("BackLine", 0.0f);
        float frontFactor = section->GetFloatOrAdd("FrontDamageFactor", 1.0f);
        float middleFactor = section->GetFloatOrAdd("MiddleDamageFactor", 1.0f);
        m_data.m_backFactor = section->GetFloatOrAdd("BackDamageFactor", 1.0f);
        m_data.m_frontLine = frontLine;
        m_data.m_backLine = backLine;
        m_data.m_frontFactor = frontFactor;
        m_data.m_middleFactor = middleFactor;
    }
    m_list.Unk0x0050c4e0(&m_data);
    m_unk0x3c = m_owner->m_unk0x08 || m_owner->m_unk0x6c->m_unk0x14;
}

#pragma auto_inline(off)

// Keeps a copy of the data, member by member.
// FUNCTION: KNIGHTRIDER 0x0050c4e0
void CUnkCollisionList::Unk0x0050c4e0(CUnkCollisionData* p_data)
{
    CUnkCollisionData* data = reinterpret_cast<CUnkCollisionData*>(reinterpret_cast<char*>(this) + 0x1e0);
    data->m_owner = p_data->m_owner;
    data->m_minImpulse = p_data->m_minImpulse;
    data->m_maxImpulse = p_data->m_maxImpulse;
    data->m_unk0x0c = p_data->m_unk0x0c;
    data->m_minTime = p_data->m_minTime;
    data->m_multiplier = p_data->m_multiplier;
    data->m_useSections = p_data->m_useSections;
    data->m_frontLine = p_data->m_frontLine;
    data->m_backLine = p_data->m_backLine;
    data->m_frontFactor = p_data->m_frontFactor;
    data->m_middleFactor = p_data->m_middleFactor;
    data->m_backFactor = p_data->m_backFactor;
}
