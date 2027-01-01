// Going on from the debriefing of a mission. CFormDebriefMission is the game's name (from its RTTI); the other names
// are ours. mission_info_next.cpp and mission_done_next.cpp have something similar for two other forms.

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

// Here the original calls the release of the pointer, so only its declaration is given.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940: ini_file_system.cpp

    CFixedProperty* Get() const { return m_object; }

    CFixedProperty* m_object; // 0x00
};

class CUnkPropertyRef1 : public CDaviRCPtr<CFixedProperty> {};

class CUnk0x0043fc60 {
public:
    CUnkPropertyRef1 Unk0x0043fc60(int p_index); // form_player_list.cpp
};

class CLeaf0x00530af0 {
public:
    void Unk0x00530af0(); // leaf_getters_50.cpp: counts one more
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

class CUnk0x00532070 {
public:
    int Unk0x00532070(); // form_button_texts.cpp
};

class CUnkTimeTables {
public:
    bool Unk0x00531f40(int p_key, unsigned int p_time); // key_feedback_and_index.cpp
};

class CUnkShownList {
public:
    void Unk0x0053a5a0(int p_unk); // form_and_card_steps.cpp
};

struct CUnkDebriefGame {
    char m_unk0x00[0x18];
    CUnk0x0043fc60* m_tree; // 0x18
    char m_unk0x1c[0x80 - 0x1c];
    int m_state; // 0x80
    char m_unk0x84[0x9c - 0x84];
    // STRONGLY SUPPORTED the score: 0x005319b0 compares it with offset 0x0c of the rows, which is CScore's value
    // (score_adding.cpp).
    int m_score; // 0x9c
    int m_unk0xa0;
    char m_unk0xa4[0xa8 - 0xa4];
    CUnk0x00532070 m_playing; // 0xa8
    char m_unk0xa9[0x1b0 - 0xa9];
    CUnk0x00530ce0 m_players; // 0x1b0
    char m_unk0x1b1[0x1c8 - 0x1b1];
    CUnkTimeTables m_tables; // 0x1c8
    char m_unk0x1c9[0x1e0 - 0x1c9];
    CUnkShownList m_list; // 0x1e0

    CUnkSlotLists* Current() { return reinterpret_cast<CUnkSlotLists*>(m_players.Unk0x00530ce0()); }

    // Is the score higher than one of those in the table of p_key? 0x00541e30 does not match without this inline
    // function.
    bool IsListed(int p_key, int p_score) { return m_tables.Unk0x00531f40(p_key, p_score); }
};

struct CUnkDebriefChoice {
    int m_action; // 0x00
    char m_unk0x04[0x0c - 0x04];
    int m_window; // 0x0c
    int m_value;  // 0x10
};

class CFormDebriefMission {
public:
    void Unk0x00541e30(CUnkDebriefChoice* p_choice);

    char m_unk0x00[0x284];
    int m_kind; // 0x284: as in small_families.cpp; 0x00541c80 sets 4, 0x00541cf0 and 0x00541e10 set 0x12
    char m_unk0x288[0x28c - 0x288];
    int m_choice; // 0x28c
    char m_unk0x290[0x2c4 - 0x290];
    CUnkDebriefGame* m_game; // 0x2c4
};

// Chooses the window that follows. With choice 1 that is window 9, or window 7 when the game's m_unk0xa0 is 0 and the
// score is higher than one in the table (0x00531f40; LIKELY a place among the best). With choice 0 it depends on m_kind:
// - 0x12 (LIKELY: the next mission) goes to window 0xe when this was the last mission of the chapter. When it was not,
//   it goes to window 0xb if 0x00530b60 says yes, and else gives action 6.
// - 4 counts one up in the player (0x00530af0), and then makes the same choice between window 0xb and action 6.
// - 3 goes to window 3.
// A quirk of the original: with action 6, 4 writes -1 to the window and the value, and 0x12 leaves them as they were.
// Windows, kinds and actions are only numbers here.
// FUNCTION: KNIGHTRIDER 0x00541e30
void CFormDebriefMission::Unk0x00541e30(CUnkDebriefChoice* p_choice)
{
    CUnkSlotLists* player = m_game->Current();
    // This local and `score` below give the order in which the original reads the members.
    CUnk0x0043fc60* tree = m_game->m_tree;
    CFixedProperty* chapters = tree->Unk0x0043fc60(0).Get();
    CUnkMissionRow* chapter = reinterpret_cast<CUnkMissionRow*>(chapters->m_list->Unk0x0043f7e0(player->m_chapter));
    switch (m_choice) {
    case 1:
        p_choice->m_window = 9;
        p_choice->m_value = -1;
        p_choice->m_action = 0;
        if (m_game->m_unk0xa0 == 0) {
            int score = m_game->m_score;
            int key = m_game->m_playing.Unk0x00532070();
            if (m_game->IsListed(key, score)) {
                p_choice->m_window = 7;
                p_choice->m_value = 1;
            }
        }
        break;
    case 0:
        switch (m_kind) {
        case 0x12:
            m_game->m_score = 0;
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
                p_choice->m_value = 0;
                p_choice->m_action = 0;
            }
            else {
                p_choice->m_action = 6;
            }
            break;
        case 4:
            reinterpret_cast<CLeaf0x00530af0*>(player)->Unk0x00530af0();
            if (player->Unk0x00530b60()) {
                p_choice->m_window = 0xb;
                p_choice->m_value = 0;
                p_choice->m_action = 0;
            }
            else {
                p_choice->m_window = -1;
                p_choice->m_value = -1;
                p_choice->m_action = 6;
            }
            break;
        case 3:
            p_choice->m_window = 3;
            p_choice->m_value = -1;
            p_choice->m_action = 0;
            break;
        }
        break;
    }
}
