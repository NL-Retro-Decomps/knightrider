// Making the cameras of a mission while it is loaded, with the parts of the screen that each of them shows. CONFIRMED:
// 0x00411170 is a method of CAppGameStateLoading; 0x00412e10, slot 1 of its vtable (0x0060e7b8), calls it with its own this
// pointer. The names of the CAppCamera and CDaviCamera classes, CDaviGameObjectCinematicDirector(Type) and
// CDaviRaceGameObjectVizInfo are the game's (from its RTTI); CUnk names, members and helpers are ours. The state is
// described here only as far as it is used; loading_state.h has more of it. The properties are also
// described only as far as they are made and filled here: camera_static_constructors.cpp, leaf_methods_seven.cpp,
// camera_property_static.cpp, forwarding_constructors.cpp, recorded_vehicle_destructors.cpp, named_type_constructors2.cpp,
// camera_dynamic_constructors.cpp, camera_follow_vehicle_constructor.cpp and camera_follow_static_constructor.cpp have
// their constructors and more of their members.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS

#include "briefing_state.h"
#include "camera_property_static_base.h"
#include "davi_setting.h"
#include "ini_file.h"
#include "vehicle_making.h"

class CAppGameStateLoading : public CAppGameState {
public:
    void Unk0x00411170(CUnkPlayStep* p_step);

    // The state that holds this one, looked up once. There are four ways here, see GameOf below.
    CAppGameStateGame* GameByGetter()
    {
        if (!m_game) {
            typedef CDaviRCPtr<CDaviGameState> (CLeaf0x0040bd90::*Getter)() const;
            Getter get = reinterpret_cast<Getter>(&CLeaf0x0040bd90::Unk0x0040bd90);
            m_game = dynamic_cast<CAppGameStateGame*>((reinterpret_cast<const CLeaf0x0040bd90*>(this)->*get)().Get());
        }
        return m_game;
    }
    // With the copy of the parent in a variable (found by trying); 0x0040f740 uses GameByCall of loading_state.h, which has none. It is made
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

    int m_unk0x2c;             // 0x2c
    int m_unk0x30;             // 0x30
    CAppGameStateGame* m_game; // 0x34
    int m_unk0x38;             // 0x38: the controller of the camera "MovieEffect" (0x0041237c), without a reference of its own
};

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

// Three words; the linker kept this constructor for everything that is made so.
struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0

    float m_a; // 0x00
    float m_b; // 0x04
    float m_c; // 0x08
};

// As CUnkLoadingStart in loading_state.h, with the constructor of the first part called.
struct CUnkCamerasStart {
    CUnkCamerasStart(const CUnkPlayStep& p_step, void* p_level, CAppGameStateLoading* p_state)
        : m_moment(Time(p_step), Step(p_step), *reinterpret_cast<const float*>(&p_step.m_app)), m_level(p_level),
          m_state(p_state)
    {
    }

    static float Time(const CUnkPlayStep& p_step) { return p_step.m_time; }
    static float Step(const CUnkPlayStep& p_step) { return p_step.m_step; }

    CUnkThree m_moment;            // 0x00: the time, the step and the application
    void* m_level;                 // 0x0c
    CAppGameStateLoading* m_state; // 0x10
};

class CAppCameraPropertyStaticSuperPursuitMode : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticSuperPursuitMode();
    char m_unk0x0c[0x24 - 0x0c];
};

class CAppCameraPropertyStaticKnightVision : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticKnightVision();
    char m_unk0x0c[0x3c - 0x0c];
};

class CDaviCameraPropertyStaticSkyBox : public CDaviCameraPropertyStatic {
public:
    CDaviCameraPropertyStaticSkyBox();
};

class CAppCameraPropertyStaticEventView : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticEventView();
    char m_unk0x0c[0x28 - 0x0c];
};

class CAppCameraPropertyStaticTargetView : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticTargetView();
    char m_unk0x0c[0x30 - 0x0c];
};

class CAppCameraPropertyStaticTargetInspect : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticTargetInspect();
    char m_unk0x0c[0x78 - 0x0c];
};

class CAppCameraPropertyStaticMiniMap : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticMiniMap();
    char m_unk0x0c[0x88 - 0x0c];
};

class CAppCameraPropertyStaticTimeAndLapView : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticTimeAndLapView();
    char m_unk0x0c[0x1c - 0x0c];
};

class CAppCameraPropertyStaticFadeOut : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticFadeOut();
    char m_unk0x0c[0x18 - 0x0c];
};

class CAppCameraPropertyStaticDebugInfo : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticDebugInfo();
    char m_unk0x0c[0x18 - 0x0c];
};

class CAppCameraPropertyStaticMissionResultView : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticMissionResultView();
    char m_unk0x0c[0x14 - 0x0c];
};

// A place in the order that shows nothing.
class CAppCameraPropertyStaticDummy : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticDummy() : CDaviCameraPropertyStatic("") {}
};

class CAppCameraPropertyStaticKittInfo : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticKittInfo(int p_kind);

private:
    friend class CAppGameStateLoading;
    void Unk0x00404510(int p_info); // hud_kitt_info_start.cpp: starts it; private and with an int as it is there

    char m_unk0x0c[0x20 - 0x0c];
};

class CAppCameraPropertyStaticDisableKitt : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticDisableKitt();
    char m_unk0x0c[0x10 - 0x0c];
};

class CAppCameraPropertyStaticSubtitles : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticSubtitles();
    char m_unk0x0c[0x5c - 0x0c];
};

struct CUnkViewMission;

class CUnkCameraStart {
public:
    void Unk0x004099e0(const CUnkViewMission* p_mission); // vehicle_steps_two.cpp: starts the subtitles
};

class CDaviCameraPropertyDynamicFollowInside : public CDaviCameraProperty {
public:
    CDaviCameraPropertyDynamicFollowInside();

    int m_target;        // 0x0c
    CUnkTriple3 m_place; // 0x10
};

class CAppCameraPropertyFollowVehicle : public CDaviCameraProperty {
public:
    CAppCameraPropertyFollowVehicle();

    virtual void VUnk0x04();
    virtual void VUnk0x08();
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
    virtual void Unk0x00403250(CDaviSettingCategory* p_settings); // vtable+0x34: reads its settings (camera_follow_settings.cpp)

    char m_unk0x0c[0x9c - 0x0c];
};

class CDaviCameraPropertyDynamicFollowStatic : public CDaviCameraProperty {
public:
    CDaviCameraPropertyDynamicFollowStatic();

    int m_target;           // 0x0c
    CUnkTriple3 m_targetOffset; // 0x10: as in movie_camera_trigger.cpp
    CUnkTriple3 m_cameraOffset; // 0x1c
    char m_unk0x28[0x54 - 0x28];
};

// camera_order.cpp and camera_controller_adding.cpp
class CDaviCameraController : public CDaviRC {
public:
    CDaviCameraController(const DaviString& p_name);

    void Unk0x0041df80(CDaviCameraProperty* p_property, int p_first, int p_second);
    void Unk0x0041e1e0();

    DaviString m_name; // 0x08
    char m_unk0x0c[0x60 - 0x0c];
    bool m_named;   // 0x60
    bool m_unk0x61; // 0x61
};

class CUnkTarget0x0041e570;

class CUnkHolder0x0041e570 {
public:
    void Unk0x0041e570(CUnkTarget0x0041e570* p_object); // object_ptr_setters.cpp: sets the target of a camera
};

class CDaviGameObjectVizInfo : public CDaviRC {
public:
    CDaviGameObjectVizInfo(); // 0x004127d0, zeroing_constructors.cpp
};

class CDaviRaceGameObjectVizInfo : public CDaviGameObjectVizInfo {
public:
    CDaviRaceGameObjectVizInfo() : m_id(-1), m_on(false) {}

    int m_id;  // 0x08
    bool m_on; // 0x0c
};

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_object); // leaf_methods_assignments.cpp: lets a counted pointer point to it
};

class CDaviGameObjectCinematicDirectorType : public CDaviGameObjectType {};

class CDaviGameObjectCinematicDirector;

class CUnkDirectorMaker {
public:
    CDaviGameObjectCinematicDirector* Unk0x00420060(int p_unused); // leaf_methods_three.cpp
};

struct CUnkNodeOwner;

class CUnk0x004b7660 {
public:
    void Unk0x004b7660(CUnkNodeOwner* p_owner); // list_member_owner.cpp
};

class CUnkStateDirector {
public:
    void Unk0x004205b0(CDaviGameState* p_state); // director_state_adding.cpp: adds a controller
};

class CUnk0x00420450 {
public:
    void Unk0x00420450(void* p_name); // director_state_adding.cpp: makes the controller of that name the current one
};

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp: the type of that name
};

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // level_object_adding.cpp
};

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // render_options.cpp: the settings of the application
};

// A row of the table of cameras, released with a call of Release.
class CUnkPropertyRef1 {
public:
    ~CUnkPropertyRef1()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    CDaviRC* Get() const { return m_object; }

    CDaviRC* m_object;
};

class CUnk0x0043fc60 {
public:
    CUnkPropertyRef1 Unk0x0043fc60(int p_index); // form_player_list.cpp: the row at that place
};

struct CUnkCameraRow {
    char m_unk0x00[0x18];
    CUnk0x0043fcc0* m_name; // 0x18
    CUnk0x0043fcc0* m_file; // 0x1c
};

// Where a table keeps its rows.
struct CUnkCameraRows {
    void* m_items; // 0x00
    int m_count;   // 0x04
};

// A counted pointer that is released in place at the end of the function.
template <class T>
struct CUnkPart {
    CUnkPart(T* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    __forceinline ~CUnkPart()
    {
        if (m_object) {
            reinterpret_cast<CUnkReleased*>(m_object)->ReleaseInPlace();
        }
    }
    void operator=(T* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkReleased*>(m_object)->ReleaseByDeleteThis();
        }
        m_object = p_object;
    }
    // The same, with a call of Release. Fitted: only the controller "Bumper" releases the one before it that way (0x00411a4b); the later
    // ones count down in place and call DeleteThis (0x00411e2a, 0x004121a1, 0x0041235e).
    void Take(T* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }
    T* operator->() const { return m_object; }
    T* Get() const { return m_object; }

    T* m_object; // 0x00
};

// The game, looked up once. Fitted to the calls: the original gets the copy of the pointer to the parent from 0x0040bd90 or
// 0x004b4340, and releases it in three ways. GameOf: 0x0040bd90 and the destructor 0x0043b940 (first at 0x0041118d and 0x004111b0).
// GameByGetter: 0x0040bd90 and Release (0x00411ca2 and 0x00411ccb, 0x00411e66 and 0x00411e92). GameByCopy: 0x004b4340 and 0x0043b940
// (0x00411fd5 and 0x00412002). GameByDeleteThis: 0x004b4340 and DeleteThis (0x004124f5 and 0x0041252f, 0x0041254f and 0x00412589).
// LIKELY the source had one function.
static inline CAppGameStateGame* GameOf(CAppGameStateLoading* p_state)
{
    if (!p_state->m_game) {
        typedef CUnkPointerByCall (CLeaf0x0040bd90::*Getter)() const;
        Getter get = reinterpret_cast<Getter>(&CLeaf0x0040bd90::Unk0x0040bd90);
        p_state->m_game = dynamic_cast<CAppGameStateGame*>(
            reinterpret_cast<CDaviGameState*>((reinterpret_cast<const CLeaf0x0040bd90*>(p_state)->*get)().Get()));
    }
    return p_state->m_game;
}

struct CUnkParentCopy {
    CUnkParentCopy(const CDaviRCPtr<CDaviGameState>& p_other)
    {
        CDaviRCPtr<CDaviGameState>* state = reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this);
        state->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(p_other);
    }
    ~CUnkParentCopy()
    {
        if (m_object) {
            m_object->ReleaseByDeleteThis();
        }
    }
    CUnkReleased* Get() const { return m_object; }

    CUnkReleased* m_object; // 0x00
};

static inline CAppGameStateGame* GameByDeleteThis(CAppGameStateLoading* p_state)
{
    if (!p_state->m_game) {
        p_state->m_game = dynamic_cast<CAppGameStateGame*>(
            reinterpret_cast<CDaviGameState*>(CUnkParentCopy(p_state->m_parent).Get()));
    }
    return p_state->m_game;
}

static inline void Follow(void* p_camera, void* p_target)
{
    static_cast<CUnkHolder0x0041e570*>(p_camera)->Unk0x0041e570(static_cast<CUnkTarget0x0041e570*>(p_target));
}

static inline CUnkStateDirector* Director(CAppGameStateGame* p_game)
{
    return reinterpret_cast<CUnkStateDirector*>(p_game->m_director);
}

static inline CUnk0x004b5270* Types(CAppGameStateGame* p_game)
{
    return reinterpret_cast<CUnk0x004b5270*>(p_game->m_triggers);
}

static inline CUnkNodeOwner* Vehicle(CAppGameStateGame* p_game)
{
    return reinterpret_cast<CUnkNodeOwner*>(p_game->m_vehicle);
}

// director_state_adding.cpp declares a CDaviGameState for what 0x004205b0 gets. Here it is a CDaviCameraController (0x0041dce0).
static inline CDaviGameState* State(CDaviCameraController* p_controller)
{
    return reinterpret_cast<CDaviGameState*>(p_controller);
}

static inline CDaviSettingList* Settings(CUnkPlayApp* p_app)
{
    return reinterpret_cast<CUnk0x00483ec0*>(p_app)->Unk0x00483ec0();
}

static inline CUnk0x0043fc60* Cameras(CUnkPlayApp* p_app)
{
    return p_app->m_setup->m_tables.m_cameras;
}

static inline CUnkCameraRow* Row(CUnkPlayApp* p_app, int p_index)
{
    return reinterpret_cast<CUnkCameraRow*>(Cameras(p_app)->Unk0x0043fc60(p_index).Get());
}

static inline const DaviString& Text(CUnk0x0043fcc0* p_property)
{
    return *static_cast<DaviString*>(p_property->Unk0x0043fcc0());
}

// Reads the place in the vehicle from which the camera looks.
static inline void ReadPlace(CDaviCameraPropertyDynamicFollowInside* p_camera, CDaviSettingCategory* p_settings)
{
    CUnkTriple3 place;
    place.m_x = p_settings->Unk0x004dca10("XOffset", "0")->Unk0x004dd850().ToFloat();
    place.m_y = p_settings->Unk0x004dca10("YOffset", "0")->Unk0x004dd850().ToFloat();
    place.m_z = p_settings->Unk0x004dca10("ZOffset", "0")->Unk0x004dd850().ToFloat();
    p_camera->m_place = place;
}

// Found by trying: the names of the cameras as variables in a block of their own, and which of the ways to look up the game
// stands where; the ways differ only in how the copy of the pointer to the parent is made and released.
// FUNCTION: KNIGHTRIDER 0x00411170
void CAppGameStateLoading::Unk0x00411170(CUnkPlayStep* p_step)
{
    CUnkCamerasStart start(*p_step, GameOf(this)->m_triggers, this);

    CDaviGameObjectCinematicDirectorType* type = dynamic_cast<CDaviGameObjectCinematicDirectorType*>(
        static_cast<CDaviGameObjectType*>(
            Types(GameOf(this))->Unk0x004b5270("CinematicDirector")));
    GameOf(this)->m_director = reinterpret_cast<CUnkNamedStates*>(
        reinterpret_cast<CUnkDirectorMaker*>(type)->Unk0x00420060(reinterpret_cast<int>(&start)));
    CDaviRaceGameObjectVizInfo* info = new CDaviRaceGameObjectVizInfo;
    reinterpret_cast<CUnk0x004c5b50*>(reinterpret_cast<char*>(GameOf(this)->m_director) + 0x40)
        ->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(info));
    reinterpret_cast<CUnk0x004b7660*>(GameOf(this)->m_director)->Unk0x004b7660(Vehicle(GameOf(this)));
    reinterpret_cast<CUnkLevelObjects*>(GameOf(this)->m_triggers)->Unk0x004b5560(Director(GameOf(this)));

    CUnkPart<CAppCameraPropertyStaticSuperPursuitMode> pursuit = new CAppCameraPropertyStaticSuperPursuitMode;
    CUnkPart<CAppCameraPropertyStaticKnightVision> knightVision = new CAppCameraPropertyStaticKnightVision;
    CUnkPart<CDaviCameraPropertyStaticSkyBox> skyBox = new CDaviCameraPropertyStaticSkyBox;
    CUnkPart<CAppCameraPropertyStaticEventView> eventView = new CAppCameraPropertyStaticEventView;
    CUnkPart<CAppCameraPropertyStaticTargetView> targetView = new CAppCameraPropertyStaticTargetView;
    CUnkPart<CAppCameraPropertyStaticTargetInspect> targetInspect = new CAppCameraPropertyStaticTargetInspect;
    CUnkPart<CAppCameraPropertyStaticMiniMap> miniMap = new CAppCameraPropertyStaticMiniMap;
    CUnkPart<CAppCameraPropertyStaticTimeAndLapView> timeAndLap = new CAppCameraPropertyStaticTimeAndLapView;
    CUnkPart<CAppCameraPropertyStaticFadeOut> fadeOut = new CAppCameraPropertyStaticFadeOut;
    CUnkPart<CAppCameraPropertyStaticDebugInfo> debugInfo = new CAppCameraPropertyStaticDebugInfo; // given to no controller, in the original too
    CUnkPart<CAppCameraPropertyStaticMissionResultView> result = new CAppCameraPropertyStaticMissionResultView;
    CUnkPart<CAppCameraPropertyStaticDummy> dummy = new CAppCameraPropertyStaticDummy;
    CUnkPart<CAppCameraPropertyStaticDummy> movieDummy = new CAppCameraPropertyStaticDummy;
    CUnkPart<CAppCameraPropertyStaticKittInfo> kittInfo = new CAppCameraPropertyStaticKittInfo(0);
    kittInfo->Unk0x00404510(reinterpret_cast<int>(&start));
    bool hud = Settings(p_step->m_app)
                   ->Unk0x004dc210("HUD_General")
                   ->Unk0x004dca10("Enable", "1")
                   ->Unk0x004dd850()
                   .ToBool();

    CUnkPart<CDaviCameraController> controller = new CDaviCameraController("Interior");
    CUnkPart<CDaviCameraPropertyDynamicFollowInside> interior = new CDaviCameraPropertyDynamicFollowInside;
    ReadPlace(interior.Get(), Settings(p_step->m_app)->Unk0x004dc210("InteriorCam"));
    Follow(interior.Get(), Vehicle(GameOf(this)));
    CUnkPart<CAppCameraPropertyStaticKittInfo> kittDash = new CAppCameraPropertyStaticKittInfo(1);
    kittDash->Unk0x00404510(reinterpret_cast<int>(&start));
    CUnkPart<CAppCameraPropertyStaticDisableKitt> disableKitt = new CAppCameraPropertyStaticDisableKitt;
    controller->Unk0x0041df80(interior.Get(), 0, 0);
    controller->Unk0x0041df80(pursuit.Get(), 1, 1);
    controller->Unk0x0041df80(knightVision.Get(), 2, 3);
    controller->Unk0x0041df80(skyBox.Get(), 3, 2);
    controller->Unk0x0041df80(kittDash.Get(), 4, 4);
    controller->Unk0x0041df80(dummy.Get(), 5, 5);
    if (hud) {
        controller->Unk0x0041df80(targetView.Get(), 6, 6);
        controller->Unk0x0041df80(targetInspect.Get(), 7, 7);
        controller->Unk0x0041df80(miniMap.Get(), 8, 8);
        controller->Unk0x0041df80(timeAndLap.Get(), 9, 9);
    }
    controller->Unk0x0041df80(fadeOut.Get(), 0xb, 0xb);
    controller->Unk0x0041df80(disableKitt.Get(), 0xc, 0xc);
    controller->Unk0x0041df80(result.Get(), 0xe, 0xe);
    controller->Unk0x0041e1e0();
    Director(GameOf(this))->Unk0x004205b0(State(controller.Get()));

    controller.Take(new CDaviCameraController("Bumper"));
    CUnkPart<CDaviCameraPropertyDynamicFollowInside> bumper = new CDaviCameraPropertyDynamicFollowInside;
    ReadPlace(bumper.Get(), Settings(p_step->m_app)->Unk0x004dc210("BumperCam"));
    Follow(bumper.Get(), Vehicle(GameOf(this)));
    controller->Unk0x0041df80(bumper.Get(), 0, 0);
    controller->Unk0x0041df80(pursuit.Get(), 1, 1);
    controller->Unk0x0041df80(knightVision.Get(), 2, 3);
    controller->Unk0x0041df80(skyBox.Get(), 3, 2);
    controller->Unk0x0041df80(dummy.Get(), 4, 4);
    if (hud) {
        controller->Unk0x0041df80(kittInfo.Get(), 5, 5);
        controller->Unk0x0041df80(targetView.Get(), 6, 6);
        controller->Unk0x0041df80(targetInspect.Get(), 7, 7);
        controller->Unk0x0041df80(miniMap.Get(), 8, 8);
        controller->Unk0x0041df80(timeAndLap.Get(), 9, 9);
    }
    controller->Unk0x0041df80(fadeOut.Get(), 0xa, 0xa);
    controller->Unk0x0041df80(disableKitt.Get(), 0xb, 0xb);
    controller->Unk0x0041df80(result.Get(), 0xd, 0xd);
    controller->Unk0x0041e1e0();
    Director(GameByGetter())->Unk0x004205b0(State(controller.Get()));

    DaviString name;
    CUnkPlayApp* app = p_step->m_app;
    int count = static_cast<CUnkCameraRows*>(reinterpret_cast<CUnk0x0043fcc0*>(Cameras(app))->Unk0x0043fcc0())->m_count;
    for (int i = 0; i < count; i++) {
        name = Text(Row(app, i)->m_name);
        DaviString path = reinterpret_cast<CUnk0x004844c0*>(app)->Unk0x004844c0(Text(Row(app, i)->m_file), "ini");
        CDaviIniFile* file = CDaviIniFileSystem::Default()->Open(path);
        controller = new CDaviCameraController(name);
        CAppCameraPropertyFollowVehicle* camera = new CAppCameraPropertyFollowVehicle;
        Follow(camera, Vehicle(GameByGetter()));
        camera->Unk0x00403250(reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210(name.Text()));
        {
            DaviString kind("FollowVehicle");
            camera->m_unk0x08 = kind;
        }
        controller->Unk0x0041df80(camera, 0, 0);
        controller->Unk0x0041df80(pursuit.Get(), 1, 1);
        controller->Unk0x0041df80(knightVision.Get(), 2, 3);
        controller->Unk0x0041df80(skyBox.Get(), 3, 2);
        controller->Unk0x0041df80(dummy.Get(), 4, 4);
        if (hud) {
            controller->Unk0x0041df80(kittInfo.Get(), 5, 5);
            controller->Unk0x0041df80(targetView.Get(), 6, 6);
            controller->Unk0x0041df80(targetInspect.Get(), 7, 7);
            controller->Unk0x0041df80(miniMap.Get(), 8, 8);
            controller->Unk0x0041df80(timeAndLap.Get(), 9, 9);
        }
        controller->Unk0x0041df80(fadeOut.Get(), 0xb, 0xb);
        controller->Unk0x0041df80(result.Get(), 0xd, 0xd);
        controller->Unk0x0041e1e0();
        Director(GameByCopy())->Unk0x004205b0(State(controller.Get()));
        reinterpret_cast<CDaviIniDiskFile*>(file)->Save();
    }

    CUnkPart<CAppCameraPropertyStaticSubtitles> subtitles = new CAppCameraPropertyStaticSubtitles;
    reinterpret_cast<CUnkCameraStart*>(subtitles.Get())
        ->Unk0x004099e0(reinterpret_cast<const CUnkViewMission*>(p_step));
    reinterpret_cast<CUnk0x004c5b50*>(&GameByCopy()->m_unk0x58)
        ->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(subtitles.Get()));

    name = "AlternativeForSubtitles";
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(app)->Unk0x004844c0(Text(Row(app, 0)->m_file), "ini");
    CDaviIniFile* file = CDaviIniFileSystem::Default()->Open(path);
    controller = new CDaviCameraController(name);
    controller->m_unk0x61 = false;
    CAppCameraPropertyFollowVehicle* camera = new CAppCameraPropertyFollowVehicle;
    Follow(camera, Vehicle(GameByCopy()));
    camera->Unk0x00403250(reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210(name.Text()));
    {
        DaviString kind("FollowVehicle");
        camera->m_unk0x08 = kind;
    }
    controller->Unk0x0041df80(camera, 0, 0);
    controller->Unk0x0041df80(skyBox.Get(), 1, 1);
    controller->Unk0x0041df80(dummy.Get(), 2, 2);
    controller->Unk0x0041df80(subtitles.Get(), 3, 3);
    controller->Unk0x0041df80(fadeOut.Get(), 4, 4);
    controller->Unk0x0041df80(result.Get(), 5, 5);
    controller->Unk0x0041e1e0();
    Director(GameByCopy())->Unk0x004205b0(State(controller.Get()));
    reinterpret_cast<CDaviIniDiskFile*>(file)->Save();

    controller = new CDaviCameraController("MovieEffect");
    controller->m_unk0x61 = false;
    m_unk0x38 = reinterpret_cast<int>(controller.Get());
    CDaviCameraPropertyDynamicFollowStatic* movie = new CDaviCameraPropertyDynamicFollowStatic;
    {
        DaviString kind("MovieEffect");
        movie->m_unk0x08 = kind;
    }
    movie->m_targetOffset = CUnkTriple3(0.0f, 0.0f, 0.0f);
    movie->m_cameraOffset = CUnkTriple3(0.0f, -100.0f, 30.0f);
    Follow(movie, Vehicle(GameByCopy()));
    controller->Unk0x0041df80(movie, 0, 0);
    controller->Unk0x0041df80(knightVision.Get(), 1, 2);
    controller->Unk0x0041df80(skyBox.Get(), 2, 1);
    controller->Unk0x0041df80(dummy.Get(), 3, 3);
    controller->Unk0x0041df80(movieDummy.Get(), 4, 4);
    controller->Unk0x0041df80(subtitles.Get(), 5, 5);
    controller->Unk0x0041df80(fadeOut.Get(), 6, 6);
    controller->Unk0x0041df80(result.Get(), 8, 8);
    controller->Unk0x0041e1e0();
    Director(GameByDeleteThis(this))->Unk0x004205b0(State(controller.Get()));
    reinterpret_cast<CUnk0x00420450*>(GameByDeleteThis(this)->m_director)->Unk0x00420450(&controller->m_name);
}
