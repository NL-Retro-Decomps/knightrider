// How long the briefing waits before its next step. Which names are the game's is in briefing_state.h.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS

#include "briefing_state.h"

// GLOBAL: KNIGHTRIDER 0x00633080
// ??_R0?AVCAppGameStateSubmission@@@8

// Starts the sixth step, which waits for the time that the part of the mission gives (0x0040cfc0).
// FUNCTION: KNIGHTRIDER 0x0040ce70
void CAppGameStateBriefing::Unk0x0040ce70(CUnkPlayStep* p_step)
{
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(6, 0);
    m_time = 0.0f;
    CUnkTables* tables = Tables(p_step);
    CAppGameStateSubmission* submission = SubmissionInPlace();
    int part = submission->m_part;
    CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(
        CUnkRowOf<CUnkPointerByDeleteThis>::Get(tables->m_missions, submission->Playing()->m_mission));
    CUnkPartRow* row = static_cast<CUnkPartRow*>(
        CUnkRowOf<CUnkPointerInPlace>::Get(tables->m_parts, mission->m_parts->Unk0x0043f280(part)));
    m_limit = static_cast<float>(row->m_lastWait->Unk0x00530cd0());
}

// Starts the fourth step, which waits before the next briefing (0x0040d150) for the time that belongs to it, or not at
// all when there is no time for it. Then 0x0040c1d0 goes to the third step, which starts that briefing. The number of
// times goes through a float, as in the original. That the list is read into a variable again was found by trying;
// without it one register is another.
// FUNCTION: KNIGHTRIDER 0x0040cff0
void CAppGameStateBriefing::Unk0x0040cff0(CUnkPlayStep* p_step)
{
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(4, 0);
    m_time = 0.0f;
    CUnkTables* tables = Tables(p_step);
    CAppGameStateSubmission* submission = SubmissionInPlace();
    int part = submission->m_part;
    CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(
        CUnkRowOf<CUnkPointerByDeleteThis>::Get(tables->m_missions, submission->Playing()->m_mission));
    CUnkPartRow* row = static_cast<CUnkPartRow*>(
        CUnkRowOf<CUnkPointerByDeleteThis>::Get(tables->m_parts, mission->m_parts->Unk0x0043f280(part)));
    float count = static_cast<float>(
        static_cast<int>(reinterpret_cast<CFixedPropIntList*>(row->m_waits)->Unk0x00556ea0()));
    int whole = static_cast<int>(count);
    if (m_next >= whole) {
        m_limit = 0.0f;
    }
    else {
        CFixedPropFloatList* list = row->m_waits;
        m_limit = list->Unk0x0043f4d0(m_next);
    }
}
