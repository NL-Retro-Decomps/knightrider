// What CFormDifficulty (the game's name, from its RTTI) does with a choice; the other names are ours.

#include "form_texts.h"

struct RaceMenuResult;

class CUnk0x00547230 {
public:
    void Unk0x0053e670(RaceMenuResult* p_result);
};

class CUnkSlotLists {
public:
    bool Unk0x00530b60(); // mission_list_tests.cpp
};

struct CUnkMissionChoices {
    char m_unk0x00[0x28];
    CFixedPropIntList* m_list; // 0x28
};

struct CUnkFormChoice {
    int m_action; // 0x00
    char m_unk0x04[0x10 - 0x04];
    int m_value; // 0x10
};

class CFormDifficultyChoice : public CUnkPlayerForm {
public:
    void Unk0x00542620(CUnkFormChoice* p_choice);

    void PassOn(CUnkFormChoice* p_choice)
    {
        reinterpret_cast<CUnk0x00547230*>(this)->Unk0x0053e670(reinterpret_cast<RaceMenuResult*>(p_choice));
    }
};

// FUNCTION: KNIGHTRIDER 0x00542620
void CFormDifficultyChoice::Unk0x00542620(CUnkFormChoice* p_choice)
{
    CUnkPlayerSlot* player = m_unk0x2c4->Current();
    if (m_unk0x284 != 4) {
        PassOn(p_choice);
        return;
    }
    switch (m_unk0x28c) {
    case 1: {
        CUnkMissionChoices* mission =
            reinterpret_cast<CUnkMissionChoices*>(m_unk0x2c4->Mission(m_unk0x2c4->Playing()));
        if (static_cast<int>(mission->m_list->Unk0x00556ea0()) > 0) {
            p_choice->m_value = 1;
            PassOn(p_choice);
        }
        else {
            p_choice->m_action = 6;
        }
        break;
    }
    case 0:
    case 2:
        *reinterpret_cast<int*>(reinterpret_cast<char*>(m_unk0x2c4) + 0x80) = 3;
        if (reinterpret_cast<CUnkSlotLists*>(player)->Unk0x00530b60()) {
            p_choice->m_value = 0;
            PassOn(p_choice);
        }
        else {
            p_choice->m_action = 6;
        }
        break;
    default:
        PassOn(p_choice);
        break;
    }
}
