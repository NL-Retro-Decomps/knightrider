// Where a particle starts and which way it goes. CEffectParticleLaunchPadSettings is the game's name (from its RTTI),
// the others are ours.

#include "launch_pad_settings.h"

#include <math.h>

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVector3 operator*(float p_scale) const { return CUnkVector3(m_x * p_scale, m_y * p_scale, m_z * p_scale); }
    void operator+=(const CUnkVector3& p_other)
    {
        m_x += p_other.m_x;
        m_y += p_other.m_y;
        m_z += p_other.m_z;
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

float Unk0x004de9a0(float p_from, float p_to); // driver_settings.cpp: any number between the two

struct CUnkTurn {
    CUnkVector3 Unk0x005b2e00(const CUnkVector3& p_point) const; // the engine's: turns a point

    float m_entry[3][3];
};

class CUnkScaledPlace {
public:
    CUnkTurn m_turn;     // 0x00
    CUnkVector3 m_place; // 0x24
    float m_scale;       // 0x30
};

// Does not match yet: the stack frame of the original is 0x18 bytes larger, 0x4c against 0x34, so the results of the two
// turns lie 0x18 bytes higher in it, and so do the arguments. The instructions are the same.
// The direction lies between two angles from the z axis and two around it, which count from the x axis; the place is
// some way along it.
// FUNCTION: KNIGHTRIDER 0x004f1070
void CEffectParticleLaunchPadSettings::Unk0x004f1070(
    const CUnkScaledPlace* p_pad, CUnkVector3* p_place, CUnkVector3* p_speed)
{
    float fromZ = Unk0x004de9a0(m_minZ, m_maxZ);
    float around = Unk0x004de9a0(m_minY, m_maxY);
    CUnkVector3 place = p_pad->m_place;
    float flat = static_cast<float>(sin(fromZ));
    CUnkVector3 direction;
    direction.m_z = static_cast<float>(cos(fromZ));
    direction.m_x = static_cast<float>(cos(around)) * flat;
    direction.m_y = static_cast<float>(sin(around)) * flat;
    float radius = Unk0x004de9a0(m_minRadius, m_maxRadius);
    if (radius != 0.0f) {
        place += p_pad->m_turn.Unk0x005b2e00(direction * radius);
    }
    *p_place = place;
    *p_speed = p_pad->m_turn.Unk0x005b2e00(direction);
}
