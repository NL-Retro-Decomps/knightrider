// How the player's keys and stick turn the wheels. The names are ours, except CHumanVehicleDriver (RTTI).

#include "human_vehicle_driver.h"

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

float Unk0x00508920(float p_value, float p_root);              // driver_and_wheel_methods.cpp: a root that keeps the sign
float Unk0x00508960(float p_value, float p_power);             // the same file: a power that keeps the sign
float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp: keeps a value within limits

// leaf_methods_eleven.cpp: which of two values is ahead by at least the tolerance, and by how much.
int Unk0x004c5070(float p_first, float p_second, float p_tolerance, float* p_difference);

class CUnk0x005087f0 {
public:
    float Unk0x005087f0(float p_value); // leaf_methods_choosing.cpp: the part of the time that a full turn takes
};

class CUnk0x005087d0 {
public:
    float Unk0x005087d0(float p_value); // tiny_methods2.cpp
};

struct CUnkRowSource;

class CUnkRowGap {
public:
    // row_measures_and_search.cpp: how far RIGHT is pushed less how far LEFT is
    float Unk0x005079a0(const CUnkRowSource* p_source);
};

// Steers with keys that are on or off. The wheels turn while one key is down, and go back to the middle while none is.
// Gives the new place of the wheels with the other sign.
// FUNCTION: KNIGHTRIDER 0x00508490
float CHumanVehicleDriver::Unk0x00508490(const CUnkHumanStep* p_step, bool p_left, bool p_right)
{
    CVehicle* body = m_car->m_body;
    float turnSpeed = body->m_drive->m_physical->m_maxSteerHi;
    float speed = body->SpeedPart();
    if (speed < 0.0f) {
        speed = -speed;
    }
    if (p_left && p_right) {
        m_turnTime = 0.0f;
        m_backTime = 0.0f;
        m_turnWay = 0;
        m_turnsBack = false;
    }
    else if (!p_left && !p_right) {
        m_turnTime = 0.0f;
        m_turnWay = 0;
        m_turnsBack = false;
        if (m_steering != 0.0f) {
            if (m_backTime == 0.0f) {
                m_turnFrom = m_steering;
            }
            m_backTime += p_step->Delta();
            // The answer is not used: the wheels always go back at the full speed.
            float part = reinterpret_cast<CUnk0x005087f0*>(this)->Unk0x005087f0(m_backTime);
            reinterpret_cast<CUnk0x005087d0*>(this)->Unk0x005087d0(part);
            float change = p_step->Delta() * turnSpeed;
            if (m_steering < 0.0f) {
                if (-change < m_steering) {
                    m_steering = 0.0f;
                }
                else {
                    m_steering += change;
                }
            }
            else {
                if (change > m_steering) {
                    m_steering = 0.0f;
                }
                else {
                    m_steering -= change;
                }
            }
        }
    }
    else {
        int way;
        if (p_left) {
            way = 1;
            if (m_steering > 0.01f) {
                m_turnsBack = true;
            }
        }
        else {
            way = 2;
            if (m_steering < -0.01f) {
                m_turnsBack = true;
            }
        }
        if (m_turnWay != way) {
            m_turnTime = 0.0f;
        }
        m_turnWay = way;
        if (m_turnTime == 0.0f) {
            m_turnFrom = m_steering;
        }
        m_turnTime += p_step->Delta();
        m_backTime = 0.0f;
        float part;
        if (m_turnsBack) {
            part = g_unk0x0060e420;
        }
        else {
            part = reinterpret_cast<CUnk0x005087f0*>(this)->Unk0x005087f0(m_turnTime);
            part = reinterpret_cast<CUnk0x005087d0*>(this)->Unk0x005087d0(part);
            if (part < 0.0f) {
                part = 0.0f;
            }
        }
        float change = part * turnSpeed * p_step->m_delta;
        if (p_left) {
            m_steering -= change;
        }
        else {
            m_steering += change;
        }
    }

    CPhysicalVehicle* physical = m_car->m_body->m_drive->m_physical;
    float turnSlow = physical->m_maxSteerAngleLo;
    float turnFast = physical->m_maxSteerAngleHi;
    float startSlow = physical->m_minSteerAngleLo;
    float startFast = physical->m_minSteerAngleHi;
    float limit = (turnFast - turnSlow) * speed + turnSlow;
    if (limit < m_steering) {
        m_steering = limit;
    }
    else if (-limit > m_steering) {
        m_steering = -limit;
    }
    float start = (startFast - startSlow) * speed + startSlow;
    if (start > (float) fabs(m_steering) && (p_left == true || p_right == true)) {
        if (m_steering < 0.0f) {
            start = -start;
        }
        m_steering = start;
    }
    return -m_steering;
}

// LIKELY analog steering: the wheels follow how far the actions are pushed, more slowly at speed. "Stick" stands for a
// key too: 0x00410280 makes drivers that always steer with this function. While the stick is within 0.25 of the middle,
// it counts as let go when it has hardly moved since m_lastStick. m_lastStick is only updated within that 0.25.
// Does not match yet: the places of power (which difference shares) and backRate on the stack are exchanged, and the
// first four values are stored in another order.
// FUNCTION: KNIGHTRIDER 0x005089a0
void CHumanVehicleDriver::Unk0x005089a0(const CUnkHumanStep* p_step)
{
    CPhysicalVehicle* physical = m_car->m_body->m_drive->m_physical;
    float backRate = physical->m_steeringParamD * 0.018434782f;
    float awayRate = physical->m_steeringParamA * 0.018434782f;
    float power = physical->m_steeringParamB;
    float speedOffset = physical->m_steeringParamC;
    float now = Unk0x00508920(-physical->m_steering, power);
    float stick =
        reinterpret_cast<CUnkRowGap*>(this)->Unk0x005079a0(reinterpret_cast<const CUnkRowSource*>(p_step));
    float difference = 0.0f;
    if (!Unk0x004c5070(stick, 0.0f, 0.25f, &difference)) {
        int moved = Unk0x004c5070(stick, m_lastStick, 0.0001f, &difference);
        m_lastStick = stick;
        if (!moved) {
            stick = 0.0f;
        }
    }
    bool back = (float) fabs(stick) < (float) fabs(now) || stick * now < 0.0f;
    float rate = back ? backRate : awayRate;
    float speed = (float) fabs(m_car->m_body->m_speed);
    float factor = 20.0f;
    if (speed > 0.0f) {
        factor = (speed + speedOffset) / speed;
        if (20.0f < factor) {
            factor = 20.0f;
        }
    }
    float part = Unk0x004cbad0(factor * rate, 0.0f, 1.0f);
    float delta = p_step->Delta();
    // Of what the wheels still have to turn, the same part is left after the same time, in few steps or in many.
    float turned = Unk0x00508960(
        (stick - now) * (g_unk0x0060e420 - (float) pow(g_unk0x0060e420 - part, delta * 54.245285f)) + now, power);
    float steering = Unk0x004cbad0(turned, -1.0f, 1.0f);
    m_steering = steering;
    CVehicle* body = m_car->m_body;
    float speedPart = body->SpeedPart();
    if (speedPart < 0.0f) {
        speedPart = -speedPart;
    }
    physical = body->m_drive->m_physical;
    float turnSlow = physical->m_maxSteerAngleLo;
    float turnFast = physical->m_maxSteerAngleHi;
    float limit = (turnFast - turnSlow) * speedPart + turnSlow;
    if (steering > limit) {
        m_steering = limit;
    }
    else if (steering < -limit) {
        m_steering = -limit;
    }
}
