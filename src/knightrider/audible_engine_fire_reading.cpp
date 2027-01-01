// Reading the sounds of a burning engine from the settings. CAudibleVehicleEngineOnFire is the game's name (from its
// RTTI); the other names are ours.

#include "audible_vehicle.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

struct CUnkEventId {
    int m_id;

    CUnkEventId() {}
    CUnkEventId(const CUnkEventId& p_other) : m_id(p_other.m_id) {}
};

class CUnkScriptSpeaker {
public:
    CUnkScriptSpeaker();                                             // mission_compiler.cpp
    CUnkEventId Unk0x004e8500(const DaviString& p_name, void* p_owner); // medium_passers.cpp

    char m_unk0x00[0x50];
};

extern CUnkScriptSpeaker* g_unk0x0065bbf0; // mission_compiler.cpp

inline CUnkScriptSpeaker* ScriptSpeaker()
{
    if (!g_unk0x0065bbf0) {
        g_unk0x0065bbf0 = new CUnkScriptSpeaker;
    }
    return g_unk0x0065bbf0;
}

__forceinline void CUnkFireSteps::Add(const CUnkFireStep& p_item)
{
    if (m_count + 1 > m_capacity) {
        int extra = 1;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        if (capacity > 0xaaaaaaa) {
            capacity = 0xaaaaaaa;
        }
        CUnkFireStep* items = (CUnkFireStep*) operator new(capacity * sizeof(CUnkFireStep));
        CopyItems(m_items, m_items + m_count, items);
        operator delete(m_items);
        m_items = items;
        m_capacity = capacity;
    }
    new (m_items + m_count) CUnkFireStep(p_item);
    m_count++;
}

// The section "EngineOnFireSteps" names a section for each step. A step without its sound ends the reading, and then
// the whole does not count as loaded.
// FUNCTION: KNIGHTRIDER 0x004fe940
void CAudibleVehicleEngineOnFire::Unk0x004fe940(CDaviSettingList* p_file, void** p_owner)
{
    CDaviSettingCategory* steps = p_file->Unk0x004dc210("EngineOnFireSteps");
    unsigned int count = reinterpret_cast<IniSection*>(steps)->GetIntOrAdd(
        "COUNT", reinterpret_cast<IniSection*>(steps)->m_entries.Count());
    for (unsigned int i = 0; i < count; i++) {
        DaviString name = steps->Unk0x004dca10(DaviString::Format("%d", i).Text(), "")->Unk0x004dd850();
        CDaviSettingCategory* step = p_file->Unk0x004dc210(name.Text());
        CUnkScriptSpeaker* speaker = ScriptSpeaker();
        CUnkEventId sound = speaker->Unk0x004e8500(step->Unk0x004dca10("Sound", "")->Unk0x004dd850(), *p_owner);
        if (sound.m_id == -1) {
            return;
        }
        m_steps.Add(CUnkFireStep(sound, reinterpret_cast<IniSection*>(step)->GetFloatOrAdd("MinimalDamage", 1.0f),
                                 reinterpret_cast<IniSection*>(step)->GetFloatOrAdd("Volume", 100.0f)));
    }
    m_loaded = true;
    reinterpret_cast<CDaviIniDiskFile*>(p_file)->Save();
}
