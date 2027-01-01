// The window with which the menu begins. CMenuState is the game's name (from its RTTI); the other names are ours.
// form_debrief_next.cpp, mission_info_next.cpp and mission_done_next.cpp make similar choices for three forms.

#define DAVI_RC_CALLS_RELEASE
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
    bool Unk0x00530bc0(); // mission_list_tests.cpp

    char m_unk0x00[0x20];
    int m_chapter; // 0x20
    int m_mission; // 0x24
};

class CUnk0x00530ce0 {
public:
    class CUnkPlayerSlot* Unk0x00530ce0(); // form_button_texts.cpp
};

class CUnkPlayingLists {
public:
    bool Unk0x005320c0(); // mission_list_tests.cpp

    char m_unk0x00[0x18];
    int m_mode; // 0x18: 0 is the campaign of the player, 1 a mission that was chosen (LIKELY, 0x0053c0a0)
};

class CUnkShownList {
public:
    void Unk0x0053a5a0(int p_unk); // form_and_card_steps.cpp
};

struct CUnkMenuGame {
    char m_unk0x00[0x18];
    CUnk0x0043fc60* m_tree; // 0x18
    char m_unk0x1c[0x80 - 0x1c];
    int m_state; // 0x80
    char m_unk0x84[0xa0 - 0x84];
    int m_outcome; // 0xa0: LIKELY how the mission ended, with 0 for a success (form_debrief_next.cpp)
    char m_unk0xa4[0xa8 - 0xa4];
    CUnkPlayingLists m_playing; // 0xa8
    char m_unk0xc4[0x1b0 - 0xc4];
    CUnk0x00530ce0 m_players; // 0x1b0
    char m_unk0x1b1[0x1e0 - 0x1b1];
    CUnkShownList m_list; // 0x1e0

    CUnkSlotLists* Current() { return reinterpret_cast<CUnkSlotLists*>(m_players.Unk0x00530ce0()); }
};

struct CUnkFirstChoice {
    int m_action; // 0x00
    char m_unk0x04[0x0c - 0x04];
    int m_window; // 0x0c
    int m_value;  // 0x10
};

class CMenuState {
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
    virtual void V68(); // the function below
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84(); // 0x004cbac0, which does nothing

    void Unk0x0053bee0(CUnkFirstChoice* p_choice);

    char m_unk0x04[0x14 - 0x04];
    bool m_unk0x14; // 0x14
    char m_unk0x15[0x58 - 0x15];
    int m_next; // 0x58
    char m_unk0x5c[0x60 - 0x5c];
    int m_start;          // 0x60: 0 for the start of the game, 1 after a mission (LIKELY)
    CUnkMenuGame* m_game; // 0x64
};

// Window 2 is the splash, 3 the main menu, 11 the information of a mission, 13 the debriefing and 14 that of the
// completed missions (menu_manager_windows.cpp).
// Does not match yet: the original has p_choice in ebx and the player in edi, here they are the other way round. The
// separate local for the tree and the two equal cases at the end were found by trying. Functions that set the choice, as
// in mission_done_next.cpp, change nothing, and one that gives the chapters makes it worse.
// FUNCTION: KNIGHTRIDER 0x0053bee0
void CMenuState::Unk0x0053bee0(CUnkFirstChoice* p_choice)
{
    p_choice->m_value = -1;
    switch (m_start) {
    case 1:
        V84();
        switch (m_game->m_playing.m_mode) {
        case 0:
            switch (m_game->m_outcome) {
            case 0: {
                CUnkSlotLists* player = m_game->Current();
                if (player->Unk0x00530bc0()) {
                    p_choice->m_window = 11;
                    p_choice->m_value = 1;
                    break;
                }
                CUnk0x0043fc60* tree = m_game->m_tree;
                CFixedProperty* chapters = tree->Unk0x0043fc60(0).Get();
                CUnkMissionRow* chapter =
                    reinterpret_cast<CUnkMissionRow*>(chapters->m_list->Unk0x0043f7e0(player->m_chapter));
                if (player->m_mission + 1 >= static_cast<int>(chapter->m_missions->Unk0x00556ea0())) {
                    p_choice->m_window = 14;
                    p_choice->m_value = 0;
                    p_choice->m_action = 0;
                    break;
                }
                m_game->m_list.Unk0x0053a5a0(2);
                m_game->m_state = 3;
                if (player->Unk0x00530b60()) {
                    p_choice->m_window = 11;
                    p_choice->m_value = 0;
                    p_choice->m_action = 0;
                    break;
                }
                m_unk0x14 = true;
                m_next = 3;
                break;
            }
            case 1:
                p_choice->m_window = 13;
                p_choice->m_value = 0;
                break;
            case 2:
                p_choice->m_window = 3;
                break;
            }
            break;
        case 1:
            switch (m_game->m_outcome) {
            case 0:
                if (m_game->m_playing.Unk0x005320c0()) {
                    p_choice->m_window = 11;
                    p_choice->m_value = 3;
                    break;
                }
                // As in the original, where a false of 0x005320c0 jumps to the next case (0x0053bf68).
            case 1:
                p_choice->m_window = 13;
                p_choice->m_value = 1;
                break;
            case 2:
                p_choice->m_window = 3;
                break;
            }
            break;
        }
        break;
    case 0:
        p_choice->m_window = 2;
        break;
    default:
        p_choice->m_window = 2;
        break;
    }
}
