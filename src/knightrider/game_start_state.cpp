// Going on from a menu state to the game itself. CDaviGameState and CAppGameStateGame are the game's names (from
// its RTTI); members and the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkHeld : public CDaviRC {};

class CDaviGameState : public CDaviRC {};

// Declared whole, so that the copy stays a call.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviGameState* Get() const { return m_object; }

    CDaviGameState* m_object; // 0x00
};

class CUnkKindObject;

struct CUnkRaceWorld {
    char m_unk0x00[0x08];
    CUnkKindObject* m_root; // 0x08
};

struct CUnkRaceScene {
    char m_unk0x00[0x60];
    CUnkRaceWorld* m_world; // 0x60
};

class CAppGameStateGame : public CDaviGameState {
public:
    char m_unk0x08[0x2c - 0x08];
    CUnkRaceScene* m_scene; // 0x2c
};

void Unk0x00415b60(CUnkKindObject* p_object, int* p_count); // leaf_methods_three.cpp

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // small_methods2.cpp
};

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp

    int m_object; // 0x00
};

class CUnk0x004d2870 {
public:
    void Unk0x004d29f0(const char* p_name, int p_value); // menu_sound_settings.cpp
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

struct CUnkRaceFlags {
    char m_unk0x00[0x10];
    bool m_unk0x10; // 0x10
    bool m_unk0x11; // 0x11
    bool m_unk0x12; // 0x12
};

struct CUnkRaceSettings {
    char m_unk0x00[0x94];
    CUnkRaceFlags m_flags; // 0x94
};

struct CUnkStartOwner {
    char m_unk0x00[0x3ac];
    CUnkRaceSettings* m_race; // 0x3ac
};

struct CUnkStartRequest {
    char m_unk0x00[0x08];
    CUnkStartOwner* m_owner; // 0x08
};

class CUnkGameStarter : public CUnkCallee0x004be8a0 {
public:
    void Unk0x00415ca0(CUnkStartRequest* p_request);

    char m_unk0x00[0x08];
    CDaviRCPtr<CDaviGameState> m_state; // 0x08
    char m_unk0x0c[0x30 - 0x0c];
    CAppGameStateGame* m_game; // 0x30
    CUnk0x004a6b10 m_screen;   // 0x34
};

// FUNCTION: KNIGHTRIDER 0x00415ca0
void CUnkGameStarter::Unk0x00415ca0(CUnkStartRequest* p_request)
{
    CUnkRaceFlags* flags = &p_request->m_owner->m_race->m_flags;
    flags->m_unk0x11 = false;
    flags->m_unk0x12 = false;
    flags->m_unk0x10 = false;
    g_unk0x0065b5f4->Unk0x004d29f0("DIM_ON_SPEECH", 100);
    Unk0x004be8a0(2, CDaviRCPtr<CUnkHeld>(reinterpret_cast<CUnkHeld*>(m_screen.Unk0x004a6b10())));
    int count = 0;
    if (!m_game) {
        CDaviRCPtr<CDaviGameState> state(m_state);
        m_game = dynamic_cast<CAppGameStateGame*>(state.Get());
    }
    Unk0x00415b60(m_game->m_scene->m_world->m_root, &count);
}
