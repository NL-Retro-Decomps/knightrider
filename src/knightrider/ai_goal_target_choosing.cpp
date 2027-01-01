// How a goal chooses the driver it is about. CAIGoalWithTarget is the game's name (from its RTTI), the others are ours.

#include "ai_goal_driver.h"

class CLeaf0x00528000 {
public:
    bool Unk0x00528000(); // leaf_getters_50e.cpp: true for a pointer without an object
};

class CLeaf0x004a8580 {
public:
    int Unk0x004a8580(); // leaf_getters_100d.cpp: the object of a pointer
};

class CUnkDrivenList {
public:
    int Unk0x0050ddc0() const; // tiny_methods3.cpp: how many have this driver as their target
};

// Found by searching: a function for the comparison gives the order of the original.
inline bool IsLess(float a, float b)
{
    return a < b;
}

// Of this family only this class has its virtual functions, as 0x00526310 calls them. CAIGoalBash derives from it
// (RTTI).
class CAIGoalWithTarget {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c(); // 0x0c: 0x00526310, declared below
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual float Judge(CUnkGoalTick* p_tick, float p_distance, CUnkAIDriver* p_other); // 0x28
    virtual CUnkGoalDriverSlots* Candidates(CUnkGoalTick* p_tick);                      // 0x2c
    // 0x30: whether a new target has to be near; no for the goals that bash (0x0056f410)
    virtual bool KeepsTarget();
    virtual float MaxDistance(); // 0x34: how far away a new target may be then, in meters
    virtual int Limit();         // 0x38: how many drivers may be after one target

    float Unk0x00526310(CUnkGoalTick* p_tick);

    int m_unk0x04[2];
    CUnkAIDriver* m_driver; // 0x0c
    CUnkAIDriver* m_wanted; // 0x10
};

// Takes the driver that is judged highest, of those that do not have too many others after them yet, and gives how
// high that is. When the goal keeps its target, another driver than the one it has must be nearer than
// MaxDistance(). Object() and Get() of a slot are a form that was found by searching.
// FUNCTION: KNIGHTRIDER 0x00526310
float CAIGoalWithTarget::Unk0x00526310(CUnkGoalTick* p_tick)
{
    float best = 0.0f;
    CUnkGoalDriverSlots* slots = Candidates(p_tick);
    CUnkAIDriver* found = 0;
    CUnkBody* own = m_driver->m_holder->m_body;
    float scale = p_tick->m_level->m_scale->m_unitsPerMeter;
    for (int i = 0; i < slots->m_count; i++) {
        if (!reinterpret_cast<CLeaf0x00528000*>(&slots->m_items[i])->Unk0x00528000()) {
            CUnkAIDriver* target = m_driver->m_target;
            if (reinterpret_cast<CUnkAIDriver*>(
                    reinterpret_cast<CLeaf0x004a8580*>(&slots->m_items[i])->Unk0x004a8580())
                    == target
                || reinterpret_cast<CUnkDrivenList*>(slots->m_items[i].Object())->Unk0x0050ddc0() < Limit()) {
                CUnkBody* other = slots->m_items[i].Object()->m_holder->m_body;
                if (other != own) {
                    float distance = Length(m_driver->m_holder->m_body->m_place - other->m_place);
                    if (!KeepsTarget() || !m_wanted || m_wanted == slots->m_items[i].Get()
                        || IsLess(distance / scale, MaxDistance())) {
                        float score = Judge(p_tick, distance, slots->m_items[i].Object());
                        if (score > best) {
                            best = score;
                            found = slots->m_items[i].Get();
                        }
                    }
                }
            }
        }
    }
    if (found) {
        m_wanted = found;
    }
    return m_wanted ? best : 0.0f;
}
