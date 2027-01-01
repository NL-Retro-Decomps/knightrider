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
