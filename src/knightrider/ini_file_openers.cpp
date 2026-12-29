// Functions that open one of the game's ini files. Names with Unk in them, the members and the functions are ours.

#include "davi_string.h"
#include "ini_file.h"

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
