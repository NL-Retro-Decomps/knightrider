// What happens to the score of the player at the start and at the end of a mission. CCampaign is the game's name (from its
// RTTI), the others are ours.

#include "davi_string.h"

class CUnkPlayerSlot {
public:
    int Unk0x00530a30(); // form_button_texts.cpp: the mission

    char m_unk0x00[0x10];
    DaviString m_name; // 0x10
    int m_time;        // 0x14
};

class CUnk0x00530ce0 {
public:
    CUnkPlayerSlot* Unk0x00530ce0(); // form_button_texts.cpp: the player in use
};

class CCampaign {
public:
    void Unk0x00530ac0(); // counted_deleting_destructors.cpp: starts again
};

class CUnk0x00530920 {
public:
    void Unk0x00530920(const DaviString& p_value); // visitors.cpp: sets the name
};

class CUnk0x005309d0 {
public:
    void Unk0x005309d0(const int& p_value); // small_methods.cpp
};

class CUnk0x00530900 {
public:
    void Unk0x00530900(const bool& p_value); // visitors.cpp
};

class CUnkFormSetting {
public:
    void Unk0x00532050(const int* p_value); // window_button_handlers.cpp
};

class CLeaf0x00530b10 {
public:
    void Unk0x00530b10(); // leaf_getters_100b.cpp
};

class CUnkTally {
public:
    void Unk0x00530b30(); // tiny_methods3.cpp
};

class CUnkRoundCounter {
public:
    void Unk0x00530b00(); // small_passers.cpp
};

// The tables of the best times.
class CUnkTimeTables {
public:
    bool Unk0x00531f20(unsigned int p_time);            // key_feedback_and_index.cpp: whether it is good enough
    bool Unk0x00531f40(int p_key, unsigned int p_time); // key_feedback_and_index.cpp: the same, for one mission
    void Unk0x00531f60(int p_key, int p_time);          // key_feedback_and_index.cpp: adds it
};

class CUnk0x00531f80 {
public:
    void Unk0x00531f80(int p_key, int p_time, int p_found); // handlers_and_factories.cpp: adds it, for one mission
};

class CUnkKeyed0x00532370 {
public:
    int m_key;
    bool m_unk0x04;
    bool m_unk0x05; // 0x05
};

class CUnk0x00532370 {
public:
    CUnkKeyed0x00532370* Unk0x00532370(int p_key); // leaf_methods_lookups.cpp: the mission with that number
};

struct CUnkScoreGame {
    CUnkPlayerSlot* Player() { return m_players.Unk0x00530ce0(); }
    CUnkKeyed0x00532370* Mission(int p_key) { return m_missions.Unk0x00532370(p_key); }

    char m_unk0x00[0x9c];
    int m_time; // 0x9c
    char m_unk0xa0[0xb4 - 0xa0];
    int m_difficulty; // 0xb4
    char m_unk0xb8[0x198 - 0xb8];
    CUnk0x00532370 m_missions; // 0x198
    char m_unk0x199[0x1b0 - 0x199];
    CUnk0x00530ce0 m_players;       // 0x1b0
    char m_unk0x1b1[0x1c8 - 0x1b1];
    CUnkTimeTables m_times; // 0x1c8
};

struct CUnkScore {
    DaviString m_name; // 0x00
    int m_time;        // 0x04
};

class CUnkShownList {
public:
    void Unk0x0053a5a0(int p_unk);

    char m_unk0x00[0x08];
    CUnkScoreGame* m_game; // 0x08
};

// 1: a new game, 2: a mission is done, 3: on to the next one, 4: the campaign is done. LIKELY, by what the steps do.
// Does not match yet: in the original all steps jump to one end, here the compiler puts the end behind each of them.
// FUNCTION: KNIGHTRIDER 0x0053a5a0
void CUnkShownList::Unk0x0053a5a0(int p_unk)
{
    CUnkPlayerSlot* player = m_game->Player();
    CUnkTimeTables* times = &m_game->m_times;
    CUnkScore score;
    switch (p_unk) {
    case 1: {
        score.m_name = player->m_name;
        reinterpret_cast<CCampaign*>(player)->Unk0x00530ac0();
        reinterpret_cast<CUnk0x00530920*>(player)->Unk0x00530920(score.m_name);
        reinterpret_cast<CUnk0x005309d0*>(player)->Unk0x005309d0(m_game->m_difficulty);
        reinterpret_cast<CUnk0x00530900*>(player)->Unk0x00530900(false);
        break;
    }
    case 2: {
        score.m_time = m_game->m_time;
        int mission = player->Unk0x00530a30();
        score.m_name = player->m_name;
        reinterpret_cast<CUnkFormSetting*>(player)->Unk0x00532050(&score.m_time);
        if (times->Unk0x00531f40(mission, score.m_time)) {
            reinterpret_cast<CUnk0x00531f80*>(times)->Unk0x00531f80(
                mission, reinterpret_cast<int>(&score.m_name), score.m_time);
        }
        m_game->Mission(mission)->m_unk0x05 = false;
        reinterpret_cast<CLeaf0x00530b10*>(player)->Unk0x00530b10();
        break;
    }
    case 3:
        reinterpret_cast<CUnkTally*>(player)->Unk0x00530b30();
        break;
    case 4:
        score.m_name = player->m_name;
        score.m_time = player->m_time;
        if (times->Unk0x00531f20(score.m_time)) {
            times->Unk0x00531f60(reinterpret_cast<int>(&score.m_name), score.m_time);
        }
        reinterpret_cast<CUnkRoundCounter*>(player)->Unk0x00530b00();
        break;
    }
}
