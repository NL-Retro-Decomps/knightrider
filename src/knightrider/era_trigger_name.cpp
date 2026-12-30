// The trigger that the game calls "MovieCameraTrigger" is given the name of the current mission. The class names
// CDaviGameState and CAppGameStateGame are the game's; the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviGameState : public CDaviRC {
public:
    virtual ~CDaviGameState();
};

class CLeaf0x00420510 {
public:
    int Unk0x00420510(); // leaf_getters_50.cpp
};

class CLeaf0x00431aa0 {
public:
    void Unk0x00431aa0(const DaviString& p_unk); // leaf_getters_50f.cpp
};

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp
};

class CAppGameStateGame : public CDaviGameState {
public:
    char m_unk0x08[0x2c - 8];
    CUnk0x004b5270* m_triggers; // 0x2c
    char m_unk0x30[0x38 - 0x30];
    CLeaf0x00420510* m_mission; // 0x38
};

class CUnkEraHolder {
public:
    void Unk0x00416990();

    CAppGameStateGame* Game()
    {
        if (!m_game) {
            CDaviRCPtr<CDaviGameState> state(m_state);
            m_game = dynamic_cast<CAppGameStateGame*>(state.Get());
        }
        return m_game;
    }

    char m_unk0x00[8];
    CDaviRCPtr<CDaviGameState> m_state; // 0x08
    char m_unk0x0c[0x30 - 0x0c];
    CAppGameStateGame* m_game; // 0x30
};

// Does not match yet: the first copy of the pointer is a call in the original.
// FUNCTION: KNIGHTRIDER 0x00416990
void CUnkEraHolder::Unk0x00416990()
{
    const DaviString& name = *reinterpret_cast<const DaviString*>(Game()->m_mission->Unk0x00420510() + 8);
    CUnk0x004b5270* triggers = Game()->m_triggers;
    reinterpret_cast<CLeaf0x00431aa0*>(triggers->Unk0x004b5270("MovieCameraTrigger"))->Unk0x00431aa0(name);
}
