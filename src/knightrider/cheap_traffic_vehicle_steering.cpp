// How a cheap traffic vehicle chooses where to drive to and how fast. CAICheapTrafficVehicle and its
// CAICheapTrafficVehicleUpdateState are the game's names (from its RTTI); the other names are ours.

#include "davi_rc.h"
#include "cheap_traffic_parts.h"
#include "cheap_traffic_waypoint.h"

int Unk0x004de960(int p_from, int p_to); // menu_pages_and_goal_steps.cpp: any number of these

struct CUnkBlinkStep;

class CUnkBlinker {
public:
    // sound_pause_and_blink.cpp: flashes with the headlights, or sounds the horn when m_unk0x2de is set
    void Unk0x00520e90(const CUnkBlinkStep& p_step);
};

// The state of a lamp. That it gets a bool serves the match.
static inline int Lamp(bool p_on)
{
    return p_on ? 1 : 0;
}

// The same as 0x004cbad0 (mission_compiler.cpp), which the original does not call here.
static inline float Clamp(float p_value, float p_low, float p_high)
{
    if (p_value < p_low) {
        return p_low;
    }
    if (p_value > p_high) {
        return p_high;
    }
    return p_value;
}

static inline CUnkThree Sum(const CUnkTriple3& a, const CUnkTriple3& b)
{
    return CUnkThree(a.m_x + b.m_x, a.m_y + b.m_y, a.m_z + b.m_z);
}

// Sets the lamps, how much the vehicle steers (m_unk0x2c8) and how much it drives (m_unk0x2c4). While it waits for a
// waypoint that is taken, 0x00520e90 then overwrites two of the lamps: the headlight gets m_unk0x2dc, which makes it
// flash, and the brake light gets 1. Otherwise m_unk0x2de (horn or headlight) is drawn again at each step.
// Found by searching: the order of the terms of side and ahead, the two steps of more, the casts of the results of Sum and
// Between (not their conversion), that link is a variable, and that drive is a reference: the original stores m_unk0x2c4
// and reads it again for the brake light; without the reference the compiler keeps the number on the floating-point stack.
// FUNCTION: KNIGHTRIDER 0x00520f60
void CAICheapTrafficVehicle::Unk0x00520f60(CUnkTrafficTick* p_tick)
{
    CUnkTrafficLamps* lamps = &m_shape->m_wanted;
    // By its address: some of the vehicles always have their lights on, the others at night.
    bool lit = (reinterpret_cast<unsigned int>(this) & 0x1fff) < 0x800;
    lamps->m_unk0x00 = 0;
    lamps->m_brakelight = 0;
    lamps->m_headlight = Lamp(lit || m_level->m_timeOfDay->m_night);
    lamps->m_rearlight = Lamp(lit || m_level->m_timeOfDay->m_night);
    lamps->m_reverse = 0;
    lamps->m_leftIndicator = 0;
    lamps->m_rightIndicator = 0;
    float speed = 0.0f;
    m_unk0x2c4 = 0.0f;
    m_unk0x2c8 = 0.0f;
    m_unk0x2dd = false;
    CUnkVehicleLink& link = NextOf(this);
    CUnkPlace* next = static_cast<CUnkPlace*>(link.m_target);
    if (next) {
        CUnkPlace* after = next->Next(m_order.m_order, this);
        CUnkTriple3 from = static_cast<CUnkPlace*>(m_last.m_target)->m_place;
        CUnkTriple3 to = next->m_place;
        if (after) {
            // The closer the vehicle is to the next waypoint, the further it aims past it, towards the one after that.
            CUnkTriple3 end = after->m_place;
            CUnkTriple3 back = to - end;
            float part = (to - m_place).Length() / (from - to).Length();
            part = Clamp(part, 0.0f, 1.0f);
            to = reinterpret_cast<const CUnkTriple3&>(Sum(back * part, end));
        }
        CUnkTriple3 way = reinterpret_cast<const CUnkTriple3&>(Between(to, m_place));
        Normalize(way);
        speed = Unk0x005216f0(next, 4, &m_unk0x278);
        reinterpret_cast<CAICheapTrafficVehicleUpdateState*>(m_state.Get())->m_unk0x49 = true;
        CUnkVehicleTurn turn = m_turn;
        // How far the way goes to the side of the vehicle, and how far ahead.
        m_unk0x2c8 = -(way.m_y * turn.m_entry[1][0] + way.m_z * turn.m_entry[2][0] + way.m_x * turn.m_entry[0][0]);
        float ahead = turn.m_entry[1][1] * way.m_y + turn.m_entry[2][1] * way.m_z + turn.m_entry[0][1] * way.m_x;
        if (ahead < 0.0f) {
            // The way is behind the vehicle: full steering.
            m_unk0x2c8 = m_unk0x2c8 < 0.0f ? -1.0f : 1.0f;
        }
    }
    if (speed > m_unk0x2c0) {
        speed = m_unk0x2c0;
    }
    // It stops when one of the three waypoints after the one it is at is taken by another (0x004ab890). A quirk of the
    // original: this always follows the first way on (0x0c), while the vehicle chooses its way with m_order (0x004abc20).
    // So these waypoints need not be on its route.
    CUnkPlace* last = static_cast<CUnkPlace*>(m_last.m_target);
    if (last && last->m_first) {
        if (!last->m_first->IsFree(this)) {
            speed = 0.0f;
            m_unk0x2dd = true;
        }
        else if (last->m_first->m_first) {
            if (!last->m_first->m_first->IsFree(this)) {
                speed = 0.0f;
                m_unk0x2dd = true;
            }
            else if (last->m_first->m_first->m_first && !last->m_first->m_first->m_first->IsFree(this)) {
                speed = 0.0f;
                m_unk0x2dd = true;
            }
        }
    }
    float more = speed;
    more -= m_localMotion.m_y;
    m_unk0x2c4 = more / (static_cast<float>(fabs(speed)) + 1.0f);
    m_unk0x2c4 = Clamp(m_unk0x2c4, -1.0f, 1.0f);
    m_unk0x2c8 = Clamp(m_unk0x2c8, -1.0f, 1.0f);
    // A quirk of the original: the brake light was put out above, so it is never 1 here.
    if (lamps->m_brakelight != 1) {
        const float& drive = m_unk0x2c4;
        lamps->m_brakelight = Lamp(drive < 0.01f);
    }
    if (m_unk0x2dd) {
        reinterpret_cast<CUnkBlinker*>(this)->Unk0x00520e90(*reinterpret_cast<CUnkBlinkStep*>(p_tick));
    }
    else if (Unk0x004de960(0, 1) == 0) {
        m_unk0x2de = true;
    }
    else {
        m_unk0x2de = false;
    }
}
