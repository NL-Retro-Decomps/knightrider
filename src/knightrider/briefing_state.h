#ifndef BRIEFING_STATE_H
#define BRIEFING_STATE_H

// The state of the game in which a part of a mission is introduced; the state of the submission makes it (0x004181c0).
// CAppGameState and CAppGameStateBriefing are the game's names (from its RTTI); the other names are ours.
//
// Only for the briefing_*.cpp files and loading_mission_vehicles.cpp. They choose the releases of counted pointers as
// submission_state.h says.

#include "davi_array.h"
#include "submission_state.h"
#include "zeroed.h"

class CAppGameState : public CDaviGameState {
public:
    CAppGameState(int p_state, CDaviRCPtr<CUnkHeld> p_held); // game_state_constructors.cpp
    virtual ~CAppGameState();

    CDaviRCPtr<CDaviGameState> m_parent; // 0x08: as in submission_state.h
    char m_unk0x0c[0x14 - 0x0c];
    bool m_finished; // 0x14
    bool m_unk0x15; // 0x15
    char m_unk0x16[0x2c - 0x16];
};

class CUnk0x00401420 {
public:
    CUnk0x00401420(); // record_constructors_small.cpp
    bool Unk0x004015a0(); // record_constructors_small.cpp: divides the text into lines

    DaviString m_text;             // 0x00
    DaviArray<DaviString> m_lines; // 0x04
    char m_unk0x10[0x28 - 0x10];
};

// A copy of the pointer to a state that is made with 0x004b4340 and released with 0x0043b940.
class CUnkParentByCall {
public:
    CUnkParentByCall(const CDaviRCPtr<CDaviGameState>& p_other)
    {
        CDaviRCPtr<CDaviGameState>* state = reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(&m_state);
        state->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(p_other);
    }
    CDaviGameState* Get() const { return static_cast<CDaviGameState*>(m_state.Get()); }

    CUnkPointerByCall m_state; // 0x00
};

// These two take their reference in place, and release it in place or with a call of DeleteThis.
struct CUnkParentInPlace {
    CUnkParentInPlace(CUnkReleased* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkParentInPlace()
    {
        if (m_object) {
            m_object->ReleaseInPlace();
        }
    }
    CUnkReleased* Get() const { return m_object; }

    CUnkReleased* m_object; // 0x00
};

// Forced: without it the compiler calls the constructor, and 0x0040d6a0 does not match.
struct CUnkParentByDeleteThis {
    __forceinline CUnkParentByDeleteThis(CUnkReleased* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkParentByDeleteThis()
    {
        if (m_object) {
            m_object->ReleaseByDeleteThis();
        }
    }
    CUnkReleased* Get() const { return m_object; }

    CUnkReleased* m_object; // 0x00
};

// A row of the table of vehicles (m_vehicles of CUnkTables).
struct CUnkPartVehicleRow {
    char m_unk0x00[0x20];
    CUnk0x00530cd0* m_number; // 0x20: the number of its driver, which 0x0040f920 hands to 0x00410900
    char m_unk0x24[0x28 - 0x24];
    CUnk0x00530cd0* m_target; // 0x28: the number of the target that it is (0x0040c9d0)
};

class CDaviCameraPropertyDynamicFollowStatic;
class CAppCameraPropertyAnimation;
struct CUnkDriverNumbers;

// Its table is 0x0060e6ec. Slot 1, which is not declared here, is 0x0040d5b0 (timed_steps_and_sound_calls.cpp): it calls
// the function of the step that the state is in.
class CAppGameStateBriefing : public CAppGameState {
public:
    CAppGameStateBriefing(CAppGameStateGame* p_game, int p_count);
    virtual ~CAppGameStateBriefing(); // game_state_row_destructor.cpp

    void Unk0x0040ba10(CUnkPlayStep* p_step);
    void Unk0x0040bdb0(CUnkPlayStep* p_step);
    void Unk0x0040c1d0(CUnkPlayStep* p_step);
    void Unk0x0040c300(CUnkPlayStep* p_step);
    void Unk0x0040c9d0(CUnkPlayStep* p_step);
    void Unk0x0040ce70(CUnkPlayStep* p_step);
    void Unk0x0040cff0(CUnkPlayStep* p_step);
    void Unk0x0040d180(CUnkPlayStep* p_step);
    void Unk0x0040d380(CUnkPlayStep* p_step);
    void Unk0x0040d6a0(CUnkDriverNumbers& p_numbers, CUnkPlayStep* p_step);
    void Unk0x0040d820(CUnkPlayStep* p_step, bool p_stop);
    void Unk0x0040d9e0(CUnkPlayStep* p_step);

    static CUnkTables* Tables(CUnkPlayStep* p_step) { return &p_step->m_app->m_setup->m_tables; }

    // The state that holds this one is the submission; three times the same, with the pointer released differently.
    CUnkReleased* Parent() const { return reinterpret_cast<CUnkReleased*>(m_parent.m_object); }
    CDaviRCPtr<CDaviGameState> ParentCopy() const { return m_parent; }
    CAppGameStateSubmission* Submission() const
    {
        return dynamic_cast<CAppGameStateSubmission*>(ParentCopy().Get());
    }
    CUnkParentInPlace ParentInPlace() const { return CUnkParentInPlace(Parent()); }
    CAppGameStateSubmission* SubmissionInPlace() const
    {
        return dynamic_cast<CAppGameStateSubmission*>(reinterpret_cast<CDaviGameState*>(ParentInPlace().Get()));
    }
    static CAppGameStatePlaying* PlayingOf(const CAppGameStateSubmission* p_submission)
    {
        return dynamic_cast<CAppGameStatePlaying*>(CUnkParentByCall(p_submission->m_parent).Get());
    }
    CUnkParentByDeleteThis ParentByDeleteThis() const { return CUnkParentByDeleteThis(Parent()); }
    CAppGameStateSubmission* SubmissionByDeleteThis() const
    {
        return dynamic_cast<CAppGameStateSubmission*>(reinterpret_cast<CDaviGameState*>(ParentByDeleteThis().Get()));
    }

    CAppGameStateGame* m_game; // 0x2c
    CUnkPreset<int> m_sound;   // 0x30: the sound that is playing, or -1 (0x0040c300)
    int m_next;                // 0x34: the next briefing of the part. STRONGLY SUPPORTED: 0x0040c300 starts the one
                               // with this number and adds one
    float m_time;              // 0x38: as in timed_steps_and_sound_calls.cpp
    float m_limit;             // 0x3c
    DaviArray<DaviString> m_unk0x40; // 0x40: texts, which 0x0040c300 shows two at a time (LIKELY)
    DaviArray<float> m_unk0x4c;      // 0x4c: how long it shows each of them
    float m_unk0x58;           // 0x58: how long it shows the present two
    float m_unk0x5c;           // 0x5c: how long they have been there
    int m_unk0x60;             // 0x60: the index of the next one, in both rows
    CUnk0x00401420 m_unk0x64;  // 0x64
    bool m_unk0x8c;            // 0x8c
    int m_count;               // 0x90: how many briefings the part has
    CDaviRCPtr<CDaviCameraPropertyDynamicFollowStatic> m_follow; // 0x94
    CDaviRCPtr<CAppCameraPropertyAnimation> m_animation;         // 0x98
};

#endif
