// The step that starts the briefing of a part of a mission: it takes the car from the player, and chooses what is in view.
// "MovieCameraTrigger", "IntroCameraAnimation", "MovieEffect" and "Kitt" are the game's own texts, and the classes of the
// casts have the game's names (from its RTTI); the other names are ours.

#define DAVI_RC_CALLS_RELEASE

#include "briefing_state.h"

#include <string.h>

struct CUnkTriple3 {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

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

class CUnk0x00431ab0 {
public:
    void* Unk0x00431ab0(); // trivial_methods.cpp
};

class CUnk0x00420450 {
public:
    void Unk0x00420450(void* p_position); // movie_sequence.cpp: takes the name of an effect
};

struct CUnkTriggerNode;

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

    char m_unk0x00[0x58];
    CUnk0x00420450* m_director; // 0x58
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

class CUnk0x0043af20 {
public:
    void Unk0x0043af20(); // small_methods.cpp
};

class CUnkTarget0x0041e570;

class CUnkHolder0x0041e570 {
public:
    void Unk0x0041e570(CUnkTarget0x0041e570* p_object); // object_ptr_setters.cpp: sets the target of a camera
};

class CUnkNamedObject;

class CUnkNamedSlots {
public:
    void Unk0x0041e0e0(CUnkNamedObject* p_object); // named_slot_replacing.cpp
};

class CUnkNamedStates {
public:
    CDaviGameState* Unk0x00420520(const DaviString& p_name); // named_state_lookup.cpp
};

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp: the object of that name
};

class CDaviCameraPropertyDynamicFollowStatic : public CDaviRC {
public:
    char m_unk0x08[0x28 - 0x08];
    CUnkTriple3 m_place; // 0x28
};

class CAppCameraPropertyAnimation : public CDaviRC {
public:
    char m_unk0x08[0x28 - 0x08];
    CUnkNamed43ad40* m_camera; // 0x28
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

// A copy of the pointer to the state that holds this one, released in place. Forced: without it the compiler calls the
// destructor.
struct CUnkParentReleased {
    CUnkParentReleased(const CDaviRCPtr<CDaviGameState>& p_other)
    {
        CDaviRCPtr<CDaviGameState>* state = reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this);
        state->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(p_other);
    }
    __forceinline ~CUnkParentReleased()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    CDaviGameState* Get() const { return m_object; }

    CDaviGameState* m_object; // 0x00
};

// What the objects of a level get in a step.
struct CUnkLevelStep {
    CUnkLevelStep(float p_time, float p_step, CUnkPlayApp* p_app, void* p_level, CAppGameStateBriefing* p_state)
        : m_time(p_time), m_step(p_step), m_app(p_app), m_level(p_level), m_state(p_state)
    {
    }

    float m_time;                   // 0x00
    float m_step;                   // 0x04
    CUnkPlayApp* m_app;             // 0x08
    void* m_level;                  // 0x0c
    CAppGameStateBriefing* m_state; // 0x10
};

DaviString Unk0x0040c190(); // fixed_texts.cpp: "MovieCameraTrigger"
DaviString Unk0x0040c1b0(); // fixed_texts.cpp: "IntroCameraAnimation"

extern DaviString g_unk0x00659380; // static_names_split.cpp: "MovieEffect"

// The name of the effect that runs when there is no camera for the briefing.
// GLOBAL: KNIGHTRIDER 0x00631d64
const char* g_unk0x00631d64 = "AlternativeForSubtitles";

static inline void Follow(void* p_camera, void* p_target)
{
    static_cast<CUnkHolder0x0041e570*>(p_camera)->Unk0x0041e570(static_cast<CUnkTarget0x0041e570*>(p_target));
}

static inline void Show(void* p_director, void* p_camera)
{
    reinterpret_cast<CUnkNamedSlots*>(static_cast<CUnkNamedStates*>(p_director)->Unk0x00420520(g_unk0x00659380))
        ->Unk0x0041e0e0(static_cast<CUnkNamedObject*>(p_camera));
}

// Does not match yet: the compiler keeps p_step in a register all the time, and the original does not.
// FUNCTION: KNIGHTRIDER 0x0040bdb0
void CAppGameStateBriefing::Unk0x0040bdb0(CUnkPlayStep* p_step)
{
    CUnkPlayApp* app = p_step->m_app;
    CUnkTables* tables = &app->m_setup->m_tables;
    CAppGameStateSubmission* submission = dynamic_cast<CAppGameStateSubmission*>(CUnkParentReleased(m_parent).Get());
    int part = submission->m_part;
    CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(
        CUnkRowOf<CUnkPointerByCall>::Get(tables->m_missions, submission->PlayingWithCalls()->m_mission));
    CUnkPartRow* row = static_cast<CUnkPartRow*>(
        CUnkRowOf<CUnkPointerByCall>::Get(tables->m_parts, mission->m_parts->Unk0x0043f280(part)));

    CUnkBriefedControls* controls = reinterpret_cast<CUnkBriefedVehicle*>(m_game->m_vehicle)->m_controls;
    controls->m_unk0x198 = row->m_unk0x54->Unk0x00530cd0() == 1;
    controls->m_unk0x199 = row->m_unk0x54->Unk0x00530cd0() == 1 && app->m_setup->m_unk0x16c == 1;
    if (row->m_unk0x54->Unk0x00530cd0()) {
        static_cast<CUnk0x0050b9d0*>(controls->m_strategy)->Unk0x0050b9d0(0);
        static_cast<CUnk0x0050b950*>(controls->m_strategy)->Unk0x0050b950(0.0f);
    }
    else {
        static_cast<CUnk0x0050b9d0*>(controls->m_strategy)->Unk0x0050b9d0(1);
        static_cast<CUnk0x0050b950*>(controls->m_strategy)->Unk0x0050b950(1.0f);
    }
    static_cast<CUnk0x0050b930*>(controls->m_strategy)->Unk0x0050b930(0.0f);
    static_cast<CUnk0x0050b9b0*>(controls->m_strategy)->Unk0x0050b9b0(1);
    Unk0x0040d820(p_step, true);

    CUnk0x004b5270* level = reinterpret_cast<CUnk0x004b5270*>(m_game->m_triggers);
    CMovieCameraTrigger* trigger = static_cast<CMovieCameraTrigger*>(level->Unk0x004b5270(Unk0x0040c190()));
    CUnkIntroCameras* intro = static_cast<CUnkIntroCameras*>(level->Unk0x004b5270(Unk0x0040c1b0()));
    CUnkLevelStep step =
        CUnkLevelStep(p_step->m_time, p_step->m_step, p_step->m_app, m_game->m_triggers, this);
    intro->Unk0x0043ac00(reinterpret_cast<CUnkIntroSource*>(&step));
    trigger->Unk0x004317f0(reinterpret_cast<CUnkTriggerNode*>(&step));

    DaviString name(*static_cast<DaviString*>(row->m_camera->Unk0x0043fcc0()));
    CUnkNamed43ad40* animation = reinterpret_cast<CUnkNamedList0x0043ad40*>(intro)->Unk0x0043ad40(name);
    if (animation) {
        reinterpret_cast<CUnk0x0043af20*>(animation)->Unk0x0043af20();
        reinterpret_cast<CUnk0x00420450*>(m_game->m_director)->Unk0x00420450(&g_unk0x00659380);
        if (*static_cast<DaviString*>(reinterpret_cast<CUnk0x00431ab0*>(trigger)->Unk0x00431ab0())
            != g_unk0x00659380) {
            trigger->m_director->Unk0x00420450(&g_unk0x00659380);
        }
        CKittVehicle* kitt = dynamic_cast<CKittVehicle*>(m_game->m_vehicle);
        m_animation->m_camera = animation;
        Follow(m_animation.Get(), kitt);
        Show(trigger->m_director, m_animation.Get());
    }
    else {
        CUnkNamedEntry0x004319e0* camera = trigger->Camera(name);
        if (camera) {
            reinterpret_cast<CUnk0x00420450*>(m_game->m_director)->Unk0x00420450(&g_unk0x00659380);
            if (_strcmpi(camera->m_targetName.Text(), "Kitt")) {
                Follow(m_follow.Get(), trigger->Target(camera->m_targetName));
            }
            else {
                Follow(m_follow.Get(), m_game->m_vehicle);
            }
            {
                CDaviRCPtr<CUnkPlacedNode> node = camera->m_node;
                m_follow->m_place = node->m_place;
            }
            Show(m_game->m_director, m_follow.Get());
        }
        else if (m_count > 0) {
            DaviString effect(g_unk0x00631d64);
            reinterpret_cast<CUnk0x00420450*>(m_game->m_director)->Unk0x00420450(&effect);
        }
    }
    m_next = 0;
    m_sound = -1;
    Unk0x0040cff0(p_step);
}
