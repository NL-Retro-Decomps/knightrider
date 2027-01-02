// The step of a particle system: it moves the particles, drops the old ones, launches new ones and works out the balls that
// they fit in. CEffectParticle, CEffectParticleTrail and CEffectParticleSystemSettings are the game's names (from its RTTI);
// members, functions and the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

int Unk0x004de960(int p_from, int p_to); // menu_pages_and_goal_steps.cpp: any number of these

void Unk0x0043bf60(CDaviRCPtr<CDaviRC>* p_from, CDaviRCPtr<CDaviRC>* p_end, CDaviRCPtr<CDaviRC>* p_to);
void Unk0x004a8db0(CDaviRCPtr<CDaviRC>* p_first, CDaviRCPtr<CDaviRC>* p_last); // race_chunk_destructor.cpp

// Three numbers, with the constructor that the original calls (tiny_methods.cpp).
struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkSum3 {
    CUnkSum3& Unk0x00403510(const CUnkSum3& p_other); // tiny_methods.cpp: adds
};

struct CUnkPoint0x004f4cd0;

struct CUnkVector3 {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkBall {
    CUnkBall() {}

    CUnkVector3 m_centre; // 0x00
    float m_radius;       // 0x0c
};

struct CUnkTrailBall {
    CUnkThree m_centre;
    float m_radius;

    float Radius() const { return m_radius; }
};

class CEffectParticleTrail : public CDaviRC {
public:
    const CUnkThree& Centre() const { return m_centre; }
    float Radius() const { return m_radius; }
    const CUnkTrailBall& Ball() const { return reinterpret_cast<const CUnkTrailBall&>(m_centre); }

    char m_unk0x08[0x24 - 0x08];
    CUnkThree m_centre; // 0x24
    float m_radius;     // 0x30
};

struct CUnkFrameClock;
class CEffectParticleSystemSettings;

class CEffectParticle : public CDaviRC {
public:
    void Unk0x004f3b70(const CUnkFrameClock* p_step, const CEffectParticleSystemSettings* p_settings);

    bool IsOld() const { return m_age > m_life; }

    char m_unk0x08[0x14 - 0x08];
    CUnkThree m_place; // 0x14
    char m_unk0x20[0x70 - 0x20];
    float m_age;    // 0x70
    float m_life;   // 0x74
    float m_radius; // 0x78
    char m_unk0x7c[0x8c - 0x7c];
    CDaviRCPtr<CEffectParticleTrail> m_trail; // 0x8c
};

// The places of a number of particles added up, and the size of the largest (particle_ball.cpp and
// leaf_methods_settings.cpp). The original puts the adding in place in two ways, and calls it once.
class CUnk0x004f4cd0 {
public:
    CUnk0x004f4cd0() : m_sum(0.0f, 0.0f, 0.0f), m_size(0.0f), m_count(0.0f) {}

    CUnkBall Unk0x004f4720(const DaviArray<CEffectParticle*>& p_particles) const;
    CUnkBall Unk0x004f4800(const DaviArray<CEffectParticle*>& p_particles) const;
    void Unk0x004f4cd0(const CUnkPoint0x004f4cd0& p_move, float p_size);

    __forceinline void Add(const CUnkThree& p_place, float p_size)
    {
        reinterpret_cast<CUnkSum3&>(m_sum).Unk0x00403510(reinterpret_cast<const CUnkSum3&>(p_place));
        m_count += 1.0f;
        if (p_size > m_size) {
            m_size = p_size;
        }
    }
    __forceinline void AddBall(const CUnkTrailBall& p_ball) { Add(p_ball.m_centre, p_ball.Radius()); }
    __forceinline void AddBallByCall(const CUnkTrailBall& p_ball)
    {
        Unk0x004f4cd0(reinterpret_cast<const CUnkPoint0x004f4cd0&>(p_ball.m_centre), p_ball.Radius());
    }
    __forceinline void AddInPlace(const CUnkThree& p_place, float p_size)
    {
        m_sum.m_x += p_place.m_x;
        m_sum.m_y += p_place.m_y;
        m_sum.m_z += p_place.m_z;
        m_count += 1.0f;
        if (p_size > m_size) {
            m_size = p_size;
        }
    }

    CUnkThree m_sum; // 0x00
    float m_size;    // 0x0c
    float m_count;   // 0x10
};

// Launches the particles; its methods are in particle_starting.cpp.
struct CUnkLaunchPad {
    char m_unk0x00[0x78];
    float m_due; // 0x78: how many particles it still has to launch
};

struct CUnkPadRow {
    int Count() const { return m_count; }
    CUnkLaunchPad* operator[](int p_index) const { return m_items[p_index]; }

    CUnkLaunchPad** m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
};

class CUnkWorkers {
public:
    // leaf_methods_three.cpp: gives a particle to the events of a kind
    void Unk0x004f7810(int p_tag, int p_a, int p_b, int p_c, int p_d);
};

class CEffectParticleSystemSettings {
public:
    void Tell(int p_tag, void* p_effect, CEffectParticle* p_particle, int p_number, int p_kind)
    {
        reinterpret_cast<CUnkWorkers*>(this)->Unk0x004f7810(
            p_tag, reinterpret_cast<int>(p_effect), reinterpret_cast<int>(p_particle), p_number, p_kind);
    }

    char m_unk0x00[0x0c];
    int m_most; // 0x0c: the number of particles that there can be
    char m_unk0x10[0xa0 - 0x10];
    float m_unk0xa0;   // 0xa0
    CUnkPadRow m_pads; // 0xa4
};

class CUnkParticleSet {
public:
    CEffectParticle* Unk0x004f4620(int p_first, int p_second); // list_adds_and_named_lines.cpp
};

// As DaviArray, with everything put in place.
struct CUnkParticleRow {
    int Count() const { return m_count; }
    CDaviRCPtr<CEffectParticle>& operator[](int p_index) { return m_items[p_index]; }
    __forceinline void Remove(int p_index, int p_count)
    {
        CDaviRCPtr<CDaviRC>* items = reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items);
        Unk0x0043bf60(items + p_index + p_count, items + m_count, items + p_index);
        Unk0x004a8db0(reinterpret_cast<CDaviRCPtr<CDaviRC>*>(&m_items[m_count - p_count]),
            reinterpret_cast<CDaviRCPtr<CDaviRC>*>(&m_items[m_count]));
        m_count -= p_count;
    }
    const DaviArray<CEffectParticle*>& Plain() const
    {
        return reinterpret_cast<const DaviArray<CEffectParticle*>&>(*this);
    }

    CDaviRCPtr<CEffectParticle>* m_items; // 0x00
    int m_count;                          // 0x04
    int m_capacity;                       // 0x08
};

// What is drawn: NiTriStripsData and NiTriShapeData both have their ball here.
struct CUnkShapeData {
    char m_unk0x00[0x0c];
    CUnkBall m_ball; // 0x0c
};

class CUnkShape {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void v38(), v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c();
    virtual void Update(float p_time, bool p_unk); // vtable+0x60
};

class CUnkSteppedEffect {
public:
    void Unk0x004f48f0(int p_unk);

    char m_unk0x00[0x34];
    int m_number; // 0x34
    char m_unk0x38[0x6c - 0x38];
    int m_kind; // 0x6c
    char m_unk0x70[0xd4 - 0x70];
    CUnkParticleRow m_particles;               // 0xd4
    CEffectParticleSystemSettings* m_settings; // 0xe0
    CUnkShape* m_shape;                        // 0xe4
    CUnkShapeData* m_data;                     // 0xe8
    int m_room;                                // 0xec
    CUnkShape* m_trailShape;                   // 0xf0
    CUnkShapeData* m_trailData;                // 0xf4
};

// An old particle makes place for the last one. The launch pads get turns, beginning with any of them, so that none goes
// short when there is no room for all the particles. Does not match yet: the register of the last shape.
// FUNCTION: KNIGHTRIDER 0x004f48f0
void CUnkSteppedEffect::Unk0x004f48f0(int p_unk)
{
    int number = m_number;
    CUnk0x004f4cd0 places;
    CUnk0x004f4cd0 trails;
    int count = m_particles.Count();
    for (int i = 0; i < count;) {
        CEffectParticle* particle = m_particles[i].Get();
        particle->Unk0x004f3b70(reinterpret_cast<const CUnkFrameClock*>(p_unk), m_settings);
        if (particle->IsOld()) {
            m_settings->Tell(2, this, particle, number, m_kind);
            count--;
            if (i < count) {
                m_particles[i] = m_particles[count];
            }
        }
        else {
            places.Add(particle->m_place, particle->m_radius);
            if (particle->m_trail.Get()) {
                trails.AddBallByCall(particle->m_trail->Ball());
            }
            i++;
        }
    }
    int size = m_particles.Count();
    int extra = size - count;
    if (extra) {
        m_particles.Remove(size - extra, extra);
    }

    if (m_settings->m_pads.Count() > 0) {
        int start = Unk0x004de960(0, m_settings->m_pads.Count() - 1);
        bool room;
        bool again;
        do {
            room = true;
            again = false;
            for (int k = start; k < m_settings->m_pads.Count(); k++) {
                CUnkLaunchPad* pad = m_settings->m_pads[k];
                float due = pad->m_due;
                if (due > 1.0f) {
                    if (due > 2.0f) {
                        again = true;
                    }
                    if (m_particles.Count() + 1 >= m_settings->m_most) {
                        room = false;
                        break;
                    }
                    CEffectParticle* particle = reinterpret_cast<CUnkParticleSet*>(this)->Unk0x004f4620(
                        reinterpret_cast<int>(m_settings), reinterpret_cast<int>(pad));
                    m_settings->Tell(1, this, particle, number, m_kind);
                    places.AddInPlace(particle->m_place, particle->m_radius);
                    if (particle->m_trail.Get()) {
                        trails.AddBall(particle->m_trail->Ball());
                    }
                    pad->m_due = due - 1.0f;
                }
            }
            start = 0;
        } while (room && again);
    }
    CEffectParticleSystemSettings* settings = m_settings;
    if (settings->m_unk0xa0 > 1.0f) {
        settings->m_unk0xa0 -= static_cast<int>(settings->m_unk0xa0);
    }

    CUnkShapeData* data = m_data;
    data->m_ball = places.Unk0x004f4720(m_particles.Plain());
    m_shape->Update(-1.0f, true);
    if (m_trailShape) {
        CUnkShapeData* trailData = m_trailData;
        trailData->m_ball = trails.Unk0x004f4800(m_particles.Plain());
        m_trailShape->Update(-1.0f, true);
    }
}
