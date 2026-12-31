// Going on from the information of a mission. CFormMissionInfo is the game's name (from its RTTI); the other names
// are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CFixedPropIntList {
public:
    unsigned int Unk0x00556ea0(); // fixed_property.cpp
};

struct CUnkMissionRow {
    char m_unk0x00[0x18];
    CFixedPropIntList* m_missions; // 0x18
};

class CFixedPropFKList {
public:
    int Unk0x0043f7e0(int p_index); // fixed_property.cpp
};

class CFixedProperty : public CDaviRC {
public:
    char m_unk0x08[0x18 - 0x08];
    CFixedPropFKList* m_list; // 0x18
};

class CUnkPropertyRef1 : public CDaviRCPtr<CFixedProperty> {};

class CUnk0x0043fc60 {
public:
    CUnkPropertyRef1 Unk0x0043fc60(int p_index); // form_player_list.cpp
};

class CUnkSlotLists {
public:
    bool Unk0x00530b60(); // mission_list_tests.cpp

    char m_unk0x00[0x20];
    int m_chapter; // 0x20
    int m_mission; // 0x24
};

class CUnk0x00530ce0 {
public:
    class CUnkPlayerSlot* Unk0x00530ce0(); // form_button_texts.cpp
};

class CUnkShownList {
public:
    void Unk0x0053a5a0(int p_unk); // form_and_card_steps.cpp
};

struct CUnkNextGame {
    char m_unk0x00[0x18];
    CUnk0x0043fc60* m_tree; // 0x18
    char m_unk0x1c[0x80 - 0x1c];
    int m_state; // 0x80
    char m_unk0x84[0x1b0 - 0x84];
    CUnk0x00530ce0 m_players; // 0x1b0
    char m_unk0x1b1[0x1e0 - 0x1b1];
    CUnkShownList m_list; // 0x1e0

    CUnkSlotLists* Current() { return reinterpret_cast<CUnkSlotLists*>(m_players.Unk0x00530ce0()); }
};

struct CUnkNextChoice {
    int m_action; // 0x00
    char m_unk0x04[0x0c - 0x04];
    int m_window; // 0x0c
    int m_value;  // 0x10
};

class CUnkMissionInfoNext {
public:
    void Unk0x00546240(CUnkNextChoice* p_choice);

    char m_unk0x00[0x28c];
    int m_choice; // 0x28c
    char m_unk0x290[0x2c4 - 0x290];
    CUnkNextGame* m_game; // 0x2c4
};

// FUNCTION: KNIGHTRIDER 0x00546240
void CUnkMissionInfoNext::Unk0x00546240(CUnkNextChoice* p_choice)
{
    CUnkSlotLists* player = m_game->Current();
    switch (m_choice) {
    case 0:
    case 2:
        p_choice->m_action = 6;
        break;
    case 1: {
        CUnk0x0043fc60* tree = m_game->m_tree;
        CFixedProperty* chapters = tree->Unk0x0043fc60(0).Get();
        CUnkMissionRow* chapter =
            reinterpret_cast<CUnkMissionRow*>(chapters->m_list->Unk0x0043f7e0(player->m_chapter));
        if (player->m_mission + 1 >= static_cast<int>(chapter->m_missions->Unk0x00556ea0())) {
            p_choice->m_window = 0xe;
            p_choice->m_value = 0;
            p_choice->m_action = 0;
            break;
        }
        m_game->m_list.Unk0x0053a5a0(2);
        m_game->m_state = 3;
        if (player->Unk0x00530b60()) {
            p_choice->m_window = 0xb;
            p_choice->m_value = 2;
            p_choice->m_action = 0;
        }
        else {
            p_choice->m_action = 6;
        }
        break;
    }
    case 3:
        p_choice->m_window = 0xd;
        p_choice->m_value = 1;
        p_choice->m_action = 0;
        break;
    }
}
