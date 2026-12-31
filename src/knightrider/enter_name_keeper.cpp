// What CFormEnterName (the game's name, from its RTTI) does with the name that was typed; the other names are ours.

#include "button_form.h"
#include "davi_string.h"

// The type record of the control that holds the name, as name_links.cpp has it.
class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065a938;

class CFormDebriefMission {
public:
    bool Unk0x0053e340(); // form_windows.cpp
};

class CUnkPlayerSlot;

class CUnk0x00530ce0 {
public:
    CUnkPlayerSlot* Unk0x00530ce0(); // form_button_texts.cpp
};

class CUnk0x00530920 {
public:
    void Unk0x00530920(const DaviString& p_value); // visitors.cpp
};

class CUnk0x00532020 {
public:
    void Unk0x00532020(const DaviString& p_value); // twin_copies.cpp
};

struct CUnkTypedName {
    char m_unk0x00[0x4f0];
    DaviString m_text; // 0x4f0
};

struct CUnkKeptGame {
    char m_unk0x00[0xa8];
    CUnk0x00532020 m_profile; // 0xa8
    char m_unk0xa9[0x1b0 - 0xa9];
    CUnk0x00530ce0 m_players; // 0x1b0
};

class CFormEnterName {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9c();
    virtual void Va0();
    virtual void Va4();
    virtual void Va8();
    virtual void Vac();
    virtual void Vb0();
    virtual void Vb4();
    virtual void Vb8();
    virtual void Vbc();
    virtual void Vc0();
    virtual void Vc4();
    virtual void Vc8();
    virtual void Unk0xcc(int p_unk);

    bool Unk0x00543070();

    char m_unk0x04[0x28c - 4];
    int m_choice; // 0x28c
    char m_unk0x290[0x2c4 - 0x290];
    CUnkKeptGame* m_game; // 0x2c4
    char m_unk0x2c8[0x20];
    CUnkControl* m_field; // 0x2e8
};

// FUNCTION: KNIGHTRIDER 0x00543070
bool CFormEnterName::Unk0x00543070()
{
    Unk0xcc(0);
    bool done = reinterpret_cast<CFormDebriefMission*>(this)->Unk0x0053e340();
    CUnkKeptGame* game = m_game;
    CUnkPlayerSlot* player = game->m_players.Unk0x00530ce0();
    DaviString name = reinterpret_cast<CUnkTypedName*>(CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a938), m_field))->m_text;
    switch (m_choice) {
    case 1:
        m_game->m_profile.Unk0x00532020(name);
        break;
    case 0:
    case 2:
        reinterpret_cast<CUnk0x00530920*>(player)->Unk0x00530920(name);
        break;
    }
    return done;
}
