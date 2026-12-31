// A composite goal asks each of its parts what it is worth and gives the best answer. CAIGoalComposite is the
// game's name; the other names are ours.

#include "davi_array.h"

struct CUnkGoalWorth {
    int m_unk0x00;
    float m_worth; // 0x04

    float Worth() const { return m_worth; }
};

class CUnkSubGoal {
public:
    virtual void v00();
    virtual void v04();
    virtual CUnkGoalWorth Unk0x08(void* p_context);
};

class CAIGoalComposite {
public:
    virtual CUnkGoalWorth Unk0x00519440(void* p_context);

    DaviArray<CUnkSubGoal*> m_goals; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x00519440
CUnkGoalWorth CAIGoalComposite::Unk0x00519440(void* p_context)
{
    CUnkGoalWorth best = m_goals[0]->Unk0x08(p_context);
    for (int i = 1; i < m_goals.Count(); i++) {
        CUnkGoalWorth worth = m_goals[i]->Unk0x08(p_context);
        if (best.Worth() < worth.Worth()) {
            best = worth;
        }
    }
    return best;
}
