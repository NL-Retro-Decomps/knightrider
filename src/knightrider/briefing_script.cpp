// The first step of the briefing: it reads the script of this part of the mission, and chooses the font of the subtitles.
// The texts are the game's own. Which names are the game's is in briefing_state.h.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS

#include "briefing_state.h"
#include "davi_setting.h"

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // hundred_byte_methods.cpp: the settings of the application
};

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_object); // leaf_methods_assignments.cpp: lets a counted pointer point to it
};

class CUnkStepLoader {
public:
    bool Unk0x00553440(const DaviString& p_path); // loop_sounds_and_steps.cpp
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

class CUnkMenuFont : public CDaviRC {
public:
    DaviString m_name; // 0x08
};

// A pointer to a font, released in place with a call of DeleteThis.
struct CUnkFontHeld {
    ~CUnkFontHeld()
    {
        if (m_object) {
            reinterpret_cast<CUnkReleased*>(m_object)->ReleaseByDeleteThis();
        }
    }
    CUnkFontHeld& operator=(const CUnkFontHeld& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkReleased*>(m_object)->ReleaseByDeleteThis();
        }
        m_object = p_other.m_object;
        return *this;
    }
    CUnkMenuFont* Get() const { return m_object; }

    CUnkMenuFont* m_object; // 0x00
};

class CUnkMenuFonts {
public:
    CUnkFontHeld Unk0x00484510(const DaviString& p_name); // menu_settings.cpp
};

class CUnkLoadedFont;

class CUnkFontRows {
public:
    CUnkLoadedFont* Unk0x00486f70(const DaviString& p_name, void* p_application); // font_row_finding.cpp
};

// The texts of the briefing, as far as used here; it starts at 0x64 of the state.
struct CUnkSubtitles {
    char m_unk0x00[0x10];
    CDaviRCPtr<CUnkMenuFont> m_font; // 0x10
    float m_lineWidth;               // 0x14
    float m_fontSize;                // 0x18
};

// The state that holds this one, and the one that holds that, each released as the original does it here. Forced: without
// it the compiler calls the destructors.
struct CUnkParentReleased {
    CUnkParentReleased(const CDaviRCPtr<CDaviGameState>& p_other)
    {
        CDaviRCPtr<CDaviGameState>* state = reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this);
        state->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(p_other);
    }
    __forceinline ~CUnkParentReleased()
    {
        if (m_object) {
            reinterpret_cast<CUnkReleased*>(m_object)->ReleaseByDeleteThis();
        }
    }
    CDaviGameState* Get() const { return m_object; }

    CDaviGameState* m_object; // 0x00
};

struct CUnkPlayingReleased {
    __forceinline ~CUnkPlayingReleased()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    CDaviRC* Get() const { return m_object; }

    CDaviRC* m_object; // 0x00
};

static inline CAppGameStatePlaying* PlayingOfState(CAppGameStateSubmission* p_state)
{
    typedef CUnkPlayingReleased (CLeaf0x0040bd90::*Getter)() const;
    Getter get = reinterpret_cast<Getter>(&CLeaf0x0040bd90::Unk0x0040bd90);
    return dynamic_cast<CAppGameStatePlaying*>(
        reinterpret_cast<CDaviGameState*>((reinterpret_cast<const CLeaf0x0040bd90*>(p_state)->*get)().Get()));
}

static inline CDaviSettingList* Settings(CUnkPlayApp* p_app)
{
    return reinterpret_cast<CUnk0x00483ec0*>(p_app)->Unk0x00483ec0();
}

static inline CUnkMenuFonts* Fonts(CUnkPlayApp* p_app)
{
    return reinterpret_cast<CUnkMenuFonts*>(p_app);
}

// Does not match yet: the original has one more place of four bytes on the stack, and deletes the font in place at the end.
// FUNCTION: KNIGHTRIDER 0x0040ba10
void CAppGameStateBriefing::Unk0x0040ba10(CUnkPlayStep* p_step)
{
    CUnkTables* tables = Tables(p_step);
    CAppGameStateSubmission* submission =
        dynamic_cast<CAppGameStateSubmission*>(CUnkParentReleased(m_parent).Get());
    int part = submission->m_part;
    CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(
        CUnkRowOf<CUnkPointerByCall>::Get(tables->m_missions, PlayingOfState(submission)->m_mission));
    int id = mission->m_parts->Unk0x0043f280(part);
    CUnkPartRow* row = static_cast<CUnkPartRow*>(CUnkRowOf<CUnkPointerByCall>::Get(tables->m_parts, id));
    const DaviString& script = *static_cast<DaviString*>(row->m_script->Unk0x0043fcc0());

    CUnkPlayApp* app = p_step->m_app;
    CDaviRCPtr<CAppMissionCompiler>& compiler = app->m_compiler;
    if (!compiler.Get()) {
        reinterpret_cast<CUnk0x004c5b50&>(compiler).Unk0x004c5b50(
            reinterpret_cast<CUnkMarked*>(new CAppMissionCompiler));
        bool messages = Settings(app)
                            ->Unk0x004dc210("DaemonCompiler")
                            ->Unk0x004dca10("GenerateEventMessages", "0")
                            ->Unk0x004dd850()
                            .ToBool();
        if (messages) {
            compiler->m_generateMessages = true;
        }
        else {
            compiler->m_generateMessages = false;
        }
    }
    CAppMissionCompiler* loader = compiler.Get();
    {
        DaviString folder("MissionScripts");
        DaviString path = reinterpret_cast<CUnk0x004844c0*>(p_step->m_app)->Unk0x004844c0(script, folder);
        reinterpret_cast<CUnkStepLoader*>(loader)->Unk0x00553440(path);
    }
    loader->m_part = id;

    CDaviSettingList* list = Settings(p_step->m_app);
    CDaviSettingCategory* settings = list->Unk0x004dc210("Subtitles");
    float lineWidth = settings->Unk0x004dca10("LineWidth", "0.64")->Unk0x004dd850().ToFloat();
    DaviString fontName = settings->Unk0x004dca10("FontName", "Atarian")->Unk0x004dd850();
    float fontSize = settings->Unk0x004dca10("FontSize", "1")->Unk0x004dd850().ToFloat();
    CUnkFontHeld font = Fonts(p_step->m_app)->Unk0x00484510(fontName);
    if (!font.Get()) {
        CUnkPlayApp* application = p_step->m_app;
        reinterpret_cast<CUnkFontRows*>(reinterpret_cast<char*>(application) + 0xf0)
            ->Unk0x00486f70(fontName + ".ini", application);
        font = Fonts(p_step->m_app)->Unk0x00484510(fontName);
    }
    CUnkSubtitles* subtitles = reinterpret_cast<CUnkSubtitles*>(&m_unk0x64);
    CUnkMenuFont* chosen = font.Get();
    if (chosen) {
        chosen->AddRef();
    }
    if (subtitles->m_font.Get()) {
        subtitles->m_font.Get()->Release();
    }
    *reinterpret_cast<CUnkMenuFont**>(&subtitles->m_font) = font.Get();
    subtitles->m_lineWidth = lineWidth;
    subtitles->m_fontSize = fontSize;
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(2, 0);
}
