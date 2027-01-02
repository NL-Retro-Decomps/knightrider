// The step of the state that loads a mission: what it does depends on the phase that it is in. CONFIRMED: 0x00412e10 is in slot
// 1 of the vtable of CAppGameStateLoading (0x0060e7b8). The texts are the game's own. CAppGameStateLoading, CDaviRaceChunkVizMgr,
// CShadowSkin and the classes of the casts have the game's names (from its RTTI); the other names are ours. The state is
// described here only as far as it is used; loading_state.h has more of it.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS

#include "briefing_state.h"
#include "camera_property_static_base.h"
#include "davi_setting.h"

#include <string.h>

struct CUnkTriple3 {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// Three words; the linker kept this constructor for everything that is made so.
struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0

    float m_a; // 0x00
    float m_b; // 0x04
    float m_c; // 0x08
};

struct CUnkLoadingMoment;
struct CUnkTargetEvent;

// A counted pointer that is always released in place.
class CUnkPointerReleased {
public:
    __forceinline ~CUnkPointerReleased()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    CDaviRC* Get() const { return m_object; }

    CDaviRC* m_object; // 0x00
};

class CAppGameStateLoading : public CAppGameState {
public:
    virtual void Unk0x00412e10(CUnkPlayStep* p_step); // vtable+0x04

    void Unk0x0040e8b0(CUnkPlayStep* p_step);             // loading_level_making.cpp
    void Unk0x0040f920(CUnkPlayStep* p_step);             // mission_vehicles_making.cpp
    void Unk0x00410d80(const CUnkLoadingMoment& p_moment); // loading_screen_making.cpp
    void Unk0x00411170(CUnkPlayStep* p_step);             // loading_cameras_making.cpp
    bool Unk0x00412800(CUnkPlayStep* p_step);             // loading_scene_reading.cpp
    void Unk0x00413aa0(CUnkTargetEvent* p_event);         // target_collecting.cpp
    void Unk0x00413bf0(CUnkPlayStep* p_step);             // loading_sounds_reading.cpp

    // The state that holds this one, looked up once; three times the same, with the pointer to it made and released
    // differently, as in loading_scene_reading.cpp.
    __forceinline CAppGameStateGame* GameByGetter()
    {
        if (!m_game) {
            typedef CUnkPointerReleased (CLeaf0x0040bd90::*Getter)() const;
            Getter get = reinterpret_cast<Getter>(&CLeaf0x0040bd90::Unk0x0040bd90);
            m_game = dynamic_cast<CAppGameStateGame*>(
                static_cast<CDaviGameState*>((reinterpret_cast<const CLeaf0x0040bd90*>(this)->*get)().Get()));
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
    __forceinline CAppGameStateGame* GameByCopy()
    {
        if (!m_game) {
            CUnkPointerByCall copy;
            CDaviRCPtr<CDaviGameState>* parent = reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(&copy);
            parent->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(m_parent);
            m_game = dynamic_cast<CAppGameStateGame*>(static_cast<CDaviGameState*>(copy.Get()));
        }
        return m_game;
    }

    // The state at 0x0c.
    const CDaviRCPtr<CDaviGameState>& Child() const
    {
        return *reinterpret_cast<const CDaviRCPtr<CDaviGameState>*>(&m_unk0x0c[0]);
    }
    int Phase() const { return *reinterpret_cast<const int*>(&m_unk0x0c[4]); }

    class CUnkScreenLevel* m_screen; // 0x2c: the level of the loading screen (loading_screen_making.cpp)
    CDaviRC* m_skin;                 // 0x30: a counted pointer to a CShadowSkin
    CAppGameStateGame* m_game;       // 0x34
    class CUnkTitleList* m_movie;    // 0x38: the controller "MovieEffect" (loading_cameras_making.cpp)
    float m_part;                    // 0x3c: how much is loaded, of one
    int m_steps;                     // 0x40: LIKELY how often phase 3 was done; the first time nothing is read
};

// As CUnkCamerasStart in loading_cameras_making.cpp.
struct CUnkLoadingStart {
    CUnkLoadingStart(const CUnkPlayStep& p_step, void* p_level, CAppGameStateLoading* p_state)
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

// The same with the constructor of the first part in place.
struct CUnkScreenStart {
    CUnkScreenStart(const CUnkPlayStep& p_step, void* p_level, CAppGameStateLoading* p_state)
        : m_time(Time(p_step)), m_step(Step(p_step)), m_app(p_step.m_app), m_level(p_level), m_state(p_state)
    {
    }

    static float Time(const CUnkPlayStep& p_step) { return p_step.m_time; }
    static float Step(const CUnkPlayStep& p_step) { return p_step.m_step; }

    float m_time;                  // 0x00
    float m_step;                  // 0x04
    CUnkPlayApp* m_app;            // 0x08
    void* m_level;                 // 0x0c
    CAppGameStateLoading* m_state; // 0x10
};

class CUnkScreenLevel {
public:
    virtual void VUnk0x00();
    virtual void VUnk0x04();
    virtual void VUnk0x08();
    virtual void VUnk0x0c(CUnkScreenStart* p_start); // vtable+0x0c: LIKELY its step
};

// An object of the scene, whose count works as that of the engine.
class CUnkPlacedNode {
public:
    virtual ~CUnkPlacedNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x84 - 0x08];
    CUnkTriple3 m_place; // 0x84: in the world
};

// As in movie_camera_trigger.cpp: a CStaticCamera.
struct CUnkNamedEntry0x004319e0 {
    char m_unk0x00[0xc4];
    CUnkPlacedNode* m_node;  // 0xc4
    DaviString m_name;       // 0xc8
    DaviString m_targetName; // 0xcc
};

struct CUnkNamedEntry0x00431a40;

class CUnkNamedRow0x004319e0 {
public:
    CUnkNamedEntry0x004319e0* Unk0x004319e0(const DaviString& p_name); // row_name_lookups.cpp
};

class CUnkNamedRow0x00431a40 {
public:
    CUnkNamedEntry0x00431a40* Unk0x00431a40(const DaviString& p_name); // row_name_lookups.cpp
};

struct CUnkTriggerNode;

class CLeaf0x00431aa0 {
public:
    void Unk0x00431aa0(const DaviString& p_unk); // leaf_getters_50f.cpp: sets a name
};

// The type of the camera triggers in a level; movie_camera_trigger.cpp has more of it.
class CMovieCameraTrigger {
public:
    void Unk0x004317f0(CUnkTriggerNode* p_node); // camera_trigger.cpp: collects the cameras

    CUnkNamedEntry0x004319e0* Camera(const DaviString& p_name)
    {
        return reinterpret_cast<CUnkNamedRow0x004319e0*>(this)->Unk0x004319e0(p_name);
    }
    CUnkNamedEntry0x00431a40* Target(const DaviString& p_name)
    {
        return reinterpret_cast<CUnkNamedRow0x00431a40*>(this)->Unk0x00431a40(p_name);
    }
};

struct CUnkIntroSource;

class CUnkIntroCameras {
public:
    void Unk0x0043ac00(CUnkIntroSource* p_source); // intro_camera_start.cpp: collects the cameras
};

struct CUnkNamed43ad40;

class CUnkNamedList0x0043ad40 {
public:
    CUnkNamed43ad40* Unk0x0043ad40(const DaviString& p_name); // name_and_character_searches.cpp
};

class CUnk0x0043af40 {
public:
    int Unk0x0043af40(); // trivial_methods.cpp: the node of the camera
};

class CUnk0x0043af50 {
public:
    int Unk0x0043af50(); // trivial_methods.cpp: the node of its target
};

struct CUnkMovedNode {
    char m_unk0x00[0x50];
    CUnkTriple3 m_position; // 0x50
};

class CUnkTarget0x0041e570;

class CUnkHolder0x0041e570 {
public:
    void Unk0x0041e570(CUnkTarget0x0041e570* p_object); // object_ptr_setters.cpp: sets the target of a camera
};

// GLOBAL: KNIGHTRIDER 0x00633648
// ??_R0?AVCDaviCameraPropertyDynamicFollowStatic@@@8

class CDaviCameraPropertyDynamicFollowStatic : public CDaviCameraProperty {
public:
    void Look(const CUnkTriple3& p_place, const CUnkTriple3& p_look)
    {
        m_place = p_place;
        m_looks = true;
        m_look = p_look;
    }
    char m_unk0x0c[0x28 - 0x0c];
    CUnkTriple3 m_place; // 0x28
    char m_unk0x34[0x44 - 0x34];
    bool m_looks;       // 0x44: LIKELY whether it looks at the place below
    CUnkTriple3 m_look; // 0x48
};

struct CUnkTitledEntry;

class CUnkTitleList {
public:
    CUnkTitledEntry* Unk0x0041e3a0(const DaviString& p_name); // leaf_methods_three.cpp: the property of that name
};

class CUnk0x00420450 {
public:
    void Unk0x00420450(void* p_name); // director_state_adding.cpp: makes the controller of that name the current one
};

class CUnk0x004b5270;
void* Unk0x0043c100(CUnk0x004b5270* p_level); // name_lookups.cpp: the type of the camera triggers
void* Unk0x0043c130(CUnk0x004b5270* p_level); // name_lookups.cpp: the type of the cameras of the introduction


class CUnkBitField {
public:
    void Unk0x00403db0(unsigned short p_value, unsigned short p_mask, unsigned short p_shift); // tiny_methods.cpp
};

class CUnkMenuFont : public CDaviRC {
public:
    char m_unk0x08[0x1428 - 0x08];
    CUnkBitField* m_alpha; // 0x1428: a NiAlphaProperty (font_description_reading.cpp)
};

class CUnkMenuFonts {
public:
    CDaviRCPtr<CUnkMenuFont> Unk0x00484510(const DaviString& p_name); // menu_settings.cpp
};

class CUnkLoadedFont;

class CUnkFontRows {
public:
    CUnkLoadedFont* Unk0x00486f70(const DaviString& p_name, void* p_application); // font_row_finding.cpp
};

// A pointer to a font, released in place with a call of DeleteThis.
struct CUnkFontHeld {
    __forceinline ~CUnkFontHeld()
    {
        if (m_object) {
            reinterpret_cast<CUnkReleased*>(m_object)->ReleaseByDeleteThis();
        }
    }
    CUnkMenuFont* Get() const { return m_object; }

    CUnkMenuFont* m_object; // 0x00
};

typedef CUnkFontHeld (CUnkMenuFonts::*CUnkFontFinder)(const DaviString&);

static __forceinline CUnkMenuFonts* Fonts(CUnkPlayApp* p_app)
{
    return reinterpret_cast<CUnkMenuFonts*>(p_app);
}


void Unk0x004bb460(); // leaf_getters_50.cpp
void Unk0x004c05e0(); // zeroed_globals.cpp

// The steps that only change the phase.
class CUnk0x0051d640 {
public:
    void Unk0x0051d640(int p_unused); // small_methods2.cpp: to 2
};

class CUnkLevelStep {
public:
    void Unk0x00410f70(int p_unk); // next_state_steps.cpp
};

class CUnk0x0040c9b0 {
public:
    void Unk0x0040c9b0(int p_unused); // small_methods2.cpp
};

class CUnk0x00410f50 {
public:
    void Unk0x00410f50(int p_unused); // small_methods2.cpp
};

class CUnkStarter {
public:
    void Unk0x004110b0(int p_unused); // tiny_calls.cpp: to 8
    void Unk0x004110d0(int p_value);  // tiny_calls.cpp
};

class CUnk0x00411110 {
public:
    void Unk0x00411110(int p_unk); // leaf_methods_three.cpp
};

class CLeaf0x00411150 {
public:
    void Unk0x00411150(void* p_error, int p_unk2); // leaf_getters_50f.cpp: to 10, with a message
};

class CUnkStateTarget {
public:
    void Unk0x0041de70(void* p_step); // leaf_getters_50f.cpp: the step of a state
};

// The state at 0x0c keeps the messages of what went wrong.
class CUnkErrorList : public CDaviGameState {
public:
    DaviString Unk0x004bea60() const; // leaf_methods_four.cpp: all of them

    char m_unk0x08[0x14 - 0x08];
    bool m_finished; // 0x14
    char m_unk0x15[0x18 - 0x15];
    DaviString* m_messages; // 0x18
    int m_count;            // 0x1c
};

// A copy of the pointer to a state that is made with 0x004b4340, and released in place with a call of DeleteThis.
struct CUnkChildCopy {
    __forceinline CUnkChildCopy(const CDaviRCPtr<CDaviGameState>& p_other)
    {
        CDaviRCPtr<CDaviGameState>* state = reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this);
        state->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(p_other);
    }
    __forceinline ~CUnkChildCopy()
    {
        if (m_object) {
            reinterpret_cast<CUnkReleased*>(m_object)->ReleaseByDeleteThis();
        }
    }
    CUnkErrorList* operator->() const { return m_object; }

    CUnkErrorList* m_object; // 0x00
};

struct CRefCounted;

class CShadowSkin : public CDaviRC {};

CShadowSkin* Unk0x004b27b0(CRefCounted* p_node, int p_unk); // member_destructors_three.cpp

struct CUnkLevelScene {
    char m_unk0x00[0x08];
    CRefCounted* m_node; // 0x08
};

struct CUnkLoadedLevel {
    char m_unk0x00[0x60];
    CUnkLevelScene* m_scene; // 0x60
};

static __forceinline CUnkLoadedLevel* Level(CAppGameStateGame* p_game)
{
    return reinterpret_cast<CUnkLoadedLevel*>(p_game->m_triggers);
}

struct CUnkLevelSource;

class CUnkDestinationList {
public:
    void Unk0x00430470(CUnkLevelSource* p_source); // destination_collecting.cpp
};

struct CUnkChunkDescription;

// twin_copies.cpp has the constructor.
class CDaviRaceChunkVizMgr {
public:
    CDaviRaceChunkVizMgr(const CUnkChunkDescription* p_description);

    char m_unk0x00[0x1c];
    DaviString m_path; // 0x1c
};

extern unsigned char g_unk0x0065aaf0; // leaf_getters_50.cpp: the CUnkChunkDescription

class CUnkPasser;

class CUnkLevelObjects {
public:
    void Unk0x004b58d0(CUnkPasser* p_player, int p_unk); // level_player_change.cpp
};

class CUnk0x004b6c70 {
public:
    void Unk0x004b6c70(); // small_leaves2.cpp
};

class CUnkChunkForwarder {
public:
    void Unk0x004b0f60(CDaviRCPtr<CDaviRC> p_chunk); // leaf_methods_three.cpp
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: a path
};

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // render_options.cpp: the settings of the application
};

static __forceinline CDaviSettingList* Settings(CUnkPlayApp* p_app)
{
    return reinterpret_cast<CUnk0x00483ec0*>(p_app)->Unk0x00483ec0();
}

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_object); // leaf_methods_assignments.cpp: lets a counted pointer point to it
};

struct CUnkTargetLevel;

class CUnkMissionGathered {
public:
    void Unk0x00437760(CUnkTargetLevel* p_level); // mission_object_gathering.cpp
};

// A row of the table at 0x28 of CUnkTables, as in loading_state.h.
struct CUnkTrackRow {
    char m_unk0x00[0x1c];
    CUnk0x0043fcc0* m_file; // 0x1c: the name of its file in the folder "Tracks"
};

// A row of a table, released with a call of Release.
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
};

// As CUnkRowOf, always inline.
template <class P>
struct CUnkTracks {
    static __forceinline void* Find(CUnk0x0043fc80* p_table, int p_id)
    {
        typedef P (CUnk0x0043fc80::*Finder)(int);
        Finder find = reinterpret_cast<Finder>(&CUnk0x0043fc80::Unk0x0043fc80);
        return (p_table->*find)(p_id).Get();
    }
};

static __forceinline const DaviString& Text(CUnk0x0043fcc0* p_property)
{
    return *static_cast<DaviString*>(p_property->Unk0x0043fcc0());
}


static __forceinline int Mission(CUnkPlaySetup* p_setup)
{
    return *reinterpret_cast<const int*>(&p_setup->m_unk0x6c[0x8c - 0x6c]);
}

static __forceinline CUnkLoadingStart StartOf(CUnkPlayStep* p_step, CAppGameStateLoading* p_state)
{
    return CUnkLoadingStart(*p_step, Level(p_state->GameByGetter()), p_state);
}

static __forceinline CShadowSkin* Skin(CAppGameStateLoading* p_state, const CUnkLoadingStart* p_start)
{
    CRefCounted* node = Level(p_state->GameByGetter())->m_scene->m_node;
    return Unk0x004b27b0(node, reinterpret_cast<int>(p_start));
}

static __forceinline CUnkScreenStart ScreenStart(CUnkPlayStep* p_step, CAppGameStateLoading* p_state)
{
    return CUnkScreenStart(*p_step, p_state->m_screen, p_state);
}

static __forceinline CDaviCameraPropertyDynamicFollowStatic* MovieCamera(CAppGameStateLoading* p_state)
{
    return dynamic_cast<CDaviCameraPropertyDynamicFollowStatic*>(
        reinterpret_cast<CDaviCameraProperty*>(p_state->m_movie->Unk0x0041e3a0("MovieEffect")));
}

static __forceinline void Follow(void* p_camera, void* p_target)
{
    static_cast<CUnkHolder0x0041e570*>(p_camera)->Unk0x0041e570(static_cast<CUnkTarget0x0041e570*>(p_target));
}

// Does not match yet: the order of the calls is that of the original, but the temporary objects get other places on the stack.
// FUNCTION: KNIGHTRIDER 0x00412e10
void CAppGameStateLoading::Unk0x00412e10(CUnkPlayStep* p_step)
{
    CUnkPlayApp* app = p_step->m_app;
    CUnkPlaySetup* setup = app->m_setup;
    CUnkMissionRow* mission =
        static_cast<CUnkMissionRow*>(CUnkTracks<CUnkPointerByCall>::Find(setup->m_tables.m_missions, Mission(setup)));
    int track = (*reinterpret_cast<CUnk0x00530cd0**>(mission->m_unk0x1c))->Unk0x00530cd0();

    switch (Phase()) {
    case 1: {
        CUnkFontFinder find = reinterpret_cast<CUnkFontFinder>(&CUnkMenuFonts::Unk0x00484510);
        CUnkPlayApp* application = p_step->m_app;
        DaviString name("Atarian");
        // Reads each font when it is not there yet, and lets its see-through parts add to what is behind them.
        CUnkMenuFont* font = (Fonts(application)->*find)(name).Get();
        if (!font) {
            reinterpret_cast<CUnkFontRows*>(reinterpret_cast<char*>(application) + 0xf0)
                ->Unk0x00486f70(name + ".ini", application);
            font = (Fonts(application)->*find)(name).Get();
        }
        if (font) {
            CUnkBitField* alpha = font->m_alpha;
            alpha->Unk0x00403db0(6, 0xf, 1);
            alpha->Unk0x00403db0(0, 0xf, 5);
        }
        name = "Blocks";
        font = (Fonts(application)->*find)(name).Get();
        if (!font) {
            reinterpret_cast<CUnkFontRows*>(reinterpret_cast<char*>(application) + 0xf0)
                ->Unk0x00486f70(name + ".ini", application);
            font = (Fonts(application)->*find)(name).Get();
        }
        if (font) {
            CUnkBitField* alpha = font->m_alpha;
            alpha->Unk0x00403db0(6, 0xf, 1);
            alpha->Unk0x00403db0(0, 0xf, 5);
        }
        Unk0x004bb460();
        Unk0x004c05e0();
        Unk0x0040e8b0(p_step);
        reinterpret_cast<CUnk0x0051d640*>(this)->Unk0x0051d640(reinterpret_cast<int>(p_step));
        break;
    }
    case 2:
        m_steps = 0;
        Unk0x00410d80(*reinterpret_cast<const CUnkLoadingMoment*>(p_step));
        break;
    case 3:
        if (m_steps > 0) {
            Unk0x00413bf0(p_step);
            if (!Unk0x00412800(p_step)) {
                DaviString error;
                reinterpret_cast<CLeaf0x00411150*>(this)->Unk0x00411150(&error, reinterpret_cast<int>(p_step));
                break;
            }
            CDaviRC* skin = Skin(this, &CUnkLoadingStart(*p_step, Level(GameByGetter()), this));
            if (skin) {
                skin->AddRef();
            }
            if (m_skin) {
                static_cast<CUnkReleased*>(m_skin)->ReleaseByDeleteThis();
            }
            m_skin = skin;
            reinterpret_cast<CUnkLevelStep*>(this)->Unk0x00410f70(reinterpret_cast<int>(p_step));
            m_part += 0.2f;
        }
        m_steps++;
        break;
    case 4:
        reinterpret_cast<CUnkStateTarget*>(CUnkChildCopy(Child()).m_object)->Unk0x0041de70(p_step);
        if (CUnkChildCopy(Child())->m_finished) {
            if (CUnkChildCopy(Child())->m_count > 0) {
                reinterpret_cast<CLeaf0x00411150*>(this)->Unk0x00411150(
                    &CUnkChildCopy(Child())->Unk0x004bea60(), reinterpret_cast<int>(p_step));
            }
            else {
                reinterpret_cast<CUnk0x0040c9b0*>(this)->Unk0x0040c9b0(reinterpret_cast<int>(p_step));
                m_part += 0.2f;
            }
        }
        break;
    case 5:
        Unk0x0040f920(p_step);
        m_part += 0.2f;
        reinterpret_cast<CUnk0x004185c0*>(this)->Unk0x004185c0(reinterpret_cast<int>(p_step));
        break;
    case 6: {
        CUnkLoadingStart start(
            static_cast<const CUnkLoadingStart&>(CUnkLoadingStart(*p_step, Level(GameByGetter()), this)));
        Unk0x00411170(p_step);
        CKittVehicle* kitt = dynamic_cast<CKittVehicle*>(GameByGetter()->m_vehicle);
        if (kitt) {
            reinterpret_cast<CUnkDestinationList*>(kitt)->Unk0x00430470(reinterpret_cast<CUnkLevelSource*>(
                &CUnkLoadingStart(reinterpret_cast<const CUnkPlayStep&>(start), Level(GameByGetter()), this)));
        }
        static_cast<CUnkIntroCameras*>(Unk0x0043c130(reinterpret_cast<CUnk0x004b5270*>(Level(GameByGetter()))))
            ->Unk0x0043ac00(reinterpret_cast<CUnkIntroSource*>(&start));
        m_part += 0.2f;
        reinterpret_cast<CUnk0x00410f50*>(this)->Unk0x00410f50(reinterpret_cast<int>(p_step));
        break;
    }
    case 7: {
        CUnkLoadingStart& start = StartOf(p_step, this);
        CDaviRaceChunkVizMgr* chunks =
            new CDaviRaceChunkVizMgr(reinterpret_cast<const CUnkChunkDescription*>(&g_unk0x0065aaf0));
        DaviString path = reinterpret_cast<CUnk0x004844c0*>(app)->Unk0x004844c0(
            Text(static_cast<CUnkTrackRow*>(
                CUnkTracks<CUnkPointerByCall>::Find(
                    *reinterpret_cast<CUnk0x0043fc80**>(&setup->m_tables.m_unk0x24[0x28 - 0x24]), track))
                     ->m_file),
            "Tracks");
        chunks->m_path = path;
        reinterpret_cast<CUnkLevelObjects*>(Level(GameWithCalls()))
            ->Unk0x004b58d0(reinterpret_cast<CUnkPasser*>(chunks), reinterpret_cast<int>(&start));
        reinterpret_cast<CUnk0x004b6c70*>(chunks)->Unk0x004b6c70();
        reinterpret_cast<CUnkChunkForwarder*>(chunks)->Unk0x004b0f60(m_skin);
        if (m_skin) {
            static_cast<CUnkReleased*>(m_skin)->ReleaseByDeleteThis();
        }
        m_skin = 0;
        Unk0x00413aa0(reinterpret_cast<CUnkTargetEvent*>(&start));

        CUnkTargetLevel* targets = reinterpret_cast<CUnkTargetLevel*>(Level(GameWithCalls()));
        CUnkPlayApp* application = p_step->m_app;
        CDaviRCPtr<CAppMissionCompiler>& compiler = application->m_compiler;
        if (!compiler.Get()) {
            reinterpret_cast<CUnk0x004c5b50&>(compiler).Unk0x004c5b50(
                reinterpret_cast<CUnkMarked*>(new CAppMissionCompiler));
            bool messages = Settings(application)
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
        reinterpret_cast<CUnkMissionGathered*>(compiler.Get())->Unk0x00437760(targets);

        CUnkPlaySetup* current = p_step->m_app->m_setup;
        CUnkMissionRow* first = static_cast<CUnkMissionRow*>(
            CUnkTracks<CUnkPropertyRef1>::Find(current->m_tables.m_missions, Mission(current)));
        CUnkPartRow* part = static_cast<CUnkPartRow*>(
            CUnkTracks<CUnkPropertyRef1>::Find(current->m_tables.m_parts, first->m_parts->Unk0x0043f280(0)));
        CUnk0x004b5270* level = reinterpret_cast<CUnk0x004b5270*>(Level(GameWithCalls()));
        CMovieCameraTrigger* trigger = static_cast<CMovieCameraTrigger*>(Unk0x0043c100(level));
        CUnkIntroCameras* intro = static_cast<CUnkIntroCameras*>(Unk0x0043c130(level));
        CUnkCameraRow* camera =
            reinterpret_cast<CUnkCameraRow*>(p_step->m_app->m_setup->m_tables.m_cameras->Unk0x0043fc60(0).Get());
        DaviString cameraName(Text(camera->m_name));
        intro->Unk0x0043ac00(reinterpret_cast<CUnkIntroSource*>(&start));
        trigger->Unk0x004317f0(reinterpret_cast<CUnkTriggerNode*>(&start));
        DaviString name(Text(part->m_camera));
        CUnkNamed43ad40* animation = reinterpret_cast<CUnkNamedList0x0043ad40*>(intro)->Unk0x0043ad40(name);
        reinterpret_cast<CLeaf0x00431aa0*>(trigger)->Unk0x00431aa0(cameraName);
        if (animation) {
            CDaviCameraPropertyDynamicFollowStatic* movie = MovieCamera(this);
            CUnkTriple3 place = reinterpret_cast<CUnkMovedNode*>(
                reinterpret_cast<CUnk0x0043af40*>(animation)->Unk0x0043af40())->m_position;
            CUnkTriple3 look = reinterpret_cast<CUnkMovedNode*>(
                reinterpret_cast<CUnk0x0043af50*>(animation)->Unk0x0043af50())->m_position;
            movie->Look(place, look);
        }
        else {
            CUnkNamedEntry0x004319e0* fixed = trigger->Camera(name);
            if (!fixed) {
                reinterpret_cast<CUnk0x00420450*>(GameByCopy()->m_director)->Unk0x00420450(&cameraName);
            }
            else {
                CDaviCameraPropertyDynamicFollowStatic* movie = MovieCamera(this);
                if (_strcmpi(fixed->m_targetName.Text(), "Kitt")) {
                    Follow(movie, trigger->Target(fixed->m_targetName));
                }
                else {
                    Follow(movie, m_game->m_vehicle);
                }
                CDaviRCPtr<CUnkPlacedNode> node = fixed->m_node;
                movie->m_place = node->m_place;
            }
        }
        m_part += 0.2f;
        reinterpret_cast<CUnkStarter*>(this)->Unk0x004110b0(reinterpret_cast<int>(p_step));
        break;
    }
    case 8:
        reinterpret_cast<CUnkStarter*>(this)->Unk0x004110d0(reinterpret_cast<int>(p_step));
        break;
    case 9:
        reinterpret_cast<CUnk0x00411110*>(this)->Unk0x00411110(reinterpret_cast<int>(p_step));
        break;
    }

    if (m_screen) {
        CUnkScreenStart start = ScreenStart(p_step, this);
        m_screen->VUnk0x0c(&start);
    }
}
