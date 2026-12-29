// Functions that read the factors of the vehicle's controllers from a category of an ini file. The setting
// names are the program's texts; the names of the classes, functions and members are ours.

#include "davi_setting.h"
#include "ini_file.h"

// The setting names, defined in static_names_split.cpp.
extern DaviString g_unk0x006593fc;
extern DaviString g_unk0x006593f4;
extern DaviString g_unk0x006593f0;
extern DaviString g_unk0x006593e8;
extern DaviString g_unk0x006593d4;
extern DaviString g_unk0x0065934c;
extern DaviString g_unk0x006592f4;
extern DaviString g_unk0x006592c8;
extern DaviString g_unk0x00659294;
extern DaviString g_unk0x00659160;
extern DaviString g_unk0x0065912c;
extern DaviString g_unk0x006590c4;
extern DaviString g_unk0x006590c8;
extern DaviString g_unk0x006590f8;
extern DaviString g_unk0x006590fc;
extern DaviString g_unk0x00659100;
extern DaviString g_unk0x00659110;
extern DaviString g_unk0x0065911c;
extern DaviString g_unk0x00659120;
extern DaviString g_unk0x00659124;
extern DaviString g_unk0x0065914c;
extern DaviString g_unk0x00659164;
extern DaviString g_unk0x00659170;
extern DaviString g_unk0x00659174;
extern DaviString g_unk0x00659178;
extern DaviString g_unk0x0065918c;
extern DaviString g_unk0x006591b8;
extern DaviString g_unk0x006591c4;
extern DaviString g_unk0x006591dc;
extern DaviString g_unk0x006591ec;
extern DaviString g_unk0x006591f0;
extern DaviString g_unk0x00659238;
extern DaviString g_unk0x0065923c;
extern DaviString g_unk0x00659240;
extern DaviString g_unk0x00659280;
extern DaviString g_unk0x00659298;
extern DaviString g_unk0x006592ac;
extern DaviString g_unk0x006592b0;
extern DaviString g_unk0x006592b4;
extern DaviString g_unk0x006592e0;
extern DaviString g_unk0x006592e4;
extern DaviString g_unk0x006592f8;
extern DaviString g_unk0x006592fc;
extern DaviString g_unk0x00659304;
extern DaviString g_unk0x00659360;
extern DaviString g_unk0x00659364;
extern DaviString g_unk0x00659368;
extern DaviString g_unk0x00659374;
extern DaviString g_unk0x0065937c;
extern DaviString g_unk0x00659388;
extern DaviString g_unk0x0065938c;
extern DaviString g_unk0x00659390;
extern DaviString g_unk0x006593ac;
extern DaviString g_unk0x006593c0;
extern DaviString g_unk0x006593d8;
extern DaviString g_unk0x006593e4;

class CUnk0x00427ae0 {
public:
    void Unk0x00427ae0(CDaviSettingCategory* p_category);

    char m_unk0x00[0x1c];
    float m_unk0x1c; // 0x1c
    float m_unk0x20; // 0x20
    float m_unk0x24; // 0x24
    float m_unk0x28; // 0x28
    float m_unk0x2c; // 0x2c
    float m_unk0x30; // 0x30
    float m_unk0x34; // 0x34
    float m_unk0x38; // 0x38
    float m_unk0x3c; // 0x3c
    float m_unk0x40; // 0x40
    float m_unk0x44; // 0x44
};

// FUNCTION: KNIGHTRIDER 0x00427ae0
void CUnk0x00427ae0::Unk0x00427ae0(CDaviSettingCategory* p_category)
{
    m_unk0x1c = p_category->Unk0x004dca10(g_unk0x006592b0.Text(), "20.0")->Unk0x004dd850().ToFloat();
    m_unk0x20 = p_category->Unk0x004dca10(g_unk0x0065914c.Text(), "5.0")->Unk0x004dd850().ToFloat();
    m_unk0x24 = p_category->Unk0x004dca10(g_unk0x00659388.Text(), "5.0")->Unk0x004dd850().ToFloat();
    m_unk0x28 = p_category->Unk0x004dca10(g_unk0x00659100.Text(), "30.0")->Unk0x004dd850().ToFloat();
    m_unk0x2c = p_category->Unk0x004dca10(g_unk0x006592ac.Text(), "5.0")->Unk0x004dd850().ToFloat();
    m_unk0x30 = p_category->Unk0x004dca10(g_unk0x0065923c.Text(), "100.0")->Unk0x004dd850().ToFloat();
    m_unk0x34 = p_category->Unk0x004dca10(g_unk0x00659178.Text(), "1.0")->Unk0x004dd850().ToFloat();
    m_unk0x38 = p_category->Unk0x004dca10(g_unk0x006591ec.Text(), "0.5")->Unk0x004dd850().ToFloat();
    m_unk0x3c = p_category->Unk0x004dca10(g_unk0x00659280.Text(), "0.1")->Unk0x004dd850().ToFloat();
    m_unk0x40 = p_category->Unk0x004dca10(g_unk0x006593c0.Text(), "0.95")->Unk0x004dd850().ToFloat();
    m_unk0x44 = p_category->Unk0x004dca10(g_unk0x006590fc.Text(), "50")->Unk0x004dd850().ToFloat();
}

class CUnk0x004288e0 {
public:
    void Unk0x004288e0(CDaviSettingCategory* p_category);

    char m_unk0x00[0x64];
    float m_unk0x64; // 0x64
    float m_unk0x68; // 0x68
    float m_unk0x6c; // 0x6c
    int m_unk0x70; // 0x70
    float m_unk0x74; // 0x74
    float m_unk0x78; // 0x78
    float m_unk0x7c; // 0x7c
    float m_unk0x80; // 0x80
    float m_unk0x84; // 0x84
    float m_unk0x88; // 0x88
    int m_unk0x8c; // 0x8c
    float m_unk0x90; // 0x90
    float m_unk0x94; // 0x94
    float m_unk0x98; // 0x98
};

// FUNCTION: KNIGHTRIDER 0x004288e0
void CUnk0x004288e0::Unk0x004288e0(CDaviSettingCategory* p_category)
{
    m_unk0x64 = p_category->Unk0x004dca10(g_unk0x0065937c.Text(), "0.95")->Unk0x004dd850().ToFloat();
    m_unk0x68 = p_category->Unk0x004dca10(g_unk0x006592b4.Text(), "6.0")->Unk0x004dd850().ToFloat();
    m_unk0x6c = p_category->Unk0x004dca10(g_unk0x00659390.Text(), "1.0")->Unk0x004dd850().ToFloat();
    m_unk0x70 = p_category->Unk0x004dca10(g_unk0x006592e0.Text(), "0")->Unk0x004dd850().ToInt();
    m_unk0x74 = p_category->Unk0x004dca10(g_unk0x0065911c.Text(), "5.0")->Unk0x004dd850().ToFloat();
    m_unk0x78 = p_category->Unk0x004dca10(g_unk0x006593ac.Text(), "1.0")->Unk0x004dd850().ToFloat();
    m_unk0x7c = p_category->Unk0x004dca10(g_unk0x00659368.Text(), "1.0")->Unk0x004dd850().ToFloat();
    m_unk0x80 = p_category->Unk0x004dca10(g_unk0x00659110.Text(), "0.5")->Unk0x004dd850().ToFloat();
    m_unk0x84 = p_category->Unk0x004dca10(g_unk0x00659374.Text(), "2.5")->Unk0x004dd850().ToFloat();
    m_unk0x88 = p_category->Unk0x004dca10(g_unk0x0065918c.Text(), "0.5")->Unk0x004dd850().ToFloat();
    m_unk0x8c = p_category->Unk0x004dca10(g_unk0x00659164.Text(), "2")->Unk0x004dd850().ToInt();
    m_unk0x90 = p_category->Unk0x004dca10(g_unk0x006592fc.Text(), "0.6")->Unk0x004dd850().ToFloat();
    m_unk0x94 = p_category->Unk0x004dca10(g_unk0x006593e4.Text(), "10")->Unk0x004dd850().ToFloat();
    m_unk0x98 = p_category->Unk0x004dca10(g_unk0x00659360.Text(), "0.5")->Unk0x004dd850().ToFloat();
}

class CUnk0x0042b410 {
public:
    void Unk0x0042b410(CDaviSettingCategory* p_category);

    char m_unk0x00[0x1c];
    float m_unk0x1c; // 0x1c
    float m_unk0x20; // 0x20
    float m_unk0x24; // 0x24
    float m_unk0x28; // 0x28
    float m_unk0x2c; // 0x2c
    float m_unk0x30; // 0x30
    float m_unk0x34; // 0x34
    float m_unk0x38; // 0x38
    int m_unk0x3c; // 0x3c
    float m_unk0x40; // 0x40
    float m_unk0x44; // 0x44
    float m_unk0x48; // 0x48
    float m_unk0x4c; // 0x4c
    float m_unk0x50; // 0x50
    float m_unk0x54; // 0x54
    float m_unk0x58; // 0x58
    float m_unk0x5c; // 0x5c
    float m_unk0x60; // 0x60
    float m_unk0x64; // 0x64
    int m_unk0x68; // 0x68
};

// FUNCTION: KNIGHTRIDER 0x0042b410
void CUnk0x0042b410::Unk0x0042b410(CDaviSettingCategory* p_category)
{
    m_unk0x1c = p_category->Unk0x004dca10(g_unk0x006590c4.Text(), "0.5")->Unk0x004dd850().ToFloat();
    m_unk0x20 = p_category->Unk0x004dca10(g_unk0x006590f8.Text(), "1.25")->Unk0x004dd850().ToFloat();
    m_unk0x24 = p_category->Unk0x004dca10(g_unk0x006591dc.Text(), "0.5")->Unk0x004dd850().ToFloat();
    m_unk0x28 = p_category->Unk0x004dca10(g_unk0x00659170.Text(), "1.0")->Unk0x004dd850().ToFloat();
    m_unk0x2c = p_category->Unk0x004dca10(g_unk0x006590c8.Text(), "0.8")->Unk0x004dd850().ToFloat();
    m_unk0x30 = p_category->Unk0x004dca10(g_unk0x00659304.Text(), "25.0")->Unk0x004dd850().ToFloat();
    m_unk0x34 = p_category->Unk0x004dca10(g_unk0x00659238.Text(), "0.2")->Unk0x004dd850().ToFloat();
    m_unk0x38 = p_category->Unk0x004dca10(g_unk0x006591f0.Text(), "0.5")->Unk0x004dd850().ToFloat();
    m_unk0x3c = p_category->Unk0x004dca10(g_unk0x00659120.Text(), "2")->Unk0x004dd850().ToInt();
    m_unk0x40 = p_category->Unk0x004dca10(g_unk0x006593d8.Text(), "2.5")->Unk0x004dd850().ToFloat();
    m_unk0x5c = p_category->Unk0x004dca10(g_unk0x006592f8.Text(), "1.25")->Unk0x004dd850().ToFloat();
    m_unk0x60 = p_category->Unk0x004dca10(g_unk0x00659364.Text(), "1.25")->Unk0x004dd850().ToFloat();
    m_unk0x64 = p_category->Unk0x004dca10(g_unk0x00659240.Text(), "9.0")->Unk0x004dd850().ToFloat();
    m_unk0x68 = p_category->Unk0x004dca10(g_unk0x00659174.Text(), "3")->Unk0x004dd850().ToInt();
    m_unk0x44 = p_category->Unk0x004dca10(g_unk0x006591c4.Text(), "0.5")->Unk0x004dd850().ToFloat();
    m_unk0x48 = p_category->Unk0x004dca10(g_unk0x00659124.Text(), "0.1")->Unk0x004dd850().ToFloat();
    m_unk0x4c = p_category->Unk0x004dca10(g_unk0x0065938c.Text(), "4.0")->Unk0x004dd850().ToFloat();
    m_unk0x50 = p_category->Unk0x004dca10(g_unk0x006591b8.Text(), "4.0")->Unk0x004dd850().ToFloat();
    m_unk0x54 = p_category->Unk0x004dca10(g_unk0x00659298.Text(), "0.4")->Unk0x004dd850().ToFloat();
    m_unk0x58 = p_category->Unk0x004dca10(g_unk0x006592e4.Text(), "1.5")->Unk0x004dd850().ToFloat();
}

int Unk0x00484500();

struct CUnkGameOptions {
    char m_unk0x00[0x168];
    int m_unk0x168; // 0x168
};

// The application, as far as these functions use it.
class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder);

    char m_unk0x00[0x3ac];
    CUnkGameOptions* m_unk0x3ac; // 0x3ac
};

class CUnk0x0042a7e0 {
public:
    void Unk0x0042a7e0();

    char m_unk0x00[0x0c];
    float m_unk0x0c; // 0x0c
    float m_unk0x10; // 0x10
    float m_unk0x14; // 0x14
    float m_unk0x18; // 0x18
    float m_unk0x1c; // 0x1c
    float m_unk0x20; // 0x20
    float m_unk0x24; // 0x24
    float m_unk0x28; // 0x28
    float m_unk0x2c; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x0042a7e0
void CUnk0x0042a7e0::Unk0x0042a7e0()
{
    DaviString name(g_unk0x00659294);
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(g_unk0x00659294, "vehicle");
    CDaviIniFile* file = CDaviIniFileSystem::Default()->Open(path);
    CDaviSettingCategory* category = reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210(g_unk0x006593fc.Text());
    m_unk0x0c = category->Unk0x004dca10(g_unk0x00659160.Text(), "0.5")->Unk0x004dd850().ToFloat();
    m_unk0x10 = category->Unk0x004dca10(g_unk0x0065934c.Text(), "0.5")->Unk0x004dd850().ToFloat();
    m_unk0x14 = category->Unk0x004dca10(g_unk0x006592f4.Text(), "0.5")->Unk0x004dd850().ToFloat();
    m_unk0x18 = category->Unk0x004dca10(g_unk0x006593d4.Text(), "0.5")->Unk0x004dd850().ToFloat();
    m_unk0x1c = category->Unk0x004dca10(g_unk0x006592c8.Text(), "0.5")->Unk0x004dd850().ToFloat();
    m_unk0x20 = category->Unk0x004dca10(g_unk0x006593f4.Text(), "1.0")->Unk0x004dd850().ToFloat();
    m_unk0x24 = category->Unk0x004dca10(g_unk0x006593f0.Text(), "0.75")->Unk0x004dd850().ToFloat();
    m_unk0x28 = category->Unk0x004dca10(g_unk0x0065912c.Text(), "0.0")->Unk0x004dd850().ToFloat();
    m_unk0x2c = category->Unk0x004dca10(g_unk0x006593e8.Text(), "1.0")->Unk0x004dd850().ToFloat();
    if (reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->m_unk0x3ac->m_unk0x168 == 1) {
        m_unk0x10 = 0;
    }
}

#pragma auto_inline(off)

// The slot of this class's table that gives the path.
struct CUnkPathSource {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0a();
    virtual void V0b();
    virtual void V0c();
    virtual void V0d();
    virtual void V0e();
    virtual void V0f();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V1a();
    virtual void V1b();
    virtual void V1c();
    virtual void V1d();
    virtual void V1e();
    virtual void V1f();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V2a();
    virtual void V2b();
    virtual void V2c();
    virtual void V2d();
    virtual void V2e();
    virtual void V2f();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual DaviString Unk0xd0(const DaviString& p_name, const DaviString& p_folder);
};

// FUNCTION: KNIGHTRIDER 0x004844c0
DaviString CUnk0x004844c0::Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder)
{
    DaviString path = reinterpret_cast<CUnkPathSource*>(this)->Unk0xd0(p_name, p_folder);
    return path;
}
