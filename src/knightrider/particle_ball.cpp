// The ball around the particles of a system, and the one around their trails. CEffectParticle and CEffectParticleTrail
// are the game's names (from its RTTI); the others are ours.

#include "davi_array.h"

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVector3 operator-(const CUnkVector3& p_other) const
    {
        return CUnkVector3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkVector3 operator/(float p_by) const
    {
        float scale = g_unk0x0060e420 / p_by;
        return CUnkVector3(m_x * scale, m_y * scale, m_z * scale);
    }
    float Square() const { return m_x * m_x + m_y * m_y + m_z * m_z; }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkTriple3;
extern CUnkTriple3 g_unk0x0065ce60; // small_vectors.cpp: zero

struct CUnkBall {
    CUnkBall() {}

    CUnkVector3 m_centre; // 0x00
    float m_radius;       // 0x0c
};

// Only what is used here of the trail of particle_trail_points.cpp and of the particle of deleting_destructors.cpp.
class CEffectParticleTrail {
public:
    char m_unk0x00[0x24];
    CUnkBall m_ball; // 0x24
};

class CEffectParticle {
public:
    char m_unk0x00[0x14];
    CUnkVector3 m_place; // 0x14
    char m_unk0x20[0x8c - 0x20];
    CEffectParticleTrail* m_trail; // 0x8c: 0x004f2f70 makes it, when there are settings for it
};

// The places of a number of particles added up, and the size of the largest. Its other function is in
// leaf_methods_settings.cpp.
class CUnk0x004f4cd0 {
public:
    CUnkBall Unk0x004f4720(const DaviArray<CEffectParticle*>& p_particles) const;
    CUnkBall Unk0x004f4800(const DaviArray<CEffectParticle*>& p_particles) const;

    CUnkVector3 m_position; // 0x00: the sum
    float m_size;           // 0x0c
    float m_count;          // 0x10
};

// The ball around the average place, half as large again as the farthest particle needs. The separate centre and the one
// result at the end LIKELY only serve the match, here and in the next function.
// FUNCTION: KNIGHTRIDER 0x004f4720
CUnkBall CUnk0x004f4cd0::Unk0x004f4720(const DaviArray<CEffectParticle*>& p_particles) const
{
    CUnkBall ball;
    if (m_count > 0.0f) {
        CUnkVector3 centre = m_position / m_count;
        float farthest = 0.0f;
        for (int i = 0; i < p_particles.Count(); i++) {
            float square = (p_particles[i]->m_place - centre).Square();
            if (square > farthest) {
                farthest = square;
            }
        }
        ball.m_centre = centre;
        ball.m_radius = (static_cast<float>(sqrt(farthest)) + m_size) * 1.5f;
    }
    else {
        ball.m_centre = reinterpret_cast<const CUnkVector3&>(g_unk0x0065ce60);
        ball.m_radius = 0.0f;
    }
    return ball;
}

// The same for the trails of the particles, by the centres of their own balls; a particle can be without a trail.
// FUNCTION: KNIGHTRIDER 0x004f4800
CUnkBall CUnk0x004f4cd0::Unk0x004f4800(const DaviArray<CEffectParticle*>& p_particles) const
{
    CUnkBall ball;
    if (m_count > 0.0f) {
        CUnkVector3 centre = m_position / m_count;
        float farthest = 0.0f;
        for (int i = 0; i < p_particles.Count(); i++) {
            const CEffectParticleTrail* trail = p_particles[i]->m_trail;
            if (trail) {
                float square = (trail->m_ball.m_centre - centre).Square();
                if (square > farthest) {
                    farthest = square;
                }
            }
        }
        ball.m_centre = centre;
        ball.m_radius = (static_cast<float>(sqrt(farthest)) + m_size) * 1.5f;
    }
    else {
        ball.m_centre = reinterpret_cast<const CUnkVector3&>(g_unk0x0065ce60);
        ball.m_radius = 0.0f;
    }
    return ball;
}
