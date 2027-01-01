// Making the level of a mission while it is loaded. CAppGameLevel, CAICheapTrafficGenerator and CDaviNiScene are the game's
// names (from its RTTI); which others are, is in loading_state.h.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS

#include "ini_file.h"
#include "loading_state.h"

class CAICheapTrafficGenerator {
public:
    CAICheapTrafficGenerator(bool p_unk); // counted_constructors.cpp

    char m_unk0x00[0x50];
};

class CUnkTimeOfDay {
public:
    void Unk0x004e8ba0(CDaviSettingList* p_settings); // effect_and_level_forwards.cpp: reads whether it is night
};

// The pointer to the new scene. The level takes it with a call, and it ends with a call of DeleteThis.
struct CUnkNewScene {
    CUnkNewScene(CDaviNiScene* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkNewScene()
    {
        if (m_object) {
            m_object->ReleaseByDeleteThis();
        }
    }

    CDaviNiScene* m_object; // 0x00
};

class CUnkInitializer {
public:
    void Unk0x004b4b80(void* p_unk); // strip_and_sun_makers.cpp: starts every type of the level
};

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_object); // leaf_methods_assignments.cpp: lets a counted pointer point to it
};

// The table at 0x28, which submission_state.h has no name for.
static inline CUnkTrackRow* Track(CUnkTables& p_tables, int p_id)
{
    CUnk0x0043fc80* tracks = *reinterpret_cast<CUnk0x0043fc80**>(&p_tables.m_unk0x24[0x28 - 0x24]);
    return static_cast<CUnkTrackRow*>(CUnkRowOf<CUnkMissionRef>::Get(tracks, p_id));
}

// The number of the property at 0x1c of the row of the mission.
static inline int TrackOf(CUnkTables& p_tables, int p_mission)
{
    CUnkMissionRow* row = static_cast<CUnkMissionRow*>(CUnkRowOf<CUnkMissionRef>::Get(p_tables.m_missions, p_mission));
    return (*reinterpret_cast<CUnk0x00530cd0**>(row->m_unk0x1c))->Unk0x00530cd0();
}

// Makes the level, with a generator of traffic when its row asks for it, gives it to the state of the game, and reads from
// the file of the level whether it is night.
// FUNCTION: KNIGHTRIDER 0x0040e8b0
void CAppGameStateLoading::Unk0x0040e8b0(CUnkPlayStep* p_step)
{
    CUnkPlayApp* app = p_step->m_app;
    // A reference, not a pointer: that was found by trying, and with a pointer the registers are others.
    CUnkTables& tables = app->m_setup->m_tables;
    int mission = Setup(p_step)->Mission();
    CAppGameLevel* level;
    if (Track(tables, TrackOf(tables, mission))->m_traffic->Unk0x00530cd0()) {
        level = new CAppGameLevel(new CAICheapTrafficGenerator(false));
    }
    else {
        level = new CAppGameLevel(0);
    }
    reinterpret_cast<CUnk0x004c5b50*>(&GameByCall()->m_triggers)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(level));
    level->m_unk0xa8 = 1;
    Unk0x0040eb30(p_step);
    // The cast stands here and not in a function of CUnkNewScene: with one function more the compiler calls two of the
    // releases above. Found by trying.
    level->m_scene = reinterpret_cast<const CDaviRCPtr<CFixedProperty>&>(CUnkNewScene(new CDaviNiScene));
    int track = TrackOf(tables, mission);
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(app)->Unk0x004844c0(
        *static_cast<DaviString*>(Track(tables, track)->m_file->Unk0x0043fcc0()), "Tracks");
    level->m_time->Unk0x004e8ba0(reinterpret_cast<CDaviSettingList*>(CDaviIniFileSystem::Default()->Open(path)));
    CUnkLoadingStart start(*p_step, level, this);
    reinterpret_cast<CUnkInitializer*>(level)->Unk0x004b4b80(&start);
    level->m_physicsOn = true;
}
