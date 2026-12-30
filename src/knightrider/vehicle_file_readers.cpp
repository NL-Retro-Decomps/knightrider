// Functions that read from, or save to, one of the game's ini files. Names with Unk in them, the members and the
// functions are ours.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

int Unk0x00484500(); // the application

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // the path of a file
};

// The name of the physics template of one of a vehicle's ini files.
// FUNCTION: KNIGHTRIDER 0x004c0d40
bool Unk0x004c0d40(const DaviString& p_vehicle, int p_number, DaviString& p_template)
{
    DaviString name = DaviString::Format("%s_%d.ini", p_vehicle.Text(), p_number);
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(name, "Vehicle");
    IniSection* physics = CDaviIniFileSystem::OpenDefaultRaw(path)->FindSection("physics");
    if (!physics) {
        return false;
    }
    p_template = reinterpret_cast<CDaviSettingCategory*>(physics)
                     ->Unk0x004dca10("physicstemplatename", "")
                     ->Unk0x004dd850();
    return true;
}

// The file that the corona section of an ini file names, or the file itself.
// Does not match yet: the return slot of the read string is computed before the other arguments are pushed.
// FUNCTION: KNIGHTRIDER 0x004b9510
CDaviIniFile* __stdcall Unk0x004b9510(CDaviIniFile* p_file)
{
    IniSection* corona = p_file->FindSection("CORONA");
    DaviString other = corona->ReadString("IniFile", "None");
    if (strcmp(other.Text(), "None") != 0) {
        CDaviIniFileSystem* system = CDaviIniFileSystem::Default();
        return system->Open(
            reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(other, "Ini"));
    }
    return p_file;
}

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // render_options.cpp: the settings file
};

struct CUnkPlaceRequest {
    char m_unk0x00[0x08];
    CUnk0x00483ec0* m_application; // 0x08
};

class CUnkPlaceSaver {
public:
    void Unk0x00417b20(const CUnkPlaceRequest* p_request);
    void Unk0x00417b70(const CUnkPlaceRequest* p_request); // sibling_shapes.cpp
    void Unk0x00417c80(const CUnkPlaceRequest* p_request);
    void Unk0x00421b20(const CUnkPlaceRequest* p_request);

    char m_unk0x00[0x14];
    bool m_saved; // 0x14
};

extern unsigned char g_unk0x00659438;

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00417c80
void CUnkPlaceSaver::Unk0x00417c80(const CUnkPlaceRequest* p_request)
{
}

// STUB: KNIGHTRIDER 0x00421b20
void CUnkPlaceSaver::Unk0x00421b20(const CUnkPlaceRequest* p_request)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00417b20
void CUnkPlaceSaver::Unk0x00417b20(const CUnkPlaceRequest* p_request)
{
    Unk0x00421b20(p_request);
    if (g_unk0x00659438) {
        m_saved = true;
        Unk0x00417c80(p_request);
        Unk0x00417b70(p_request);
        reinterpret_cast<CDaviSettingInfo*>(this)->Unk0x004b9a60(
            *reinterpret_cast<const DaviString*>(p_request->m_application->Unk0x00483ec0()));
        reinterpret_cast<CDaviIniDiskFile*>(p_request->m_application->Unk0x00483ec0())->Save();
    }
}

struct CUnkTemplatedVehicle {
    char m_unk0x00[0x294];
    int m_number; // 0x294
    char m_unk0x298[0x2a4 - 0x298];
    DaviString m_name; // 0x2a4
};

// The physics template of a vehicle, of its own number or of number 0.
// FUNCTION: KNIGHTRIDER 0x00410d00
DaviString Unk0x00410d00(CUnkTemplatedVehicle* p_vehicle, bool p_numbered)
{
    DaviString name;
    name = p_vehicle->m_name;
    int number = p_vehicle->m_number;
    DaviString result;
    Unk0x004c0d40(name, p_numbered ? number : 0, result);
    return result;
}

