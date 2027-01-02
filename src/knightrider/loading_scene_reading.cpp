// Reading the scene of a mission while it is loaded, with the settings in the file of its track. CONFIRMED: 0x00412800 is
// a method of CAppGameStateLoading; 0x00412e10, slot 1 of its vtable (0x0060e7b8), calls it with its own this pointer.
// CAppGameStateLoading, CDaviNiScene, CDaviNiCamera, CTimeOfDaySettings and CVehicleLighting are the game's names (from its
// RTTI); the other names are ours. The state and the level are described here only as far as they are used;
// loading_state.h has more of them.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_array.h"
#include "davi_string.h"

// Only what is used here, so that emptying it stays a call.
template <>
class DaviArray<DaviString> {
public:
    DaviArray();
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

protected:
    DaviString* m_items; // 0x00
    int m_count;         // 0x04
    int m_capacity;      // 0x08
};

#include "briefing_state.h"
#include "davi_setting.h"
#include "ini_file.h"

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: a path
};

class CDaviNiCamera;
class CUnkViewCamera;
class CUnkTextNode;
class CUnkMorphedNode;
struct CUnkFogNode;
struct CUnkDrawContext;

class CDaviNiScene {
public:
    bool Unk0x0048a290(const DaviString& p_path, DaviString& p_error, void* p_owner); // scene_file_loading.cpp
    CDaviRCPtr<CDaviNiCamera> Unk0x0048a4b0();                                        // scene_camera_making.cpp
};

class CUnk0x00485c50 {
public:
    void Unk0x00485c50(int p_unk); // trivial_methods.cpp
};

struct CUnkSceneCamera {
    char m_unk0x00[0x08];
    CUnkViewCamera* m_node; // 0x08
};

// What is used here of a CDaviNiScene.
struct CUnkSceneParts {
    char m_unk0x00[0x08];
    void* m_node;                // 0x08
    CUnk0x00485c50 m_unk0x0c;    // 0x0c
    char m_unk0x0d[0x14 - 0x0d];
    CUnkSceneCamera** m_cameras; // 0x14
    int m_count;                 // 0x18
};

class CUnkTrafficStarter {
public:
    virtual void VUnk0x00(CDaviIniFile* p_file, void* p_start); // vtable+0x00
};

struct CUnkSceneLevel {
    CDaviNiScene* Scene() const { return m_scene; }
    CUnkSceneParts* Parts() const { return reinterpret_cast<CUnkSceneParts*>(m_scene); }

    char m_unk0x00[0x60];
    CDaviNiScene* m_scene; // 0x60
    char m_unk0x64[0xa4 - 0x64];
    CUnkTrafficStarter* m_traffic; // 0xa4
};

// A row of the table at 0x28 of CUnkTables, as in loading_state.h.
struct CUnkTrackRow {
    char m_unk0x00[0x18];
    CUnk0x0043fcc0* m_scene;   // 0x18: the name of the file with its scene
    CUnk0x0043fcc0* m_file;    // 0x1c: the name of the file with its settings
    CUnk0x00530cd0* m_traffic; // 0x20: whether there is other traffic
};

// As CUnkParentByCall, always inline.
class CUnkParentHeld {
public:
    __forceinline CUnkParentHeld(const CDaviRCPtr<CDaviGameState>& p_other)
    {
        CDaviRCPtr<CDaviGameState>* state = reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(&m_state);
        state->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(p_other);
    }
    CDaviGameState* Get() const { return static_cast<CDaviGameState*>(m_state.Get()); }

    CUnkPointerByCall m_state; // 0x00
};

class CAppGameStateLoading : public CAppGameState {
public:
    bool Unk0x00412800(CUnkPlayStep* p_step);

    static CUnkSceneLevel* Level(CAppGameStateGame* p_game)
    {
        return reinterpret_cast<CUnkSceneLevel*>(p_game->m_triggers);
    }

    // The state that holds this one, looked up once; three times the same, with the pointer to it released differently.
    __forceinline CAppGameStateGame* GameByGetter()
    {
        if (!m_game) {
            typedef CDaviRCPtr<CDaviGameState> (CLeaf0x0040bd90::*Getter)() const;
            Getter get = reinterpret_cast<Getter>(&CLeaf0x0040bd90::Unk0x0040bd90);
            m_game = dynamic_cast<CAppGameStateGame*>((reinterpret_cast<const CLeaf0x0040bd90*>(this)->*get)().Get());
        }
        return m_game;
    }
    __forceinline CAppGameStateGame* GameWithCalls()
    {
        if (!m_game) {
            typedef CUnkPointerByCall (CLeaf0x0040bd90::*Getter)() const;
            Getter get = reinterpret_cast<Getter>(&CLeaf0x0040bd90::Unk0x0040bd90);
            m_game = dynamic_cast<CAppGameStateGame*>(
                static_cast<CDaviGameState*>((reinterpret_cast<const CLeaf0x0040bd90*>(this)->*get)().Get()));
        }
        return m_game;
    }
    __forceinline CAppGameStateGame* GameByCall()
    {
        if (!m_game) {
            m_game = dynamic_cast<CAppGameStateGame*>(CUnkParentHeld(m_parent).Get());
        }
        return m_game;
    }

    int m_unk0x2c;             // 0x2c
    int m_unk0x30;             // 0x30
    CAppGameStateGame* m_game; // 0x34
};

// As in loading_state.h.
struct CUnkLoadingStart {
    CUnkLoadingStart(const CUnkPlayStep& p_step, CUnkSceneLevel* p_level, CAppGameStateLoading* p_state)
        : m_time(Time(p_step)), m_step(Step(p_step)), m_app(p_step.m_app), m_level(p_level), m_state(p_state)
    {
    }
    static float Time(const CUnkPlayStep& p_step) { return p_step.m_time; }
    static float Step(const CUnkPlayStep& p_step) { return p_step.m_step; }

    float m_time;                  // 0x00
    float m_step;                  // 0x04
    CUnkPlayApp* m_app;            // 0x08
    CUnkSceneLevel* m_level;       // 0x0c
    CAppGameStateLoading* m_state; // 0x10
};

class CUnkTimeOfDay {
public:
    void Unk0x004e8ba0(CDaviSettingList* p_settings); // effect_and_level_forwards.cpp
};

class CUnkWordList {
public:
    int Unk0x004e8f30(CUnkTextNode* p_node, bool p_below); // scene_node_texts.cpp
};

// member_constructors2.cpp has the constructor.
class CTimeOfDaySettings : public CDaviObjectVirtual {
public:
    CTimeOfDaySettings();

    int m_unk0x04;                   // 0x04
    DaviArray<DaviString> m_unk0x08; // 0x08
    DaviArray<DaviString> m_unk0x14; // 0x14
    char m_unk0x20;                  // 0x20
};

class CUnk0x004abed0 {
public:
    void Unk0x004abf90(CDaviIniDiskFile* p_file, bool p_save); // effect_settings.cpp: reads the change of the colours

    char m_unk0x00[0x18];
};

class CUnkSceneMorpher {
public:
    void Unk0x004acbd0(CUnkMorphedNode* p_node); // scene_colour_morpher.cpp
};

class CUnkTrackOwner {
public:
    ~CUnkTrackOwner(); // pair_rows_and_distance.cpp
};

class CUnkStateHolder {
public:
    CUnkStateHolder(); // small_constructors.cpp

    int m_unk0x00;          // 0x00
    CUnk0x004abed0 m_state; // 0x04
    int m_unk0x1c;          // 0x1c
};

// The change of the colours of a scene: its constructor, its method and its destructor have other names of ours.
struct CUnkSceneColours : public CUnkStateHolder {
    ~CUnkSceneColours() { reinterpret_cast<CUnkTrackOwner*>(this)->~CUnkTrackOwner(); }
};

class CUnk0x00485860 {
public:
    void Unk0x00485860(IniSection* p_section); // settings_loaders.cpp
};

class CUnkViewLens {
public:
    void Unk0x004858c0(CUnkViewCamera* p_camera) const; // leaf_methods_three.cpp
};

class CUnkFirstView {
public:
    CUnkFirstView(); // rotator_and_wheel_steps.cpp

    float m_unk0x00[4];
};

class CUnk0x0041fd10 {
public:
    void Unk0x0041fd10(CDaviSettingList* p_list); // render_options.cpp
};

class CUnkFogSettings {
public:
    void Unk0x0041fbc0(CUnkFogNode* p_node); // fog_property_setting.cpp: releases the node
};

struct CUnkScaleSet {
    CUnkScaleSet(); // tiny_methods.cpp

    float m_unk0x00[5];
};

class CUnk0x00412db0 {
public:
    void* Unk0x00412db0(); // trivial_methods.cpp: the address of the pointer to the scene
};

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp: the scene
};

class CUnk0x00406bf0 {
public:
    int Unk0x00406bf0(); // trivial_methods.cpp: the node of the scene
};

class CVehicleLighting {
public:
    static void CreateSun(CUnkDrawContext* p_context, CDaviIniFile* p_file); // vehicle_lighting_sun.cpp
};

template <class P>
struct CUnkTracks {
    // As CUnkRowOf, always inline.
    static __forceinline void* Find(CUnk0x0043fc80* p_table, int p_id)
    {
        typedef P (CUnk0x0043fc80::*Finder)(int);
        Finder find = reinterpret_cast<Finder>(&CUnk0x0043fc80::Unk0x0043fc80);
        return (p_table->*find)(p_id).Get();
    }
    // The number of the property at 0x1c of the row of the mission.
    static __forceinline int Of(CUnkTables& p_tables, int p_mission)
    {
        CUnkMissionRow* row = static_cast<CUnkMissionRow*>(Find(p_tables.m_missions, p_mission));
        return (*reinterpret_cast<CUnk0x00530cd0**>(row->m_unk0x1c))->Unk0x00530cd0();
    }
    static __forceinline CUnkTrackRow* Row(CUnkTables& p_tables, int p_track)
    {
        CUnk0x0043fc80* tracks = *reinterpret_cast<CUnk0x0043fc80**>(&p_tables.m_unk0x24[0x28 - 0x24]);
        return static_cast<CUnkTrackRow*>(Find(tracks, p_track));
    }
};

static __forceinline DaviString TrackPath(CUnkPlayStep* p_step, CUnk0x0043fcc0* p_name, const DaviString& p_folder)
{
    CUnk0x004844c0* application = reinterpret_cast<CUnk0x004844c0*>(p_step->m_app);
    return application->Unk0x004844c0(*static_cast<DaviString*>(p_name->Unk0x0043fcc0()), p_folder);
}

typedef CUnkPointerByDeleteThis (CDaviNiScene::*CUnkCameraAdder)();
typedef CUnkPointerByDeleteThis (CDaviIniFileSystem::*CUnkFileOpener)(const DaviString&);

static inline CUnkLoadingStart StartOf(CUnkPlayStep* p_step, CAppGameStateLoading* p_state)
{
    return CUnkLoadingStart(*p_step, CAppGameStateLoading::Level(p_state->GameByCall()), p_state);
}

// Reads the scene of the track, and then from the file with its settings the words, the colours, the camera, the fog and
// the sun. Gives false when the scene cannot be read.
// FUNCTION: KNIGHTRIDER 0x00412800
bool CAppGameStateLoading::Unk0x00412800(CUnkPlayStep* p_step)
{
    CUnkTables& tables = p_step->m_app->m_setup->m_tables;
    int mission = *reinterpret_cast<const int*>(&p_step->m_app->m_setup->m_unk0x6c[0x8c - 0x6c]);
    int track = CUnkTracks<CUnkPointerByCall>::Of(tables, mission);
    DaviString error;
    DaviString scenePath = TrackPath(p_step, CUnkTracks<CUnkPointerByCall>::Row(tables, track)->m_scene, "Tracks");
    DaviString path = TrackPath(p_step, CUnkTracks<CUnkPointerByCall>::Row(tables, track)->m_file, "Tracks");
    CUnkSceneLevel* level = Level(GameWithCalls());
    if (!level->Scene()->Unk0x0048a290(scenePath, error, reinterpret_cast<void*>(1))) {
        return false;
    }
    CDaviIniFile* file = CDaviIniFileSystem::Default()->Open(path);
    CTimeOfDaySettings time;
    reinterpret_cast<CUnkTimeOfDay*>(&time)->Unk0x004e8ba0(reinterpret_cast<CDaviSettingList*>(file));
    reinterpret_cast<CUnkWordList*>(&time)->Unk0x004e8f30(static_cast<CUnkTextNode*>(level->Parts()->m_node), true);
    {
        CUnkSceneColours colours;
        colours.m_state.Unk0x004abf90(static_cast<CDaviIniDiskFile*>(file), false);
        reinterpret_cast<CUnkSceneMorpher*>(&colours)->Unk0x004acbd0(
            static_cast<CUnkMorphedNode*>(level->Parts()->m_node));
    }
    if (!Level(GameWithCalls())->Parts()->m_count) {
        (Level(GameWithCalls())->Scene()->*reinterpret_cast<CUnkCameraAdder>(&CDaviNiScene::Unk0x0048a4b0))();
    }
    Level(GameWithCalls())->Parts()->m_unk0x0c.Unk0x00485c50(0);
    CUnkFirstView view;
    reinterpret_cast<CUnk0x00485860*>(&view)->Unk0x00485860(
        reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210("Camera")));
    reinterpret_cast<CUnkViewLens*>(&view)->Unk0x004858c0(Level(GameByGetter())->Parts()->m_cameras[0]->m_node);
    CUnkScaleSet fog;
    reinterpret_cast<CUnk0x0041fd10*>(&fog)->Unk0x0041fd10(reinterpret_cast<CDaviSettingList*>(file));
    typedef void (CUnkFogSettings::*FogSetter)(CUnkParentInPlace);
    FogSetter set = reinterpret_cast<FogSetter>(&CUnkFogSettings::Unk0x0041fbc0);
    (reinterpret_cast<CUnkFogSettings*>(&fog)->*set)(reinterpret_cast<CUnkReleased*>(
        reinterpret_cast<CUnk0x00406bf0*>(reinterpret_cast<CUnk0x004a6b10*>(
            reinterpret_cast<CUnk0x00412db0*>(level)->Unk0x00412db0())->Unk0x004a6b10())->Unk0x00406bf0()));
    CUnkParentInPlace sunFile(
        (CDaviIniFileSystem::Default()->*reinterpret_cast<CUnkFileOpener>(&CDaviIniFileSystem::OpenCounted))(path).Get());
    CUnkLoadingStart context = StartOf(p_step, this);
    CVehicleLighting::CreateSun(
        reinterpret_cast<CUnkDrawContext*>(&context), reinterpret_cast<CDaviIniFile*>(sunFile.Get()));
    if (CUnkTracks<CUnkMissionRef>::Row(tables, CUnkTracks<CUnkMissionRef>::Of(tables, mission))
            ->m_traffic->Unk0x00530cd0()) {
        CUnkLoadingStart start(*p_step, level, this);
        level->m_traffic->VUnk0x00(file, &start);
    }
    return true;
}
