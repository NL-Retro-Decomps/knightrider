// The force that helps KITT to steer: it pushes sideways and ahead, and not down, for its third number is 0. It is shared
// between two places, LIKELY the front and the back: the forces 1 and 7 lie between those of the wheels 0 and 1, and of
// the wheels 2 and 3 (0x0060e388: 0, 2, 6, 8). CKITTDownForceSystem is the game's name (from its RTTI), the others are
// ours.

#include <math.h>

float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp: keeps a value between two limits
extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTrail {
    CUnkVector m_forces[14]; // 0x00
    bool m_used;             // 0xa8
};

struct CUnkPushedCore {
    char m_unk0x00[0x20];
    float m_mass; // 0x20
};

struct CUnkPushedBody {
    char m_unk0x00[0x98];
    CUnkPushedCore* m_core; // 0x98
};

struct CUnkPushedVehicle {
    char m_unk0x00[0xdc];
    float m_unk0xdc; // 0xdc
    char m_unk0xe0[0x3b4 - 0xe0];
    int m_mode; // 0x3b4
};

struct CUnkPushedCar {
    float Speed() const { return m_speed; }
    float TopSpeed() const { return m_topSpeed; }

    char m_unk0x00[0x0c];
    CUnkPushedBody* m_body; // 0x0c
    char m_unk0x10[0x30 - 0x10];
    CUnkPushedVehicle* m_vehicle; // 0x30
    char m_unk0x34[0x120 - 0x34];
    float m_speed;    // 0x120
    float m_topSpeed; // 0x124
    char m_unk0x128[0x15c - 0x128];
    float m_steering; // 0x15c
};

class CKITTDownForceSystem {
public:
    virtual void V00();
    void Unk0x00428060();

    CUnkPushedCar* m_car; // 0x04
    CUnkTrail* m_forces;  // 0x08
    char m_unk0x0c[0x30 - 0x0c];
    // The constructor (force_systems.cpp) sets these to 0 as whole numbers; here they are read as floats.
    float m_strength;  // 0x30
    float m_steerPart; // 0x34
    float m_backPart;  // 0x38: how much of it goes to the second place, LIKELY the back
    float m_aheadPart; // 0x3c: how much of each part works along the second axis, always ahead
};

// Does not match yet: the last 1.0 is written as a literal here, and the original reads the constant at 0x0060e420 there.
// With the name of that constant the compiler moves the load below two stores. The instructions are the same otherwise.
// The factor 3.6 makes kilometres per hour of metres per second.
// FUNCTION: KNIGHTRIDER 0x00428060
void CKITTDownForceSystem::Unk0x00428060()
{
    if (m_strength != 0.0f) {
        CUnkPushedCar* car = m_car;
        if (!car->m_vehicle->m_mode) {
            float speed = car->Speed() * 3.6f;
            if (speed > 0.0f) {
                float factor = Unk0x004cbad0(speed / car->TopSpeed(), 0.0f, 1.0f);
                float steering = car->m_steering;
                float turn = Unk0x004cbad0(steering, -0.3f, 0.3f) * m_steerPart;
                CUnkVector force;
                force.m_z = 0.0f;
                CUnkPushedCar* pushed = m_car; // the same car; the original reads it again
                float unk0xdc = pushed->m_vehicle->m_unk0xdc;
                m_forces->m_used = true;
                float weight = pushed->m_body->m_core->m_mass;
                weight *= unk0xdc;
                float push = turn * weight * factor * m_strength;
                float front = (g_unk0x0060e420 - m_backPart) * push;
                float back = push * m_backPart;
                force.m_x = (g_unk0x0060e420 - m_aheadPart) * front;
                force.m_y = static_cast<float>(fabs(front * m_aheadPart));
                m_forces->m_forces[1] = force;
                force.m_x = (1.0f - m_aheadPart) * back;
                force.m_y = static_cast<float>(fabs(back * m_aheadPart));
                m_forces->m_forces[7] = force;
            }
        }
    }
}
