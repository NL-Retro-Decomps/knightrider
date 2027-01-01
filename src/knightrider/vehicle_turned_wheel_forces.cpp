// The force that presses KITT on the road, as a whole and at each wheel. CKITTDownForceSystem is the game's name (from its
// RTTI), the others are ours.

#include "wheel_forces.h"

class CKITTDownForceSystem {
public:
    virtual void V00();
    void Unk0x00427ea0(void* p_unk);

    CUnkForcedVehicle* m_car; // 0x04
    CUnkTrail* m_forces;      // 0x08
    char m_unk0x0c[0x1c - 0x0c];
    float m_wholePart;    // 0x1c
    float m_loosePart;    // 0x20
    float m_touchingPart; // 0x24
};

extern const int g_unk0x0060e388[4]; // vehicle_turned_forces.cpp: which of the forces belongs to each wheel

// Presses the vehicle down as a whole and at each wheel, with parts of its weight. Only the force on the whole is turned;
// those of the wheels are not, unlike in 0x004274e0. m_touchingPart does nothing when m_loosePart is 0.
// FUNCTION: KNIGHTRIDER 0x00427ea0
void CKITTDownForceSystem::Unk0x00427ea0(void* p_unk)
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
            if (!car->m_wheels[i]->IsTouching()) {
                force.m_z = -(car->m_body->m_core->m_mass * m_loosePart);
            }
            else {
                force.m_z = -(car->m_wheels[i]->Share() * car->m_body->m_core->m_mass * m_touchingPart);
            }
            m_forces->m_forces[g_unk0x0060e388[i]] = force;
        }
    }
}
