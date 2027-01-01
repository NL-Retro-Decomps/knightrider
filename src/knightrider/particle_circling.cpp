// The animation "CIRCULAR" of a particle: it circles around the line along which it moves.
// CEffectParticle and CEffectParticleSystemSettings are the game's names (from its RTTI); members, functions and the other
// names are ours.

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

class CLeaf0x004023f0 {
public:
    float Unk0x004023f0(); // leaf_getters_100c.cpp: the length
};

struct CUnkPoint3 {
    CUnkPoint3 Unk0x004034c0(float p_divisor) const; // small_arrays.cpp: divides by a number

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTriple3 {
    CUnkTriple3() {}

    CUnkTriple3 Unk0x0047a1a0(const CUnkTriple3& p_other) const; // small_vectors.cpp: the sum
    float Length() { return reinterpret_cast<CLeaf0x004023f0*>(this)->Unk0x004023f0(); }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

CUnkTriple3 Unk0x00488920(float p_scale, const CUnkTriple3& p_vector); // small_vectors.cpp: the product

// The same three numbers, with the constructor that the original calls (tiny_methods.cpp).
struct CUnkThree : public CUnkTriple3 {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0
};

extern CUnkPoint3 g_unk0x0065c930; // scene_environment_effect.cpp: along x
extern CUnkPoint3 g_unk0x0065ce50; // scene_environment_effect.cpp: along z

struct CUnkTrailPoint;
extern CUnkTrailPoint g_unk0x0065cb00; // sibling_shapes.cpp: along y

float Unk0x004de9a0(float p_from, float p_to); // driver_settings.cpp: any number between the two

// __forceinline for the match: without it the compiler leaves one of them as a call. LIKELY the sum and the product are the
// operators of which the original calls 0x0047a1a0 and 0x00488920 at the end of 0x004f3440, where it put no more in place.
__forceinline CUnkTriple3 Sum(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
{
    return CUnkThree(p_a.m_x + p_b.m_x, p_a.m_y + p_b.m_y, p_a.m_z + p_b.m_z);
}

__forceinline CUnkTriple3 Difference(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
{
    return CUnkThree(p_a.m_x - p_b.m_x, p_a.m_y - p_b.m_y, p_a.m_z - p_b.m_z);
}

__forceinline CUnkTriple3 Times(float p_scale, const CUnkTriple3& p_vector)
{
    return CUnkThree(p_vector.m_x * p_scale, p_vector.m_y * p_scale, p_vector.m_z * p_scale);
}

// Makes the length one; a vector of almost nothing becomes zero.
inline void Normalise(CUnkTriple3& p_way)
{
    float length = p_way.Length();
    if (length > 0.000001f) {
        float scale = g_unk0x0060e420 / length;
        p_way.m_x *= scale;
        p_way.m_y *= scale;
        p_way.m_z *= scale;
    }
    else {
        p_way.m_x = 0.0f;
        p_way.m_y = 0.0f;
        p_way.m_z = 0.0f;
    }
}

// A direction that is at right angles to both, or zero when they lie along one line; as in scene_environment_effect.cpp.
inline CUnkTriple3 UnitCross(const CUnkTriple3& p_first, const CUnkTriple3& p_second)
{
    // Loaded first: found by trying, as in shadow_map_drawing.cpp, and LIKELY not the original's. It gives the order of the
    // factors in the first number.
    float y = p_first.m_y;
    float z = p_first.m_z;
    CUnkThree cross(y * p_second.m_z - z * p_second.m_y,
        p_first.m_z * p_second.m_x - p_first.m_x * p_second.m_z,
        p_first.m_x * p_second.m_y - p_first.m_y * p_second.m_x);
    float length = cross.Length();
    if (length > 0.000001f) {
        return reinterpret_cast<const CUnkTriple3&>(
            static_cast<const CUnkPoint3&>(reinterpret_cast<const CUnkPoint3&>(cross).Unk0x004034c0(length)));
    }
    return CUnkThree(0.0f, 0.0f, 0.0f);
}

// What lies a part of the way between the value at the start and that at the end.
inline float Blend(float p_part, float p_start, float p_end)
{
    return (g_unk0x0060e420 - p_part) * p_start + p_part * p_end;
}

struct CUnkFrameClock {
    float Elapsed() const { return m_elapsed; }

    float m_time;    // 0x00
    float m_elapsed; // 0x04
};

class CEffectParticleSystemSettings {
public:
    char m_unk0x00[0x78];
    float m_timeMin; // 0x78: CONFIRMED, "AnimationTimeDelayIntervalMin" (0x004f6a00, particle_animation_settings.cpp)
    float m_timeMax; // 0x7c: CONFIRMED, "AnimationTimeDelayIntervalMax" (the same)
};

struct CUnkVector3;

// The other members are in particle_effect_stepping.cpp. CONFIRMED: 0x004f2f70, which starts a particle, fills in the
// speeds and the radii. They are the settings "AnimationStartSpeed", "AnimationEndSpeed", "AnimationStartRadius" and
// "AnimationEndRadius", times any number within the variation of the settings.
class CEffectParticle {
public:
    void Unk0x004f3440(
        CUnkVector3* p_velocity, const CUnkFrameClock* p_step, const CEffectParticleSystemSettings* p_settings);

    char m_unk0x00[0x44];
    CUnkTriple3 m_offset; // 0x44: 0x004f3b70 adds it to its place
    float m_startSpeed;   // 0x50: how fast the angle changes
    float m_endSpeed;     // 0x54
    float m_startRadius;  // 0x58
    float m_endRadius;    // 0x5c
    float m_angle;        // 0x60: where on the circle it is, or where its present stretch began
    float m_duration;     // 0x64: of the present stretch; zero when it follows the circle itself
    float m_left;         // 0x68: what is left of that time; 0x004f2f70 starts with zero
    float m_nextAngle;    // 0x6c: where the present stretch ends
    float m_age;          // 0x70
    float m_life;         // 0x74: the age that it gets
};

// Works out the offset of a particle that circles around its way. The speed and the radius go from their start to their
// end with its age. Without a duration it follows the circle. With one, it goes in straight stretches between two points
// of the circle; for each new stretch the settings give a new duration, between the smallest and the largest.
// The circle lies square to the way. For its first direction the way is crossed with a unit vector: along y when x or z of
// the way is larger than its y, otherwise along x when y is larger than x, otherwise along z when x and y are larger than
// z. When all three are as large, also for a particle that stands still, z becomes the way and y the first direction.
// Found by trying: that the angle is read from the member for both the sine and the cosine in the last part, and that the
// cosine of m_angle times the radius has a name of its own (across) where the other products have none.
// FUNCTION: KNIGHTRIDER 0x004f3440
void CEffectParticle::Unk0x004f3440(
    CUnkVector3* p_velocity, const CUnkFrameClock* p_step, const CEffectParticleSystemSettings* p_settings)
{
    CUnkTriple3 way = reinterpret_cast<const CUnkTriple3&>(*p_velocity);
    Normalise(way);
    CUnkTriple3 side;
    CUnkTriple3 size = way;
    size.m_x = fabsf(size.m_x);
    size.m_y = fabsf(size.m_y);
    size.m_z = fabsf(size.m_z);
    if (size.m_x <= size.m_y && size.m_z <= size.m_y) {
        if (size.m_z <= size.m_x && size.m_y <= size.m_x) {
            if (size.m_y <= size.m_z && size.m_x <= size.m_z) {
                way = reinterpret_cast<const CUnkTriple3&>(g_unk0x0065ce50);
                side = reinterpret_cast<const CUnkTriple3&>(g_unk0x0065cb00);
            }
            else {
                side = UnitCross(way, reinterpret_cast<const CUnkTriple3&>(g_unk0x0065ce50));
            }
        }
        else {
            side = UnitCross(way, reinterpret_cast<const CUnkTriple3&>(g_unk0x0065c930));
        }
    }
    else {
        side = UnitCross(way, reinterpret_cast<const CUnkTriple3&>(g_unk0x0065cb00));
    }
    CUnkTriple3 up = UnitCross(way, side);
    float part = m_age / m_life;
    float radius = Blend(part, m_startRadius, m_endRadius);
    float speed = Blend(part, m_startSpeed, m_endSpeed);
    if (m_duration > 0.0f) {
        m_left -= p_step->Elapsed();
        if (m_left < 0.0f) {
            float time = Unk0x004de9a0(p_settings->m_timeMin, p_settings->m_timeMax);
            m_angle = m_nextAngle;
            m_nextAngle += time * speed;
            m_duration = time;
            m_left = time;
        }
        CUnkTriple3 to = Sum(Times(sinf(m_nextAngle) * radius, side), Times(cosf(m_nextAngle) * radius, up));
        float across = cosf(m_angle) * radius;
        CUnkTriple3 from = Sum(Times(sinf(m_angle) * radius, side), Times(across, up));
        m_offset = Sum(Times(g_unk0x0060e420 - m_left / m_duration, Difference(to, from)), from);
    }
    else {
        m_angle += speed * p_step->Elapsed();
        m_offset = Unk0x00488920(sinf(m_angle) * radius, side)
                       .Unk0x0047a1a0(Unk0x00488920(cosf(m_angle) * radius, up));
    }
}
