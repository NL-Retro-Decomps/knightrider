// Making the trail of a particle, and which of its points it can do without. CEffectParticleTrail,
// CEffectParticleTrailSettings and CEffectTextureJitterState are the game's names (from its RTTI); the others are ours.

#include "davi_array.h"
#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVector3 operator-(const CUnkVector3& p_other) const
    {
        return CUnkVector3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    float Dot(const CUnkVector3& p_other) const { return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z; }
    float Square() const { return m_x * m_x + m_y * m_y + m_z * m_z; }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkTriple3;
extern CUnkTriple3 g_unk0x0065ce60; // small_vectors.cpp: zero

struct CUnkBall {
    CUnkBall(const CUnkVector3& p_centre, float p_radius) : m_centre(p_centre), m_radius(p_radius) {}

    CUnkVector3 m_centre; // 0x00
    float m_radius;       // 0x0c
};

struct CUnkTrailPoint {
    CUnkTrailPoint(float p_life, const CUnkVector3& p_place) : m_life(p_life), m_place(p_place) {}
    void operator=(const CUnkTrailPoint& p_other)
    {
        m_life = p_other.m_life;
        m_place = p_other.m_place;
    }

    float m_life;        // 0x00: 0x004f7e00 lowers it and drops the points that have none left
    CUnkVector3 m_place; // 0x04
};

// The linker kept the growing of a row under this type of item (leaf_methods_three.cpp).
struct CUnkFourWords;

template <>
class DaviArray<CUnkFourWords> {
public:
    void Reserve(int p_capacity);
};

struct CUnkQuad;
CUnkQuad* Unk0x004fb660(const CUnkQuad* p_first, const CUnkQuad* p_last, CUnkQuad* p_to); // small_vectors.cpp: copies

// As DaviArray, with the making of room in place. It has no destructor here: that of the trail (0x004f7d30) is in
// base_state_and_trail.cpp.
struct CUnkPointRow {
    CUnkPointRow() : m_items(0), m_count(0), m_capacity(0) {}

    void Reserve(int p_capacity)
    {
        if (m_capacity < p_capacity) {
            CUnkTrailPoint* items = (CUnkTrailPoint*) operator new(p_capacity * sizeof(CUnkTrailPoint));
            Unk0x004fb660(reinterpret_cast<CUnkQuad*>(m_items), reinterpret_cast<CUnkQuad*>(m_items + m_count),
                reinterpret_cast<CUnkQuad*>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = p_capacity;
        }
    }

    void Add(const CUnkTrailPoint& p_point)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x7ffffff) {
                capacity = 0x7ffffff;
            }
            reinterpret_cast<DaviArray<CUnkFourWords>*>(this)->Reserve(capacity);
        }
        new (m_items + m_count) CUnkTrailPoint(p_point);
        m_count++;
    }

    void RemoveAt(int p_index)
    {
        CUnkTrailPoint* to = m_items + p_index;
        CUnkTrailPoint* end = m_items + m_count;
        for (CUnkTrailPoint* from = m_items + p_index + 1; from != end; from++) {
            *to = *from;
            to++;
        }
        DestroyItems(m_items + m_count - 1, m_items + m_count);
        m_count--;
    }

    CUnkTrailPoint* m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
};

// The settings; their constructor is in sibling_shapes.cpp.
class CEffectParticleTrailSettings : public CDaviRC {
public:
    virtual ~CEffectParticleTrailSettings();

    float MinDistanceSquare() const { return m_minDistanceSquare; }
    float MinCosineSquare() const { return m_minCosineSquare; }

    float m_minDistance;        // 0x08
    float m_minDistanceSquare;  // 0x0c: CONFIRMED, 0x004f79b0 works it out from 0x08
    float m_maxAngle;           // 0x10
    float m_minCosineSquare;    // 0x14: CONFIRMED, the same function works it out from 0x10
    char m_unk0x18[0x34 - 0x18];
    bool m_simplify; // 0x34: drop the points that the trail can do without
    char m_unk0x35[0x48 - 0x35];
    CDaviRC* m_jitter; // 0x48
};

class CDaviRCCopyAble : public CDaviRC {};

class CEffectTextureJitterState : public CDaviRCCopyAble {
public:
    CEffectTextureJitterState(CDaviRC* p_settings); // leaf_methods_three.cpp
    virtual ~CEffectTextureJitterState();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    char m_unk0x08[0x20 - 0x08];
};

class CUnkTrailStep {
public:
    void Unk0x004f8080(); // effect_bounds.cpp: works the ball out
};

// Its destructor is in base_state_and_trail.cpp.
class CEffectParticleTrail : public CDaviRC {
public:
    CEffectParticleTrail(CEffectParticleTrailSettings* p_settings);
    virtual ~CEffectParticleTrail();
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    bool Unk0x004f81d0(int p_index) const;

    // In the game this is a counted pointer too (CONFIRMED: 0x004f7d30 releases it). It is a plain one for the
    // match: with a counted pointer, or any other class with a constructor that was tried, the compiler calls the
    // constructor of CDaviObjectVirtual in 0x004f7c00, and the original has that in place.
    CDaviRC* m_unk0x08;                                  // 0x08
    CDaviRCPtr<CEffectParticleTrailSettings> m_settings; // 0x0c
    CUnkPointRow m_points;                               // 0x10
    CDaviRCPtr<CEffectTextureJitterState> m_jitter;      // 0x1c
    float m_unk0x20;                                     // 0x20
    CUnkBall m_ball;                                     // 0x24
};

// FUNCTION: KNIGHTRIDER 0x004f7c00
CEffectParticleTrail::CEffectParticleTrail(CEffectParticleTrailSettings* p_settings)
    : m_unk0x08(0), m_settings(p_settings), m_unk0x20(-1.0f),
      m_ball(reinterpret_cast<const CUnkVector3&>(g_unk0x0065ce60), 0.0f)
{
    m_points.Reserve(8);
    m_jitter = new CEffectTextureJitterState(m_settings->m_jitter);
    reinterpret_cast<CUnkTrailStep*>(this)->Unk0x004f8080();
}

// Whether the trail can do without a point: the trail does not turn back there, and the point is close to the one
// before or after it, or the turn is small. The points before and after are not checked: 0x004f7f50 asks only with at
// least four points, and for the third from the end. The different order of the two comparisons of lengths LIKELY only
// serves the match.
// FUNCTION: KNIGHTRIDER 0x004f81d0
bool CEffectParticleTrail::Unk0x004f81d0(int p_index) const
{
    const CUnkTrailPoint* point = &m_points.m_items[p_index];
    CUnkVector3 after = point[1].m_place - point[0].m_place;
    CUnkVector3 before = point[0].m_place - point[-1].m_place;
    float dot = after.Dot(before);
    if (dot > 0.0f) {
        float afterSquare = after.Square();
        if (m_settings->MinDistanceSquare() > afterSquare) {
            return true;
        }
        float beforeSquare = before.Square();
        if (beforeSquare < m_settings->MinDistanceSquare()) {
            return true;
        }
        if (dot * dot / (beforeSquare * afterSquare) >= m_settings->MinCosineSquare()) {
            return true;
        }
    }
    return false;
}

// What the trail follows, as far as it is known.
struct CUnkTrailed {
    char m_unk0x00[0x20];
    CUnkVector3 m_place; // 0x20
};

class CUnkRepeating {
public:
    void Unk0x004f7f50(int p_followed); // the trail, as leaf_methods_three.cpp knows it
};

// Adds a point where the trail is now, and drops one that it can do without.
// FUNCTION: KNIGHTRIDER 0x004f7f50
void CUnkRepeating::Unk0x004f7f50(int p_followed)
{
    CEffectParticleTrail* trail = reinterpret_cast<CEffectParticleTrail*>(this);
    trail->m_points.Add(CUnkTrailPoint(1.0f, reinterpret_cast<CUnkTrailed*>(p_followed)->m_place));
    if (trail->m_settings->m_simplify && trail->m_points.m_count >= 4) {
        int index = trail->m_points.m_count - 3;
        if (trail->Unk0x004f81d0(index)) {
            trail->m_points.RemoveAt(index);
        }
    }
}
