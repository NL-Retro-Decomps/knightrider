// Methods that make a few calls in a row, or replace a member and pass it on. The class names that come from the
// program's type information are the game's; the CUnk names and all names of methods and members are ours.

#include <string.h>

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "effect_fader.h"
#include "ini_file.h"
#include "davi_setting.h"

int Unk0x00484500(); // trivial_methods.cpp

// A counted pointer to an object of NetImmerse.
struct CUnkNodePtr {
    void operator=(CUnkCountedNode* p_node)
    {
        if (p_node) {
            p_node->m_refs++;
        }
        if (m_node) {
            m_node->Release();
        }
        m_node = p_node;
    }

    CUnkCountedNode* m_node;
};

struct CUnkAgeingTime;
struct CUnkStep0x04;

class CUnkAgeingTrail {
public:
    void Unk0x004f7e00(const CUnkAgeingTime* p_time, int p_unk); // ageing_points.cpp
};

class CUnkRepeating {
public:
    void Unk0x004f7ef0(int p_value, CUnkStep0x04* p_step); // leaf_methods_three.cpp
};

class CUnkTrailStep {
public:
    void Unk0x004f7dd0(int p_time, int p_unk);
    void Unk0x004f8080();
};

// FUNCTION: KNIGHTRIDER 0x004f7dd0
void CUnkTrailStep::Unk0x004f7dd0(int p_time, int p_unk)
{
    reinterpret_cast<CUnkAgeingTrail*>(this)->Unk0x004f7e00(reinterpret_cast<const CUnkAgeingTime*>(p_time), p_unk);
    reinterpret_cast<CUnkRepeating*>(this)->Unk0x004f7ef0(p_time, reinterpret_cast<CUnkStep0x04*>(p_unk));
    Unk0x004f8080();
}

class CVehicle;
struct CUnkWorldOfEntries;
CVehicle* Unk0x0051e170(void* p_object, CUnkWorldOfEntries* p_world); // vehicle_forwards.cpp

class CUnkNumberedList {
public:
    void Unk0x0051e2a0(int p_number); // numbered_list_add.cpp
};

struct CUnkSeenOwner {
    char m_unk0x00[0xdc];
    char* m_unk0xdc;
};

class CUnk0x0051e1b0 {
public:
    void Unk0x0051e1b0(int p_object);
    static CVehicle* Find(CUnkWorldOfEntries* p_world, void* p_object) { return Unk0x0051e170(p_object, p_world); }

    int m_unk0x00;
    CUnkSeenOwner* m_owner; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x0051e1b0
void CUnk0x0051e1b0::Unk0x0051e1b0(int p_object)
{
    CVehicle* vehicle = Find(*reinterpret_cast<CUnkWorldOfEntries**>(m_owner->m_unk0xdc + 8), reinterpret_cast<void*>(p_object));
    if (vehicle) {
        reinterpret_cast<CUnkNumberedList*>(this)->Unk0x0051e2a0(reinterpret_cast<int>(vehicle));
    }
}

class CUnk0x004f6ca0 {
public:
    void Unk0x004f6ca0(void* p_unk, CDaviIniFile* p_file); // effect_settings.cpp
};

class CUnkParticleSettings {
public:
    void Unk0x004f6a00(CDaviIniFile* p_file, void* p_unk); // particle_animation_settings.cpp
};

class CUnkLaunchPads {
public:
    void Unk0x004f64e0(void* p_unk, CDaviIniFile* p_file); // sound_and_pad_settings.cpp
};

class CUnkParticleColors {
public:
    void Unk0x004f6e10(void* p_unk, CDaviIniFile* p_settings); // particle_color_settings.cpp
};

class CUnkJitterOwner {
public:
    void Unk0x004f6ed0(int p_unused, CDaviIniFile* p_file); // leaf_methods_three.cpp
};

class CEffectParticleSystemSettings {
public:
    void Unk0x004f7280(int p_unk, CDaviIniFile* p_file); // effect_updates.cpp
};

class CUnkGoalHolder {
public:
    void Unk0x004f7040(int p_unused, int p_name); // leaf_methods_three.cpp
};

class CUnkParticleReader {
public:
    void Unk0x004f72b0(void* p_unk, CDaviIniFile* p_file, int p_last);
    void Unk0x004f7090(void* p_unk, CDaviIniFile* p_file, int p_last);
};

// Reads the settings of a particle system, one group after the other.
// FUNCTION: KNIGHTRIDER 0x004f72b0
void CUnkParticleReader::Unk0x004f72b0(void* p_unk, CDaviIniFile* p_file, int p_last)
{
    reinterpret_cast<CUnk0x004f6ca0*>(this)->Unk0x004f6ca0(p_unk, p_file);
    reinterpret_cast<CUnkParticleSettings*>(this)->Unk0x004f6a00(reinterpret_cast<CDaviIniFile*>(p_unk), p_file);
    reinterpret_cast<CUnkLaunchPads*>(this)->Unk0x004f64e0(p_unk, p_file);
    reinterpret_cast<CUnkParticleColors*>(this)->Unk0x004f6e10(p_unk, p_file);
    reinterpret_cast<CUnkJitterOwner*>(this)->Unk0x004f6ed0(reinterpret_cast<int>(p_unk), p_file);
    reinterpret_cast<CEffectParticleSystemSettings*>(this)->Unk0x004f7280(reinterpret_cast<int>(p_unk), p_file);
    Unk0x004f7090(p_unk, p_file, p_last);
    reinterpret_cast<CUnkGoalHolder*>(this)->Unk0x004f7040(reinterpret_cast<int>(p_unk), reinterpret_cast<int>(p_file));
}

class CUnkShapeShower {
public:
    void Unk0x00516050(int p_index); // lookups_and_marks.cpp
};

class CAICheapTrafficVehicleUpdateState {
public:
    virtual void Unk0x00();
    virtual bool Unk0x04(int p_unk0, int p_unk1);
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual int Unk0x10(int p_unk);

    bool Unk0x00516140(int p_unk0, int p_unk1);

    char m_unk0x04[0x24 - 0x04];
    float m_distance; // 0x24
    int m_unk0x28;
    float m_shownDistance; // 0x2c
    int m_shownFor;        // 0x30
};

// Does nothing until the distance is known.
// FUNCTION: KNIGHTRIDER 0x00516140
bool CAICheapTrafficVehicleUpdateState::Unk0x00516140(int p_unk0, int p_unk1)
{
    if (m_distance == -1.0f) {
        return false;
    }
    if (m_shownDistance != m_distance || m_shownFor != p_unk1) {
        reinterpret_cast<CUnkShapeShower*>(this)->Unk0x00516050(Unk0x10(p_unk1));
    }
    bool result = Unk0x04(p_unk0, p_unk1);
    m_shownFor = p_unk1;
    m_shownDistance = m_distance;
    return result;
}

class CUnkHandbrake {
public:
    bool Unk0x00519b90(CDaviIniFile* p_file); // target_settings.cpp
};

class CAIVehicleDriver {
public:
    void Unk0x00519eb0();                         // small_passers.cpp
    void Unk0x0051a140(const DaviString& p_name); // ai_driver_settings.cpp
};

// The same object as CAIVehicleDriver: its vtable 0x006154c4 has 0x00519eb0 at 0x54 and 0x00519ee0 at 0x5c, and
// ai_vehicle_driver.h has the handbrake at 0x148 too.
class CUnkDriverSettings {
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
    virtual CDaviIniDiskFile* Unk0x5c();

    void Unk0x00519e70(const DaviString& p_name);

    char m_unk0x04[0x108 - 0x04];
    bool m_loaded; // 0x108
    char m_unk0x109[0x148 - 0x109];
    CUnkHandbrake m_handbrake; // 0x148
};

// FUNCTION: KNIGHTRIDER 0x00519e70
void CUnkDriverSettings::Unk0x00519e70(const DaviString& p_name)
{
    Unk0x54();
    reinterpret_cast<CAIVehicleDriver*>(this)->Unk0x0051a140(p_name);
    m_handbrake.Unk0x00519b90(Unk0x5c());
    Unk0x5c()->Save();
    m_loaded = true;
}

class CUnkDriverLimits {
public:
    void Unk0x0051eb30(CDaviSettingCategory* p_category); // driver_settings.cpp
};

class CUnkCharacter {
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

    void Unk0x0051e4b0();

    char m_unk0x04[0x174 - 0x04];
    int m_difficulty;          // 0x174
    CUnkDriverLimits m_limits; // 0x178
};

// Reads the limits for the difficulty of the game.
// FUNCTION: KNIGHTRIDER 0x0051e4b0
void CUnkCharacter::Unk0x0051e4b0()
{
    reinterpret_cast<CAIVehicleDriver*>(this)->Unk0x00519eb0();
    DaviString name = DaviString::Format("CatchupDifficulty%d", m_difficulty);
    m_limits.Unk0x0051eb30(Unk0x5c()->Unk0x004dc210(name.Text()));
}

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
};

bool Unk0x004f0660(CUnkCountedNode* p_node, bool p_copy); // effect_fade_steps.cpp

// FUNCTION: KNIGHTRIDER 0x004f0600
void CUnkEffectFader::Unk0x004f0600(CDaviGameState* p_node, CDaviIniFile* p_file)
{
    m_node = reinterpret_cast<CUnkCountedNode*>(p_node);
    Unk0x004f05d0(p_file);
    if (m_enabled) {
        Unk0x004f0660(m_node.Get(), false);
        reinterpret_cast<CUnkSceneNodeTimer*>(m_node.Get())->Unk0x0056b1f0();
    }
}

struct CUnkThreeWords {
    int m_values[3];
};

struct CUnkLitLevel;
class NiDirectionalLight;

// The lighting of a vehicle, as far as it is needed here; vehicle_lighting.h has all of it.
class CVehicleLighting {
public:
    void Unk0x00511070(CUnkLitLevel* p_level);
    NiDirectionalLight* Unk0x00510a50(CUnkLitLevel* p_level); // vehicle_lighting_construction.cpp

    char m_unk0x00[0x0c];
    bool m_first; // 0x0c
    bool m_looks; // 0x0d
    char m_unk0x0e[0x1c - 0x0e];
    CUnkNodePtr m_light; // 0x1c
    char m_unk0x20[0x38 - 0x20];
    CUnkThreeWords m_colour; // 0x38
};

// FUNCTION: KNIGHTRIDER 0x00511070
void CVehicleLighting::Unk0x00511070(CUnkLitLevel* p_level)
{
    m_light = reinterpret_cast<CUnkCountedNode*>(Unk0x00510a50(p_level));
    m_colour = *reinterpret_cast<CUnkThreeWords*>(reinterpret_cast<char*>(m_light.m_node) + 0x100);
    m_first = true;
    m_looks = true;
}

struct CUnkEventId {
    CUnkEventId() {}
    CUnkEventId(int p_id) : m_id(p_id) {}
    CUnkEventId(const CUnkEventId& p_other) : m_id(p_other.m_id) {}

    int m_id;
};

struct CUnkTextRecord;

struct CUnkSourceHandle {
    CUnkSourceHandle(int p_index) : m_index(p_index) {}

    int m_index;
};

class CUnkSources {
public:
    CUnkSourceHandle Unk0x004d2cf0(const CUnkTextRecord& p_record, int p_second, bool p_first);

    char m_unk0x00[0x1c];
    char** m_records; // 0x1c

    char* Item(int p_index) const { return m_records[p_index]; }
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // leaf_methods_five.cpp

class CUnk0x004e8470 {
public:
    void* Unk0x004e8470(const DaviString& p_name); // name_lookups.cpp
};

class CUnkScriptSpeaker {
public:
    CUnkEventId Unk0x004e8500(const DaviString& p_name, void* p_owner);
};

// Does not match yet: the original takes other registers for the row of records.
// FUNCTION: KNIGHTRIDER 0x004e8500
CUnkEventId CUnkScriptSpeaker::Unk0x004e8500(const DaviString& p_name, void* p_owner)
{
    int id = -1;
    int* event = static_cast<int*>(reinterpret_cast<CUnk0x004e8470*>(this)->Unk0x004e8470(p_name));
    if (event) {
        CUnkSources* sources = reinterpret_cast<CUnkSources*>(g_unk0x0065b5f4);
        const CUnkTextRecord& record = *reinterpret_cast<CUnkTextRecord*>(sources->Item(event[1]) + 4);
        id = sources->Unk0x004d2cf0(record, reinterpret_cast<int>(p_owner), false).m_index;
    }
    return CUnkEventId(id);
}

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // render_options.cpp
};

class CUnkLoadedFont;

class CUnkFontRows {
public:
    CUnkLoadedFont* Unk0x00486f70(const DaviString& p_name, void* p_application);
};

inline void LoadFont(char* p_application, const DaviString& p_name)
{
    reinterpret_cast<CUnkFontRows*>(p_application + 0xf0)->Unk0x00486f70(p_name, p_application);
}

struct CUnkPageRequest {
    char m_unk0x00[8];
    char* m_application; // 0x08
};

struct CUnkSettingRow {
    int m_unk0x00;
    CDaviSettingInfo** m_items; // 0x04
    int m_count;                // 0x08

    CDaviSettingInfo* Item(int p_index) const { return m_items[p_index]; }
};

class CUnkStatePage : public CDaviRC {
public:
    void Unk0x0049f0e0(int p_unk);
};

// Loads every font that the settings name.
// FUNCTION: KNIGHTRIDER 0x0049f0e0
void CUnkStatePage::Unk0x0049f0e0(int p_unk)
{
    CUnkPageRequest* request = reinterpret_cast<CUnkPageRequest*>(p_unk);
    CUnkSettingRow* fonts = reinterpret_cast<CUnkSettingRow*>(
        reinterpret_cast<CUnk0x00483ec0*>(request->m_application)->Unk0x00483ec0()->Unk0x004dc210("Fonts"));
    for (int i = 0; i < fonts->m_count; i++) {
        LoadFont(request->m_application, fonts->Item(i)->Unk0x004dd850());
    }
}

struct CUnkTriangleCorners;

class CUnkTriangleStore {
public:
    void Unk0x00601760(CUnkTriangleCorners& p_triangle, int p_unk); // shape_triangles.cpp
};

struct CUnkPointHolder {
    char m_unk0x00[8];
    float* m_points; // 0x08
};

struct CUnkSizedItem {
    char m_unk0x00[0x08];
    int* m_indices; // 0x08
    int m_size;     // 0x0c
    int m_unk0x10;
    CUnkPointHolder* m_holder; // 0x14
};

class CUnkSizeCounter {
public:
    void Unk0x00601630(CUnkSizedItem* p_item);

    char m_unk0x00[0x84];
    unsigned short m_used; // 0x84
};

// FUNCTION: KNIGHTRIDER 0x00601630
void CUnkSizeCounter::Unk0x00601630(CUnkSizedItem* p_item)
{
    int* index = p_item->m_indices;
    float* points = p_item->m_holder->m_points;
    for (int i = 0; i < p_item->m_size; i++) {
        if (m_used + 0x18 >= 0x200) {
            break;
        }
        reinterpret_cast<CUnkTriangleStore*>(this)->Unk0x00601760(
            *reinterpret_cast<CUnkTriangleCorners*>(points + *index * 3), 0);
        index++;
    }
}

int CompareMemory(const void* p_a, unsigned int p_sizeA, const void* p_b, unsigned int p_sizeB, int p_exact); // text_util.cpp

// In the first two, p_key is really the address of the name of the setting, a const char*: 0x0050fcf0 passes "General" and
// "Type". It is a number only because their callers (scene_node_texts.cpp, vehicle_wheel_objects.cpp) declare it so.
class CUnkTextPart {
public:
    bool Unk0x004dfed0(const char* p_section, unsigned int p_key, const char* p_word, int p_exact);
    bool Unk0x004dff40(const char* p_section, unsigned int p_key, const char* p_default, DaviString& p_part);
    // text_setting_finding.cpp: looks up a setting of a section
    bool Unk0x004dfa90(const char* p_section, const char* p_key, const char** p_start, int* p_count);
};

// Whether a setting has this value.
// FUNCTION: KNIGHTRIDER 0x004dfed0
bool CUnkTextPart::Unk0x004dfed0(const char* p_section, unsigned int p_key, const char* p_word, int p_exact)
{
    const char* start;
    int count;
    if (Unk0x004dfa90(p_section, reinterpret_cast<const char*>(p_key), &start, &count)) { // the cast: see the class
        int length = strlen(p_word);
        return length == count && CompareMemory(p_word, length, start, count, p_exact) == 0;
    }
    return false;
}

// Gives the value of a setting, or the default when there is none. The result says whether the setting was there.
// FUNCTION: KNIGHTRIDER 0x004dff40
bool CUnkTextPart::Unk0x004dff40(const char* p_section, unsigned int p_key, const char* p_default, DaviString& p_part)
{
    const char* start;
    int count;
    bool found;
    if (Unk0x004dfa90(p_section, reinterpret_cast<const char*>(p_key), &start, &count)) { // the cast: see the class
        found = true;
    }
    else {
        start = p_default;
        count = strlen(p_default);
        found = false;
    }
    p_part = DaviString(start, 0, count);
    return found;
}

class CUnk0x005b01b0 {
public:
    void Unk0x005b01b0(int p_count, unsigned short* p_values, int p_unk);
};

struct CUnkTimedData {
    char m_unk0x00[0x2e];
    unsigned short m_index; // 0x2e
    char m_unk0x30[0x40 - 0x30];
    int m_unk0x40;
};

class CUnkGrower {
public:
    void Unk0x004ff900(int p_unk);

    char m_unk0x00[0xe8];
    CUnkTimedData* m_data; // 0xe8
    char m_unk0xec[0x104 - 0xec];
    int m_count; // 0x104
    int m_unk0x108;
    unsigned short* m_lengths; // 0x10c
};

// Does not match yet: the original takes other registers.
// FUNCTION: KNIGHTRIDER 0x004ff900
void CUnkGrower::Unk0x004ff900(int p_unk)
{
    if (m_count != p_unk) {
        CUnkTimedData* data = m_data;
        if (p_unk > 0) {
            m_lengths[0] = p_unk + 2;
        }
        else {
            m_lengths[0] = 0;
        }
        reinterpret_cast<CUnk0x005b01b0*>(data)->Unk0x005b01b0(1, m_lengths, data->m_unk0x40);
        data->m_index = 0xffff;
        m_count = p_unk;
    }
}

struct CUnkKeyOf0x18 {
    float m_time; // 0x00
    int m_unk0x04[5];
};

// Orders the keys of a curve by their time.
// FUNCTION: KNIGHTRIDER 0x004df090
int Unk0x004df090(CUnkKeyOf0x18 p_key, const float* p_time)
{
    if (p_key.m_time == *p_time) {
        return 0;
    }
    if (p_key.m_time < *p_time) {
        return -1;
    }
    return 1;
}
