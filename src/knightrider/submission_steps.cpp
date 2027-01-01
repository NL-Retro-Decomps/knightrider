// The steps of the state in which the parts of a mission are played: the briefing, what is said at the
// end of a part, and the score. Which classes are the game's and which are ours is in submission_state.h.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS

#include "submission_state.h"

class CAppGameStateBriefing : public CUnkHeld {
public:
    CAppGameStateBriefing(CAppGameStateGame* p_game, int p_count); // not written yet, at 0x0040b6f0

    char m_unk0x08[0x9c - 0x08];
};

extern const float g_unk0x0060e420; // float_constants.cpp: 1

// Makes the state of the briefing, always, and hands it the number of briefings that the part has.
// FUNCTION: KNIGHTRIDER 0x004181c0
void CAppGameStateSubmission::Unk0x004181c0(void* p_unk)
{
    CUnkPlaySetup* setup = static_cast<CUnkPlayStep*>(p_unk)->m_app->m_setup;
    setup->m_result.m_done = false;
    int part = m_part;
    CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(
        CUnkRowOf<CUnkPointerByDeleteThis>::Get(setup->m_tables.m_missions, Playing()->m_mission));
    CUnkPartRow* row = static_cast<CUnkPartRow*>(
        CUnkRowOf<CUnkMissionRef>::Get(setup->m_tables.m_parts, mission->m_parts->Unk0x0043f280(part)));
    int count = row->m_briefings->Unk0x00556ea0();
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(2, new CAppGameStateBriefing(m_game, count));
    PlayingInPlace()->m_eraDue = false;
}

// Turns the other sounds down when something is said at the end of the part.
// FUNCTION: KNIGHTRIDER 0x004185e0
void CAppGameStateSubmission::Unk0x004185e0(void* p_unk)
{
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(5, 0);
    m_speech = 0;
    m_sound = -1;
    CUnkTables* tables = &static_cast<CUnkPlayStep*>(p_unk)->m_app->m_setup->m_tables;
    CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(
        CUnkRowOf<CUnkPointerInPlace>::Get(tables->m_missions, Playing()->m_mission));
    int part = m_part;
    CUnkPartRow* row = static_cast<CUnkPartRow*>(
        CUnkRowOf<CUnkPointerInPlace>::Get(tables->m_parts, mission->m_parts->Unk0x0043f280(part)));
    if ((int) row->m_speeches->Unk0x00556ea0() > 0) {
        g_unk0x0065b5f4->Unk0x004d29f0("DIM_ON_SPEECH", 40);
    }
}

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

inline CUnkSoundHandle SoundNamed(CUnk0x0043fcc0* p_name)
{
    return CUnkScriptSpeaker::Get()->Unk0x004e8550(*static_cast<DaviString*>(p_name->Unk0x0043fcc0()));
}

// Plays what is said at the end of the part, one sound after the other.
// Does not match yet: only the scratch registers differ where the new sound is looked up in the list of sounds; the
// original has the sound bank in edx and the number in eax.
// FUNCTION: KNIGHTRIDER 0x004186f0
void CAppGameStateSubmission::Unk0x004186f0(void* p_unk)
{
    CUnkTables* tables = &static_cast<CUnkPlayStep*>(p_unk)->m_app->m_setup->m_tables;
    CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(
        CUnkRowOf<CUnkMissionRef>::Get(tables->m_missions, PlayingByCall()->m_mission));
    int part = m_part;
    CUnkPartRow* row = static_cast<CUnkPartRow*>(
        CUnkRowOf<CUnkPointerByCall>::Get(tables->m_parts, mission->m_parts->Unk0x0043f280(part)));
    int count = row->m_speeches->Unk0x00556ea0();
    if (m_sound != -1) {
        if (!reinterpret_cast<CUnkBankUser*>(g_unk0x0065b5f4->Sound(m_sound))->Unk0x004d3700()) {
            if (m_speech >= count) {
                g_unk0x0065b5f4->Unk0x004d29f0("DIM_ON_SPEECH", 100);
                reinterpret_cast<CUnk0x004185c0*>(this)->Unk0x004185c0(reinterpret_cast<int>(p_unk));
            }
            else {
                m_sound = -1;
            }
        }
    }
    else if (m_speech < count) {
        CUnkSpeechRow* speech = static_cast<CUnkSpeechRow*>(
            CUnkRowOf<CUnkMissionRef>::Get(tables->m_speeches, row->m_speeches->Unk0x0043f280(m_speech)));
        CUnk0x0043fcc0* name = speech->m_sound;
        CUnkSoundHandle& handle = reinterpret_cast<CUnkSoundHandle&>(m_sound);
        handle = SoundNamed(name);
        g_unk0x0065b5f4->Sound(m_sound)->Unk0x004d3680(0);
        m_speech++;
    }
    else {
        g_unk0x0065b5f4->Unk0x004d29f0("DIM_ON_SPEECH", 100);
        reinterpret_cast<CUnk0x004185c0*>(this)->Unk0x004185c0(reinterpret_cast<int>(p_unk));
    }
}

class CUnk0x0050a740 {
public:
    float Unk0x0050a760(); // driver_states.cpp: the damage, as a part of 1 (LIKELY)
};

// Adds the score of the part: for having done it, for the time that is left and for the health of KITT, by a percentage
// of the difficulty. Then the next part starts, or the mission is a success.
// Does not match yet: the original first adds 0x94 to the pointer to the setup and then stores the result and the score
// through it; here the compiler adds that to each of the two offsets, and pushes the name of the sound earlier.
// FUNCTION: KNIGHTRIDER 0x004188b0
void CAppGameStateSubmission::Unk0x004188b0(void* p_unk)
{
    CUnkPlayStep* step = static_cast<CUnkPlayStep*>(p_unk);
    CUnkPlayApp* app = step->m_app;
    CUnkTables* tables = &app->m_setup->m_tables;
    CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(
        CUnkRowOf<CUnkPointerByCall>::Get(tables->m_missions, PlayingWithCalls()->m_mission));
    int part = m_part;
    CUnkPartRow* row = static_cast<CUnkPartRow*>(
        CUnkRowOf<CUnkPointerByCall>::Get(tables->m_parts, mission->m_parts->Unk0x0043f280(part)));
    CUnkBonusRow* bonus = static_cast<CUnkBonusRow*>(
        CUnkRowOf<CUnkPointerByCall>::Get(tables->m_bonuses, row->m_bonus->Unk0x00530cd0()));
    CKittVehicle* kitt = Kitt();
    float now = step->m_time;
    float left = row->m_time->Unk0x00530cd0() - (now - m_since);
    if (left < 0.0f) {
        left = 0.0f;
    }
    unsigned int score = row->m_score->Unk0x00530cd0();
    score += (int) (bonus->m_perTime->Unk0x00530cd0() * left);
    CUnk0x00530cd0* perHealth = bonus->m_perHealth;
    float health = g_unk0x0060e420 - reinterpret_cast<CUnk0x0050a740*>(kitt)->Unk0x0050a760();
    score += (int) (perHealth->Unk0x00530cd0() * health * 100.0f);
    float factor = g_unk0x0060e420;
    switch (app->m_setup->m_difficulty) {
    case 0:
        factor = static_cast<CUnkLevelRow*>(CUnkRowOf<CUnkMissionRef>::Get(tables->m_levels, 1))
                     ->m_percentage->Unk0x00530cd0() *
                 0.01f;
        break;
    case 1:
        factor = static_cast<CUnkLevelRow*>(CUnkRowOf<CUnkPointerByCall>::Get(tables->m_levels, 2))
                     ->m_percentage->Unk0x00530cd0() *
                 0.01f;
        break;
    case 2:
        factor = static_cast<CUnkLevelRow*>(CUnkRowOf<CUnkMissionRef>::Get(tables->m_levels, 3))
                     ->m_percentage->Unk0x00530cd0() *
                 0.01f;
        break;
    }
    m_game->m_score += (int) (score * factor);
    m_part++;
    if (m_part < (int) mission->m_parts->Unk0x00556ea0()) {
        Unk0x004181c0(p_unk);
    }
    else {
        CUnkPlaySetup* setup = app->m_setup;
        setup->m_result.m_unk0x11 = true;
        CUnkPlayResult* result = &setup->m_result;
        result->m_outcome = 0;
        result->m_score = m_game->m_score;
        int sound = g_unk0x0065b5f4->Unk0x004d2b60("MISSION_SUCCESS", 0, 0).m_sound;
        g_unk0x0065b5f4->Sound(sound)->Unk0x004d3680(0);
        reinterpret_cast<CUnkFadeStarter*>(this)->Unk0x00418bc0(reinterpret_cast<int>(p_unk));
    }
}
