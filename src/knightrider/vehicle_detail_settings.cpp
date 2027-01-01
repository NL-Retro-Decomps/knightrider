// Reads which files and nodes a vehicle uses for its first level of detail. The words of the settings are the game's, the
// names are ours.

#include "davi_string.h"
#include "davi_setting.h"
#include "ini_file.h"

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: the path of a file
};

struct CUnkDetailFiles {
    char m_unk0x00[0x1c];
    int m_hasDamage; // 0x1c
    char m_unk0x20[0x64 - 0x20];
    DaviString m_file;       // 0x64
    DaviString m_node;       // 0x68
    DaviString m_damageFile; // 0x6c
    DaviString m_damageNode; // 0x70
};

class CUnkLoadedObject {
public:
    void Unk0x00504e90(void* p_part, CDaviIniDiskFile* p_file, int* p_extra, int p_value);
};

// The third argument is the name of the nodes when the file has none, the fourth finds the files.
// Does not match yet: the same instructions, with other registers for the four values that are kept.
// FUNCTION: KNIGHTRIDER 0x00504e90
void CUnkLoadedObject::Unk0x00504e90(void* p_part, CDaviIniDiskFile* p_file, int* p_extra, int p_value)
{
    const char* node = reinterpret_cast<const DaviString*>(p_extra)->Text();
    DaviString name = DaviString::Format("%s%d", "lod_", 0);
    IniSection* section =
        reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210(name.Text()));
    DaviString file = section->GetString("lodfilename", "");
    CUnkDetailFiles* files = static_cast<CUnkDetailFiles*>(p_part);
    files->m_file = reinterpret_cast<CUnk0x004844c0*>(p_value)->Unk0x004844c0(file, "vehicle");
    files->m_node = section->GetString("lodnodename", node);
    DaviString damage = section->GetString("damagefilename", "");
    files->m_hasDamage = strcmp(damage.Text(), "") != 0;
    files->m_damageFile = reinterpret_cast<CUnk0x004844c0*>(p_value)->Unk0x004844c0(damage, "vehicle");
    files->m_damageNode = section->GetString("damagenodename", node);
}
