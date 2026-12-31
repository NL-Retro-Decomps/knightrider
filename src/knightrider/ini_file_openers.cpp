// Functions that open one of the game's ini files. Names with Unk in them, the members and the functions are ours.

#include "davi_string.h"
#include "ini_file.h"
#include "davi_setting.h"

#include <direct.h>
#include <string.h>

int Unk0x00484500(); // the application

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // the path of a file
};

// FUNCTION: KNIGHTRIDER 0x0051e500
CDaviIniFile* Unk0x0051e500()
{
    DaviString name("AI.INI");
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(name, "ini");
    return CDaviIniFileSystem::Default()->Open(path);
}

extern DaviString g_unk0x006591c8; // the vehicle data file (static_names_split.cpp)
extern DaviString g_unk0x0065939c; // the section of the down force

class CUnk0x00427270 {
public:
    void Unk0x00427270(CDaviSettingCategory* p_category); // launch_settings.cpp
};

class CUnkDownForceUser {
public:
    void Unk0x00422900();

    char m_unk0x00[0x3b4];
    int m_force; // 0x3b4
};

// Reads the settings of the down force.
// FUNCTION: KNIGHTRIDER 0x00422900
void CUnkDownForceUser::Unk0x00422900()
{
    DaviString name(g_unk0x006591c8);
    DaviString path =
        reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(g_unk0x006591c8, "vehicle");
    CDaviIniFile* file = CDaviIniFileSystem::Default()->Open(path);
    if (m_force) {
        reinterpret_cast<CUnk0x00427270*>(m_force)->Unk0x00427270(
            reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210(g_unk0x0065939c.Text()));
    }
}

class CUnkOpponentFile {
public:
    CDaviIniFile* Unk0x00527330();

    char m_unk0x00[0xd4];
    int m_character; // 0xd4
};

// FUNCTION: KNIGHTRIDER 0x00527330
CDaviIniFile* CUnkOpponentFile::Unk0x00527330()
{
    DaviString name = DaviString::Format("AICharacter%d.ini", m_character);
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(name, "ini");
    return CDaviIniFileSystem::Default()->Open(path);
}

class CUnk0x0043fd20 {
public:
    void* Unk0x0043fd20(); // trivial_methods.cpp: the name of the file
};

class CUnkDatabaseFile {
public:
    CDaviIniFile* Unk0x0053a200(CUnk0x0043fd20* p_named);
};

// FUNCTION: KNIGHTRIDER 0x0053a200
CDaviIniFile* CUnkDatabaseFile::Unk0x0053a200(CUnk0x0043fd20* p_named)
{
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())
                          ->Unk0x004844c0(*static_cast<DaviString*>(p_named->Unk0x0043fd20()), "Common");
    return CDaviIniFileSystem::Default()->Open(path);
}

// FUNCTION: KNIGHTRIDER 0x00519ee0
CDaviIniFile* Unk0x00519ee0()
{
    return CDaviIniFileSystem::Default()->Open(".\\AI.ini");
}

// LIBRARY: KNIGHTRIDER 0x00557f0a
// __mkdir

#pragma auto_inline(off)
class CUnkShooter {
public:
    void Unk0x0041a3d0();
    void Unk0x00484230();
    void Unk0x00484600();

    char m_unk0x00[0x3f8];
    unsigned short m_frames; // 0x3f8
};

// STUB: KNIGHTRIDER 0x00484230
void CUnkShooter::Unk0x00484230()
{
}

// STUB: KNIGHTRIDER 0x00484600
void CUnkShooter::Unk0x00484600()
{
}
#pragma auto_inline(on)

// Counts down to the next screenshot, and makes the folder for it.
// FUNCTION: KNIGHTRIDER 0x0041a3d0
void CUnkShooter::Unk0x0041a3d0()
{
    Unk0x00484230();
    if (m_frames > 0) {
        if (--m_frames == 0) {
            _mkdir(reinterpret_cast<CUnk0x004844c0*>(this)->Unk0x004844c0("", "Screenshots").Text());
            Unk0x00484600();
        }
    }
}

class CUnk0x004dd880 {
public:
    float Unk0x004dd880(int p_unk); // small_families.cpp
};

class CUnkWheelSplines {
public:
    bool Unk0x004c32a0(const DaviString& p_file);
    void Unk0x004c33b0(CDaviIniFile* p_file, const DaviString& p_name, float* p_points);

    char m_unk0x00[0x10];
    float m_front[20]; // 0x10
    float m_rear[20];  // 0x60
    float m_power[20]; // 0xb0
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004c33b0
void CUnkWheelSplines::Unk0x004c33b0(CDaviIniFile* p_file, const DaviString& p_name, float* p_points)
{
    DaviString text;
    CDaviSettingCategory* category = reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210(p_name.Text());
    CDaviSettingInfo* count = category->Unk0x004dca10("numpoints", "0");
    count->Unk0x004dd850().ToInt();
    for (int i = 0; i < 10; i++) {
        text = DaviString::Format("%d", i);
        CDaviSettingInfo* info = category->Unk0x004dca10(text.Text(), "0.0");
        if (info->Unk0x004dd910() != 2) {
            continue;
        }
        p_points[i * 2] = reinterpret_cast<CUnk0x004dd880*>(info)->Unk0x004dd880(0);
        p_points[i * 2 + 1] = reinterpret_cast<CUnk0x004dd880*>(info)->Unk0x004dd880(1);
    }
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004c32a0
bool CUnkWheelSplines::Unk0x004c32a0(const DaviString& p_file)
{
    CDaviIniFile* file = CDaviIniFileSystem::Default()->Open(p_file);
    memset(m_front, 0, sizeof(m_front));
    memset(m_rear, 0, sizeof(m_rear));
    memset(m_power, 0, sizeof(m_power));
    DaviString name = DaviString::Format("SPLINE_FRONTWHEELFRICTION");
    Unk0x004c33b0(file, name, m_front);
    name = DaviString::Format("SPLINE_REARWHEELFRICTION");
    Unk0x004c33b0(file, name, m_rear);
    name = DaviString::Format("SPLINE_ENGINEPOWER");
    Unk0x004c33b0(file, name, m_power);
    return true;
}

struct CUnkTunedVehicle {
    char m_unk0x00[0x08];
    char m_unk0x08[0x0c - 0x08];
    DaviString m_name; // 0x0c
    char m_unk0x10[0x54 - 0x10];
    int m_number; // 0x54
    int m_unk0x58;
};

class CUnkTuningReader {
public:
    virtual void Unk0x00();
    virtual void Unk0x04(CDaviIniFile* p_file, int p_unk);
};

struct CUnkTunerContext {
    char m_unk0x00[0x08];
    CUnk0x004844c0* m_application; // 0x08

    CUnk0x004844c0* Application() const { return m_application; }
};

class CUnkTuner {
public:
    void Unk0x0050f790(CUnkTunedVehicle* p_vehicle, CUnkTunerContext* p_context);

    char m_unk0x00[0x274];
    CUnkTuningReader* m_reader; // 0x274
};

// FUNCTION: KNIGHTRIDER 0x0050f790
void CUnkTuner::Unk0x0050f790(CUnkTunedVehicle* p_vehicle, CUnkTunerContext* p_context)
{
    CDaviIniFileSystem* system = CDaviIniFileSystem::Default();
    DaviString name = DaviString::Format("%s_%d.ini", p_vehicle->m_name.Text(), p_vehicle->m_number);
    CDaviIniFile* file = system->Open(p_context->Application()->Unk0x004844c0(name, "vehicle"));
    m_reader->Unk0x04(file, p_vehicle->m_unk0x58);
}


class CUnkSavedStack {
public:
    void Unk0x004ad740(); // leaf_methods_four.cpp
};

struct CUnkChunkRow {
    char m_unk0x00[0x1c];
    CUnkSavedStack* m_part; // 0x1c
};

// The drawings of the race's chunks, read from their file.
class CUnkChunkSet {
public:
    void Unk0x004aecf0(); // leaf_methods_three.cpp
    void Unk0x004afdc0(const CDaviRCPtr<CDaviIniFile>& p_file);

    char m_unk0x00[0x08];
    CUnkChunkRow** m_rows; // 0x08
    int m_count;           // 0x0c
    char m_unk0x10[0xbc - 0x10];
    DaviString m_path; // 0xbc
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004afdc0
void CUnkChunkSet::Unk0x004afdc0(const CDaviRCPtr<CDaviIniFile>& p_file)
{
}
#pragma auto_inline(on)

class CUnkChunkManager {
public:
    void Unk0x004b0fa0();

    char m_unk0x00[0x14];
    CUnkChunkSet* m_set; // 0x14
};

// Reads the file of the drawings again.
// FUNCTION: KNIGHTRIDER 0x004b0fa0
void CUnkChunkManager::Unk0x004b0fa0()
{
    CUnkChunkSet* set = m_set;
    for (int i = 0; i < set->m_count; i++) {
        CUnkChunkRow* row = set->m_rows[i];
        if (row->m_part) {
            row->m_part->Unk0x004ad740();
        }
    }
    CDaviIniFileSystem::Default()->Close(set->m_path.Text());
    CDaviRCPtr<CDaviIniFile> file = CDaviIniFileSystem::Default()->OpenCounted(set->m_path);
    set->Unk0x004afdc0(file);
    set->Unk0x004aecf0();
}
