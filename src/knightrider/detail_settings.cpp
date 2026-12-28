// The settings of UpdateStateSettings.ini: how far away things are still updated, and from which level of detail on.
// The names of the classes, the members and the functions are ours, the settings are the game's.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

int Unk0x00516230(const char* p_level);

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder);
};

class CUnkDetailVehicle {
public:
    char m_unk0x00[0x08];
    CUnk0x004844c0* m_unk0x08; // 0x08
};

// A distance and its square.
struct CUnkDistance {
    void Update() { m_square = m_value * m_value; }

    float m_value;  // 0x00
    float m_square; // 0x04
};

class CUnkDetailBase {
public:
    CUnkDetailBase() : m_unk0x04(0) {}
    virtual ~CUnkDetailBase();

    int m_unk0x04; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00615394
class CUnkDetailSettings : public CUnkDetailBase {
public:
    CUnkDetailSettings(CUnkDetailVehicle* p_vehicle);

    CUnkDistance m_low;    // 0x08
    CUnkDistance m_medium; // 0x10
    CUnkDistance m_high;   // 0x18
    CUnkDistance m_max;    // 0x20
    int m_lighting;        // 0x28: from which level each thing is on
    int m_skidMarkNew;     // 0x2c
    int m_skidMarkExisting; // 0x30
    int m_shadow;          // 0x34
    int m_effects;         // 0x38
    int m_driver;          // 0x3c
    int m_updateLights;    // 0x40
    int m_updateWheels;    // 0x44
    int m_updateDriver;    // 0x48
};

#define SETTING(section, key, value) reinterpret_cast<CDaviSettingInfo*>(section->FindOrAddFloat(key, value, 2))
#define LEVEL(key, value) Unk0x00516230(section->Unk0x004dca10(key, value)->Unk0x004dd850().Text())

// FUNCTION: KNIGHTRIDER 0x005162c0
CUnkDetailSettings::CUnkDetailSettings(CUnkDetailVehicle* p_vehicle)
{
    CDaviIniFileSystem* system = CDaviIniFileSystem::Default();
    DaviString path = p_vehicle->m_unk0x08->Unk0x004844c0("UpdateStateSettings.ini", "vehicle");
    CDaviIniFile* file = system->Open(path);
    IniSection* distances =
        reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210("distances"));
    SETTING(distances, "Min", 0.0f)->Unk0x004dd850().ToFloat();
    m_low.m_value = SETTING(distances, "Low", 125.0f)->Unk0x004dd850().ToFloat();
    m_low.Update();
    m_medium.m_value = SETTING(distances, "Medium", 300.0f)->Unk0x004dd850().ToFloat();
    m_medium.Update();
    m_high.m_value = SETTING(distances, "High", 450.0f)->Unk0x004dd850().ToFloat();
    m_high.Update();
    m_max.m_value = SETTING(distances, "Max", 600.0f)->Unk0x004dd850().ToFloat();
    m_max.Update();
    CDaviSettingCategory* section = reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210("switches");
    m_lighting = LEVEL("Lighting", "medium");
    m_skidMarkNew = LEVEL("SkidMarkNew", "medium");
    m_skidMarkExisting = LEVEL("SkidMarkExisting", "medium");
    m_shadow = LEVEL("Shadow", "low");
    m_effects = LEVEL("Effects", "low");
    m_driver = LEVEL("Driver", "low");
    m_updateLights = LEVEL("UpdateLights", "medium");
    m_updateWheels = LEVEL("UpdateWheels", "low");
    m_updateDriver = LEVEL("UpdateDriver", "medium");
    reinterpret_cast<CDaviIniDiskFile*>(file)->Save();
}

// Which level of detail a setting names: 1 to 5, and 0 for an unknown word.
#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00516230
int Unk0x00516230(const char* p_level)
{
    if (strcmpi(p_level, "min") == 0) {
        return 1;
    }
    if (strcmpi(p_level, "low") == 0) {
        return 2;
    }
    if (strcmpi(p_level, "medium") == 0) {
        return 3;
    }
    if (strcmpi(p_level, "high") == 0) {
        return 4;
    }
    return strcmpi(p_level, "max") == 0 ? 5 : 0;
}
#pragma auto_inline(on)
