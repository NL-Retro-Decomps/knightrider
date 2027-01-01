// The force that presses a vehicle on the road as a whole and at each wheel, from the other class with its own table of
// wheels (vehicle_trail_forces.cpp). The names are ours.

#include "wheel_forces.h"

class CUnkTrailKeeper {
public:
    virtual void V00();
    void Unk0x004274e0(int p_unk);

    CUnkForcedVehicle* m_car; // 0x04
    CUnkTrail* m_forces;      // 0x08
    char m_unk0x0c[0x1c - 0x0c];
    float m_wholePart;    // 0x1c
    float m_loosePart;    // 0x20
    float m_touchingPart; // 0x24
};

extern const int g_unk0x0060e378[4]; // vehicle_trail_forces.cpp: which of the forces belongs to each wheel

// Presses the vehicle down as a whole and at each wheel, with parts of its weight. The original does not set x and y
// back for each wheel: only z is new, and the rest is still the turned force of the wheel before. Its sibling
// 0x00427ea0 does not turn the forces of the wheels at all. m_touchingPart does nothing when m_loosePart is 0.
// FUNCTION: KNIGHTRIDER 0x004274e0
void CUnkTrailKeeper::Unk0x004274e0(int p_unk)
{
    CUnkForcedVehicle* car = m_car;
    CUnkTurn back = car->Turn().Unk0x005b3070();
    CUnkVector force;
    if (m_wholePart != 0.0f) {
        m_forces->m_used = true;
        force.m_x = 0.0f;
        force.m_y = 0.0f;
        force.m_z = -(car->m_body->m_core->m_mass * m_wholePart);
        force = back.Unk0x005b2e00(force);
        m_forces->m_forces[4] = force;
    }
    if (m_loosePart != 0.0f) {
        m_forces->m_used = true;
        force.m_x = 0.0f;
        force.m_y = 0.0f;
        force.m_z = 0.0f;
        for (int i = 0; i < car->m_wheelCount; i++) {
            float push;
            if (!car->m_wheels[i]->IsTouching()) {
                push = car->m_body->m_core->m_mass * m_loosePart;
            }
            else {
                push = car->m_wheels[i]->Share() * car->m_body->m_core->m_mass * m_touchingPart;
            }
            force.m_z = -push;
            force = back.Unk0x005b2e00(force);
            m_forces->m_forces[g_unk0x0060e378[i]] = force;
        }
    }
}
