// The driver that cuts off another car. CAIGoalCutoff, CDaviGameObject and CDaviObjectWithRefProp are the game's names
// (from its RTTI), the others are ours; the members that the ini file sets are named after its keys (0x00524b90 in
// ai_goal_settings.cpp).

#define DAVI_RC_CALLS_RELEASE
#include "ai_goal_driver.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

// A vector whose constructor is called.
struct CUnkThree {
    operator const CUnkVector&() const { return *reinterpret_cast<const CUnkVector*>(this); }
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0
    float m_x, m_y, m_z;
};

// The driver (CUnkAIDriver); ai_goal_road_speed.cpp describes more of it.
struct CUnkRivalGoal {
    float Unk0x0051ab50(CUnkRivalDriver* p_driver); // ai_goal_road_speed.cpp
};

class CDaviGameState;

// The counted pointer whose copy and release are calls. What it points to here is no game state: the linker folded the
// copies (0x004b4340) and the releases (0x0043b940) of such pointers into one each, and CDaviGameState is the type that
// the copy has in our symbols (game_state_tree.cpp).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // game_state_tree.cpp
    ~CDaviRCPtr();                                         // 0x0043b940

    CDaviGameState* m_object;
};

class CDaviObjectRefProp;
class CDaviGameObject;

template <class T>
class CDaviObjectPtr;

// What the look-up of the referred object gives.
template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr();

    CDaviRCPtr<CDaviGameState> m_ref; // 0x00
};

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

// 0x004da710 is declared with another return type in object_ref_prop.cpp. Here the result is released by 0x0043b680,
// the destructor of a CDaviObjectPtr, so the call goes through a pointer to a member with that return type.
typedef CDaviObjectPtr<CDaviGameObject> (CDaviObjectWithRefProp::*CUnkGetRef)();

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

// A weak pointer to a driver: it holds what stands for the driver.
struct CUnkDriverHold {
    CUnkAIDriver* Object() const { return m_ref->m_driver; }
    void Hold(CUnkMarked* p_value) { reinterpret_cast<CUnk0x004c5b50*>(this)->Unk0x004c5b50(p_value); }
    __forceinline void Set(CUnkAIDriver* p_driver)
    {
        if (!p_driver) {
            if (m_ref) {
                reinterpret_cast<CDaviRC*>(m_ref)->Release();
            }
            m_ref = 0;
        }
        else {
            CDaviRCPtr<CDaviGameState> found((reinterpret_cast<CDaviObjectWithRefProp*>(p_driver)
                                                 ->*reinterpret_cast<CUnkGetRef>(
                                                     &CDaviObjectWithRefProp::Unk0x004da710))()
                                                 .m_ref);
            Hold(reinterpret_cast<CUnkMarked*>(found.m_object));
        }
    }

    CUnkGoalDriverRef* m_ref;
};

// ai_goal_cutoff.h has this class too, for its destructor and its vtable, without the members. Both stay, as 0x28 needs
// another type there.
// The defaults (0x00524ac0) are given here; the ini file can change them. An offset to the front is NEGATIVE:
// 0x00525120 subtracts it from the place of the other car.
class CAIGoalCutoff {
public:
    float Unk0x00524ee0(CUnkGoalTick* p_tick); // vtable+0x0c
    void Unk0x00525120(CUnkGoalTick* p_tick);  // vtable+0x24

    int m_unk0x00[3];        // the vtable and CAIGoal, see ai_goal_driver.h
    CUnkAIDriver* m_driver;  // 0x0c
    float m_verticalRange;   // 0x10: VerticalRange, 100; in fact the range to the side
    float m_horizontalRange; // 0x14: HorizontalRange, 100; in fact the range along the car
    float m_sideOffset;      // 0x18: SideOffset, 30
    float m_sideFrontOffset; // 0x1c: SideFrontOffset, -40
    float m_frontOffset;     // 0x20: FrontOffset, -200
    float m_frontSideOffset; // 0x24: FrontSideOffset, 10
    CUnkDriverHold m_other;  // 0x28
};

// Takes the driver that is best to cut off, and gives how good that is: 1 for one that is at m_frontOffset along the
// car, and less to both sides of that, to 0 at a difference of m_horizontalRange. With the defaults that is best for a
// car just less than 200 behind, and nothing for one that is less than 100 behind or that is ahead.
// The use of `column` and `way` for both distances was found by searching.
// FUNCTION: KNIGHTRIDER 0x00524ee0
float CAIGoalCutoff::Unk0x00524ee0(CUnkGoalTick* p_tick)
{
    CUnkGoalDriverSlots& slots = p_tick->m_level->m_drivers;
    CUnkAIDriver* driver = m_driver;
    CUnkBody* own = driver->m_holder->m_body;
    m_other.Hold(0);
    float best = 0.0f;
    for (int i = 0; i < slots.m_count; i++) {
        CUnkAIDriver* other = slots.m_items[i].Object();
        if (other->m_holder->m_body != own) {
            CUnkVector column = driver->m_holder->m_body->m_turn.Side();
            CUnkVector way = other->m_holder->m_body->m_place - driver->m_holder->m_body->m_place;
            float side = way.Dot(column);
            column = driver->m_holder->m_body->m_turn.Ahead();
            way = other->m_holder->m_body->m_place - driver->m_holder->m_body->m_place;
            float ahead = way.Dot(column);
            float score = 0.0f;
            if (ahead > m_frontOffset && ahead < m_horizontalRange && side > -m_verticalRange
                && side < m_verticalRange) {
                float nearness = g_unk0x0060e420 - (float) fabs(ahead - m_frontOffset) / m_horizontalRange;
                score = Unk0x004cbad0(nearness, 0.0f, 1.0f);
            }
            if (score > best) {
                best = score;
                m_other.Set(slots.m_items[i].Get());
            }
        }
    }
    return m_other.m_ref && m_other.m_ref->m_driver ? best : 0.0f;
}

inline CUnkThree WayTo(const CUnkVector& p_from, const CUnkVector& p_to)
{
    return CUnkThree(p_to.m_x - p_from.m_x, p_to.m_y - p_from.m_y, p_to.m_z - p_from.m_z);
}

// Steers to a point in front of the other car, on the side where the driver is. With the defaults: as long as the
// driver is not yet 40 ahead of the other car, the point is 40 in front of that car and 30 to the side, so the driver
// passes it. After that it is 200 in front and only 10 to the side, so the driver cuts in.
// The use of `ahead` and `away` for both distances was found by searching.
// FUNCTION: KNIGHTRIDER 0x00525120
void CAIGoalCutoff::Unk0x00525120(CUnkGoalTick* p_tick)
{
    bool beside = false;
    bool right = false;
    CUnkVector offset;
    CUnkVector ahead;
    m_driver->m_holder->m_body->m_turn.SideColumn(ahead);
    CUnkVector away =
        WayTo(m_driver->m_holder->m_body->m_place, m_other.Object()->m_holder->m_body->m_place);
    float side = away.Dot(ahead);
    m_driver->m_holder->m_body->m_turn.Column(ahead);
    away = WayTo(m_driver->m_holder->m_body->m_place, m_other.Object()->m_holder->m_body->m_place);
    if (away.Dot(ahead) > m_sideFrontOffset) {
        beside = true;
    }
    if (side > 0.0f) {
        right = true;
    }
    if (beside) {
        if (right) {
            offset = CUnkVector(m_sideOffset, m_sideFrontOffset, 0.0f);
        }
        else {
            offset = CUnkVector(-m_sideOffset, m_sideFrontOffset, 0.0f);
        }
    }
    else {
        if (right) {
            offset = CUnkVector(m_frontSideOffset, m_frontOffset, 0.0f);
        }
        else {
            offset = CUnkVector(-m_frontSideOffset, m_frontOffset, 0.0f);
        }
    }
    float wanted;
    CUnkRivalDriver* road = m_driver->m_holder->m_body->m_waypoint;
    if (road) {
        wanted = reinterpret_cast<CUnkRivalGoal*>(m_driver)->Unk0x0051ab50(road);
    }
    else {
        wanted = 30.0f;
    }
    CUnkBody* body = m_other.Object()->m_holder->m_body;
    CUnkVector place = body->m_place - body->m_turn.Unk0x005b2e00(offset);
    m_other.Object()->m_holder->m_body->m_turn.Column(ahead);
    m_driver->V64(p_tick, place, ahead, m_other.Object()->m_holder->m_body->Speed(), wanted, false, true);
}
