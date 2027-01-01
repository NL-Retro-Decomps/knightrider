// How much a driver wants to hinder another car. CAIGoalHinder is the game's name (from its RTTI), the others are ours;
// the members that the ini file sets are named after its keys (0x00525ae0 in ai_goal_settings.cpp).

#include "ai_goal_driver.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

// The goal itself.
class CUnkHinderPart {
public:
    float Unk0x00525ef0(); // physics_and_race_steps.cpp: the speed the road allows
};

class CAIGoalHinder {
public:
    float Unk0x00525f20(CUnkGoalTick* p_tick); // vtable+0x0c

    int m_unk0x00[3];         // the vtable and CAIGoal, see ai_goal_driver.h
    CUnkAIDriver* m_driver;   // 0x0c
    float m_rearRange;        // 0x10: RearRange
    float m_frontRange;       // 0x14: FrontRange
    float m_sideRange;        // 0x18: SideRange
    float m_speedRange;       // 0x1c: SpeedRange
    float m_maxRelativeSpeed; // 0x20: MaxRelativeSpeed
    int m_unk0x24;
    float m_minRelativeSpeed; // 0x28: MinRelativeSpeed
    float m_positionOffset;   // 0x2c: PositionOffset
    float m_speedOffset;      // 0x30: SpeedOffset
    CUnkAIDriver* m_other;    // 0x34
};

// Takes the driver that is best to hinder of those that are near, and gives how good that is: more when the other one
// is faster than this driver, and when this driver goes about as fast as the road allows. The other one's speed counts
// from m_minRelativeSpeed below this driver's on.
// Speed() and the variables for the two parts are a form that was found by searching.
// FUNCTION: KNIGHTRIDER 0x00525f20
float CAIGoalHinder::Unk0x00525f20(CUnkGoalTick* p_tick)
{
    CUnkGoalDriverSlots& slots = p_tick->m_level->m_drivers;
    float best = 0.0f;
    CUnkAIDriver* driver = m_driver;
    CUnkBody* own = driver->m_holder->m_body;
    m_other = 0;
    float speed = driver->m_holder->m_body->Speed();
    float allowed = reinterpret_cast<CUnkHinderPart*>(this)->Unk0x00525ef0();
    for (int i = 0; i < slots.m_count; i++) {
        CUnkAIDriver* other = slots.m_items[i].Object();
        CUnkBody* body = other->m_holder->m_body;
        if (body != own) {
            float fitting = 0.0f;
            float faster = 0.0f;
            CUnkBody* from = driver->m_holder->m_body;
            float side = (body->m_place - from->m_place).Dot(from->m_turn.Side());
            float ahead = (body->m_place - from->m_place).Dot(from->m_turn.Ahead());
            if (ahead > -m_rearRange && ahead < m_frontRange && side > -m_sideRange && side < m_sideRange) {
                fitting = g_unk0x0060e420 - (float) fabs(allowed - speed) / m_speedRange;
                fitting = Unk0x004cbad0(fitting, 0.0f, 1.0f);
                faster = (other->m_holder->m_body->Speed() - driver->m_holder->m_body->Speed() + m_minRelativeSpeed)
                    / m_maxRelativeSpeed;
                faster = Unk0x004cbad0(faster, 0.0f, 1.0f);
            }
            float score = faster * fitting;
            if (score > best) {
                best = score;
                m_other = slots.m_items[i].Get();
            }
        }
    }
    return m_other ? best : 0.0f;
}
