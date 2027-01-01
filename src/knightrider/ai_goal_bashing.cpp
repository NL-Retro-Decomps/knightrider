// The driver that bashes another car. CAIGoalBash and CAIGoalBashByOpponent are the game's names (from its RTTI), the
// others are ours; the members that the ini file sets are named after its keys (ai_goal_settings.cpp).

#include "ai_goal_driver.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

// The goal itself: 0x005264f0 is of CAIGoalWithTarget (LIKELY: it calls slot 0x38 of its vtable).
class CUnkSeatWish {
public:
    // leaf_methods_three.cpp: makes the wanted driver the target, unless too many others are after it
    void Unk0x005264f0(int p_unused);
};

class CUnk0x0051e670 {
public:
    int Unk0x0051e670(); // trivial_methods.cpp: what counts the irritation of a driver
};

// The next three are one object: what counts the irritation.
class CUnkUsedList {
public:
    void Unk0x0051e3b0(); // lowers every count that is above 0 by one
};

class CUnkShrunk {
public:
    void Unk0x0051e250(int p_limit); // menu_pages_and_goal_steps.cpp: sets the highest count
};

class CUnkNumberedList {
public:
    int Unk0x0051e390(int p_key); // leaf_methods_requesters.cpp: the count for a car
};

class CUnk0x0050b8b0 {
public:
    void Unk0x0050b8b0(int p_unk); // small_methods2.cpp
};

// A driver counts for each car how much it is irritated by it ("irritation" is from the ini keys, 0x00522d90). LIKELY
// the count is of collisions: 0x0051e1b0 raises it (through 0x0051e2a0) for an object that slot 0x50 of the driver,
// 0x0051e650, is given. Who calls that slot is not traced.
#define IRRITATION(type, p_driver) \
    (reinterpret_cast<type*>(reinterpret_cast<CUnk0x0051e670*>(p_driver)->Unk0x0051e670()))

inline void LimitIrritation(CUnkAIDriver* p_driver, int p_limit)
{
    IRRITATION(CUnkShrunk, p_driver)->Unk0x0051e250(p_limit);
}

inline int CountIrritation(CUnkAIDriver* p_driver, CUnkBody* p_body)
{
    return IRRITATION(CUnkNumberedList, p_driver)->Unk0x0051e390(reinterpret_cast<int>(p_body));
}

// Derives from CAIGoalWithTarget by the RTTI; that class, with its virtual functions, is in
// ai_goal_target_choosing.cpp.
class CAIGoalBash {
public:
    void Unk0x00522b00(CUnkGoalTick* p_tick); // vtable+0x24

    int m_unk0x00[3];                  // the vtable and CAIGoal, see ai_goal_driver.h
    CUnkAIDriver* m_driver;            // 0x0c
    CUnkAIDriver* m_wanted;            // 0x10
    float m_bashSpeed;                 // 0x14: BashSpeed
    float m_decrementInterval;         // 0x18: DecrementInterval
    float m_advancedThreshold;         // 0x1c: AdvancedBashThreshold, a speed of the target
    float m_advancedInterval;          // 0x20: AdvancedBashInterval, the time of one swing to and fro
    float m_advancedRange;             // 0x24: AdvancedBashRange, a distance along the target
    float m_advancedDecrementInterval; // 0x28: AdvancedDecrementInterval
    float m_start;                     // 0x2c
    float m_passed;                    // 0x30
    float m_passedAdvanced;            // 0x34
};

// Steers into the target, at the target's speed plus up to m_bashSpeed. When the target is slower than
// m_advancedThreshold, aims at a point that swings from m_advancedRange behind it to as far before it, and back. Either
// way all counts of irritation go down by one each time an interval has passed, which is another one for a slow target.
// Does not match yet: m_advancedInterval is loaded before the zeros of `offset` are stored, and the second half of the
// swing subtracts and changes the sign (fsub, fchs) where the original has one fsubr with m_advancedRange. This form of
// that half was found by searching: the plain `m_advancedRange - range * part` scores lower.
// FUNCTION: KNIGHTRIDER 0x00522b00
void CAIGoalBash::Unk0x00522b00(CUnkGoalTick* p_tick)
{
    reinterpret_cast<CUnkSeatWish*>(this)->Unk0x005264f0(reinterpret_cast<int>(p_tick));
    CUnkAIDriver* driver = m_driver;
    if (driver->m_target) {
        CUnkVector ahead;
        CUnkVector place;
        if ((float) fabs(driver->m_target->m_holder->m_body->m_speed) < m_advancedThreshold) {
            CUnkVector offset(0.0f, 0.0f, 0.0f);
            float at = (float) fmod(p_tick->Now() + m_start, m_advancedInterval) / m_advancedInterval;
            if (at < 0.5f) {
                float part = at * 2.0f;
                float range = m_advancedRange * 2.0f;
                offset.m_y = range * part - m_advancedRange;
            }
            else {
                float part = (at - 0.5f) * 2.0f;
                float range = m_advancedRange * 2.0f;
                offset.m_y = -(range * part - m_advancedRange);
            }
            m_passedAdvanced += p_tick->Step();
            if (m_passedAdvanced > m_advancedDecrementInterval) {
                IRRITATION(CUnkUsedList, driver)->Unk0x0051e3b0();
                m_passedAdvanced = 0.0f;
            }
            offset = m_driver->m_target->Body()->m_turn.Unk0x005b2e00(offset);
            place = offset + m_driver->m_target->Body()->m_place;
            m_driver->m_target->Body()->m_turn.Column(ahead);
        }
        else {
            m_passed += p_tick->Step();
            if (m_passed > m_decrementInterval) {
                IRRITATION(CUnkUsedList, driver)->Unk0x0051e3b0();
                m_passed = 0.0f;
            }
            place = m_driver->m_target->Body()->m_place;
            m_driver->m_target->Body()->m_turn.Column(ahead);
        }
        m_driver->V64(p_tick, place, ahead, m_driver->m_target->Body()->Speed(),
            (float) fabs(sin(p_tick->Now() * 2.0f)) * m_bashSpeed + m_driver->m_target->Body()->Speed(), false, true);
        reinterpret_cast<CUnk0x0050b8b0*>(m_driver->m_holder)->Unk0x0050b8b0(1); // not known what this is for
    }
}

class CAIGoalBashByOpponent : public CAIGoalBash {
public:
    float Unk0x00523000(CUnkGoalTick* p_tick, float p_distance, CUnkAIDriver* p_other); // vtable+0x28

    int m_minIrritation;   // 0x38: MinIrritationThreshold
    int m_maxIrritation;   // 0x3c: MaxIrritationThreshold
    float m_bashRange;     // 0x40: BashRange, before and behind the driver
    float m_sideRange;     // 0x44: SideRange
    int m_irritationRange; // 0x48: the highest minus the lowest (0x00522d90)
    bool m_limitSet;       // 0x4c
};

// How much the driver wants to bash the other one: more when it is near, and only when the irritation is at its
// highest. That looks like a mistake of the original: it divides whole numbers (idiv at 0x00523168) before it makes a
// float of the result, so `irritated` is not the part of the way from the lowest to the highest count, but 0 below the
// highest and 1 from there on.
// FUNCTION: KNIGHTRIDER 0x00523000
float CAIGoalBashByOpponent::Unk0x00523000(CUnkGoalTick* p_tick, float p_distance, CUnkAIDriver* p_other)
{
    if (!m_limitSet) {
        LimitIrritation(m_driver, m_maxIrritation);
        m_limitSet = true;
    }
    CUnkBody* body = m_driver->m_holder->m_body;
    CUnkBody* other = p_other->m_holder->m_body;
    float side = (other->m_place - body->m_place).Dot(body->m_turn.Side());
    float ahead = (other->m_place - body->m_place).Dot(body->m_turn.Ahead());
    if (ahead < m_bashRange && ahead > -m_bashRange && side > -m_sideRange && side < m_sideRange) {
        float nearness = Unk0x004cbad0(g_unk0x0060e420 - p_distance / m_bashRange, 0.0f, 1.0f);
        int count = CountIrritation(m_driver, p_other->m_holder->m_body);
        if (count >= m_minIrritation) {
            float irritated = Unk0x004cbad0((float) ((count - m_minIrritation) / m_irritationRange), 0.0f, 1.0f);
            return irritated * nearness;
        }
    }
    return 0.0f;
}
