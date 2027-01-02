// Starting one particle of an effect. CEffectParticle, CEffectParticleTrail, CEffectParticleTrailSettings,
// CEffectParticleSystemSettings, CEffectColorJitterState and CEffectTextureJitterState are the game's names (from its
// RTTI); members, functions and the other names are ours.

// The original has the deleting of a colour state in place once and calls it twice.
#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

#include <math.h>

float Unk0x004de9a0(float p_from, float p_to); // driver_settings.cpp: any number between the two

// Three numbers, with the constructor that the original calls (tiny_methods.cpp).
struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0

    float m_a; // 0x00
    float m_b; // 0x04
    float m_c; // 0x08
};

struct CUnkVector3 {
    void operator/=(float p_by)
    {
        float scale = 1.0f / p_by;
        m_x *= scale;
        m_y *= scale;
        m_z *= scale;
    }
    float Length() const
    {
        return static_cast<float>(sqrt(m_x * m_x + m_y * m_y + m_z * m_z));
    }

    float m_x;
    float m_y;
    float m_z;
};

inline CUnkThree Sum(const CUnkVector3& p_first, const CUnkVector3& p_second)
{
    return CUnkThree(p_first.m_x + p_second.m_x, p_first.m_y + p_second.m_y, p_first.m_z + p_second.m_z);
}

inline CUnkThree Difference(const CUnkVector3& p_first, const CUnkVector3& p_second)
{
    return CUnkThree(p_first.m_x - p_second.m_x, p_first.m_y - p_second.m_y, p_first.m_z - p_second.m_z);
}

inline CUnkThree Times(const CUnkVector3& p_vector, float p_scale)
{
    return CUnkThree(p_vector.m_x * p_scale, p_vector.m_y * p_scale, p_vector.m_z * p_scale);
}

inline const CUnkVector3& AsVector(const CUnkThree& p_numbers)
{
    return reinterpret_cast<const CUnkVector3&>(p_numbers);
}

struct CUnkTriple3;
struct CUnkPoint3;
extern CUnkTriple3 g_unk0x0065ce60; // small_vectors.cpp: zero
extern CUnkPoint3 g_unk0x0065ce50;  // scene_environment_effect.cpp: along z

inline const float& Larger(const float& p_first, const float& p_second)
{
    return p_first < p_second ? p_second : p_first;
}

class CLeaf0x004eed90 {
public:
    void Unk0x004eed90(); // leaf_getters_50.cpp: one user more
};

class CLeaf0x004eeda0 {
public:
    void Unk0x004eeda0(); // leaf_getters_50.cpp: one user less
};

struct CUnkJitterRange {
    char m_unk0x00[0x18];
    int m_count; // 0x18
};

// The two states are in leaf_methods_three.cpp.
class CEffectColorJitterState : public CDaviRC {
public:
    CEffectColorJitterState(CDaviRC* p_settings); // 0x004eece0
    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    CEffectColorJitterState* Unk0x004eedb0(); // a copy
    void Use() { reinterpret_cast<CLeaf0x004eed90*>(this)->Unk0x004eed90(); }
    void Leave() { reinterpret_cast<CLeaf0x004eeda0*>(this)->Unk0x004eeda0(); }
    void SetColour(short p_colour)
    {
        if (m_range && p_colour >= 0 && p_colour < m_range->m_count) {
            m_colour = p_colour;
        }
    }

    char m_unk0x08[0x14 - 0x08];
    short m_colour; // 0x14
    char m_unk0x16[0x1c - 0x16];
    CUnkJitterRange* m_range; // 0x1c
};

class CEffectTextureJitterState : public CDaviRC {
public:
    CEffectTextureJitterState(CDaviRC* p_settings); // 0x004f9cd0
    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void Use() { reinterpret_cast<CLeaf0x004eed90*>(this)->Unk0x004eed90(); }
    void Leave() { reinterpret_cast<CLeaf0x004eeda0*>(this)->Unk0x004eeda0(); }

    char m_unk0x08[0x20 - 0x08];
};

class CEffectParticleTrailSettings {
public:
    char m_unk0x00[0x30];
    float m_distance; // 0x30: CONFIRMED, "DistanceToParticle" (0x004f7b60, effect_settings.cpp)
};

class CEffectParticleTrail : public CDaviRC {
public:
    CEffectParticleTrail(CEffectParticleTrailSettings* p_settings); // particle_trail_points.cpp
    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    char m_unk0x08[0x34 - 0x08];
};

class CEffectParticleSystemSettings {
public:
    char m_unk0x00[0x28];
    CDaviRC* m_colourJitter;               // 0x28
    CDaviRC* m_textureJitter;              // 0x2c
    CEffectParticleTrailSettings* m_trail; // 0x30
    char m_unk0x34[0x38 - 0x34];
    int m_colourFrom; // 0x38: what it takes of the colour of the particle that launches it: 1 the number, 2 all
    float m_unk0x3c;  // 0x3c
    float m_unk0x40;  // 0x40
    float m_unk0x44;  // 0x44
    float m_unk0x48;  // 0x48
    float m_unk0x4c;  // 0x4c
    float m_unk0x50;  // 0x50
    char m_unk0x54[0x78 - 0x54];
    float m_unk0x78; // 0x78
    float m_unk0x7c; // 0x7c
    float m_unk0x80; // 0x80
    float m_unk0x84; // 0x84
    float m_unk0x88; // 0x88
    float m_unk0x8c; // 0x8c
    float m_unk0x90; // 0x90
    float m_unk0x94; // 0x94
    float m_unk0x98; // 0x98
    float m_unk0x9c; // 0x9c
};

class CEffectParticle;

// What launches particles.
class CUnkLaunchPad {
public:
    virtual ~CUnkLaunchPad();
    virtual void Unk0x04();
    virtual void Launch(
        CUnkVector3* p_place, CUnkVector3* p_velocity, const CEffectParticleSystemSettings* p_settings); // vtable+0x08
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual CEffectParticle* Source(); // vtable+0x14: the particle that it is at, when it is at one
};

// The counting of a CDaviRC, with the deleting in place.
class CUnkInPlace {
public:
    virtual ~CUnkInPlace();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

template <class T>
static __forceinline void TakeInPlace(CDaviRCPtr<T>& p_pointer, T* p_object)
{
    if (p_object) {
        p_object->AddRef();
    }
    if (p_pointer.Get()) {
        reinterpret_cast<CUnkInPlace*>(p_pointer.Get())->Release();
    }
    *reinterpret_cast<T**>(&p_pointer) = p_object;
}

// The other members are in particle_effect_stepping.cpp and particle_circling.cpp.
class CEffectParticle {
public:
    void Unk0x004f2f70(int p_first, int p_second);

    char m_unk0x00[0x08];
    CUnkVector3 m_direction; // 0x08
    CUnkVector3 m_place;     // 0x14
    CUnkVector3 m_end;       // 0x20: the end behind it
    CUnkVector3 m_velocity;  // 0x2c
    CUnkVector3 m_launched;  // 0x38
    CUnkVector3 m_offset;    // 0x44
    float m_startSpeed;      // 0x50
    float m_endSpeed;        // 0x54
    float m_startRadius;     // 0x58
    float m_endRadius;       // 0x5c
    float m_angle;           // 0x60
    float m_duration;        // 0x64
    float m_left;            // 0x68
    float m_unk0x6c;         // 0x6c: starts as the same angle
    float m_age;             // 0x70
    float m_life;            // 0x74
    float m_radius;          // 0x78: of a ball around a cube with sides of twice the largest size
    float m_startSize;       // 0x7c
    float m_endSize;         // 0x80
    CDaviRCPtr<CEffectColorJitterState> m_colour;    // 0x84
    CDaviRCPtr<CEffectTextureJitterState> m_texture; // 0x88
    CDaviRCPtr<CEffectParticleTrail> m_trail;        // 0x8c
};

// Starts it: rolls its life, size and movement, lets the launch pad give it a place and a velocity, and makes its colour,
// its picture and, when there are settings for that, its trail. Does not match yet: the registers of the trail's
// settings, and one multiplication that the original pops.
// FUNCTION: KNIGHTRIDER 0x004f2f70
void CEffectParticle::Unk0x004f2f70(int p_first, int p_second)
{
    const CEffectParticleSystemSettings* settings = reinterpret_cast<const CEffectParticleSystemSettings*>(p_first);
    CUnkLaunchPad* pad = reinterpret_cast<CUnkLaunchPad*>(p_second);
    m_age = 0.0f;
    m_life = Unk0x004de9a0(settings->m_unk0x4c, settings->m_unk0x50);
    float scale = Unk0x004de9a0(settings->m_unk0x44, settings->m_unk0x48);
    m_startSize = scale * settings->m_unk0x3c;
    m_endSize = scale * settings->m_unk0x40;
    const float& largest = Larger(m_endSize, m_startSize);
    m_radius = static_cast<float>(sqrt(largest * largest * 3.0f));
    pad->Launch(&m_launched, &m_velocity, settings);
    m_offset = reinterpret_cast<const CUnkVector3&>(g_unk0x0065ce60);
    m_unk0x6c = m_angle = Unk0x004de9a0(0.0f, 6.2831855f);
    m_duration = Unk0x004de9a0(settings->m_unk0x78, settings->m_unk0x7c);
    m_left = 0.0f;
    float speed = Unk0x004de9a0(settings->m_unk0x88, settings->m_unk0x8c);
    m_startSpeed = speed * settings->m_unk0x80;
    m_endSpeed = speed * settings->m_unk0x84;
    float radius = Unk0x004de9a0(settings->m_unk0x98, settings->m_unk0x9c);
    m_startRadius = radius * settings->m_unk0x90;
    m_endRadius = radius * settings->m_unk0x94;
    m_place = AsVector(Sum(m_offset, m_launched));
    m_direction = m_velocity;
    float length = m_direction.Length();
    if (length < 0.0001f) {
        m_direction = reinterpret_cast<const CUnkVector3&>(g_unk0x0065ce50);
    }
    else {
        m_direction /= length;
    }
    float distance = settings->m_trail ? settings->m_trail->m_distance : 1.0f;
    float part = m_age / m_life;
    float size = (1.0f - part) * m_startSize + part * m_endSize;
    m_end = AsVector(Difference(m_place, AsVector(Times(m_direction, size * distance * 0.5f))));

    CEffectParticle* source = pad->Source();
    int from = settings->m_colourFrom;
    if (!source) {
        from = 0;
    }
    switch (from) {
    case 2:
        if (m_colour.Get()) {
            m_colour->Leave();
        }
        TakeInPlace(m_colour, source->m_colour->Unk0x004eedb0());
        m_colour->Use();
        break;
    case 1: {
        if (m_colour.Get()) {
            m_colour->Leave();
        }
        m_colour = new CEffectColorJitterState(settings->m_colourJitter);
        m_colour->Use();
        short colour = source->m_colour->m_colour;
        m_colour->SetColour(colour);
        break;
    }
    case 0:
        goto fresh;
    default:
    fresh:
        if (m_colour.Get()) {
            m_colour->Leave();
        }
        m_colour = new CEffectColorJitterState(settings->m_colourJitter);
        m_colour->Use();
        break;
    }
    if (m_texture.Get()) {
        m_texture->Leave();
    }
    TakeInPlace(m_texture, new CEffectTextureJitterState(settings->m_textureJitter));
    m_texture->Use();
    if (settings->m_trail) {
        TakeInPlace(m_trail, new CEffectParticleTrail(settings->m_trail));
    }
}
