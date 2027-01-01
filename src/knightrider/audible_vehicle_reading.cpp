// Makes the sounds of a vehicle: reads which of them are on, and has each of them read its own settings. CAudibleVehicle and
// CDaviSoundProperty are the game's names (from its RTTI), the others are ours.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

int Unk0x00484500(); // trivial_methods.cpp: the application

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: a path
};

struct CUnkSkidOwner;

class CUnk0x004fefe0 {
public:
    void Unk0x004fefe0(CDaviIniFile* p_file, CUnkSkidOwner* p_owner); // sound_settings.cpp
};

class CUnkImpactSounds {
public:
    bool Unk0x004fc320(CDaviSettingList* p_file, void* p_unk); // threshold_settings.cpp
};

class CUnkVehicleSounds {
public:
    bool Unk0x004fc430(CDaviSettingList* p_file, void** p_owner); // sound_and_pad_settings.cpp
};

// The object that stands for the vehicle, as CUnkVehicleProxy of audible_vehicle.h.
struct CUnkVehicleProxy {
    void* m_table;
    int m_refs;      // 0x04
    void* m_vehicle; // 0x08
};

struct CUnkVehiclePointer {
    void* Get() const { return !m_proxy ? 0 : m_proxy->m_vehicle; }

    CUnkVehicleProxy* m_proxy; // 0x00
};

// What the sounds below have in common: the game's CDaviSoundProperty. Its table has nine functions (data/classes.tsv).
class CUnkSoundTable {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
};

// The sounds that read their settings with the function at 0x24 of their table.
class CUnkReadingSound : public CUnkSoundTable {
public:
    virtual void V24(CDaviIniFile* p_file, void** p_owner);
};

class CUnkEngineSoundTable : public CUnkSoundTable {
public:
    virtual void V24(CDaviSettingList* p_file, void* p_vehicle, void** p_owner); // 0x004fd3b0
    virtual void V28(CDaviIniFile* p_file, void* p_vehicle, void** p_owner);     // 0x004fda90
};

// audible_vehicle.h describes all members.
class CAudibleVehicle {
public:
    void Unk0x004fbc30(CDaviSettingList* p_file, void** p_owner); // vtable+0x00

    void* m_table;
    bool m_heard;                 // 0x04
    CUnkVehiclePointer m_vehicle; // 0x08
    char m_unk0x0c[0x38 - 0x0c];
    bool m_grouped; // 0x38
    char m_unk0x39[0x3c - 0x39];
    char m_engine[0x38]; // 0x3c
    bool m_engineLoaded; // 0x74
    char m_unk0x75[0xfc - 0x75];
    DaviString m_name; // 0xfc
    void* m_owner;     // 0x100
    char m_skid[0x08]; // 0x104
    bool m_skidLoaded; // 0x10c
    char m_unk0x10d[0x12c - 0x10d];
    char m_horn[0x18]; // 0x12c
    bool m_hornLoaded; // 0x144
    char m_unk0x145[0x148 - 0x145];
    char m_fire[0x28]; // 0x148
    bool m_fireLoaded; // 0x170
    char m_unk0x171[0x174 - 0x171];
    char m_turbo[0x1c]; // 0x174
    bool m_turboLoaded; // 0x190
    char m_unk0x191[0x19c - 0x191];
    bool m_hasDamage; // 0x19c
    bool m_hasRoad;   // 0x19d
    bool m_hasEngine; // 0x19e
    bool m_hasSkid;   // 0x19f
    bool m_hasHorn;   // 0x1a0
    bool m_unk0x1a1;  // 0x1a1
    bool m_hasFire;   // 0x1a2
    bool m_hasTurbo;  // 0x1a3
};

// Reads the section "General". For each kind of sound it says whether the vehicle has it, and names the file with its
// settings in the folder "Sound". When one of these files does not give all its sounds, the kinds after it are not read,
// those before it stay loaded, the settings are not saved and m_heard keeps its value.
// With "UseNewCarEngineModel" the file of the engine is not read here: only its path and the owner are kept.
// The original calls the engine, the horn, the fire and the turbo through their tables although they are members, hence the
// casts to a class with a table. The damage, the road and the skid are direct calls.
// FUNCTION: KNIGHTRIDER 0x004fbc30
void CAudibleVehicle::Unk0x004fbc30(CDaviSettingList* p_file, void** p_owner)
{
    DaviString folder("Sound");
    DaviString name;
    DaviString path;
    CDaviSettingCategory* settings = p_file->Unk0x004dc210("General");
    IniSection* general = reinterpret_cast<IniSection*>(settings);

    m_hasDamage = general->GetBoolOrAdd("DamageSoundEnabled", true);
    if (m_hasDamage) {
        name = settings->Unk0x004dca10("DamageSettings", "DamageSettings.ini")->Unk0x004dd850();
        path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(name, folder);
        if (!reinterpret_cast<CUnkImpactSounds*>(this)->Unk0x004fc320(
                reinterpret_cast<CDaviSettingList*>(CDaviIniFileSystem::Default()->Open(path)), p_owner)) {
            return;
        }
    }
    m_hasRoad = general->GetBoolOrAdd("ParticleSoundEnabled", true);
    if (m_hasRoad) {
        name = settings->Unk0x004dca10("ParticlesSettings", "ParticlesSettings.ini")->Unk0x004dd850();
        path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(name, folder);
        if (!reinterpret_cast<CUnkVehicleSounds*>(this)->Unk0x004fc430(
                reinterpret_cast<CDaviSettingList*>(CDaviIniFileSystem::Default()->Open(path)), p_owner)) {
            return;
        }
    }
    m_grouped = general->GetBoolOrAdd("UseNewCarEngineModel", false);
    m_hasEngine = general->GetBoolOrAdd("EngineSoundEnabled", true);
    if (m_hasEngine) {
        if (m_grouped) {
            name = settings->Unk0x004dca10("EngineSettings", "DefCarSound.ini")->Unk0x004dd850();
            m_name = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(name, folder);
            m_owner = *p_owner;
        }
        else {
            name = settings->Unk0x004dca10("EngineSettings", "EngineSettings.ini")->Unk0x004dd850();
            path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(name, folder);
            reinterpret_cast<CUnkEngineSoundTable*>(m_engine)->V28(
                CDaviIniFileSystem::Default()->Open(path), m_vehicle.Get(), p_owner);
            if (!m_engineLoaded) {
                return;
            }
        }
    }
    m_hasSkid = general->GetBoolOrAdd("SkidSoundEnabled", true);
    if (m_hasSkid) {
        name = settings->Unk0x004dca10("SkidSettings", "SkidSettings.ini")->Unk0x004dd850();
        path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(name, folder);
        reinterpret_cast<CUnk0x004fefe0*>(m_skid)->Unk0x004fefe0(
            CDaviIniFileSystem::Default()->Open(path), reinterpret_cast<CUnkSkidOwner*>(p_owner));
        if (!m_skidLoaded) {
            return;
        }
    }
    m_hasHorn = general->GetBoolOrAdd("HornSoundEnabled", true);
    if (m_hasHorn) {
        name = settings->Unk0x004dca10("HornSettings", "HornSettings.ini")->Unk0x004dd850();
        path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(name, folder);
        reinterpret_cast<CUnkReadingSound*>(m_horn)->V24(CDaviIniFileSystem::Default()->Open(path), p_owner);
        if (!m_hornLoaded) {
            return;
        }
    }
    m_hasFire = general->GetBoolOrAdd("EngineOnFireSoundEnabled", true);
    if (m_hasFire) {
        name = settings->Unk0x004dca10("EngineOnFireSettings", "EngineOnFireSettings.ini")->Unk0x004dd850();
        path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(name, folder);
        reinterpret_cast<CUnkReadingSound*>(m_fire)->V24(CDaviIniFileSystem::Default()->Open(path), p_owner);
        if (!m_fireLoaded) {
            return;
        }
    }
    m_hasTurbo = general->GetBoolOrAdd("TurboSoundEnabled", true);
    if (m_hasTurbo) {
        name = settings->Unk0x004dca10("TurboSettings", "TurboSettings.ini")->Unk0x004dd850();
        path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(name, folder);
        reinterpret_cast<CUnkReadingSound*>(m_turbo)->V24(CDaviIniFileSystem::Default()->Open(path), p_owner);
        if (!m_turboLoaded) {
            return;
        }
    }
    reinterpret_cast<CDaviIniDiskFile*>(p_file)->Save();
    m_heard = true;
}
