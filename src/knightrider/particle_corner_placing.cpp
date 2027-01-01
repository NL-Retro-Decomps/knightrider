// Placing the corners of a particle system: six for each particle, two triangles that face the camera, or the other way
// that the system has as its "FaceNormal".
// CNiDirectedTriangles is the game's name (from its RTTI); the others are ours.

#include "particle_geometry.h"
#include "particle_system.h"

// The engine's vector and turn, under the names that its functions have in our symbols.
struct CUnkVector {
    operator const CUnkTriple3&() const { return reinterpret_cast<const CUnkTriple3&>(*this); }

    float m_x;
    float m_y;
    float m_z;
};

// That the second constructor is a __forceinline was found by trying.
struct CUnkTurn {
    CUnkTurn() {}
    __forceinline CUnkTurn(float p_angle, const CUnkTriple3& p_axis)
    {
        Unk0x005b2a80(p_angle, p_axis.m_x, p_axis.m_y, p_axis.m_z);
    }

    void Unk0x005b2a80(float p_angle, float p_x, float p_y, float p_z); // rotator_and_wheel_steps.cpp: about an axis
    CUnkTurn Unk0x005b2c70(const CUnkTurn& p_other) const;              // rotation_results.cpp: one after the other

    float m_entries[9];
};

CUnkVector operator*(const CUnkVector& p_vector, const CUnkTurn& p_turn); // 0x005b2e80, body_state_copying.cpp

struct CUnkPoint3 {
    CUnkPoint3 Unk0x00402e80(const CUnkPoint3& p_other) const; // small_arrays.cpp: the difference

    float m_x;
    float m_y;
    float m_z;
};

class CUnkKindHolder {
public:
    int Unk0x004e29b0(); // leaf_methods_three.cpp: the particle system that the geometry is for
};

extern CUnkMatrix33 g_unk0x0065cee0; // small_vectors.cpp: no rotation

// That these three are __forceinline was found by trying.
__forceinline CUnkTriple3 Turned(const CUnkTriple3& p_vector, const CUnkTurn& p_turn)
{
    return reinterpret_cast<const CUnkVector&>(p_vector) * p_turn;
}

__forceinline void GetColumn(const CUnkMatrix33& p_turn, int p_column, CUnkTriple3& p_values)
{
    p_values.m_x = p_turn.m_values[p_column];
    p_values.m_y = p_turn.m_values[p_column + 3];
    p_values.m_z = p_turn.m_values[p_column + 6];
}

__forceinline CUnkTriple3 Scaled(const CUnkTriple3& p_vector, float p_factor)
{
    CUnkTriple3 result;
    result.m_x = p_vector.m_x * p_factor;
    result.m_y = p_vector.m_y * p_factor;
    result.m_z = p_vector.m_z * p_factor;
    return result;
}

// Sums and differences of corners whose constructor is a call. The original LIKELY has one operator for each: the
// compiler puts the first ones wholly in place, then calls the constructor, and in the end calls the operators. The
// different forms only serve the match, and so does __forceinline: without it the calls start much earlier.
__forceinline CUnkTriple3 SumByCall(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
{
    return reinterpret_cast<const CUnkTriple3&>(
        CUnkThree(p_a.m_x + p_b.m_x, p_a.m_y + p_b.m_y, p_a.m_z + p_b.m_z));
}

__forceinline CUnkTriple3 DifferenceByCall(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
{
    return reinterpret_cast<const CUnkTriple3&>(
        CUnkThree(p_a.m_x - p_b.m_x, p_a.m_y - p_b.m_y, p_a.m_z - p_b.m_z));
}

inline const CUnkPoint3& Point(const CUnkTriple3& p_vector)
{
    return reinterpret_cast<const CUnkPoint3&>(p_vector);
}

// Places the corners of all particles; the columns of p_turn are the directions ahead, to the right and up in the
// world: those of the camera, or m_faceTurn in a system with a "FaceNormal" (0x004e7982). In a system with a stretch
// time a particle reaches from where it was to where it is (0x004e2a70), in others it is turned by its own angle. Found
// by trying: the four vectors before the loop, and `*` for the width only.
// A bug of the original: the turn of the node above is used when there is none, so from the address 0x60, and "no
// rotation" when there is one: the turn of the node above never counts. CONFIRMED by 0x004e2bb4 and the jump at
// 0x004e2bbb; that it never goes wrong is LIKELY because there always is one.
// FUNCTION: KNIGHTRIDER 0x004e2ba0
void CNiDirectedTriangles::Unk0x004e2ba0(const CUnkMatrix33& p_turn)
{
    CUnkTurn world;
    if (m_parent == 0) {
        world = reinterpret_cast<const CUnkTurn&>(m_parent->m_worldTurn);
    }
    else {
        world = reinterpret_cast<const CUnkTurn&>(g_unk0x0065cee0);
    }
    CUnkTurn turn = world.Unk0x005b2c70(reinterpret_cast<const CUnkTurn&>(m_turn));
    CUnkTriple3 ahead;
    GetColumn(p_turn, 0, ahead);
    ahead = Turned(ahead, turn);
    CUnkTriple3 right;
    GetColumn(p_turn, 1, right);
    right = Turned(right, turn);
    CUnkTriple3 up;
    GetColumn(p_turn, 2, up);
    up = Turned(up, turn);
    CParticleSystem* system =
        reinterpret_cast<CParticleSystem*>(reinterpret_cast<CUnkKindHolder*>(this)->Unk0x004e29b0());
    CUnkTriple3* places = m_data->m_placesOfCorners;
    CUnkTriple3 tall;
    CUnkTriple3 across;
    CUnkTriple3 top;
    CUnkTriple3 bottom;
    for (int i = 0; i < system->m_particles.Count(); i++) {
        const CUnkParticle* particle = system->m_particles[i];
        tall = Scaled(up, particle->m_size);
        across = right * particle->m_size * particle->m_aspect;
        top = particle->m_place;
        bottom = particle->m_place;
        if (system->m_stretchTime > 0.0f) {
            Unk0x004e2a70(reinterpret_cast<const CUnkDirectedEdge*>(particle), reinterpret_cast<CUnkVector3*>(&top),
                reinterpret_cast<CUnkVector3*>(&bottom), reinterpret_cast<CUnkVector3*>(&tall));
        }
        else {
            CUnkTurn spin(particle->m_angle, ahead);
            across = Turned(across, spin);
            tall = Turned(tall, spin);
        }
        *places++ = top - across + tall;
        *places++ = DifferenceByCall(DifferenceByCall(bottom, across), tall);
        *places++ = SumByCall(SumByCall(top, across), tall);
        *places++ = SumByCall(SumByCall(top, across), tall);
        *places++ = reinterpret_cast<const CUnkTriple3&>(
            Point(bottom).Unk0x00402e80(Point(across)).Unk0x00402e80(Point(tall)));
        *places++ = reinterpret_cast<const CUnkTriple3&>(
            Point(bottom.Unk0x0047a1a0(across)).Unk0x00402e80(Point(tall)));
    }
}
