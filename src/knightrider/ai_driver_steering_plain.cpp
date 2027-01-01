// How a computer driver of the plain kind steers its car to a place. CAIVehicleDriver is the game's name (from its RTTI),
// the others are ours.

#include "ai_driver_steering_parts.h"

// ai_driver_numbers_plain.cpp
extern const float g_unk0x00615404; // no brake
extern const float g_unk0x00615408; // full brake
extern const float g_unk0x0061540c; // no gas
extern const float g_unk0x00615410; // full gas
extern const float g_unk0x00615414; // full steering
extern const float g_unk0x00615420; // the longest time to take for a change of speed
extern const float g_unk0x00615424; // how hard to push for an acceleration
extern const float g_unk0x00615428; // 30 degrees: from here on the steering is full
extern const float g_unk0x0061542c; // 72 degrees: the most that the car turns away from its direction

// Steers to a place, with the direction to have there, the speed there and the speed to drive. All of it is level: the
// heights do not count. p_a allows the boost at full gas. The further the car is beside the line through the place, the more it
// turns to it, at most 72 degrees. That is reached at the radius for its speed, kept within 50 and 200 with p_b, within 50 and
// 2500 without.
// 0x0051e6d0 (ai_driver_steering.cpp), the same function of CAppAIVehicleDriver, differs in how it chooses the
// acceleration. The forms that were found by searching are described there.
// FUNCTION: KNIGHTRIDER 0x0051a6d0
void CAIVehicleDriver::Unk0x0051a6d0(CUnkGoalTick* p_tick, const CUnkVector& p_place, const CUnkVector& p_ahead,
    float p_speed, float p_wanted, bool p_a, bool p_b)
{
    CUnkBody* body = m_holder->m_body;
    CUnkVector to = p_place - Place(body);
    CUnkVector speed = OwnSpeed(body);
    CUnkVector direction = p_ahead;
    Level(direction);
    // How far the place is to the side of the line with the wanted direction, and how far ahead.
    CUnkVector off;
    off.m_x = to.m_x * direction.m_y - to.m_y * direction.m_x;
    off.m_y = to.m_x * direction.m_x + to.m_y * direction.m_y;
    CUnkTurn turn = body->m_turn;
    // From the wanted direction to that of the car.
    float angle = Wrap(static_cast<float>(atan2(turn.m_entry[1][1], turn.m_entry[0][1]))
        - static_cast<float>(atan2(p_ahead.m_y, p_ahead.m_x)));
    float brake = g_unk0x00615404;
    float gas = g_unk0x0061540c;
    float steering;
    if (static_cast<float>(fabs(angle)) > 2.5132742f) {
        // More than 144 degrees off: full steering, and backwards when it wants to go forwards.
        p_wanted = p_wanted >= 0.0f ? -1.0f : 1.0f;
        if (angle > 0.0f) {
            steering = -1.0f;
        }
        else {
            steering = 1.0f;
        }
    }
    else {
        float from = speed.m_y - p_speed;
        float acceleration
            = reinterpret_cast<CLeaf0x0051a6b0*>(this)->Unk0x0051a6b0(from, p_wanted - p_speed, off.m_y);
        // When that takes more than 10 (LIKELY seconds) or goes the wrong way, it takes the acceleration that brings the car
        // to the place in that time. Also when the time is 0: without an acceleration, or at the wanted speed already.
        float time = 0.0f;
        if (acceleration != 0.0f) {
            time = (p_wanted - speed.m_y) / acceleration;
        }
        if (time <= 0.0f || time > g_unk0x00615420) {
            acceleration = reinterpret_cast<CLeaf0x0051a6b0*>(this)->Unk0x0051a6b0(
                from, off.m_y / g_unk0x00615420 * 2.0f - from, off.m_y);
        }
        p_wanted = acceleration * g_unk0x00615424;
        float radius = reinterpret_cast<CUnkSteps*>(this)->Unk0x0051ad00(speed.m_y);
        float most = p_b ? 200.0f : 2500.0f;
        float part = off.m_x / Unk0x004cbad0(radius, 50.0f, most);
        float wanted = -(Unk0x004cbad0(part, -1.0f, 1.0f) * g_unk0x0061542c);
        if (speed.m_y < 0.0f) {
            wanted *= -1.0f;
        }
        float turning = (wanted - angle) / g_unk0x00615428;
        turning = Unk0x004cbad0(turning, -1.0f, 1.0f);
        // The faster the car goes, the less it steers.
        float damping = speed.m_y >= 0.0f ? m_dampingAhead : m_dampingBack;
        steering = Unk0x004cbad0(
            damping / (static_cast<float>(fabs(m_holder->m_body->m_speed)) + damping) * turning, -1.0f, 1.0f);
    }
    float push = Unk0x004cbad0(p_wanted, -1.0f, 1.0f);
    if (speed.m_y < 0.0f) {
        steering *= -1.0f;
    }
    float wheel = steering * g_unk0x00615414;
    bool handbrake = m_done && speed.m_y > m_handbrakeSpeed && m_handbrakeUsed;
    if (push >= 0.0f) {
        gas = (g_unk0x00615410 - g_unk0x0061540c) * push + g_unk0x0061540c;
    }
    else {
        brake = g_unk0x00615404 - (g_unk0x00615408 - g_unk0x00615404) * push;
    }
    bool boosted = p_a && gas >= g_unk0x0060e420;
    reinterpret_cast<CUnkControls*>(m_holder)->Unk0x0050b850();
    // LIKELY whether it is night, see m_owner in ai_vehicle_driver.h.
    reinterpret_cast<CUnk0x0050b8d0*>(m_holder)->Unk0x0050b8d0(m_owner->m_options->m_unk0x20);
    reinterpret_cast<CUnk0x0050b8f0*>(m_holder)->Unk0x0050b8f0(wheel);
    reinterpret_cast<CUnk0x0050b930*>(m_holder)->Unk0x0050b930(gas);
    reinterpret_cast<CUnk0x0050b950*>(m_holder)->Unk0x0050b950(brake);
    // 0x0050b9d0 is declared with an int, but gets the four bytes at a bool, as in small_methods2.cpp.
    reinterpret_cast<CUnk0x0050b9d0*>(m_holder)->Unk0x0050b9d0(*reinterpret_cast<int*>(&handbrake));
    reinterpret_cast<CUnk0x0050b970*>(m_holder)->Unk0x0050b970(boosted);
}
