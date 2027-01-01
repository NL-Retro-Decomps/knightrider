// Two steps of the playing state, for playing_state_events.cpp. The class names CDaviGameState and CAppGameStateGame
// are the game's (from its RTTI); the other names are ours.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviGameState : public CDaviRC {
public:
    virtual ~CDaviGameState();
};

class CFixedProperty;

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object;
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr() {}
    ~CDaviRCPtr();

    void* m_object;
};

// The copies of the state pointer: one that releases in place and one that calls the destructor.
class CUnkStateHeld : public CDaviRCPtr<CDaviGameState> {
public:
    CUnkStateHeld(const CDaviRCPtr<CDaviGameState>& p_other) : CDaviRCPtr<CDaviGameState>(p_other) {}
    ~CUnkStateHeld()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    CDaviGameState* Get() const { return m_object; }
};

class CUnkStateKept {
public:
    CUnkStateKept(const CDaviRCPtr<CDaviGameState>& p_other)
    {
        CDaviRCPtr<CDaviGameState>* state = reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(&m_state);
        state->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(p_other);
    }
    CDaviGameState* Get() const { return static_cast<CDaviGameState*>(m_state.m_object); }

    CDaviRCPtr<CFixedProperty> m_state;
};

class CUnk0x004203f0 {
public:
    void Unk0x004203f0(); // leaf_methods_choosing.cpp
};

class CUnkPlayApplication;

struct CUnkPlayPoint {
    CUnkPlayPoint(const CUnkPlayPoint& p_other) : m_x(p_other.X()), m_y(p_other.Y()),
        m_application(p_other.m_application)
    {
    }
    float X() const { return m_x; }
    float Y() const { return m_y; }

    float m_x;
    float m_y;
    CUnkPlayApplication* m_application; // 0x08
};

struct CUnkPlayHit;

class CUnkPlayTriggers {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Unk0x0c(CUnkPlayHit* p_hit);
};

class CAppGameStateGame : public CDaviGameState {
public:
    char m_unk0x08[0x2c - 8];
    CUnkPlayTriggers* m_triggers; // 0x2c
    char m_unk0x30[0x38 - 0x30];
    CUnk0x004203f0* m_mission; // 0x38
};

class CUnkEraHolder;

struct CUnkPlayHit {
    CUnkPlayHit(const CUnkPlayPoint& p_point, CUnkPlayTriggers* p_triggers, CUnkEraHolder* p_state) :
        m_point(p_point), m_triggers(p_triggers), m_state(p_state)
    {
    }

    CUnkPlayPoint m_point; // 0x00
    CUnkPlayTriggers* m_triggers; // 0x0c
    CUnkEraHolder* m_state; // 0x10
};

class CUnkStateTarget {
public:
    void Unk0x0041de70(void* p_unk); // leaf_getters_50f.cpp
};

class CUnkPlayTarget : public CDaviRC {
public:
    void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    void DropHere()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    char m_unk0x08[0x14 - 8];
    bool m_finished; // 0x14
};

class CUnkTargetHeld {
public:
    CUnkTargetHeld(CUnkPlayTarget* p_target) : m_target(p_target)
    {
        if (m_target) {
            m_target->AddRef();
        }
    }
    ~CUnkTargetHeld()
    {
        if (m_target) {
            m_target->Drop();
        }
    }
    CUnkPlayTarget* operator->() const { return m_target; }

    CUnkPlayTarget* m_target;
};

class CUnkTargetKept {
public:
    CUnkTargetKept(CUnkPlayTarget* p_target) : m_target(p_target)
    {
        if (m_target) {
            m_target->AddRef();
        }
    }
    ~CUnkTargetKept()
    {
        if (m_target) {
            m_target->DropHere();
        }
    }
    CUnkPlayTarget* operator->() const { return m_target; }

    CUnkPlayTarget* m_target;
};

class CUnkPauseStep {
public:
    void Unk0x00415e90(int p_unk); // next_state_steps.cpp
};

struct CUnkStartRequest;

class CUnkGameStarter {
public:
    void Unk0x00415ca0(CUnkStartRequest* p_request); // game_start_state.cpp
};

struct CUnkPlayEvent {
    char m_unk0x00[0x0c];
    int m_kind; // 0x0c
};

struct CUnkApplicationHolder;
void __stdcall Unk0x00416650(CUnkApplicationHolder* p_holder); // leaf_methods_three.cpp

class CUnkEraHolder {
public:
    void Unk0x00416990(); // era_trigger_name.cpp
    bool Unk0x00416a70(CUnkPlayEvent** p_event, int p_unk);
    void Unk0x00416530(const CUnkPlayPoint& p_point);

    void Unk0x00415d70(const CUnkPlayPoint& p_point);
    CUnkTargetHeld Target() const { return CUnkTargetHeld(m_target); }
    CUnkTargetKept TargetKept() const { return CUnkTargetKept(m_target); }

    CAppGameStateGame* Game()
    {
        if (!m_game) {
            CUnkStateKept state(m_state);
            m_game = dynamic_cast<CAppGameStateGame*>(state.Get());
        }
        return m_game;
    }
    CAppGameStateGame* GameHeld()
    {
        if (!m_game) {
            CUnkStateHeld state(m_state);
            m_game = dynamic_cast<CAppGameStateGame*>(state.Get());
        }
        return m_game;
    }

    char m_unk0x00[8];
    CDaviRCPtr<CDaviGameState> m_state; // 0x08
    CUnkPlayTarget* m_target; // 0x0c
    int m_stage; // 0x10
    bool m_unk0x14;
    char m_unk0x15[0x30 - 0x15];
    CAppGameStateGame* m_game; // 0x30
    char m_unk0x34[0x38 - 0x34];
    bool m_eraDue; // 0x38
};

// FUNCTION: KNIGHTRIDER 0x00415d70
void CUnkEraHolder::Unk0x00415d70(const CUnkPlayPoint& p_point)
{
    Unk0x00416650(reinterpret_cast<CUnkApplicationHolder*>(const_cast<CUnkPlayPoint*>(&p_point)));
    reinterpret_cast<CUnkStateTarget*>(Target().m_target)->Unk0x0041de70(const_cast<CUnkPlayPoint*>(&p_point));
    if (TargetKept()->m_finished) {
        m_unk0x14 = true;
    }
    CUnkPlayHit hit(p_point, GameHeld()->m_triggers, this);
    Game()->m_triggers->Unk0x0c(&hit);
}

// When the screen is done, the game starts.
// FUNCTION: KNIGHTRIDER 0x00416530
void CUnkEraHolder::Unk0x00416530(const CUnkPlayPoint& p_point)
{
    CUnkPlayHit hit(p_point, Game()->m_triggers, this);
    Game()->m_triggers->Unk0x0c(&hit);
    reinterpret_cast<CUnkStateTarget*>(Target().m_target)->Unk0x0041de70(const_cast<CUnkPlayPoint*>(&p_point));
    if (TargetKept()->m_finished) {
        reinterpret_cast<CUnkGameStarter*>(this)->Unk0x00415ca0(
            reinterpret_cast<CUnkStartRequest*>(const_cast<CUnkPlayPoint*>(&p_point)));
    }
}
