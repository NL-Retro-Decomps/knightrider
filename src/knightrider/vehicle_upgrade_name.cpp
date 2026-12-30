// The name of one upgrade of a vehicle, from the settings of the vehicles. The names are ours.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

extern DaviString g_unk0x0065ac54; // "metaphysics.ini", defined in static_names_merged.cpp

int Unk0x00484500(); // trivial_methods.cpp

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

class CUnkUpgradedVehicle {
public:
    DaviString Unk0x004c4620(int p_upgrade);

    char m_unk0x00[0x114];
    DaviString m_section; // 0x114
};

// FUNCTION: KNIGHTRIDER 0x004c4620
DaviString CUnkUpgradedVehicle::Unk0x004c4620(int p_upgrade)
{
    DaviString name;
    DaviString path =
        reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(g_unk0x0065ac54, "Vehicle");
    CDaviSettingList* file = reinterpret_cast<CDaviSettingList*>(CDaviIniFileSystem::Default()->Open(path));
    CDaviSettingCategory* section = file->Unk0x004dc210(m_section.Text());
    DaviString key = DaviString::Format("upgrade%d", p_upgrade);
    CDaviSettingInfo* info = section->Unk0x004dca10(key.Text(), "");
    name = info->Unk0x004dd850();
    return name;
}
