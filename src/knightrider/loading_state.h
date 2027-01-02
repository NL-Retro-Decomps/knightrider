#ifndef LOADING_STATE_H
#define LOADING_STATE_H

// The state of the game that loads a mission, for the loading_*.cpp files that make its level, its sounds and its
// vehicles. CAppGameStateLoading, CAppGameLevel, CPlayerVehicle and CVehicleType are the game's names (from its RTTI); the
// other names are ours. loading_screen_making.cpp and loading_screen_step.cpp have the part for the screen.

#include "briefing_state.h"
#include "vehicle_making.h"

class CPlayerVehicle : public CVehicle {};

// The settings of the game, with members that submission_state.h does not reach. Which ones these are follows from
// 0x004e87d0 and 0x004e8820, which hand them on as "SFX" and "MUSIC", and from form_graphics_showing.cpp.
struct CUnkLoadedSetup : public CUnkPlaySetup {
    char m_unk0x170[0x174 - 0x170];
    int m_musicVolume;   // 0x174
    int m_effectsVolume; // 0x178
    char m_unk0x17c[0x188 - 0x17c];
    int m_detail; // 0x188

    int Mission() const { return *reinterpret_cast<const int*>(&m_unk0x6c[0x8c - 0x6c]); } // 0x8c: main_state_videos.cpp
};

// What the functions of the level get, as in loading_screen_making.cpp: the step of the state, with the two times copied
// through functions.
struct CUnkLoadingMoment {
    CUnkLoadingMoment(const CUnkPlayStep& p_step) : m_time(Time(p_step)), m_step(Step(p_step)), m_app(p_step.m_app) {}
    static float Time(const CUnkPlayStep& p_step) { return p_step.m_time; }
    static float Step(const CUnkPlayStep& p_step) { return p_step.m_step; }

    float m_time;       // 0x00
    float m_step;       // 0x04
    CUnkPlayApp* m_app; // 0x08
};

// The scene of a level. ni_scene.h and overlay_scene_loading.cpp have more of the members. Its base in the program is
// CDaviRC (from its RTTI); CUnkReleased, which is ours, only adds the ways to release it.
class CDaviNiScene : public CUnkReleased {
public:
    CDaviNiScene(); // counted_constructors_two.cpp
    virtual ~CDaviNiScene();

    CDaviRCPtr<CUnkGraphicalNode> m_scene; // 0x08
    char m_unk0x0c[0x30 - 0x0c];
};

class CUnkTimeOfDay;

// held_row_destructors.cpp has the constructor. The bases are left out here: CRaceGameLevel, CDaviGameLevel and CDaviRC
// (from its RTTI). m_physicsOn is named as in game_level_constructor.cpp, and 0xac as in race_level_constructor.cpp:
// CDaviGameLevel has another m_time, at 0x50. 0x60 is m_view in the first of these and m_world in playing_state_steps.cpp.
class CAppGameLevel {
public:
    CAppGameLevel(void* p_traffic);
    virtual ~CAppGameLevel();

    char m_unk0x04[0x48 - 0x04];
    bool m_physicsOn; // 0x48
    char m_unk0x49[0x60 - 0x49];
    CDaviRCPtr<CFixedProperty> m_scene; // 0x60: CONFIRMED a CDaviNiScene: 0x0040e8b0 stores the new one here
    char m_unk0x64[0xa8 - 0x64];
    int m_unk0xa8;              // 0xa8
    CUnkTimeOfDay* m_time;      // 0xac: a CTimeOfDaySettings
    char m_unk0xb0[0xd0 - 0xb0];
};

// A row of the table at 0x28 of CUnkTables. 0x0040e8b0 finds it there by the number of the property at 0x1c of the row of a
// mission, and 0x00413bf0 takes what that property points to: LIKELY the same row.
struct CUnkTrackRow {
    char m_unk0x00[0x1c];
    CUnk0x0043fcc0* m_file;    // 0x1c: the name of its file in the folder "Tracks"
    CUnk0x00530cd0* m_traffic; // 0x20: CONFIRMED: when it is not 0, 0x0040e8b0 makes a CAICheapTrafficGenerator. LIKELY:
                               // whether there is other traffic
    char m_unk0x24[0x28 - 0x24];
    CUnk0x0043fcc0* m_sounds; // 0x28: the name of the file with its sounds
};

class CAppGameStateLoading;
struct CUnkPoint0x0040e560;

struct CUnkLoadingStart {
    CUnkLoadingStart(const CUnkPlayStep& p_step, CAppGameLevel* p_level, CAppGameStateLoading* p_state)
        : m_moment(p_step), m_level(p_level), m_state(p_state)
    {
    }

    CUnkLoadingMoment m_moment;    // 0x00
    CAppGameLevel* m_level;        // 0x0c
    CAppGameStateLoading* m_state; // 0x10
};

// A named place in the scene; record_copies.cpp has its copy constructor.
struct CUnkNamedRecord {
    CUnkNamedRecord(const CUnkNamedRecord& p_other); // 0x004101e0

    int m_key;                            // 0x00
    DaviString m_name;                    // 0x04
    CDaviRCPtr<CUnkGraphicalNode> m_node; // 0x08
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
};

class CAppGameStateLoading : public CAppGameState {
public:
    void Unk0x0040e8b0(CUnkPlayStep* p_step);
    void Unk0x0040eb30(CUnkPlayStep* p_step); // loading_object_types.cpp

    // The table is 0x0060e7b8. Slot 0 is the destructor, and the slots without an address are declared only to give
    // 0x0040f740 its place.
    virtual void Unk0x00412e10(CUnkPlayStep* p_step); // vtable+0x04: does the step that the state is in; not written yet
    virtual void Unk0x00412dc0(const CUnkPoint0x0040e560& p_point, int p_button); // vtable+0x08: game_state_clicks.cpp
    virtual void VUnk0x0c();
    virtual void VUnk0x10();
    virtual void VUnk0x14();
    virtual void VUnk0x18();
    virtual void VUnk0x1c();
    virtual void VUnk0x20();
    virtual void VUnk0x24();
    virtual void VUnk0x28();
    virtual void VUnk0x2c();
    virtual void VUnk0x30();
    virtual void VUnk0x34();
    virtual void VUnk0x38();
    virtual void VUnk0x3c();
    // vtable+0x40: 0x0040f920 calls it through the table
    virtual CPlayerVehicle* Unk0x0040f740(CVehicleType::CCreateArgs* p_args, CUnkPlayStep* p_step, CUnkNamedRecord p_place,
        const DaviString& p_name, CVehicleType* p_type);
    void Unk0x00413bf0(CUnkPlayStep* p_step);
    // These make the drivers. CONFIRMED that they are methods of this state: 0x0040f920 calls them with its own this
    // pointer, and they use m_game and m_parent.
    void Unk0x00410280(CUnkPlayStep* p_step, CPlayerVehicle* p_vehicle); // loading_player_driver_making.cpp
    void Unk0x00410900(CUnkPlayStep* p_step, CPlayerVehicle* p_vehicle, const DaviString* p_name,
        int p_number); // loading_opponent_making.cpp

    static const CUnkLoadedSetup* Setup(CUnkPlayStep* p_step)
    {
        return static_cast<const CUnkLoadedSetup*>(p_step->m_app->m_setup);
    }
    static CUnkTables* Tables(CUnkPlayStep* p_step) { return &p_step->m_app->m_setup->m_tables; }

    // submission_state.h declares 0x2c as CUnkPlayTriggers. CONFIRMED that it is the level: 0x0040e8b0 stores the new
    // CAppGameLevel there.
    static CAppGameLevel* Level(CAppGameStateGame* p_game)
    {
        return reinterpret_cast<CAppGameLevel*>(p_game->m_triggers);
    }

    // The state that holds this one, looked up once; twice the same, with the copy of the pointer released differently.
    CDaviRCPtr<CDaviGameState> ParentCopy() const { return m_parent; }
    CAppGameStateGame* Game()
    {
        if (!m_game) {
            m_game = dynamic_cast<CAppGameStateGame*>(ParentCopy().Get());
        }
        return m_game;
    }
    CAppGameStateGame* GameByCall()
    {
        if (!m_game) {
            m_game = dynamic_cast<CAppGameStateGame*>(CUnkParentByCall(m_parent).Get());
        }
        return m_game;
    }

    // As Game and GameByCall, with the call of the function that gives the parent.
    CAppGameStateGame* GameByGetter()
    {
        if (!m_game) {
            typedef CDaviRCPtr<CDaviGameState> (CLeaf0x0040bd90::*Getter)() const;
            Getter get = reinterpret_cast<Getter>(&CLeaf0x0040bd90::Unk0x0040bd90);
            m_game = dynamic_cast<CAppGameStateGame*>((reinterpret_cast<const CLeaf0x0040bd90*>(this)->*get)().Get());
        }
        return m_game;
    }
    // With the copy of the parent in a variable (found by trying); 0x0040f740 uses GameByCall, which has none. It is made
    // here and not with CUnkParentByCall, because the compiler calls the constructor of that class in 0x00410280 and
    // 0x00410900.
    CAppGameStateGame* GameByCopy()
    {
        if (!m_game) {
            CUnkPointerByCall copy;
            CDaviRCPtr<CDaviGameState>* parent = reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(&copy);
            parent->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(m_parent);
            m_game = dynamic_cast<CAppGameStateGame*>(static_cast<CDaviGameState*>(copy.Get()));
        }
        return m_game;
    }

    // 0x2c and 0x30 are counted pointers, which the destructor 0x0040e850 releases (deleting_destructors.cpp); they are int
    // here because these files do not use them.
    int m_unk0x2c;             // 0x2c: the level of the loading screen (loading_screen_making.cpp)
    int m_unk0x30;             // 0x30
    CAppGameStateGame* m_game; // 0x34
    int m_unk0x38;             // 0x38
    float m_part;              // 0x3c: how much is loaded, of one
    int m_unk0x40;             // 0x40
    bool m_ready;              // 0x44
};

#endif
