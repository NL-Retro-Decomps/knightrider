// How many missions there are of the chosen kind. CFormMissionInfo is the game's name (from its RTTI).

#include "form_texts.h"

struct CUnkMissionKinds {
    char m_unk0x00[0x28];
    CFixedPropIntList* m_first;  // 0x28
    CFixedPropIntList* m_second; // 0x2c

    int Firsts() const { return m_first->Unk0x00556ea0(); }
    int Seconds() const { return m_second->Unk0x00556ea0(); }
};

class CUnkMissionCounter : public CUnkPlayerForm {
public:
    int Unk0x005465f0();

    CUnkMissionKinds* Kinds(int p_id) { return reinterpret_cast<CUnkMissionKinds*>(m_unk0x2c4->Mission(p_id)); }
};

// FUNCTION: KNIGHTRIDER 0x005465f0
int CUnkMissionCounter::Unk0x005465f0()
{
    CUnkPlayerSlot* player = m_unk0x2c4->Current();
    int count = 0;
    switch (m_unk0x28c) {
    case 0:
        count = Kinds(player->Unk0x00530a30())->m_first->Unk0x00556ea0();
        break;
    case 1:
        count = Kinds(player->Unk0x00530a30())->Seconds();
        break;
    case 2:
        count = Kinds(m_unk0x2c4->Playing())->Firsts();
        break;
    case 3:
        count = Kinds(m_unk0x2c4->Playing())->Seconds();
        break;
    }
    return count;
}
