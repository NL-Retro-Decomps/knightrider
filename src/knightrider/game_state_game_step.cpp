// The step of the state of the game that holds a mission: first its loading, then its playing, then its end. CONFIRMED:
// 0x0040ddd0 is slot 1 of the vtable of CAppGameStateGame (0x0060e730). CDaviGameState, CAppGameState, CAppGameStateGame
// and CAppMissionCompiler are the game's names (from its RTTI); the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"

class CDaviGameState : public CDaviRC {
public:
    char m_unk0x08[0x0c - 0x08];
    CDaviRC* m_child; // 0x0c: the state inside this one (its child), a CDaviRCPtr<CDaviGameState>
    int m_step;       // 0x10
    bool m_done;      // 0x14
    char m_unk0x15[0x1c - 0x15];
    int m_errorCount; // 0x1c
    char m_unk0x20[0x28 - 0x20];
};

// Declared whole, so that the copy stays a call.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviGameState* operator->() const { return m_object; }
    CDaviGameState* Get() const { return m_object; }

    CDaviGameState* m_object; // 0x00
};

struct CUnkMenuValue;

// The clearing that the linker folded with that of other rows (menu_properties.cpp).
template <class T>
class DaviArray;

template <>
class DaviArray<CUnkMenuValue> {
public:
    void Clear(bool p_free); // 0x0043bee0

    CUnkMenuValue* m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
};

class CAppMissionCompiler : public CDaviRC {
public:
    CAppMissionCompiler(); // mission_compiler.cpp
    virtual ~CAppMissionCompiler();
    virtual void Unk0x00437630(const void* p_drop); // vtable+0x04
    virtual void Unk0x00437660();                   // vtable+0x08, mission_compiler_reset.cpp: empties it

    char m_unk0x08[0x5c - 0x08];
    DaviArray<CUnkMenuValue> m_unk0x5c; // 0x5c
    char m_unk0x68[0x74 - 0x68];
    bool m_generateMessages; // 0x74
    char m_unk0x75[0xc0 - 0x75];
};

class CUnkSessionHolder {
public:
    void Unk0x005534e0(); // leaf_methods_three.cpp
};

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_object); // leaf_methods_assignments.cpp: lets a counted pointer point to it
};

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // hundred_byte_methods.cpp: the settings file
};

class CUnkNumberedB : public CDaviRC {};

class CUnkRoundRobinOwnerC {
public:
    CDaviRCPtr<CUnkNumberedB> Unk0x004c6fb0(int p_number); // round_robin_rows.cpp: the group of this number
};

class CUnkFadeGroup {
public:
    void Unk0x004c9350(float p_alpha); // tiny_methods.cpp: sets the volume of the group
};

// As in submission_state.h.
struct CUnkPlayApp {
    // Makes the mission compiler when there is none. STRONGLY SUPPORTED that this is a function: the string of its
    // setting has the place of the argument of 0x0040ddd0 (0x0040e34a), which it does not get in the function itself.
    CAppMissionCompiler* Compiler()
    {
        if (!m_compiler.Get()) {
            reinterpret_cast<CUnk0x004c5b50*>(&m_compiler)
                ->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(new CAppMissionCompiler));
            if (reinterpret_cast<CUnk0x00483ec0*>(this)
                    ->Unk0x00483ec0()
                    ->Unk0x004dc210("DaemonCompiler")
                    ->Unk0x004dca10("GenerateEventMessages", "0")
                    ->Unk0x004dd850()
                    .ToBool()) {
                m_compiler->m_generateMessages = true;
            }
            else {
                m_compiler->m_generateMessages = false;
            }
        }
        return m_compiler.Get();
    }

    char m_unk0x00[0x7c];
    char m_sounds[0x3b0 - 0x7c];                // 0x7c: a CUnkRoundRobinOwnerC
    CDaviRCPtr<CAppMissionCompiler> m_compiler; // 0x3b0
};

struct CUnkPlayStep {
    float m_time;       // 0x00
    float m_step;       // 0x04
    CUnkPlayApp* m_app; // 0x08
};

class CUnkStateTarget {
public:
    void Unk0x0041de70(void* p_step); // leaf_getters_50f.cpp: the step of the state
};

class CUnkErrorList {
public:
    DaviString Unk0x004bea60() const; // leaf_methods_four.cpp
};

class CLeaf0x0040ddb0 {
public:
    void Unk0x0040ddb0(void* p_message, int p_step); // leaf_getters_50f.cpp
};

class CUnkLoadStarter {
public:
    void Unk0x0040dcd0(int p_unused); // leaf_methods_three.cpp: to the loading state
};

struct CUnkStartEvent;

class CUnkPlayStarter {
public:
    void Unk0x0040dd10(CUnkStartEvent* p_event); // leaf_methods_three.cpp: to the playing state
};

class CUnk0x0040dd60 {
public:
    void Unk0x0040dd60(void* p_unused); // leaf_methods_settings.cpp: to the last step
};

struct CUnkPlayDriver {
    char m_unk0x00[0x199];
    bool m_unk0x199; // 0x199
};

struct CUnkPlayVehicle {
    char m_unk0x00[0x270];
    CUnkPlayDriver* m_driver; // 0x270
};

class CAppGameState : public CDaviGameState {
public:
    int m_unk0x28;
};

// game_state_constructors.cpp has the constructor and the table.
class CAppGameStateGame : public CAppGameState {
public:
    virtual ~CAppGameStateGame();
    virtual void Unk0x0040ddd0(CUnkPlayStep* p_step); // vtable+0x04

    CDaviRCPtr<CDaviGameState> Child() const { return reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(m_child); }

    CDaviRCPtr<CDaviRC> m_level; // 0x2c: the CAppGameLevel (0x0040e8b0)
    int m_unk0x30;
    CUnkPlayVehicle* m_vehicle; // 0x34
    void* m_director;           // 0x38
    bool m_unk0x3c;             // 0x3c: 0x0040f920 sets it when it has made the vehicle
};

// The first step starts the loading. In the second and the third, the state inside this one (its child) does its step; once
// that is done, 0x0040ddb0 gets its errors when it has any, and otherwise the playing or the last step follows. The last step silences
// the sounds 0x17 to 0x22, lets go of the level, empties the mission compiler, which is made first when there is none, and
// is done. In the calls of this file, the group of a sound is used after the pointer to it is released, as in the original.
// FUNCTION: KNIGHTRIDER 0x0040ddd0
void CAppGameStateGame::Unk0x0040ddd0(CUnkPlayStep* p_step)
{
    switch (m_step) {
    case 1:
        reinterpret_cast<CUnkLoadStarter*>(this)->Unk0x0040dcd0(reinterpret_cast<int>(p_step));
        break;
    case 2:
        reinterpret_cast<CUnkStateTarget*>(Child().Get())->Unk0x0041de70(p_step);
        if (Child()->m_done) {
            if (Child()->m_errorCount > 0) {
                reinterpret_cast<CLeaf0x0040ddb0*>(this)->Unk0x0040ddb0(
                    &reinterpret_cast<CUnkErrorList*>(Child().Get())->Unk0x004bea60(), reinterpret_cast<int>(p_step));
            }
            else {
                reinterpret_cast<CUnkPlayStarter*>(this)->Unk0x0040dd10(reinterpret_cast<CUnkStartEvent*>(p_step));
            }
        }
        break;
    case 3:
        reinterpret_cast<CUnkStateTarget*>(Child().Get())->Unk0x0041de70(p_step);
        if (Child()->m_done) {
            if (Child()->m_errorCount > 0) {
                reinterpret_cast<CLeaf0x0040ddb0*>(this)->Unk0x0040ddb0(
                    &reinterpret_cast<CUnkErrorList*>(Child().Get())->Unk0x004bea60(), reinterpret_cast<int>(p_step));
            }
            else {
                reinterpret_cast<CUnk0x0040dd60*>(this)->Unk0x0040dd60(p_step);
            }
        }
        break;
    case 4: {
        m_vehicle->m_driver->m_unk0x199 = false;
        CUnkRoundRobinOwnerC* sounds = reinterpret_cast<CUnkRoundRobinOwnerC*>(p_step->m_app->m_sounds);
        CUnkFadeGroup* group;
        group = reinterpret_cast<CUnkFadeGroup*>(sounds->Unk0x004c6fb0(0x17).Get());
        if (group) {
            group->Unk0x004c9350(0.0f);
        }
        group = reinterpret_cast<CUnkFadeGroup*>(sounds->Unk0x004c6fb0(0x18).Get());
        if (group) {
            group->Unk0x004c9350(0.0f);
        }
        group = reinterpret_cast<CUnkFadeGroup*>(sounds->Unk0x004c6fb0(0x19).Get());
        if (group) {
            group->Unk0x004c9350(0.0f);
        }
        group = reinterpret_cast<CUnkFadeGroup*>(sounds->Unk0x004c6fb0(0x1a).Get());
        if (group) {
            group->Unk0x004c9350(0.0f);
        }
        group = reinterpret_cast<CUnkFadeGroup*>(sounds->Unk0x004c6fb0(0x1b).Get());
        if (group) {
            group->Unk0x004c9350(0.0f);
        }
        group = reinterpret_cast<CUnkFadeGroup*>(sounds->Unk0x004c6fb0(0x1c).Get());
        if (group) {
            group->Unk0x004c9350(0.0f);
        }
        group = reinterpret_cast<CUnkFadeGroup*>(sounds->Unk0x004c6fb0(0x1d).Get());
        if (group) {
            group->Unk0x004c9350(0.0f);
        }
        group = reinterpret_cast<CUnkFadeGroup*>(sounds->Unk0x004c6fb0(0x1e).Get());
        if (group) {
            group->Unk0x004c9350(0.0f);
        }
        group = reinterpret_cast<CUnkFadeGroup*>(sounds->Unk0x004c6fb0(0x1f).Get());
        if (group) {
            group->Unk0x004c9350(0.0f);
        }
        group = reinterpret_cast<CUnkFadeGroup*>(sounds->Unk0x004c6fb0(0x20).Get());
        if (group) {
            group->Unk0x004c9350(0.0f);
        }
        group = reinterpret_cast<CUnkFadeGroup*>(sounds->Unk0x004c6fb0(0x21).Get());
        if (group) {
            group->Unk0x004c9350(0.0f);
        }
        group = reinterpret_cast<CUnkFadeGroup*>(sounds->Unk0x004c6fb0(0x22).Get());
        if (group) {
            group->Unk0x004c9350(0.0f);
        }
        m_vehicle = 0;
        m_director = 0;
        m_level = 0;
        m_unk0x3c = false;
        CUnkPlayApp* app = p_step->m_app;
        CAppMissionCompiler* compiler = app->Compiler();
        compiler->Unk0x00437660();
        reinterpret_cast<CUnkSessionHolder*>(compiler)->Unk0x005534e0();
        compiler->m_unk0x5c.Clear(false);
        m_done = true;
        break;
    }
    }
}
