// The end of the state in which a mission is played. CAppGameStateGame, CAppGameState and CSndEngine are the game's names
// (from its RTTI), the others are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// As in release_destructors.cpp, where the destructor of such an item is.
struct CUnkShareCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkShared {
public:
    virtual void Unk0x00(int p_flags);

    CUnkShareCount* m_uses; // 0x04
};

class CUnkSharer : public CDaviRC {
public:
    CUnkShared* m_used; // 0x08
};

struct CUnkLastUserRef {
    ~CUnkLastUserRef()
    {
        if (m_user.Get() && m_user->m_used && m_user->m_used->m_uses && m_user->m_used->m_uses->m_count - 1 == 1) {
            m_user->m_used->Unk0x00(1);
        }
    }

    CDaviRCPtr<CUnkSharer> m_user;
};

struct CUnkKeyAndRef {
    int m_key;             // 0x00
    CUnkLastUserRef m_ref; // 0x04
};

class CUnkScriptSpeaker {
public:
    CUnkScriptSpeaker();  // mission_compiler.cpp
    void Unk0x004e83e0(); // script_speaker_reset.cpp

    char m_unk0x00[0x50];
};

extern CUnkScriptSpeaker* g_unk0x0065bbf0; // mission_compiler.cpp

inline CUnkScriptSpeaker* ScriptSpeaker()
{
    if (!g_unk0x0065bbf0) {
        g_unk0x0065bbf0 = new CUnkScriptSpeaker;
    }
    return g_unk0x0065bbf0;
}

class CSndEngine {
public:
    void Unk0x004d2f20(); // sound_engine_destructor.cpp
    void Unk0x004d2ec0(); // leaf_methods_three.cpp
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // leaf_methods_five.cpp

inline CSndEngine* Sounds()
{
    return reinterpret_cast<CSndEngine*>(g_unk0x0065b5f4);
}

class CAppGameState {
public:
    virtual ~CAppGameState(); // derived_classes.cpp

    char m_unk0x04[0x2c - 0x04];
};

// The table is annotated in game_state_constructors.cpp.
class CAppGameStateGame : public CAppGameState {
public:
    virtual ~CAppGameStateGame();

    CDaviRCPtr<CDaviRC> m_scene; // 0x2c
    CDaviRCPtr<CDaviRC> m_unk0x30;
    int m_unk0x34;
    int m_mission; // 0x38
    bool m_unk0x3c;
    int m_unk0x40;
    DaviArray<CUnkKeyAndRef> m_items; // 0x44
    DaviString m_unk0x50;
    int m_unk0x54;
    CDaviRCPtr<CDaviRC> m_unk0x58;
};

// SYNTHETIC: KNIGHTRIDER 0x0040db60
// CAppGameStateGame::`scalar deleting destructor'

// Lets go of the scene before the sounds are stopped.
// FUNCTION: KNIGHTRIDER 0x0040db80
CAppGameStateGame::~CAppGameStateGame()
{
    m_mission = 0;
    m_scene = 0;
    m_unk0x3c = false;
    m_unk0x30 = 0;
    m_unk0x34 = 0;
    ScriptSpeaker()->Unk0x004e83e0();
    Sounds()->Unk0x004d2f20();
    Sounds()->Unk0x004d2ec0();
}
