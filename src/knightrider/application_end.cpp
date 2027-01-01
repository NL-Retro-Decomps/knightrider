// The end of the application. CApplication, CDaviNiApplication, CHighscores, CCampaigns and CSecrets are the game's
// names (from its RTTI); the other names are ours.

// At this depth the bases of the members stay calls, as in the original. Found by trying.
#pragma inline_depth(2)

#include "davi_rc.h"
#include "davi_string.h"
#include "ni_application.h"

class CUnkSoundGroups {
public:
    void Unk0x0043bdd0(bool p_free); // sound_groups.cpp: empties the row

    int m_unk0x00[3];
};

// The destructor of CHighscores is virtual and the next two are not, as in the files that define them: the linker finds
// them by a name that says so. In the original none of the three is in the table of its class (data/classes.tsv).
class CHighscores {
public:
    virtual ~CHighscores(); // leaf_methods_three.cpp

    char m_unk0x04[0x18 - 0x04];
};

class CCampaigns {
public:
    ~CCampaigns(); // engine_and_menu_constructors.cpp

    char m_unk0x00[0x18];
};

class CSecrets {
public:
    ~CSecrets(); // secrets_destructor.cpp

    char m_unk0x00[0x18];
};

class CUnkManyPointers {
public:
    ~CUnkManyPointers(); // many_pointers_destructor.cpp

    char m_unk0x00[0x74];
};

class CUnkSetupPart0x84 : public CDaviObjectVirtual {
public:
    char m_unk0x04[0x10 - 0x04];
};

class CUnkSetupResult : public CDaviObjectVirtual {
public:
    char m_unk0x04[0x28 - 0x04];
};

// What is played and how far the player is. Not all that lies between the members is known. Here with what it has to
// destroy; submission_state.h and playing_state_steps.cpp describe the members that they use, at the same offsets.
struct CUnkPlaySetup {
    // The row empties itself (LIKELY); written here because the compiler then puts it in place, as the original does.
    ~CUnkPlaySetup() { m_sounds.Unk0x0043bdd0(true); }

    char m_unk0x00[0x08];
    CUnkManyPointers m_tables; // 0x08
    char m_unk0x7c[0x84 - 0x7c];
    CUnkSetupPart0x84 m_unk0x84; // 0x84
    CUnkSetupResult m_result;    // 0x94
    DaviString m_unk0xbc;        // 0xbc
    char m_unk0xc0[0x190 - 0xbc - sizeof(DaviString)];
    DaviString m_unk0x190; // 0x190
    char m_unk0x194[0x198 - 0x190 - sizeof(DaviString)];
    CSecrets m_secrets;           // 0x198
    CCampaigns m_campaigns;       // 0x1b0
    CHighscores m_highscores;     // 0x1c8
    CUnkSetupPart0x84 m_unk0x1e0; // 0x1e0
    CUnkSoundGroups m_sounds;     // 0x1f0
};

// A counted object that is ended in place.
class CUnkEnded : public CDaviRC {
public:
    void End()
    {
        m_refs = -1;
        delete this;
    }
    __forceinline void ReleaseInPlace()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
};

struct CUnkEndedPointer {
    ~CUnkEndedPointer()
    {
        if (m_object) {
            m_object->ReleaseInPlace();
        }
    }
    void End()
    {
        if (m_object) {
            m_object->End();
            m_object = 0;
        }
    }

    CUnkEnded* m_object; // 0x00
};

void Unk0x004ddfc0(); // small_calls.cpp: ends the text table
void Unk0x004e7fb0(); // effect_and_level_forwards.cpp: ends the speaker of the scripts
void Unk0x004d2870(); // small_calls.cpp: ends the sound bank

// VTABLE: KNIGHTRIDER 0x0060eae4
class CApplication : public CDaviNiApplication {
public:
    virtual ~CApplication();

    char m_unk0x398[0x3a8 - 0x398]; // whether these are of this class or of its base is not known
    CUnkEndedPointer m_state;       // 0x3a8: a CAppGameStateMain (game_state_forwards.cpp)
    CUnkPlaySetup* m_setup;         // 0x3ac
    CUnkEndedPointer m_compiler;    // 0x3b0: a CAppMissionCompiler (submission_part_end.cpp)
};

#pragma auto_inline(off)
// The state is ended here whoever else still points to it; its pointer is then empty.
// FUNCTION: KNIGHTRIDER 0x00419c40
CApplication::~CApplication()
{
    delete m_setup;
    m_setup = 0;
    m_state.End();
    Unk0x004ddfc0();
    Unk0x004e7fb0();
    Unk0x004d2870();
}
#pragma auto_inline(on)

// SYNTHETIC: KNIGHTRIDER 0x00419c20
// CApplication::`scalar deleting destructor'
