// Making what CApplication keeps of a game: the tables, the settings and how far the player is. application_end.cpp has
// the destructor of the same object. CGameData, CMissionSettings, CMissionResults, CMenuSettings, CGeneralOptions,
// CSecrets, CCampaigns, CHighscores and CAppGameDataRules are the game's names (from its RTTI); the other names are ours.

#include "davi_array.h"
#include "davi_string.h"

int Unk0x0053a2a0(DaviString p_name, int p_unused, const DaviString& p_other); // name_compares.cpp

// The same object as CUnkManyPointers below, under the name that leaf_methods_three.cpp gives it.
class CUnkTableRefresher {
public:
    void Unk0x0043eeb0(); // leaf_methods_three.cpp: reads the tables
};

// The tables; application_tables_making.cpp has the members.
class CUnkManyPointers {
public:
    CUnkManyPointers(); // 0x00534290, application_tables_making.cpp
    ~CUnkManyPointers();

    char m_unk0x00[0x74];
};

class CLeaf0x00531fb0 {
public:
    CLeaf0x00531fb0* Unk0x00531fb0(); // leaf_getters_100c.cpp
};

// LIKELY 0x00531fb0 is the constructor of this part: it gives its own address back.
struct CUnkSetupChoice {
    CUnkSetupChoice() { reinterpret_cast<CLeaf0x00531fb0*>(this)->Unk0x00531fb0(); }

    bool m_unk0x00;
    int m_unk0x04;
};

// The constructors of the parts are in zeroing_constructors.cpp, member_constructors2.cpp, menu_and_particle_settings.cpp,
// options_and_property_constructors.cpp, engine_and_menu_constructors.cpp and leaf_methods_three.cpp.
class CMissionSettings {
public:
    CMissionSettings();

    char m_unk0x00[0x10];
};

class CMissionResults {
public:
    CMissionResults();

    char m_unk0x00[0x14];
};

// The three functions are those of the tables 0x00616714, 0x006166dc, 0x006166bc, 0x00616734 and 0x00616704.
class CGameData {
public:
    virtual void Unk0x00();                            // vtable+0x00
    virtual void Unk0x04();                            // vtable+0x04
    virtual void Unk0x08(CUnkManyPointers* p_tables); // vtable+0x08

    int m_unk0x04; // 0x04
};

class CMenuSettings : public CGameData {
public:
    CMenuSettings();

    char m_unk0x08[0x24 - 0x08];
};

class CUnkOptionKeys : public CGameData {
public:
    char m_unk0x08[0x88 - 0x08];
};

class CGeneralOptions : public CGameData {
public:
    CGeneralOptions();

    char m_unk0x08[0x14 - 0x08];
    CUnkOptionKeys m_keys; // 0x14
    char m_unk0x9c[0xcc - 0x9c];
};

class CSecrets : public CGameData {
public:
    CSecrets();

    char m_unk0x08[0x18 - 0x08];
};

class CCampaigns : public CGameData {
public:
    CCampaigns();

    char m_unk0x08[0x18 - 0x08];
};

class CHighscores : public CGameData {
public:
    CHighscores();

    char m_unk0x08[0x18 - 0x08];
};

class CUnk0x004ca3c0 {
public:
    void Unk0x004ca3c0(float p_unk); // trivial_methods.cpp: sets the word at 0x08, here a pointer
};

struct CUnkPlaySetup;

class CAppGameDataRules {
public:
    CAppGameDataRules();

    void SetOwner(CUnkPlaySetup* p_owner)
    {
        typedef void (CUnk0x004ca3c0::*CUnkSet)(CUnkPlaySetup*);
        (reinterpret_cast<CUnk0x004ca3c0*>(this)->*reinterpret_cast<CUnkSet>(&CUnk0x004ca3c0::Unk0x004ca3c0))(p_owner);
    }

    char m_unk0x00[0x08];
    CUnkPlaySetup* m_owner; // 0x08
};

// As in menu_option_adding.cpp.
struct CUnkFlaggedName {
    DaviString m_name; // 0x00
    char m_flag;       // 0x04
};

// 0x0053a2a0 compares for this row. menu_option_adding.cpp gives it a CUnkFlaggedName by value where name_compares.cpp
// has a text and a number: the same two words on the stack.
struct CUnkOptionNames {
    typedef int (*Compare)(DaviString p_name, int p_unused, const DaviString& p_other);

    CUnkOptionNames(Compare p_compare, bool p_unique)
        : m_items(0), m_count(0), m_capacity(0), m_descending(0), m_compare(p_compare), m_unique(p_unique)
    {
    }

    CUnkFlaggedName* m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
    int m_descending;         // 0x0c
    Compare m_compare;        // 0x10
    bool m_unique;            // 0x14
};

// The options that 0x0053a450 and 0x0053a4f0 switch on and off by name (option_readers_and_curves.cpp), which also pass
// the second flag on to the CSecrets at 0x198 of the owner. The flags are named after the texts that set them. In
// option_readers_and_curves.cpp the names of the last two are the other way round.
class CUnkNamedOptions {
public:
    CUnkNamedOptions(CUnkPlaySetup* p_owner)
        : m_owner(p_owner), m_entries(Unk0x0053a2a0, true), m_winner(false), m_roam(false), m_power(false)
    {
    }

    CUnkPlaySetup* m_owner;    // 0x00
    CUnkOptionNames m_entries; // 0x04
    bool m_winner;             // 0x1c
    bool m_roam;               // 0x1d
    bool m_power;              // 0x1e
};

struct CUnkPlaySetup {
    CUnkPlaySetup();

    int m_unk0x00;
    int m_unk0x04;
    CUnkManyPointers m_tables;   // 0x08
    CUnkSetupChoice m_unk0x7c;   // 0x7c
    CMissionSettings m_mission;  // 0x84
    CMissionResults m_result;    // 0x94
    CMenuSettings m_menu;        // 0xa8
    CGeneralOptions m_options;   // 0xcc
    CSecrets m_secrets;          // 0x198
    CCampaigns m_campaigns;      // 0x1b0
    CHighscores m_highscores;    // 0x1c8
    CAppGameDataRules m_rules;   // 0x1e0
    CUnkNamedOptions m_switches; // 0x1ec
};

// Reads the tables and hands them to every part that needs them.
// FUNCTION: KNIGHTRIDER 0x00534160
CUnkPlaySetup::CUnkPlaySetup() : m_unk0x00(0), m_unk0x04(0), m_switches(this)
{
    reinterpret_cast<CUnkTableRefresher*>(&m_tables)->Unk0x0043eeb0();
    CGameData* menu = &m_menu;
    menu->Unk0x08(&m_tables);
    CGameData* options = &m_options;
    options->Unk0x08(&m_tables);
    CGameData* campaigns = &m_campaigns;
    campaigns->Unk0x08(&m_tables);
    CGameData* secrets = &m_secrets;
    secrets->Unk0x08(&m_tables);
    CGameData* highscores = &m_highscores;
    highscores->Unk0x08(&m_tables);
    CGameData* keys = &m_options.m_keys;
    keys->Unk0x08(&m_tables);
    m_rules.SetOwner(this);
}
