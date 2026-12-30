// Methods that make the next game state and hand it over. The class names of the states are the game's (from its
// RTTI); the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkHeld : public CDaviRC {
public:
    CDaviRCPtr<CUnkHeld> m_next; // 0x08
};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // game_state_tree.cpp
};

class CAppGameStateGame;

class CUnkStateUserA {
public:
    CAppGameStateGame* Unk0x00411050(); // cast_handlers.cpp
};

class CUnkStateUserB {
public:
    CAppGameStateGame* Unk0x00415f00(); // cast_handlers.cpp
};

class CUnk0x00411040 {
public:
    int Unk0x00411040();
};

class CUnkStarter {
public:
    void Unk0x00415420(); // tiny_calls.cpp
};

// The constructors are in game_state_constructors.cpp and leaf_methods_four.cpp.
class CAppGameStatePause : public CUnkHeld {
public:
    CAppGameStatePause(CDaviRCPtr<CUnkHeld> p_next, int p_unk);

    char m_unk0x0c[0xb4 - 0x0c];
};

class CUnkLazyPage : public CDaviRC {};

class CDaviGameLevelStateCreateObjects : public CUnkHeld {
public:
    CDaviGameLevelStateCreateObjects(CDaviRCPtr<CUnkHeld> p_level);

    char m_unk0x0c[0x38 - 0x0c];
    CDaviRCPtr<CUnkLazyPage> m_page; // 0x38
    char m_unk0x3c[0x64 - 0x3c];
};

class CMemoryCardGameState : public CUnkHeld {
public:
    CMemoryCardGameState(int p_unk0, CUnkHeld* p_unk1, CUnkHeld* p_unk2, int p_unk3);

    char m_unk0x0c[0x4c - 0x0c];
};

class CAppGameStateMCMessage : public CUnkHeld {
public:
    CAppGameStateMCMessage();

    char m_unk0x0c[0x84 - 0x0c];
};

class CAppSaveGame : public CUnkHeld {
public:
    CAppSaveGame(int p_owner);

    char m_unk0x0c[0x20 - 0x0c];
};

class CUnkPageOwner {
public:
    CDaviRCPtr<CUnkLazyPage> Unk0x0040b680(int p_unused); // leaf_methods_three.cpp
};

struct CUnkSavingCar {
    char m_unk0x00[0x7c];
    int m_slot;    // 0x7c
    int m_request; // 0x80
};

struct CUnkSavingDriver {
    char m_unk0x00[0x3ac];
    CUnkSavingCar* m_car; // 0x3ac
};

struct CUnkSavingSource {
    char m_unk0x00[0x08];
    CUnkSavingDriver* m_driver; // 0x08
};

class CUnkPauseStep {
public:
    void Unk0x00415e90(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00415e90
void CUnkPauseStep::Unk0x00415e90(int p_unk)
{
    CAppGameStatePause* state = new CAppGameStatePause(
        reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x00411040*>(
            reinterpret_cast<CUnkStateUserB*>(this)->Unk0x00415f00())->Unk0x00411040()),
        p_unk);
    reinterpret_cast<CUnkStarter*>(state)->Unk0x00415420();
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(3, state);
}

class CUnkLevelStep {
public:
    void Unk0x00410f70(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00410f70
void CUnkLevelStep::Unk0x00410f70(int p_unk)
{
    CDaviGameLevelStateCreateObjects* state = new CDaviGameLevelStateCreateObjects(
        reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x00411040*>(
            reinterpret_cast<CUnkStateUserA*>(this)->Unk0x00411050())->Unk0x00411040()));
    CDaviRCPtr<CUnkLazyPage> page = reinterpret_cast<CUnkPageOwner*>(this)->Unk0x0040b680(p_unk);
    state->m_page = page;
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(4, state);
}

inline int Slot(CUnkSavingCar* p_car)
{
    return reinterpret_cast<int>(&p_car->m_slot);
}

class CUnkStateOwner414840 {
public:
    void Unk0x00414770(const CUnkSavingSource* p_source);

private:
    void Unk0x004148c0(void* p_unk);
};

// Saves the game when that was asked for, and otherwise goes on as usual.
// Does not match yet: the arguments of the state are read in another order.
// FUNCTION: KNIGHTRIDER 0x00414770
void CUnkStateOwner414840::Unk0x00414770(const CUnkSavingSource* p_source)
{
    CUnkSavingDriver* driver = p_source->m_driver;
    if (driver->m_car->m_request != -1) {
        CMemoryCardGameState* state = new CMemoryCardGameState(
            driver->m_car->m_request, new CAppSaveGame(reinterpret_cast<int>(driver->m_car)),
            new CAppGameStateMCMessage, Slot(driver->m_car));
        reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(15, state);
        driver->m_car->m_request = -1;
    }
    else {
        Unk0x004148c0(const_cast<CUnkSavingSource*>(p_source));
    }
}

class CRaceMenuState {
public:
    void Unk0x0051ca30(); // state_dispatchers.cpp
};

class CUnkCardScreen {
public:
    void Unk0x0053be30();

    char m_unk0x00[0x64];
    CUnkSavingCar* m_car; // 0x64
};

// The same for a screen that knows the car itself.
// Does not match yet: as 0x00414770.
// FUNCTION: KNIGHTRIDER 0x0053be30
void CUnkCardScreen::Unk0x0053be30()
{
    if (m_car->m_request != -1) {
        CMemoryCardGameState* state = new CMemoryCardGameState(
            m_car->m_request, new CAppSaveGame(reinterpret_cast<int>(m_car)), new CAppGameStateMCMessage,
            Slot(m_car));
        reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(0, state);
        m_car->m_request = -1;
    }
    else {
        reinterpret_cast<CRaceMenuState*>(this)->Unk0x0051ca30();
    }
}

