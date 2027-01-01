// The step of a particle system: it follows its node, makes and moves its particles and hands its geometry back when it
// was not drawn for a while. CParticleSystem and NiParticleSystemNode are the game's names (from its RTTI); members,
// functions and the other names are ours.

#include "particle_geometry.h"

CUnkTriple3 Unk0x00488920(float p_scale, const CUnkTriple3& p_vector); // small_vectors.cpp: the product

struct CUnkParticleStep {
    float Elapsed() const { return m_elapsed; }

    float m_time;    // 0x00
    float m_elapsed; // 0x04
};

// A rotation of the engine.
struct CUnkTurn {
    CUnkTurn Unk0x005b2c70(const CUnkTurn& p_other) const;       // rotation_results.cpp: the product
    CUnkTriple3 Unk0x005b2e00(const CUnkTriple3& p_point) const; // turns a point

    float m_entry[3][3]; // 0x00
};

struct CUnkPlacing {
    // The place of something that is placed in this one. Without __forceinline the compiler makes a call of it in
    // 0x004e6e60, and the original has it in place.
    __forceinline CUnkPlacing operator*(const CUnkPlacing& p_own) const
    {
        CUnkPlacing result;
        result.m_turn = m_turn.Unk0x005b2c70(p_own.m_turn);
        result.m_place = m_place.Unk0x0047a1a0(Unk0x00488920(m_scale, m_turn.Unk0x005b2e00(p_own.m_place)));
        return result;
    }

    CUnkTurn m_turn;     // 0x00
    CUnkTriple3 m_place; // 0x24
    float m_scale;       // 0x30
};

struct CUnkPlacedNode {
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14: the first bit hides it
    char m_unk0x16[0x2c - 0x16];
    CUnkPlacing m_own;   // 0x2c
    CUnkPlacing m_world; // 0x60
};

struct CUnkPiece;

class CUnkPieceSink {
public:
    void Unk0x004b6d90(CUnkPiece* p_piece); // tiny_calls2.cpp
};

struct CUnkShownState {
    char m_unk0x00[0x0d];
    bool m_shown; // 0x0d
};

// The part of CDaviGameObject that particle_system.h leaves open.
struct CUnkSystemObject {
    CUnkPlacedNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x38];
    CUnkPieceSink* m_sink; // 0x38
    char m_unk0x3c[0x44 - 0x3c];
    CUnkShownState* m_state; // 0x44
    char m_unk0x48[0x94 - 0x48];
    bool m_hasNode;         // 0x94
    CUnkPlacedNode* m_node; // 0x98
};

struct CUnkSystemTarget {
    char m_unk0x00[0x08];
    CUnkSystemObject* m_object; // 0x08
};

// What m_target is: a pointer to what holds the object. That only Get looks whether there is one was found by trying.
struct CUnkTargetHandle {
    CUnkSystemObject* Get() const { return m_held ? m_held->m_object : 0; }
    CUnkSystemObject* operator->() const { return m_held->m_object; }

    CUnkSystemTarget* m_held; // 0x00
};

struct CUnkCurveKey;

class CUnkCurve {
public:
    float ValueAt(const int& p_key) const { return Unk0x004fae90(reinterpret_cast<const CUnkCurveKey*>(&p_key)); }

    float Unk0x004fae90(const CUnkCurveKey* p_key) const; // leaf_methods_four.cpp
};

class CUnkPowered {
public:
    void Unk0x004b83d0(float p_time); // frame_blend.cpp

    float Value() const { return m_curve->ValueAt(m_key); }

    char m_unk0x00[0x08];
    CUnkCurve* m_curve; // 0x08
    int m_key;          // 0x0c
    char m_unk0x10[0x19 - 0x10];
    bool m_unk0x19; // 0x19
};

class CUnkRedrawn {
public:
    void Unk0x004e7280(bool p_now); // leaf_methods_three.cpp
};

class CUnkOrders {
public:
    void Unk0x004e59f0(); // leaf_methods_three.cpp
};

struct CUnkPoseSource;

class CUnkPosed {
public:
    void Unk0x004e3170(const CUnkPoseSource* p_source); // tiny_methods2.cpp
};

class NiParticleSystemNode {
public:
    void Unk0x004e32f0(); // deleting_destructors.cpp
};

// The members of a particle system that particle_system.h gives another type, as this file needs them.
inline CUnkSystemObject* ObjectOf(CParticleSystem* p_system)
{
    return reinterpret_cast<CUnkSystemObject*>(p_system);
}

inline CUnkPowered* EffectOf(CParticleSystem* p_system)
{
    return *reinterpret_cast<CUnkPowered**>(&p_system->m_effect);
}

inline const CUnkTargetHandle& TargetOf(const CParticleSystem* p_system)
{
    return *reinterpret_cast<const CUnkTargetHandle*>(&p_system->m_target);
}

// Steps the particles, or waits for the first of them. Gives false when the system was not drawn for a while.
inline bool Run(CParticleSystem* p_system, const CUnkParticleStep* p_step, bool& p_moved)
{
    if (p_system->m_waited >= p_system->m_delayTime) {
        p_system->Unk0x004e64b0(p_step);
    }
    else {
        p_system->m_waited += p_step->m_elapsed;
    }
    p_moved = true;
    return !(p_step->m_time - p_system->m_drawnTime > 0.25f);
}

inline void Follow(CParticleSystem* p_system)
{
    const CUnkPlacing& own = (*reinterpret_cast<CUnkPlacedNode**>(&p_system->m_first))->m_own;
    const CUnkPlacing& parent = (*reinterpret_cast<CUnkPlacedNode**>(&p_system->m_second))->m_world;
    CUnkPlacing world = parent * own;
    p_system->m_centre = world.m_place;
    p_system->m_rotation = reinterpret_cast<const CUnkMatrix33&>(world.m_turn);
}

// Does not match yet: the code is the same, but 0x005b2e00 (the engine's) and 0x004e64b0 are not written yet. CONFIRMED:
// in our build the calls of both (at +0xce, +0x205 and +0x2d7) go to one address, where the original has two. So LIKELY
// it becomes exact when 0x004e64b0 is written.
// FUNCTION: KNIGHTRIDER 0x004e6e60
void CParticleSystem::Unk0x004e6e60(const CUnkParticleStep* p_step)
{
    if (EffectOf(this) && EffectOf(this)->m_unk0x19) {
        EffectOf(this)->Unk0x004b83d0(p_step->Elapsed());
        reinterpret_cast<CUnkRedrawn*>(this)->Unk0x004e7280(EffectOf(this)->Value() > 0.45f);
    }
    bool shown;
    bool moved = false;
    m_unk0x274 = 0;
    if (m_moving) {
        if (!TargetOf(this).Get()) {
            Follow(this);
            if (ObjectOf(this)->m_sink) {
                if ((m_unk0x1b4 - m_centre).Square() > 4096.0f) {
                    ObjectOf(this)->m_sink->Unk0x004b6d90(reinterpret_cast<CUnkPiece*>(this));
                    m_unk0x1b4 = m_centre;
                }
                shown = ObjectOf(this)->m_state->m_shown;
                moved = true;
            }
            else {
                shown = true;
                moved = true;
            }
        }
        else {
            shown = TargetOf(this)->m_state->m_shown;
            if (shown) {
                Follow(this);
                moved = true;
            }
            CUnkPlacedNode* node = ObjectOf(this)->Node();
            if (!shown) {
                node->m_flags |= 1;
            }
            else {
                node->m_flags &= ~1;
            }
        }
    }
    else {
        shown = ObjectOf(this)->m_state->m_shown;
    }
    if (!(m_shown && (shown || m_life.m_length != g_unk0x00613b5c)) || !Run(this, p_step, moved)) {
        reinterpret_cast<CUnkOrders*>(this)->Unk0x004e59f0();
    }
    if (moved || m_particles.Count() > 0) {
        m_node->Unk0x004e32f0();
        if (m_geometries.Count() > 0) {
            reinterpret_cast<CUnkPosed*>(m_geometries[0])
                ->Unk0x004e3170(reinterpret_cast<const CUnkPoseSource*>(this));
        }
    }
}
