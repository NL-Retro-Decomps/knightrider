// The angle at which a wheel moves sideways, out of its speed. The names are ours.

#include <math.h>

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTurn {
    CUnkVector Unk0x005b2e00(const CUnkVector& p_point) const;
    CUnkTurn Unk0x005b3070() const;

    float m_entry[3][3]; // 0x00
};

class CUnkMovingPart {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual const CUnkTurn& Rotation();    // vtable+0x08
    virtual const CUnkVector& Velocity();  // vtable+0x0c
};

class CUnkSlipping {
public:
    float Unk0x004ce500(int p_wheel);

    char m_unk0x00[0xd8];
    CUnkMovingPart* m_wheels[4]; // 0xd8
    char m_unk0xe8[0x120 - 0xe8];
    float m_speed; // 0x120

    float Speed() const { return m_speed; }
};

// Does not match yet: one jump goes to the other way out.
// FUNCTION: KNIGHTRIDER 0x004ce500
float CUnkSlipping::Unk0x004ce500(int p_wheel)
{
    CUnkVector velocity(0.0f, 0.0f, 0.0f);
    velocity = m_wheels[p_wheel]->Velocity();
    CUnkTurn turn = m_wheels[p_wheel]->Rotation().Unk0x005b3070();
    CUnkVector local = turn.Unk0x005b2e00(velocity);
    if (m_speed != 0.0f && static_cast<float>(fabs(m_speed)) >= 0.009999999776482582f) {
        float angle = static_cast<float>(atan(local.m_x / Speed()));
        if (angle < 0.0f) {
            angle *= -1.0f;
        }
        return angle;
    }
    return 0.0f;
}
