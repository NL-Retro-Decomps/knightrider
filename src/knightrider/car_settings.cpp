// The settings of a car from its ini file: the factors of its controllers, the two clippings of its body and the
// sounds. The settings are the game's; the names of the classes, the functions and the members are ours.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

// The setting names, defined in static_names_split.cpp.
extern DaviString g_unk0x006593c4;
extern DaviString g_unk0x00659104;
extern DaviString g_unk0x00659340;
extern DaviString g_unk0x00659384;
extern DaviString g_unk0x00659408;
extern DaviString g_unk0x006592f0;
extern DaviString g_unk0x006592ec;
extern DaviString g_unk0x006592e8;
extern DaviString g_unk0x006592a8;
extern DaviString g_unk0x006593b8;
extern DaviString g_unk0x006593b4;
extern DaviString g_unk0x006593bc;
extern DaviString g_unk0x0065942c;
extern DaviString g_unk0x00659358;
extern DaviString g_unk0x0065936c;
extern DaviString g_unk0x006591b0;
extern DaviString g_unk0x006590f0;
extern DaviString g_unk0x0065932c;
extern DaviString g_unk0x006590f4;
extern DaviString g_unk0x006593d0;
extern DaviString g_unk0x006593e0;
extern DaviString g_unk0x0065924c;
extern DaviString g_unk0x006593b0;
extern DaviString g_unk0x00659428;
extern DaviString g_unk0x00659294;

int Unk0x00484500();

struct CUnkSoundHandle {
    CUnkSoundHandle() {}
    CUnkSoundHandle(const CUnkSoundHandle& p_other) : m_sound(p_other.m_sound) {}

    void* m_sound;
};

class CUnk0x004d2870 {
public:
    CUnkSoundHandle Unk0x004d2b60(const DaviString& p_name, int p_unk1, int p_unk2);
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder);
};

class CUnk0x0042b410 {
public:
    void Unk0x0042b410(CDaviSettingCategory* p_category);
};

class CUnk0x00427ae0 {
public:
    void Unk0x00427ae0(CDaviSettingCategory* p_category);
};

class CUnk0x004288e0 {
public:
    void Unk0x004288e0(CDaviSettingCategory* p_category);
};

struct CUnkClipping {
    CUnkClipping(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
    int m_unk0x0c; // 0x0c
};

struct CUnkCarProperties {
    char m_unk0x00[0x64];
    CUnkClipping* m_unk0x64; // 0x64
    CUnkClipping* m_unk0x68; // 0x68
};

struct CUnkCarShape {
    char m_unk0x00[0x98];
    CUnkCarProperties* m_unk0x98; // 0x98
};

struct CUnkCarBody {
    char m_unk0x00[0x0c];
    CUnkCarShape* m_unk0x0c; // 0x0c
    char m_unk0x10[0x54 - 0x10];
    CUnk0x004288e0* m_unk0x54; // 0x54
};

struct CUnkCarModel {
    char m_unk0x00[0x14];
    CUnkCarBody* m_unk0x14; // 0x14
};

class CUnkCar {
public:
    void Unk0x0042e240();

    char m_unk0x00[0xc4];
    CUnkCarModel* m_unk0xc4; // 0xc4
    char m_unk0xc8[0x420 - 0xc8];
    CUnkSoundHandle m_turboBoostSound;  // 0x420
    CUnkSoundHandle m_skiModeSound;     // 0x424
    CUnkSoundHandle m_spmStartSound;    // 0x428
    CUnkSoundHandle m_spmTickSound;     // 0x42c
    CUnkSoundHandle m_spmProgressSound; // 0x430
    CUnkSoundHandle m_spmStopSound;     // 0x434
    char m_unk0x438[0x4a4 - 0x438];
    bool m_useClipping;       // 0x4a4
    bool m_useSecondClipping; // 0x4a5
    float m_clippingX;        // 0x4a8
    float m_clippingY;        // 0x4ac
    float m_clippingZ;        // 0x4b0
    float m_secondClippingX;  // 0x4b4
    float m_secondClippingY;  // 0x4b8
    float m_secondClippingZ;  // 0x4bc
    float m_unk0x4c0;         // 0x4c0
    float m_unk0x4c4;         // 0x4c4
    float m_unk0x4c8;         // 0x4c8
    float m_unk0x4cc;         // 0x4cc
    float m_unk0x4d0;         // 0x4d0
    float m_unk0x4d4;         // 0x4d4
    float m_unk0x4d8;         // 0x4d8
    float m_unk0x4dc;         // 0x4dc
    float m_unk0x4e0;         // 0x4e0
    float m_unk0x4e4;         // 0x4e4
    char m_unk0x4e8[0x574 - 0x4e8];
    CUnk0x0042b410* m_unk0x574; // 0x574
    CUnk0x00427ae0* m_unk0x578; // 0x578
};

#define VALUE(key, value) category->Unk0x004dca10(key.Text(), value)->Unk0x004dd850()

// FUNCTION: KNIGHTRIDER 0x0042e240
void CUnkCar::Unk0x0042e240()
{
    DaviString name = g_unk0x00659294;
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(g_unk0x00659294, "vehicle");
    CDaviIniFileSystem* system = CDaviIniFileSystem::Default();
    CDaviSettingList* file = reinterpret_cast<CDaviSettingList*>(system->Open(path));
    if (m_unk0x574) {
        m_unk0x574->Unk0x0042b410(file->Unk0x004dc210(g_unk0x006593c4.Text()));
    }
    if (m_unk0x578) {
        m_unk0x578->Unk0x00427ae0(file->Unk0x004dc210(g_unk0x00659104.Text()));
    }
    if (m_unk0xc4->m_unk0x14->m_unk0x54) {
        CDaviSettingCategory* skiMode = file->Unk0x004dc210(g_unk0x00659340.Text());
        m_unk0xc4->m_unk0x14->m_unk0x54->Unk0x004288e0(skiMode);
    }
    CDaviSettingCategory* category = file->Unk0x004dc210(g_unk0x00659384.Text());
    m_useClipping = VALUE(g_unk0x00659408, "0").ToBool();
    if (m_useClipping) {
        m_clippingX = VALUE(g_unk0x006592f0, "4000.0").ToFloat();
        m_clippingY = VALUE(g_unk0x006592ec, "4000.0").ToFloat();
        m_clippingZ = VALUE(g_unk0x006592e8, "4000.0").ToFloat();
        CUnkCarBody* body = m_unk0xc4->m_unk0x14;
        if (body->m_unk0x0c->m_unk0x98->m_unk0x64) {
            body->m_unk0x0c->m_unk0x98->m_unk0x64->m_x = m_clippingX;
            body->m_unk0x0c->m_unk0x98->m_unk0x64->m_y = m_clippingY;
            body->m_unk0x0c->m_unk0x98->m_unk0x64->m_z = m_clippingZ;
        } else {
            body->m_unk0x0c->m_unk0x98->m_unk0x64 = new CUnkClipping(m_clippingX, m_clippingY, m_clippingZ);
        }
    } else {
        CUnkCarBody* body = m_unk0xc4->m_unk0x14;
        if (body->m_unk0x0c->m_unk0x98->m_unk0x64) {
            delete body->m_unk0x0c->m_unk0x98->m_unk0x64;
            body->m_unk0x0c->m_unk0x98->m_unk0x64 = 0;
        }
    }
    m_useSecondClipping = VALUE(g_unk0x006592a8, "0").ToBool();
    if (m_useSecondClipping) {
        m_secondClippingX = VALUE(g_unk0x006593b8, "70.0").ToFloat();
        m_secondClippingY = VALUE(g_unk0x006593b4, "70.0").ToFloat();
        m_secondClippingZ = VALUE(g_unk0x006593bc, "70.0").ToFloat();
        CUnkCarBody* body = m_unk0xc4->m_unk0x14;
        if (body->m_unk0x0c->m_unk0x98->m_unk0x68) {
            body->m_unk0x0c->m_unk0x98->m_unk0x68->m_x = m_secondClippingX;
            body->m_unk0x0c->m_unk0x98->m_unk0x68->m_y = m_secondClippingY;
            body->m_unk0x0c->m_unk0x98->m_unk0x68->m_z = m_secondClippingZ;
        } else {
            body->m_unk0x0c->m_unk0x98->m_unk0x68 =
                new CUnkClipping(m_secondClippingX, m_secondClippingY, m_secondClippingZ);
        }
    } else {
        CUnkCarBody* body = m_unk0xc4->m_unk0x14;
        if (body->m_unk0x0c->m_unk0x98->m_unk0x68) {
            delete body->m_unk0x0c->m_unk0x98->m_unk0x68;
            body->m_unk0x0c->m_unk0x98->m_unk0x68 = 0;
        }
    }
    category = file->Unk0x004dc210(g_unk0x0065942c.Text());
    m_unk0x4c0 = VALUE(g_unk0x00659358, "0").ToFloat();
    m_unk0x4c4 = VALUE(g_unk0x0065936c, "0.4").ToFloat();
    m_unk0x4c8 = VALUE(g_unk0x006591b0, "3.0").ToFloat();
    m_unk0x4cc = VALUE(g_unk0x006590f0, "1.0").ToFloat();
    m_unk0x4d0 = VALUE(g_unk0x0065932c, "0.2").ToFloat();
    m_unk0x4d4 = VALUE(g_unk0x006590f4, "20").ToFloat();
    category = file->Unk0x004dc210(g_unk0x006593d0.Text());
    m_unk0x4d8 = VALUE(g_unk0x006593e0, "2").ToFloat();
    m_unk0x4dc = VALUE(g_unk0x0065924c, "0.5").ToFloat();
    m_unk0x4e0 = VALUE(g_unk0x006593b0, "200").ToFloat();
    m_unk0x4e4 = VALUE(g_unk0x00659428, "350").ToFloat();
    m_turboBoostSound = g_unk0x0065b5f4->Unk0x004d2b60("TurboBoost", 0, 0);
    m_skiModeSound = g_unk0x0065b5f4->Unk0x004d2b60("SkiMode", 0, 0);
    m_spmStartSound = g_unk0x0065b5f4->Unk0x004d2b60("SPMStart", 0, 0);
    m_spmTickSound = g_unk0x0065b5f4->Unk0x004d2b60("SPMTick", 0, 0);
    m_spmProgressSound = g_unk0x0065b5f4->Unk0x004d2b60("SPMProgress", 0, 0);
    m_spmStopSound = g_unk0x0065b5f4->Unk0x004d2b60("SPMStop", 0, 0);
}
