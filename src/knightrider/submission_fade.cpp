// The last step of a mission: the picture and the sound fade out. Which classes are the game's and which are ours is in
// submission_state.h.

#define DAVI_RC_CALLS_DELETE_THIS

#include "submission_state.h"

DaviString Unk0x0040c190(); // fixed_texts.cpp

extern const float g_unk0x0060e420; // float_constants.cpp: 1

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp: the object of that name
};

// What a sequence gets when it starts.
struct CUnkFrame {
    CUnkFrame(
        float p_time,
        float p_step,
        CUnkPlayApp* p_app,
        CUnkPlayTriggers* p_triggers,
        CAppGameStateSubmission* p_state)
        : m_time(p_time), m_step(p_step), m_app(p_app), m_triggers(p_triggers), m_state(p_state)
    {
    }

    float m_time;                     // 0x00
    float m_step;                     // 0x04
    CUnkPlayApp* m_app;               // 0x08
    CUnkPlayTriggers* m_triggers;     // 0x0c
    CAppGameStateSubmission* m_state; // 0x10
};

class CUnkSequenceSet {
public:
    void Unk0x00431ac0(CUnkFrame* p_frame); // row_growth_and_walks.cpp
};

// Fades the picture and the sound out; then starts the sequences that 0x004b5270 finds and is finished.
// FUNCTION: KNIGHTRIDER 0x00418c20
void CAppGameStateSubmission::Unk0x00418c20(void* p_unk)
{
    CUnkPlayStep* step = static_cast<CUnkPlayStep*>(p_unk);
    if (m_faded >= g_unk0x0060e420) {
        m_fade->m_part = -1.0f;
        m_fade = 0;
        CUnk0x004b5270* triggers = reinterpret_cast<CUnk0x004b5270*>(m_game->m_triggers);
        CUnkSequenceSet* sequences = static_cast<CUnkSequenceSet*>(triggers->Unk0x004b5270(Unk0x0040c190()));
        CUnkFrame frame(step->m_time, step->m_step, step->m_app, m_game->m_triggers, this);
        sequences->Unk0x00431ac0(&frame);
        m_finished = true;
    }
    else {
        g_unk0x0065b5f4->Unk0x004d29f0("DIM_ON_SPEECH", (int) ((g_unk0x0060e420 - m_faded) * 100.0f));
        m_fade->SetPart(m_faded);
        CUnkTables* tables = &step->m_app->m_setup->m_tables;
        CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(
            CUnkRowOf<CUnkPointerInPlace>::Get(tables->m_missions, Playing()->m_mission));
        float passed = step->m_step;
        m_faded += passed / mission->m_fadeTime->Unk0x00530cd0();
    }
}
