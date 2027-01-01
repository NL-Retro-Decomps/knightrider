// Two steps of the briefing that lead on to the next one. Which names are the game's is in briefing_state.h.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS

#include "briefing_state.h"
#include "davi_setting.h"

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // hundred_byte_methods.cpp: the settings of the application
};

class CUnk0x0040ad90 {
public:
    void Unk0x0040ad90(); // small_methods.cpp
};

class CUnk0x004ddfc0 {
public:
    CUnk0x004ddfc0(); // davi_language.cpp

    const DaviString& Unk0x004de250(int p_number); // davi_language.cpp: the text of that number

    char m_unk0x00[0x1c];
};

extern CUnk0x004ddfc0* g_unk0x0065b624; // small_calls.cpp

static __forceinline CUnk0x004ddfc0* Texts()
{
    if (!g_unk0x0065b624) {
        g_unk0x0065b624 = new CUnk0x004ddfc0;
    }
    return g_unk0x0065b624;
}

// What the display of the car shows, as far as used here.
struct CUnkDisplayedText {
    char m_unk0x00[0x1c];
    DaviString m_text; // 0x1c
    bool m_changed;    // 0x20
};

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_object); // leaf_methods_assignments.cpp: lets a counted pointer point to it
};

// After the wait, the third step starts the next briefing. When there are any, the other sounds become softer.
// FUNCTION: KNIGHTRIDER 0x0040c1d0
void CAppGameStateBriefing::Unk0x0040c1d0(CUnkPlayStep* p_step)
{
    m_sound = -1;
    CUnkTables* tables = Tables(p_step);
    CAppGameStateSubmission* submission = SubmissionByDeleteThis();
    int part = submission->m_part;
    CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(
        CUnkRowOf<CUnkPointerByDeleteThis>::Get(tables->m_missions, submission->Playing()->m_mission));
    CUnkPartRow* row = static_cast<CUnkPartRow*>(
        CUnkRowOf<CDaviRCPtr<CUnkMissionData> >::Get(tables->m_parts, mission->m_parts->Unk0x0043f280(part)));
    if (static_cast<int>(row->m_briefings->Unk0x00556ea0()) > 0) {
        g_unk0x0065b5f4->Unk0x004d29f0("DIM_ON_SPEECH", 40);
    }
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(3, 0);
}

// Ends the briefing: the seventh step starts the script of the mission, and the display of the car shows what the part
// is about.
// FUNCTION: KNIGHTRIDER 0x0040d180
void CAppGameStateBriefing::Unk0x0040d180(CUnkPlayStep* p_step)
{
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(7, 0);
    m_game->m_unk0x58->Unk0x0040ad90();
    CUnkPlayApp* app = p_step->m_app;
    CDaviRCPtr<CAppMissionCompiler>& compiler = app->m_compiler;
    if (!compiler.Get()) {
        reinterpret_cast<CUnk0x004c5b50&>(compiler).Unk0x004c5b50(
            reinterpret_cast<CUnkMarked*>(new CAppMissionCompiler));
        bool messages = reinterpret_cast<CUnk0x00483ec0*>(app)
                            ->Unk0x00483ec0()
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
    compiler->m_unk0x75 = true;
    CVehicle* vehicle = m_game->m_vehicle; // in a variable first, as in Kitt() of submission_state.h
    CKittVehicle* kitt = dynamic_cast<CKittVehicle*>(vehicle);
    if (kitt) {
        CUnkTables* tables = Tables(p_step);
        CAppGameStateSubmission* submission = SubmissionByDeleteThis();
        int part = submission->m_part;
        CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(
            CUnkRowOf<CDaviRCPtr<CUnkMissionData> >::Get(tables->m_missions, PlayingOf(submission)->m_mission));
        CUnkPartRow* row = static_cast<CUnkPartRow*>(
            CUnkRowOf<CDaviRCPtr<CUnkMissionData> >::Get(tables->m_parts, mission->m_parts->Unk0x0043f280(part)));
        CUnk0x00530cd0* goal = row->m_goal;
        CUnk0x004ddfc0* texts = Texts();
        CUnkDisplayedText* display = reinterpret_cast<CUnkDisplayedText*>(kitt->m_display);
        display->m_text = texts->Unk0x004de250(goal->Unk0x00530cd0());
        display->m_changed = true;
    }
}

class CUnkPropertyRef1 : public CDaviRCPtr<CFixedProperty> {};

class CUnk0x0043fc60 {
public:
    CUnkPropertyRef1 Unk0x0043fc60(int p_index); // form_player_list.cpp: the row at that place
};

struct CUnkTitledEntry;

class CUnkTitleList {
public:
    CUnkTitledEntry* Unk0x0041e3a0(const DaviString& p_name); // leaf_methods_three.cpp
};

class CUnkNamedStates {
public:
    CDaviGameState* Unk0x00420520(const DaviString& p_name); // named_state_lookup.cpp
};

class CUnk0x00420450 {
public:
    void Unk0x00420450(void* p_position); // movie_sequence.cpp
};

class CUnk0x00431ab0 {
public:
    void* Unk0x00431ab0(); // trivial_methods.cpp
};

class CUnk0x004b5270;
void* Unk0x0043c100(CUnk0x004b5270* p_unk); // name_lookups.cpp: the type of the camera triggers of a level

// The getter of the values at 0x14 has this name, because the linker folded it with the one of an ini file.
class CDaviIniFile {
public:
    int SectionCount() const; // ini_file.cpp
};

struct CUnkScriptValueFormula {
    float Unk0x004665b0(); // mission_difficulty.cpp
};

struct CUnkCameraPart {
    char m_unk0x00[0x24];
    CUnkScriptValueFormula* m_distance; // 0x24
};

struct CUnkCameraRow {
    char m_unk0x00[0x18];
    CUnk0x0043fcc0* m_name; // 0x18
};

struct CUnkRowCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CDaviCameraProperty {
public:
    virtual ~CDaviCameraProperty();
};

// GLOBAL: KNIGHTRIDER 0x00632430
// ??_R0?AVCAppCameraPropertyFollowVehicle@@@8

class CAppCameraPropertyFollowVehicle : public CDaviCameraProperty {};

class CLeaf0x004034b0 {
public:
    void Unk0x004034b0(float p_unk); // leaf_getters_50.cpp
};

class CUnk0x0050b930 {
public:
    void Unk0x0050b930(float p_gas); // small_methods2.cpp
};

class CUnk0x0050b950 {
public:
    void Unk0x0050b950(float p_brake); // small_methods2.cpp
};

class CUnk0x0050b9b0 {
public:
    void Unk0x0050b9b0(int p_unk); // small_methods2.cpp
};

class CUnk0x0050b9d0 {
public:
    void Unk0x0050b9d0(int p_unk); // small_methods2.cpp
};

struct CUnkBriefedControls {
    char m_unk0x00[0xdc];
    void* m_strategy; // 0xdc
    char m_unk0xe0[0x198 - 0xe0];
    bool m_unk0x198;
    bool m_unk0x199;
};

struct CUnkBriefedVehicle {
    char m_unk0x00[0x270];
    CUnkBriefedControls* m_controls; // 0x270
};

// Does not match yet: the instructions are the same, but some values are in other registers.
// The last step: sets the cameras that follow a vehicle for this part of the mission, puts the vehicles in their place and
// hands the car to the player.
// FUNCTION: KNIGHTRIDER 0x0040d380
void CAppGameStateBriefing::Unk0x0040d380(CUnkPlayStep* p_step)
{
    CUnkPlayApp* app = p_step->m_app;
    CUnkTables* tables = &app->m_setup->m_tables;
    CAppGameStateSubmission* submission = Submission();
    int part = submission->m_part;
    CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(
        CUnkRowOf<CUnkPointerByCall>::Get(tables->m_missions, submission->PlayingWithCalls()->m_mission));
    CUnkPartRow* row = static_cast<CUnkPartRow*>(
        CUnkRowOf<CUnkPointerByCall>::Get(tables->m_parts, mission->m_parts->Unk0x0043f280(part)));
    int count = static_cast<CUnkRowCount*>(reinterpret_cast<CUnk0x0043fcc0*>(tables->m_cameras)->Unk0x0043fcc0())->m_count;
    for (int i = 0; i < count; i++) {
        CUnkCameraRow* camera = reinterpret_cast<CUnkCameraRow*>(tables->m_cameras->Unk0x0043fc60(i).Get());
        CUnk0x0043fcc0* name = camera->m_name;
        CUnkNamedStates* director = m_game->m_director;
        CUnkTitleList* properties = reinterpret_cast<CUnkTitleList*>(director->Unk0x00420520(*static_cast<DaviString*>(name->Unk0x0043fcc0())));
        CUnkTitledEntry* property = properties->Unk0x0041e3a0("FollowVehicle");
        if (property) {
            float distance = reinterpret_cast<CUnkCameraPart*>(reinterpret_cast<CDaviIniFile*>(row->m_bonus)->SectionCount())
                                 ->m_distance->Unk0x004665b0();
            CAppCameraPropertyFollowVehicle* follow =
                dynamic_cast<CAppCameraPropertyFollowVehicle*>(reinterpret_cast<CDaviCameraProperty*>(property));
            reinterpret_cast<CLeaf0x004034b0*>(follow)->Unk0x004034b0(distance);
        }
    }
    void* triggers = Unk0x0043c100(reinterpret_cast<CUnk0x004b5270*>(m_game->m_triggers));
    CAppGameStateGame* game = m_game;
    CUnkNamedStates* movies = game->m_director;
    reinterpret_cast<CUnk0x00420450*>(movies)->Unk0x00420450(static_cast<CUnk0x00431ab0*>(triggers)->Unk0x00431ab0());
    Unk0x0040d9e0(p_step);
    CUnkBriefedControls* controls = reinterpret_cast<CUnkBriefedVehicle*>(m_game->m_vehicle)->m_controls;
    controls->m_unk0x198 = true;
    controls->m_unk0x199 = app->m_setup->m_unk0x16c == 1;
    static_cast<CUnk0x0050b9d0*>(controls->m_strategy)->Unk0x0050b9d0(0);
    static_cast<CUnk0x0050b950*>(controls->m_strategy)->Unk0x0050b950(0.0f);
    static_cast<CUnk0x0050b930*>(controls->m_strategy)->Unk0x0050b930(0.0f);
    static_cast<CUnk0x0050b9b0*>(controls->m_strategy)->Unk0x0050b9b0(1);
    m_finished = true;
}
