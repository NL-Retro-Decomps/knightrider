// Traction control: wheels that slip get less of the drive, wheels that do not slip get what is left over.
// CTCSDriveSystemStrategy is the game's name (from its RTTI), the others are ours.

#include "vehicle_controller_strategy.h"

extern const float g_unk0x0060e420; // 1

// One value for each wheel.
struct CUnkWheelValues {
    float Get(int p_wheel) const { return m_values[p_wheel]; }
    void Set(int p_wheel, float p_value) { m_values[p_wheel] = p_value; }

    float m_values[4];
};

// FUNCTION: KNIGHTRIDER 0x0050a0a0
void CTCSDriveSystemStrategy::Unk0x04(int p_unk)
{
    CUnkImpact& impact = m_controller->m_holder->m_car->m_impact;
    float left = 0.0f;
    int steady = 0;
    m_active = false;
    CUnkWheelValues given;
    float slips[4];
    int i;
    for (i = 0; i < 4; i++) {
        given.Set(i, impact.Share(i));
        slips[i] = m_controller->m_holder->m_car->m_wheels[i].m_slip;
        if (slips[i] <= 0.0f) {
            slips[i] = 0.0f;
            steady++;
        }
        if (!m_active && slips[i] > 0.25f) {
            m_active = true;
        }
        float part = g_unk0x0060e420 - slips[i];
        if (part < 0.125f) {
            part = 0.125f;
        }
        part *= given.Get(i);
        given.Set(i, part);
        left += impact.Share(i) - part;
    }
    if (steady > 0) {
        left /= steady;
        for (i = 0; i < 4; i++) {
            if (slips[i] <= 0.0f) {
                given.m_values[i] += left;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        impact.SetShare(i, given.Get(i));
    }
}
