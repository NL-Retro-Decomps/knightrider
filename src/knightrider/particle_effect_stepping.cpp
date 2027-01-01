// The step of one particle of an effect: it falls, moves, turns to where it goes and takes its trail along.
// CEffectParticle, CEffectParticleTrail, CEffectParticleTrailSettings and CEffectParticleSystemSettings are the game's
// names (from its RTTI); members, functions and the other names are ours.

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkFrameClock {
    float Elapsed() const { return m_elapsed; }

    float m_time;    // 0x00
    float m_elapsed; // 0x04
};

class CUnkFrameStepper {
public:
    void Unk0x004f9dd0(const CUnkFrameClock& p_clock); // frame_stepper.cpp
};

class CUnkTrailStep {
public:
    void Unk0x004f7dd0(int p_time, int p_unk); // medium_passers.cpp
};

// Three numbers, with the constructor that the original calls (tiny_methods.cpp).
struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0

    float m_a; // 0x00
    float m_b; // 0x04
    float m_c; // 0x08
};

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVector3 operator+(const CUnkVector3& p_other) const
    {
        return CUnkVector3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkVector3 operator-(const CUnkVector3& p_other) const
    {
        return CUnkVector3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkVector3 operator*(float p_scale) const
    {
        return CUnkVector3(m_x * p_scale, m_y * p_scale, m_z * p_scale);
    }
    void operator+=(const CUnkVector3& p_other)
    {
        m_x += p_other.m_x;
        m_y += p_other.m_y;
        m_z += p_other.m_z;
    }
    void operator/=(float p_by)
    {
        float scale = g_unk0x0060e420 / p_by;
        m_x *= scale;
        m_y *= scale;
        m_z *= scale;
    }
    // The two doubles are as in audible_vehicle_collision.cpp: only so are both numbers loaded before the squares. The
    // brackets were found by trying: without them, or with the square of x as the last one, 0x004f3b70 does not match.
    float Length() const
    {
        double y = m_y;
        double z = m_z;
        return static_cast<float>(sqrt(m_x * m_x + (y * y + z * z)));
    }

    float m_x;
    float m_y;
    float m_z;
};

// The difference, made by the constructor of another class.
inline CUnkThree DifferenceMade(const CUnkVector3& p_first, const CUnkVector3& p_second)
{
    return CUnkThree(p_first.m_x - p_second.m_x, p_first.m_y - p_second.m_y, p_first.m_z - p_second.m_z);
}

class CEffectParticleTrailSettings {
public:
    char m_unk0x00[0x30];
    float m_distance; // 0x30: CONFIRMED, "DistanceToParticle" (0x004f7b60, effect_settings.cpp)
};

class CEffectParticleSystemSettings {
public:
    char m_unk0x00[0x30];
    CEffectParticleTrailSettings* m_trail; // 0x30: CONFIRMED, 0x004f2f70 makes the trail with it (0x004f33f2)
    char m_unk0x34[0x5c - 0x34];
    float m_gravity; // 0x5c: CONFIRMED, "Gravity" (0x004f6ca0, effect_settings.cpp)
    char m_unk0x60[0x74 - 0x60];
    int m_animation; // 0x74: CONFIRMED, "Animation" (0x004f6a00): 0 for NONE, 1 for CIRCULAR (0x004f63b0)
};

class CEffectParticleTrail;

class CEffectParticle {
public:
    void Unk0x004f3b70(const CUnkFrameClock* p_step, const CEffectParticleSystemSettings* p_settings);
    void Unk0x004f3440(
        CUnkVector3* p_velocity, const CUnkFrameClock* p_step, const CEffectParticleSystemSettings* p_settings);

    char m_unk0x00[0x08];
    CUnkVector3 m_unk0x08; // 0x08: the direction it goes in
    CUnkVector3 m_place;   // 0x14
    CUnkVector3 m_unk0x20; // 0x20: the end behind it
    CUnkVector3 m_unk0x2c; // 0x2c: the velocity
    CUnkVector3 m_unk0x38; // 0x38: its place without the offset: where it was launched, plus the way it went
    CUnkVector3 m_unk0x44; // 0x44: the offset, which is added to that
    char m_unk0x50[0x70 - 0x50];
    float m_unk0x70;               // 0x70: its age
    float m_unk0x74;               // 0x74: the age that it gets
    char m_unk0x78[0x7c - 0x78];
    float m_unk0x7c;               // 0x7c: the size at the start
    float m_unk0x80;               // 0x80: and at the end
    CUnkFrameStepper* m_unk0x84;   // 0x84
    CUnkFrameStepper* m_unk0x88;   // 0x88
    CEffectParticleTrail* m_trail; // 0x8c: 0x004f2f70 makes it, when there are settings for it
};

// What the comments above say of the members without a name is STRONGLY SUPPORTED by this function and by 0x004f2f70, which
// starts a particle: it lets the launch pad fill in 0x38 and 0x2c as the place and the velocity (0x004f1dc0), and sets the
// offset at 0x44 to zero (g_unk0x0065ce60). After that 0x004f3440 changes the offset
// (particle_circling.cpp).
// FUNCTION: KNIGHTRIDER 0x004f3b70
void CEffectParticle::Unk0x004f3b70(const CUnkFrameClock* p_step, const CEffectParticleSystemSettings* p_settings)
{
    m_unk0x70 += p_step->Elapsed();
    m_unk0x2c.m_z -= p_step->Elapsed() * p_settings->m_gravity;
    if (p_settings->m_animation == 1) {
        Unk0x004f3440(&m_unk0x2c, p_step, p_settings);
    }
    m_unk0x38 += m_unk0x2c * p_step->m_elapsed;
    CUnkVector3 before = m_place;
    m_place = m_unk0x38 + m_unk0x44;
    CUnkVector3 direction = reinterpret_cast<const CUnkVector3&>(
        static_cast<const CUnkThree&>(DifferenceMade(m_place, before)));
    if (p_step->m_elapsed > 0.0f) {
        direction /= p_step->m_elapsed;
    }
    float length = direction.Length();
    if (length > 0.0f) {
        direction /= length;
        m_unk0x08 = direction;
    }
    m_unk0x84->Unk0x004f9dd0(*p_step);
    m_unk0x88->Unk0x004f9dd0(*p_step);
    if (m_trail) {
        float part = m_unk0x70 / m_unk0x74;
        float size = (g_unk0x0060e420 - part) * m_unk0x7c + part * m_unk0x80;
        m_unk0x20 = m_place - m_unk0x08 * (size * p_settings->m_trail->m_distance * 0.5f);
        reinterpret_cast<CUnkTrailStep*>(m_trail)->Unk0x004f7dd0(
            reinterpret_cast<int>(this), reinterpret_cast<int>(p_step));
    }
}
