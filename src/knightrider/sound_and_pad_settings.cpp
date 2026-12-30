// Functions that read sounds, launch pads and a type from the settings. CAudibleVehicleHorn and
// CAudibleVehicleTurbo are the game's names (from its RTTI); names with Unk in them, the members and the functions
// are ours.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

// The empty string of the type reader.
// GLOBAL: KNIGHTRIDER 0x00610d8c
extern const char g_unk0x00610d8c[] = "";

struct CUnkEventId {
    int m_id;

    CUnkEventId() {}
    CUnkEventId(const CUnkEventId& p_other) : m_id(p_other.m_id) {}
};

class CUnkScriptSpeaker {
public:
    CUnkScriptSpeaker();
    CUnkEventId Unk0x004e8500(const DaviString& p_name, void* p_owner);

    char m_unk0x00[0x50];
};

extern CUnkScriptSpeaker* g_unk0x0065bbf0;

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004e8500
CUnkEventId CUnkScriptSpeaker::Unk0x004e8500(const DaviString& p_name, void* p_owner)
{
    return CUnkEventId();
}
#pragma auto_inline(on)

inline CUnkScriptSpeaker* ScriptSpeaker()
{
    if (!g_unk0x0065bbf0) {
        g_unk0x0065bbf0 = new CUnkScriptSpeaker;
    }
    return g_unk0x0065bbf0;
}

class CAudibleVehicleHorn {
public:
    void Unk0x004fedc0(CDaviSettingList* p_file, void** p_owner);

    char m_unk0x00[0x14];
    int m_sound;   // 0x14
    bool m_loaded; // 0x18
};

// Does not match yet: the original keeps the temporaries in a frame of its own.
// FUNCTION: KNIGHTRIDER 0x004fedc0
void CAudibleVehicleHorn::Unk0x004fedc0(CDaviSettingList* p_file, void** p_owner)
{
    CUnkScriptSpeaker* speaker = ScriptSpeaker();
    m_sound = speaker->Unk0x004e8500(
        p_file->Unk0x004dc210("HornSound")->Unk0x004dca10("Horn", "")->Unk0x004dd850(), *p_owner).m_id;
    if (m_sound != -1) {
        m_loaded = true;
        reinterpret_cast<CDaviIniDiskFile*>(p_file)->Save();
    }
}

struct CUnkSoundHandle {
    int m_sound;

    CUnkSoundHandle() {}
    CUnkSoundHandle(const CUnkSoundHandle& p_other) : m_sound(p_other.m_sound) {}
};

class CUnk0x004d2870 {
public:
    CUnkSoundHandle Unk0x004d2ba0(const DaviString& p_name, void* p_owner, int p_unk);
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

class CAudibleVehicleTurbo {
public:
    void Unk0x004ff270(CDaviSettingList* p_file, void** p_owner);

    char m_unk0x00[0x14];
    int m_igniting;  // 0x14
    int m_streaming; // 0x18
    bool m_loaded;   // 0x1c
};

// Does not match yet: the original keeps the sound bank and the owner in other registers.
// FUNCTION: KNIGHTRIDER 0x004ff270
void CAudibleVehicleTurbo::Unk0x004ff270(CDaviSettingList* p_file, void** p_owner)
{
    CDaviSettingCategory* sounds = p_file->Unk0x004dc210("Sounds");
    m_igniting = g_unk0x0065b5f4
                     ->Unk0x004d2ba0(sounds->Unk0x004dca10("Igniting", "")->Unk0x004dd850(), *p_owner, 0)
                     .m_sound;
    if (m_igniting != -1) {
        m_streaming = g_unk0x0065b5f4
                          ->Unk0x004d2ba0(sounds->Unk0x004dca10("Streaming", "")->Unk0x004dd850(), *p_owner, 0)
                          .m_sound;
        if (m_streaming != -1) {
            m_loaded = true;
            reinterpret_cast<CDaviIniDiskFile*>(p_file)->Save();
        }
    }
}

DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default);

inline bool IsNoType(const DaviString& p_type)
{
    if (!_strcmpi(p_type.Text(), g_unk0x00610d8c) || !_strcmpi(p_type.Text(), "none")) {
        return true;
    }
    return false;
}

// Reads the type from the settings, or asks the object for it when there is no file.
// FUNCTION: KNIGHTRIDER 0x00514990
bool Unk0x00514990(void* p_object, CDaviSettingList* p_file, DaviString& p_type)
{
    if (!p_file) {
        p_type = Unk0x0048e3d0(p_object, "General", "Type", g_unk0x00610d8c);
    }
    else {
        p_type = p_file->Unk0x004dc210("General")->Unk0x004dca10("Type", g_unk0x00610d8c)->Unk0x004dd850();
    }
    return !IsNoType(p_type);
}

class CUnkCloner;

class CUnkCopyHolder {
public:
    void Unk0x004f1420(CUnkCloner* p_source, int p_unk); // leaf_methods_four.cpp
};

class CUnkLaunchPads {
public:
    void Unk0x004f64e0(void* p_unk, CDaviIniFile* p_file);
    void Unk0x004f6590(IniSection* p_section, void* p_unk);

    char m_unk0x00[0x10];
    int m_unk0x10;
    CUnkCloner* m_unk0x14;
    char m_unk0x18[0xa4 - 0x18];
    CUnkCopyHolder** m_pads; // 0xa4
    int m_count;            // 0xa8
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004f6590
void CUnkLaunchPads::Unk0x004f6590(IniSection* p_section, void* p_unk)
{
}
#pragma auto_inline(on)

// Reads the launch pads until more than ten numbers in a row or in all are missing.
// FUNCTION: KNIGHTRIDER 0x004f64e0
void CUnkLaunchPads::Unk0x004f64e0(void* p_unk, CDaviIniFile* p_file)
{
    int missing = 0;
    for (int i = 0; i < 100; i++) {
        DaviString name = DaviString::Format("LaunchPad%d", i);
        IniSection* section = p_file->FindSection(name.Text());
        if (section) {
            Unk0x004f6590(section, p_unk);
        }
        else if (++missing > 10) {
            break;
        }
    }
    if (!m_count) {
        Unk0x004f6590(0, p_unk);
    }
    for (int j = 0; j < m_count; j++) {
        m_pads[j]->Unk0x004f1420(m_unk0x14, m_unk0x10);
    }
}

// Looks the sounds of a vehicle up by their keys. The class name is not known.
class CUnkVehicleSounds {
public:
    CUnkEventId Unk0x004fc4e0(CDaviSettingCategory* p_category, const DaviString& p_key, void** p_owner);
    CUnkSoundHandle Unk0x004fc560(CDaviSettingCategory* p_category, const DaviString& p_key, void** p_owner);
    bool Unk0x004fc430(CDaviSettingList* p_file, void** p_owner);

    char m_unk0x00[0x24];
    int m_water; // 0x24
    int m_dust;  // 0x28
};

// auto_inline is off so that the caller below calls this method, as the original does.
#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004fc4e0
CUnkEventId CUnkVehicleSounds::Unk0x004fc4e0(
    CDaviSettingCategory* p_category, const DaviString& p_key, void** p_owner)
{
    CUnkEventId sound;
    sound.m_id = -1;
    CDaviSettingInfo* info = reinterpret_cast<CDaviSettingInfo*>(
        reinterpret_cast<IniSection*>(p_category)->FindEntry(p_key.Text()));
    if (info) {
        CUnkScriptSpeaker* speaker = ScriptSpeaker();
        sound = speaker->Unk0x004e8500(info->Unk0x004dd850(), *p_owner);
    }
    return sound;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004fc560
CUnkSoundHandle CUnkVehicleSounds::Unk0x004fc560(
    CDaviSettingCategory* p_category, const DaviString& p_key, void** p_owner)
{
    CUnkSoundHandle sound;
    sound.m_sound = -1;
    CDaviSettingInfo* info = reinterpret_cast<CDaviSettingInfo*>(
        reinterpret_cast<IniSection*>(p_category)->FindEntry(p_key.Text()));
    if (info) {
        CUnk0x004d2870* bank = g_unk0x0065b5f4;
        sound = bank->Unk0x004d2ba0(info->Unk0x004dd850(), *p_owner, 0);
    }
    return sound;
}

// FUNCTION: KNIGHTRIDER 0x004fc430
bool CUnkVehicleSounds::Unk0x004fc430(CDaviSettingList* p_file, void** p_owner)
{
    CDaviSettingCategory* general = p_file->Unk0x004dc210("General");
    int dust = Unk0x004fc4e0(general, "Dust", p_owner).m_id;
    if (dust == -1) {
        return false;
    }
    m_dust = dust;
    int water = Unk0x004fc4e0(general, "Water", p_owner).m_id;
    if (water == -1) {
        return false;
    }
    m_water = water;
    return true;
}

