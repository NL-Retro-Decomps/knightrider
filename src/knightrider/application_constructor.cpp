// Making the application. CApplication is the game's name (from its RTTI); the other names are ours.

#include "application_object.h"
#include "davi_setting.h"
#include "ini_file.h"

int Unk0x00480e10(const char* p_prefix, const char* p_name); // named_entry_making.cpp: adds a folder for a prefix
const DaviString& Unk0x00419b60(const char* p_file);         // drive_search.cpp: the drives that hold a file

class CUnkNamedOptions {
public:
    void Unk0x0053a2d0(const DaviString& p_name); // menu_option_adding.cpp: adds an option that is off

    char m_unk0x00[0x20];
};

// application_play_setup.cpp has the constructor and the other members.
struct CUnkPlaySetup {
    CUnkPlaySetup();

    char m_unk0x00[0x1ec];
    CUnkNamedOptions m_switches; // 0x1ec
    char m_unk0x20c[4];          // the original makes an object of 0x210 bytes
};

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // hundred_byte_methods.cpp: the settings file
};

class CUnk0x004322b0 {
public:
    void Unk0x00432300(CDaviSettingList* p_list); // tiny_calls.cpp: reads the two flags
};

class CUnkPhysicsOptions {
public:
    void Unk0x004cb8e0(CDaviIniDiskFile* p_file); // physics_options_loading.cpp
};

class CUnkWorld {
public:
    char m_unk0x00[4];
    bool m_rayCastCars; // 0x04: as in physics_options_loading.cpp
    char m_unk0x05[0x1c - 0x05];
};

extern CUnkWorld* g_unk0x0065b5e8; // handlers_and_factories.cpp
CUnkWorld* Unk0x004cba90();        // makes it

inline CUnkWorld* World()
{
    if (!g_unk0x0065b5e8) {
        return Unk0x004cba90();
    }
    return g_unk0x0065b5e8;
}

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // the sounds, a CSndEngine
void Unk0x004d2840();                   // leaf_methods_three.cpp: makes them

class CUnkSoundStart {
public:
    bool Unk0x004d2890(int p_quality, bool p_disabled);

    char m_unk0x00[0x38];
    bool m_hasSound; // 0x38
};

// The program calls functions of other libraries through one pointer.
extern void(__stdcall* g_unk0x006adec0)(void*); // deleting_destructors.cpp
#define IMPORT_CALL(type) (reinterpret_cast<type>(g_unk0x006adec0))

typedef void(__stdcall* CUnkSetSoundWindow)(int p_driver, void* p_window);
typedef int(__stdcall* CUnkShowCursor)(int p_show);

struct CUnkSoundBank {
    char m_unk0x00[0x1c];
    int m_driver; // 0x1c
    char m_unk0x20[0x2ac - 0x20];
    bool m_convert; // 0x2ac

    void SetWindow(void* p_window) { IMPORT_CALL(CUnkSetSoundWindow)(m_driver, p_window); }
};

CUnkSoundBank* Unk0x004d6cc0(); // voice_factory.cpp

extern bool g_unk0x0063b0bc;  // maker_factory_methods.cpp
extern float g_unk0x00640b50; // rotator_and_wheel_steps.cpp

class CUnk0x0041a680 {
public:
    void Unk0x0041a680(); // application_settings.cpp: loads the texts of the chosen language
};

struct CUnkWindow {
    char m_unk0x00[0x04];
    void* m_handle; // 0x04
};

static inline IniSection* General(CDaviSettingList* p_settings)
{
    return reinterpret_cast<IniSection*>(p_settings->Unk0x004dc210("General"));
}

// 0x0047db69, in the engine, calls this.
// Every instruction is that of the original. The score is low because the size of this function in data/knightrider.csv
// (854 bytes) takes in the next one, 0x00419820, to which this one jumps.
// FUNCTION: KNIGHTRIDER 0x00419800
CApplication* Unk0x00419800()
{
    return new CApplication;
}

#pragma auto_inline(off)
// Defines "file:", the prefix of a path: the present folder, and every drive that holds a file of the game (LIKELY to find the
// disc). Then it makes what the game keeps (CUnkPlaySetup), reads the settings, and starts the sounds and the texts. LIKELY the
// first call through the pointer (0x00419aa4) gives the sound library the window, and the last one (0x00419b46) hides the
// cursor: the exe imports _AIL_set_DirectSound_HWND@8, which takes two arguments, and ShowCursor, which takes one. It
// imports SetCursor too, which also takes one.
// FUNCTION: KNIGHTRIDER 0x00419820
CApplication::CApplication()
    : CDaviNiApplication(reinterpret_cast<void*>(3), "Application", "Application.ini", 640, 480), m_setup(0),
      m_clock(0.05f), m_unk0x3f4(true), m_screenShotMode(false), m_frames(0)
{
    Unk0x00480e10("file:", ".\\");
    const DaviString& drives = Unk0x00419b60("Data\\Vehicle\\kitt_spm_graphical.NIF");
    for (unsigned int i = 0; i < drives.Length(); i++) {
        Unk0x00480e10("file:", DaviString::Format("%c:\\", drives.At(i)).Text());
    }

    m_setup = new CUnkPlaySetup;
    m_step.Set(0.0f, 0.0f, this);

    CDaviSettingList* settings = reinterpret_cast<CUnk0x00483ec0*>(this)->Unk0x00483ec0();
    reinterpret_cast<CUnk0x004322b0&>(m_renderFlags).Unk0x00432300(settings);
    IniSection* general = General(settings);
    m_screenShotMode = general->GetBoolOrAdd("ScreenShotMode", false);
    m_disableSound = general->GetBoolOrAdd("DisableSound", false);
    m_tweakCarSound = general->GetBoolOrAdd("TweakCarSound", false);

    m_setup->m_switches.Unk0x0053a2d0("roam");
    m_setup->m_switches.Unk0x0053a2d0("power");

    World()->m_rayCastCars =
        settings->Unk0x004dc210("General")->Unk0x004dca10("RayCastCars", "0")->Unk0x004dd850().ToBool();

    Unk0x004d2840();
    reinterpret_cast<CUnkSoundStart*>(g_unk0x0065b5f4)->Unk0x004d2890(1, m_disableSound);
    void* window = (*reinterpret_cast<CUnkWindow**>(&m_unk0x04[0x14 - 0x04]))->m_handle;
    if (reinterpret_cast<CUnkSoundStart*>(g_unk0x0065b5f4)->m_hasSound) {
        Unk0x004d6cc0()->SetWindow(window);
    }
    bool convert =
        settings->Unk0x004dc210("General")->Unk0x004dca10("Sampleconversion", "0")->Unk0x004dd850().ToBool();
    Unk0x004d6cc0()->m_convert = convert;

    g_unk0x0063b0bc = General(settings)->GetBoolOrAdd("MakePhysicsPermanent", true);
    reinterpret_cast<CUnk0x0041a680*>(this)->Unk0x0041a680();
    reinterpret_cast<CUnkPhysicsOptions*>(World())
        ->Unk0x004cb8e0(reinterpret_cast<CDaviIniDiskFile*>(reinterpret_cast<CUnk0x00483ec0*>(this)->Unk0x00483ec0()));
    g_unk0x00640b50 = 0.15f;
    IMPORT_CALL(CUnkShowCursor)(0);
}
#pragma auto_inline(on)
