// Reads the speed and the offset of the phantom of an opponent from AI.INI. The words of the settings are the game's, the
// names are ours.

#include "davi_setting.h"
#include "ini_file.h"

int Unk0x00484500(); // trivial_methods.cpp: the application

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: the path of a file
};

class CUnkCharacter {
public:
    void Unk0x00527410();

    char m_unk0x00[0x1b0];
    float m_maxSpeed;  // 0x1b0
    float m_maxOffset; // 0x1b4
};

// A speed of nothing stands for 1, without any offset.
// FUNCTION: KNIGHTRIDER 0x00527410
void CUnkCharacter::Unk0x00527410()
{
    DaviString name("AI.INI");
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(name, "ini");
    CDaviIniFile* file = CDaviIniFileSystem::Default()->Open(path);
    CDaviSettingCategory* section = reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210("Phantom");
    CDaviSettingInfo* speed = section->Unk0x004dca10("MaxSpeed", "20.0");
    CDaviSettingInfo* offset = section->Unk0x004dca10("MaxOffset", "100.0");
    m_maxSpeed = speed->Unk0x004dd850().ToFloat();
    m_maxOffset = offset->Unk0x004dd850().ToFloat();
    reinterpret_cast<CDaviIniDiskFile*>(file)->Save();
    if (m_maxSpeed == 0.0f) {
        m_maxOffset = 0.0f;
        m_maxSpeed = 1.0f;
    }
}
