// Functions that read one of the application's settings. Names with Unk in them, the members and the functions are
// ours.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

int Unk0x00484500(); // the application

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // render_options.cpp: the settings file

    float Unk0x0041a520();
    bool Unk0x0041a480();

    char m_unk0x00[0x3f7];
    bool m_unk0x3f7; // 0x3f7
};

class CUnkForwarder {
public:
    void Unk0x004840c0(int p_unk0, int p_unk1, int p_unk2, int p_unk3); // motion_recorder_and_casts.cpp
};

class CUnkRateShower {
public:
    void Unk0x00483bb0();
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00483bb0
void CUnkRateShower::Unk0x00483bb0()
{
}
#pragma auto_inline(on)

// GLOBAL: KNIGHTRIDER 0x00659439
bool g_unk0x00659439;

// GLOBAL: KNIGHTRIDER 0x0065943c
float g_unk0x0065943c;

// The frame rate that the game is held to; it is read once.
// FUNCTION: KNIGHTRIDER 0x0041a520
float CUnk0x00483ec0::Unk0x0041a520()
{
    if (!g_unk0x00659439) {
        g_unk0x00659439 = true;
        CDaviSettingInfo* info = Unk0x00483ec0()
                                     ->Unk0x004dc210("General")
                                     ->Unk0x004dca10("FixedFrameRate", DaviString::Format("%.2f", 0.0).Text());
        g_unk0x0065943c = info->Unk0x004dd850().ToFloat();
    }
    return g_unk0x0065943c;
}

struct CUnkRateColor {
    float m_unk0x00;
    float m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x0041a480
bool CUnk0x00483ec0::Unk0x0041a480()
{
    bool show = Unk0x00483ec0()
                    ->Unk0x004dc210("RenderOptionsPC")
                    ->Unk0x004dca10("ShowFps", "0")
                    ->Unk0x004dd850()
                    .ToBool();
    if (!m_unk0x3f7 && show) {
        CUnkRateColor color;
        color.m_unk0x00 = 0.9f;
        color.m_unk0x04 = 1.0f;
        color.m_unk0x08 = 0.1f;
        color.m_unk0x0c = 0.0f;
        reinterpret_cast<CUnkForwarder*>(this)->Unk0x004840c0(reinterpret_cast<int>(&color), 0x40a00000, 0x10, 0x14);
        reinterpret_cast<CUnkRateShower*>(this)->Unk0x00483bb0();
    }
    return true;
}

// GLOBAL: KNIGHTRIDER 0x00640b4c
int g_unk0x00640b4c = -1;

// FUNCTION: KNIGHTRIDER 0x0050e630
int Unk0x0050e630()
{
    if (g_unk0x00640b4c == -1) {
        int type = reinterpret_cast<IniSection*>(
            reinterpret_cast<CUnk0x00483ec0*>(Unk0x00484500())->Unk0x00483ec0()->Unk0x004dc210("General"))
                       ->GetIntOrAdd("EffectHullType", 0);
        if (type < 0 || type > 1) {
            type = 0;
        }
        g_unk0x00640b4c = type;
    }
    return g_unk0x00640b4c;
}

struct CUnkSoundHandle {
    CUnkSoundHandle() {}
    CUnkSoundHandle(const CUnkSoundHandle& p_other) : m_sound(p_other.m_sound) {}

    int m_sound;
};

class CUnkScriptSpeaker {
public:
    CUnkScriptSpeaker(); // mission_compiler.cpp
    CUnkSoundHandle Unk0x004e8550(const DaviString& p_name);

    static CUnkScriptSpeaker* Get()
    {
        extern CUnkScriptSpeaker* g_unk0x0065bbf0;
        if (!g_unk0x0065bbf0) {
            g_unk0x0065bbf0 = new CUnkScriptSpeaker;
        }
        return g_unk0x0065bbf0;
    }

    char m_unk0x00[0x50];
};

class CUnkMenuSfxLoader {
public:
    void Unk0x0053fd70(); // menu_sound_loading.cpp
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // the path of a file
};

class CUnkLabelSet {
public:
    void Unk0x004de1f0();                     // leaf_methods_three.cpp
    void Unk0x004ddfe0(CDaviIniFile* p_file); // leaf_methods_three.cpp
};

class CUnkMarkedState {
public:
    void Unk0x005327d0(); // sibling_shapes.cpp
};

class CUnkCardMessageState {
public:
    void Unk0x0053ff40(void* p_context);
    void Unk0x00532500(void* p_context);
    void Unk0x00540040(void* p_context);
    void Unk0x0053fe10();
    float Unk0x005326c0(); // trivial_methods.cpp

    char m_unk0x00[0x74];
    float m_time;     // 0x74
    bool m_hasSound;  // 0x78
    int m_click;      // 0x7c
    int m_focus;      // 0x80
};

#pragma auto_inline(off)
// Reads the state's labels from its file.
// FUNCTION: KNIGHTRIDER 0x00532500
void CUnkCardMessageState::Unk0x00532500(void* p_context)
{
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0("MCStrings.INI", "TextLanguage");
    CDaviRCPtr<CDaviIniFile> file = CDaviIniFileSystem::Default()->OpenCounted(path);
    CUnkLabelSet* labels = reinterpret_cast<CUnkLabelSet*>(m_unk0x00 + 0x48);
    labels->Unk0x004de1f0();
    labels->Unk0x004ddfe0(file.Get());
    reinterpret_cast<CUnkMarkedState*>(this)->Unk0x005327d0();
}

// STUB: KNIGHTRIDER 0x00540040
void CUnkCardMessageState::Unk0x00540040(void* p_context)
{
}

// FUNCTION: KNIGHTRIDER 0x0053fe10
void CUnkCardMessageState::Unk0x0053fe10()
{
    m_click = CUnkScriptSpeaker::Get()->Unk0x004e8550("MS_BUTTONCLICK").m_sound;
    if (m_click == -1) {
        reinterpret_cast<CUnkMenuSfxLoader*>(this)->Unk0x0053fd70();
        m_click = CUnkScriptSpeaker::Get()->Unk0x004e8550("MS_BUTTONCLICK").m_sound;
        m_hasSound = true;
    }
    else {
        m_hasSound = false;
    }
    m_focus = CUnkScriptSpeaker::Get()->Unk0x004e8550("MS_FOCUSCHANGE").m_sound;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0053ff40
void CUnkCardMessageState::Unk0x0053ff40(void* p_context)
{
    Unk0x00532500(p_context);
    Unk0x00540040(p_context);
    m_time = reinterpret_cast<CUnk0x00483ec0*>(Unk0x00484500())
                 ->Unk0x00483ec0()
                 ->Unk0x004dc210("MemoryCard")
                 ->Unk0x004dca10("MessageTime", DaviString::Format("%.2f", Unk0x005326c0()).Text())
                 ->Unk0x004dd850()
                 .ToFloat();
    Unk0x0053fe10();
}

class CUnk0x004ddfc0 {
public:
    CUnk0x004ddfc0(); // davi_language.cpp

    char m_unk0x00[0x1c];
};

extern CUnk0x004ddfc0* g_unk0x0065b624; // the text table

static __forceinline CUnkLabelSet* Labels()
{
    if (!g_unk0x0065b624) {
        g_unk0x0065b624 = new CUnk0x004ddfc0;
    }
    return reinterpret_cast<CUnkLabelSet*>(g_unk0x0065b624);
}

class CUnk0x00530990 {
public:
    void Unk0x00530990(const int& p_value); // small_methods.cpp
};

static inline int ReadLanguage(CDaviIniFile* p_file)
{
    CDaviSettingCategory* general = reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("General");
    return general->Unk0x004dca10("Language", "1")
        ->Unk0x004dd850()
        .ToInt();
}

static inline void SetLanguage(char* p_settings, int p_language)
{
    reinterpret_cast<CUnk0x00530990*>(p_settings + 0xa8)->Unk0x00530990(p_language);
}

class CUnk0x0041a680 {
public:
    void Unk0x0041a680();

    char m_unk0x00[0x3ac];
    char* m_settings; // 0x3ac
};

// Reads the chosen language and loads its texts.
// FUNCTION: KNIGHTRIDER 0x0041a680
void CUnk0x0041a680::Unk0x0041a680()
{
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(this)->Unk0x004844c0("Language.ini", "common");
    CDaviIniFile* file = CDaviIniFileSystem::Default()->Open(path);
    int language = ReadLanguage(file);
    SetLanguage(m_settings, language);
    DaviString texts =
        reinterpret_cast<CUnk0x004844c0*>(this)->Unk0x004844c0("langstrings.ini", "TextLanguage");
    CDaviRCPtr<CDaviIniFile> strings = CDaviIniFileSystem::Default()->OpenCounted(texts);
    Labels()->Unk0x004de1f0();
    Labels()->Unk0x004ddfe0(strings.Get());
}
