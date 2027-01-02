#ifndef SUBMISSION_STATE_H
#define SUBMISSION_STATE_H

// The state of the game in which the parts of a mission are played. CAppGameStateSubmission, CDaviGameState,
// CAppGameStateGame, CAppGameStatePlaying, CAppGameStateBriefing, CAppMissionCompiler, CVehicle and CKittVehicle are
// the game's names (from its RTTI); the other names are ours.
//
// Only for the submission_*.cpp files and, through briefing_state.h, for the briefing_*.cpp files,
// loading_mission_vehicles.cpp, mission_vehicles_making.cpp, loading_cameras_making.cpp and the files of loading_state.h. The DAVI_RC_CALLS macros
// and SUBMISSION_ENDS_POINTERS give the same classes other bodies in each of them, as the original needs. Not together
// with fixed_record.h or form_texts.h, which describe some of the same classes in another way.

#include "checked_list.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// The original releases its counted pointers in four ways: it calls the destructor, it calls Release, it calls
// DeleteThis, or it has everything in place. The compiler chose that by the room it had left; here it is written out.
// A file says with the DAVI_RC_CALLS macros of davi_rc.h what CDaviRCPtr does.
class CFixedProperty;

#ifdef SUBMISSION_ENDS_POINTERS
class CFixedProperty : public CDaviRC {};
#else
// The counted pointer whose destructor and assignment the linker folded with others (ini_file_system.cpp).
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();                                             // 0x0043b940
    void operator=(const CDaviRCPtr<CFixedProperty>& p_other); // 0x0043b5a0

    CDaviRC* Get() const { return m_object; }

    CDaviRC* m_object; // 0x00
};
#endif

typedef CDaviRCPtr<CFixedProperty> CUnkPointerByCall;

// A counted object that is released in place.
class CUnkReleased : public CDaviRC {
public:
    __forceinline void ReleaseInPlace()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
    __forceinline void ReleaseByDeleteThis()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
};

struct CUnkPointerInPlace {
    CUnkPointerInPlace(const CUnkPointerInPlace& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkPointerInPlace()
    {
        if (m_object) {
            m_object->ReleaseInPlace();
        }
    }
    CUnkReleased* Get() const { return m_object; }

    CUnkReleased* m_object; // 0x00
};

struct CUnkPointerByDeleteThis {
    ~CUnkPointerByDeleteThis()
    {
        if (m_object) {
            m_object->ReleaseByDeleteThis();
        }
    }
    CUnkReleased* Get() const { return m_object; }

    CUnkReleased* m_object; // 0x00
};

class CUnkHeld : public CDaviRC {};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // small_methods2.cpp: changes the step of the state
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0(); // trivial_methods.cpp: the number of a property
};

class CUnk0x0043fcc0 {
public:
    void* Unk0x0043fcc0(); // trivial_methods.cpp: the text of a property
};

class CFixedPropIntList {
public:
    int Unk0x0043f280(int p_index); // fixed_property.cpp
    unsigned int Unk0x00556ea0();   // fixed_property.cpp: how many
};

class CFixedPropFloatList {
public:
    float Unk0x0043f4d0(int p_index); // fixed_property.cpp
};

// A row of one of the tables of the game. Each table has rows of its own shape.
class CUnkMissionData : public CDaviRC {};

class CUnkMissionRef : public CDaviRCPtr<CUnkMissionData> {};

class CUnk0x0043fc80 {
public:
    CUnkMissionRef Unk0x0043fc80(int p_id); // form_button_texts.cpp: the row of that number
};

struct CUnkMissionRow {
    char m_unk0x00[0x18];
    CFixedPropIntList* m_parts; // 0x18
    char m_unk0x1c[0x58 - 0x1c];
    CUnk0x00530cd0* m_fadeTime; // 0x58
};

struct CUnkPartRow {
    char m_unk0x00[0x18];
    CUnk0x0043fcc0* m_script; // 0x18: the name of the file with the script of the part (0x0040ba10)
    CUnk0x0043fcc0* m_camera; // 0x1c: the name of the camera in the briefing (0x0040bdb0)
    CFixedPropIntList* m_targets; // 0x20: the targets that KITT gets (0x0040c9d0)
    CFixedPropIntList* m_briefings; // 0x24
    CFixedPropFloatList* m_waits;   // 0x28: how long to wait before each briefing (0x0040cff0)
    CFixedPropIntList* m_speeches;  // 0x2c
    char m_unk0x30[0x34 - 0x30];
    CUnk0x00530cd0* m_lastWait; // 0x34: how long to wait in the sixth step of the briefing (0x0040ce70)
    char m_unk0x38[0x3c - 0x38];
    CFixedPropIntList* m_vehicles; // 0x3c: STRONGLY SUPPORTED, 0x0040f920 makes the vehicles of these numbers
    CUnk0x00530cd0* m_score; // 0x40
    CUnk0x00530cd0* m_bonus; // 0x44
    char m_unk0x48[0x4c - 0x48];
    CUnk0x00530cd0* m_time; // 0x4c
    CUnk0x00530cd0* m_goal; // 0x50: the text that the display of the car gets (0x0040d180)
    CUnk0x00530cd0* m_unk0x54; // 0x54
};

struct CUnkSpeechRow {
    char m_unk0x00[0x18];
    CUnk0x0043fcc0* m_sound;     // 0x18
    CUnk0x00530cd0* m_speaker;   // 0x1c: LIKELY: 0x0040adc0 chooses what belongs to this number
    CFixedPropIntList* m_texts;  // 0x20: the numbers of its texts
    CUnk0x00530cd0* m_lengths[3]; // 0x24: how long it is, by m_unk0xc8 of the setup (0x0040c300)
};

struct CUnkBonusRow {
    char m_unk0x00[0x1c];
    CUnk0x00530cd0* m_perTime;   // 0x1c
    CUnk0x00530cd0* m_perHealth; // 0x20
};

struct CUnkLevelRow {
    char m_unk0x00[0x1c];
    CUnk0x00530cd0* m_percentage; // 0x1c
};

// The row of that number, with the pointer to it released as class P does.
template <class P>
struct CUnkRowOf {
    static void* Get(CUnk0x0043fc80* p_table, int p_id)
    {
        typedef P (CUnk0x0043fc80::*Finder)(int);
        Finder find = reinterpret_cast<Finder>(&CUnk0x0043fc80::Unk0x0043fc80);
        return (p_table->*find)(p_id).Get();
    }
};

// The tables of the game.
struct CUnkTables {
    char m_unk0x00[0x18];
    CUnk0x0043fc80* m_missions; // 0x18
    CUnk0x0043fc80* m_parts;    // 0x1c
    CUnk0x0043fc80* m_targets;  // 0x20: as m_targets of CUnkPartRow
    char m_unk0x24[0x2c - 0x24];
    class CUnk0x0043fc60* m_cameras; // 0x2c: the table "ExteriorCamera" (0x0053493d): films use them (0x0040d380), and 0x00411170
                                     // makes a controller for each row
    CUnk0x0043fc80* m_speeches; // 0x30
    char m_unk0x34[0x38 - 0x34];
    CUnk0x0043fc80* m_vehicles; // 0x38: as m_vehicles of CUnkPartRow
    char m_unk0x3c[0x5c - 0x3c];
    CUnk0x0043fc80* m_levels;  // 0x5c
    CUnk0x0043fc80* m_bonuses; // 0x60
};

struct CUnkPlayResult {
    char m_unk0x00[0x08];
    unsigned int m_score; // 0x08
    int m_outcome;        // 0x0c: 0xa0 in the setup; 0 is a success (0x004188b0)
    bool m_done;          // 0x10
    bool m_unk0x11;
    bool m_failed; // 0x12
};

// Also in application_end.cpp, with what it has to destroy, and in playing_state_steps.cpp.
struct CUnkPlaySetup {
    char m_unk0x00[0x08];
    CUnkTables m_tables; // 0x08
    char m_unk0x6c[0x90 - 0x6c];
    int m_difficulty;        // 0x90
    CUnkPlayResult m_result; // 0x94
    char m_unk0xa8[0xc8 - 0xa8];
    int m_unk0xc8;
    char m_unk0xcc[0x16c - 0xcc];
    int m_unk0x16c;
};

class CAppMissionCompiler : public CDaviRC {
public:
    CAppMissionCompiler(); // mission_compiler.cpp

    char m_unk0x08[0x74 - 0x08];
    bool m_generateMessages; // 0x74
    bool m_unk0x75;
    char m_unk0x76[0xb8 - 0x76];
    int m_part; // 0xb8: the number of the part (0x0040ba10)
    char m_unk0xbc[0xc0 - 0xbc];
};

struct CUnkPlayApp {
    char m_unk0x00[0x3ac];
    CUnkPlaySetup* m_setup;                     // 0x3ac
    CDaviRCPtr<CAppMissionCompiler> m_compiler; // 0x3b0
};

// What a state gets every frame.
struct CUnkPlayStep {
    float m_time;       // 0x00
    float m_step;       // 0x04
    CUnkPlayApp* m_app; // 0x08
};

class CDaviGameState : public CUnkHeld {};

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

    CDaviGameState* Get() const { return m_object; }

    CDaviGameState* m_object; // 0x00
};

class CAppGameStatePlaying : public CDaviGameState {
public:
    char m_unk0x08[0x2c - 0x08];
    int m_mission; // 0x2c
    char m_unk0x30[0x38 - 0x30];
    bool m_eraDue; // 0x38: playing_state_events.cpp
};

class CVehicle {
public:
    virtual ~CVehicle();
};

class CUnkScriptDisplay;
struct CUnkShownList;

class CKittVehicle : public CVehicle {
public:
    char m_unk0x04[0x494 - 0x04];
    CUnkScriptDisplay* m_display; // 0x494
    CUnkShownList* m_shown;       // 0x498
};

class CUnkPlayTriggers;

// The state that holds the playing state; 0x004167e0 hands it to the constructor of the submission.
class CAppGameStateGame : public CDaviGameState {
public:
    char m_unk0x08[0x2c - 0x08];
    CUnkPlayTriggers* m_triggers; // 0x2c: the CAppGameLevel (0x0040e8b0 stores it)
    char m_unk0x30[0x34 - 0x30];
    CVehicle* m_vehicle; // 0x34
    class CUnkNamedStates* m_director; // 0x38: a CDaviGameObjectCinematicDirector (0x004112a9 stores it)
    char m_unk0x3c[0x44 - 0x3c];
    int m_vehicles[3]; // 0x44: a DaviArray of the vehicles of the mission (0x0040c9d0)
    char m_unk0x50[0x54 - 0x50];
    unsigned int m_score; // 0x54
    class CUnk0x0040ad90* m_unk0x58;
};

struct CUnkFade {
    void SetPart(float p_part) { m_part = p_part; }

    char m_unk0x00[0x14];
    float m_part; // 0x14
};

class CLeaf0x0040bd90 {
public:
    CDaviRCPtr<CDaviRC> Unk0x0040bd90() const; // leaf_getters_100b.cpp: the state that holds this one
};

// 0x00418da0 (leaf_methods_three.cpp), which calls these by the stage, is in its table 0x0060e9b8.
class CAppGameStateSubmission : public CDaviGameState {
public:
    void Unk0x004181c0(void* p_unk);
    void Unk0x00418400(void* p_unk);
    void Unk0x004185e0(void* p_unk);
    void Unk0x004186f0(void* p_unk);
    void Unk0x004188b0(void* p_unk);
    void Unk0x00418c20(void* p_unk);

    CDaviRCPtr<CDaviGameState> Parent() const { return m_parent; }
    CUnkPointerInPlace ParentInPlace() const { return reinterpret_cast<const CUnkPointerInPlace&>(m_parent); }

    // The state that holds this one is the playing state; four times the same, with the pointer released differently.
    CAppGameStatePlaying* Playing() const { return dynamic_cast<CAppGameStatePlaying*>(Parent().Get()); }
    CAppGameStatePlaying* PlayingInPlace() const
    {
        return dynamic_cast<CAppGameStatePlaying*>(reinterpret_cast<CDaviGameState*>(ParentInPlace().Get()));
    }
    CAppGameStatePlaying* PlayingByCall() const
    {
        return dynamic_cast<CAppGameStatePlaying*>(reinterpret_cast<CDaviGameState*>(
            reinterpret_cast<const CLeaf0x0040bd90*>(this)->Unk0x0040bd90().Get()));
    }
    CAppGameStatePlaying* PlayingWithCalls() const
    {
        typedef CDaviRCPtr<CFixedProperty> (CLeaf0x0040bd90::*Getter)() const;
        Getter get = reinterpret_cast<Getter>(&CLeaf0x0040bd90::Unk0x0040bd90);
        return dynamic_cast<CAppGameStatePlaying*>(
            reinterpret_cast<CDaviGameState*>((reinterpret_cast<const CLeaf0x0040bd90*>(this)->*get)().Get()));
    }

    // With the vehicle in a variable first the registers are those of the original; found by trying.
    CKittVehicle* Kitt() const
    {
        CVehicle* vehicle = m_game->m_vehicle;
        return dynamic_cast<CKittVehicle*>(vehicle);
    }

    CDaviRCPtr<CDaviGameState> m_parent; // 0x08: 0x004be8a0 writes it when a state gets a child
    char m_unk0x0c[0x10 - 0x0c];
    int m_stage;     // 0x10
    bool m_finished; // 0x14
    char m_unk0x15[0x2c - 0x15];
    CAppGameStateGame* m_game; // 0x2c
    int m_part;                // 0x30: which part of the mission
    CUnkFade* m_fade;          // 0x34
    float m_faded;             // 0x38
    float m_since;             // 0x3c
    int m_sound;               // 0x40: what is said, or -1
    int m_speech;              // 0x44: which speech of the part
}; // 0x48 bytes (0x004167e0)

class CUnk0x004185c0 {
public:
    void Unk0x004185c0(int p_unused); // small_methods2.cpp
};

class CUnkFadeStarter {
public:
    void Unk0x00418bc0(int p_unused); // leaf_methods_three.cpp
};

struct CUnkSoundHandle {
    CUnkSoundHandle() {}
    CUnkSoundHandle(const CUnkSoundHandle& p_other) : m_sound(p_other.m_sound) {}

    int m_sound;
};

class CUnkFormSound {
public:
    void Unk0x004d3680(bool p_unk); // leaf_methods_two.cpp: starts it
};

class CUnkBankUser {
public:
    bool Unk0x004d3700(); // tiny_methods2.cpp: does it still sound
};

class CUnk0x004d2870 {
public:
    void Unk0x004d29f0(const char* p_name, int p_value);                          // menu_sound_settings.cpp
    CUnkSoundHandle Unk0x004d2b60(const DaviString& p_name, int p_unk1, int p_unk2); // sound_settings.cpp

    CUnkFormSound* Sound(int p_sound) const { return m_sounds[p_sound]; }

    char m_unk0x00[0x1c];
    CheckedList<CUnkFormSound*> m_sounds; // 0x1c
};

extern CUnk0x004d2870* g_unk0x0065b5f4; // small_calls.cpp

#endif
