// What the playing state does when something happens. The class names CDaviGameState and CAppGameStateGame are the
// game's; the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviGameState : public CDaviRC {
public:
    virtual ~CDaviGameState();
};

class CUnk0x004203f0 {
public:
    void Unk0x004203f0(); // leaf_methods_choosing.cpp
};

struct CUnkPlayPoint {
    float m_x;
    float m_y;
    float m_z;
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
    CUnkPlayPoint m_point;        // 0x00
    CUnkPlayTriggers* m_triggers; // 0x0c
    CUnkEraHolder* m_state;       // 0x10
};

class CUnkPlayTarget : public CDaviRC {
public:
    void Unk0x0041de70(void* p_point);

    char m_unk0x08[0x14 - 8];
    bool m_finished; // 0x14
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

class CUnkEraHolder {
public:
    void Unk0x00416990(); // era_trigger_name.cpp
    bool Unk0x00416a70(CUnkPlayEvent** p_event, int p_unk);
    void Unk0x00416530(const CUnkPlayPoint& p_point);

    CAppGameStateGame* Game()
    {
        if (!m_game) {
            CDaviRCPtr<CDaviGameState> state(m_state);
            m_game = dynamic_cast<CAppGameStateGame*>(state.Get());
        }
        return m_game;
    }

    char m_unk0x00[8];
    CDaviRCPtr<CDaviGameState> m_state;  // 0x08
    CDaviRCPtr<CUnkPlayTarget> m_target; // 0x0c
    int m_stage;                         // 0x10
    char m_unk0x14[0x30 - 0x14];
    CAppGameStateGame* m_game; // 0x30
    char m_unk0x34[0x38 - 0x34];
    bool m_eraDue; // 0x38
};

// FUNCTION: KNIGHTRIDER 0x00416a70
bool CUnkEraHolder::Unk0x00416a70(CUnkPlayEvent** p_event, int p_unk)
{
    switch ((*p_event)->m_kind) {
    case 2:
        switch (m_stage) {
        case 2:
            if (m_eraDue) {
                Game()->m_mission->Unk0x004203f0();
                Unk0x00416990();
                return true;
            }
            break;
        }
        break;
    case 0:
        switch (m_stage) {
        case 2:
            reinterpret_cast<CUnkPauseStep*>(this)->Unk0x00415e90(p_unk);
            return true;
        }
        break;
    }
    return false;
}
