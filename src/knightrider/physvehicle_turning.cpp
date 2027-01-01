// How a controller turns a body to the way it has to stand. CPhysicalControllerMotion is the name in the program's
// RTTI; the others are ours.

#include <math.h>

struct CUnkEngineAxis {
    CUnkEngineAxis() {}

    void Set(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }
    void Scale(float p_scale)
    {
        float x = m_x * p_scale;
        float y = m_y * p_scale;
        float z = m_z * p_scale;
        Set(x, y, z);
    }
    void AddScaled(const CUnkEngineAxis& p_from, const CUnkEngineAxis& p_way, float p_length)
    {
        m_x = p_way.m_x * p_length + p_from.m_x;
        m_y = p_way.m_y * p_length + p_from.m_y;
        m_z = p_way.m_z * p_length + p_from.m_z;
    }
    void Add(const CUnkEngineAxis& p_other)
    {
        m_x += p_other.m_x;
        m_y += p_other.m_y;
        m_z += p_other.m_z;
    }
    float& operator[](int p_axis) { return (&m_x)[p_axis]; }

    float m_x;
    float m_y;
    float m_z;
    float m_unk0x0c;
};

// A turn of the engine.
class CUnkEngineTurn {
public:
    CUnkEngineTurn() {}
    void Unk0x004498c0(const CUnkEngineTurn& p_from);                                 // the engine's: LIKELY the way back
    void Unk0x004498f0(const CUnkEngineTurn& p_first, const CUnkEngineTurn& p_second); // the engine's: LIKELY one after the other
    void Unk0x00449210(CUnkEngineAxis& p_angles) const;                               // the engine's

    float Dot(const CUnkEngineTurn& p_other) const
    {
        return p_other.m_x * m_x + m_y * p_other.m_y + m_z * p_other.m_z + m_w * p_other.m_w;
    }

    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

// What moves in the engine.
class CUnkEngineCore {
public:
    char m_unk0x00[0x14];
    float m_inertia[3]; // 0x14: LIKELY, by its use in 0x004cc260; the same for the one at 0x34
    char m_unk0x20[0x34 - 0x20];
    float m_inverseInertia[3]; // 0x34
    char m_unk0x40[0xb0 - 0x40];
    CUnkEngineAxis m_turning; // 0xb0
    char m_unk0xc0[0x100 - 0xc0];
    CUnkEngineTurn m_turn; // 0x100
};

// The step of time of the engine.
struct CUnkEngineStep {
    float m_time;    // 0x00
    float m_perTime; // 0x04: one over it
};

class CPhysicalControllerMotion {
public:
    virtual void Unk0x004cc1d0(int p_unk0, int p_unk1);
    void Unk0x004cc260(int p_unk0, int p_unk1);

    char m_unk0x04[0x14 - 0x04];
    CUnkEngineTurn m_target; // 0x14
    char m_unk0x24[0x34 - 0x24];
    float m_strongest[3]; // 0x34: the most it may turn with, for each axis
    char m_unk0x40[0x4c - 0x40];
    float m_strength; // 0x4c
    float m_damping;  // 0x50
    char m_unk0x54[0x5c - 0x54];
    // What moves (CUnkEngineCore), not the body that holds it: m_turning is at 0xb0 here and in what body_refresh.cpp finds
    // through 0x98 of its CUnkEngineBody. vectors_and_motions.cpp has this member as CUnkEngineBody.
    CUnkEngineCore* m_body; // 0x5c
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x004498c0
// CUnkEngineTurn::Unk0x004498c0

void CUnkEngineTurn::Unk0x004498c0(const CUnkEngineTurn& p_from)
{
}

// LIBRARY: KNIGHTRIDER 0x004498f0
// CUnkEngineTurn::Unk0x004498f0

void CUnkEngineTurn::Unk0x004498f0(const CUnkEngineTurn& p_first, const CUnkEngineTurn& p_second)
{
}

// LIBRARY: KNIGHTRIDER 0x00449210
// CUnkEngineTurn::Unk0x00449210

void CUnkEngineTurn::Unk0x00449210(CUnkEngineAxis& p_angles) const
{
}
#pragma auto_inline(on)

// Turns the body to the way it has to stand, with no more than the strongest turn around each axis.
// The pointer to the target and the order of the first product in Dot were found by searching.
// FUNCTION: KNIGHTRIDER 0x004cc260
void CPhysicalControllerMotion::Unk0x004cc260(int p_unk0, int p_unk1)
{
    const CUnkEngineStep* step = reinterpret_cast<const CUnkEngineStep*>(p_unk0);
    float perTime = step->m_perTime;
    CUnkEngineTurn back;
    back.Unk0x004498c0(m_target);
    CUnkEngineTurn way;
    way.Unk0x004498f0(back, m_body->m_turn);
    CUnkEngineAxis angles;
    way.Unk0x00449210(angles);
    CUnkEngineTurn* target = &m_target;
    CUnkEngineCore* core = m_body;
    if (target->Dot(core->m_turn) < 0.0f) {
        angles.Scale(perTime * m_strength);
    }
    else {
        angles.Scale(-perTime * m_strength);
    }
    CUnkEngineAxis change;
    change.AddScaled(angles, core->m_turning, -m_damping);
    for (int i = 2; i >= 0; i--) {
        float turn = core->m_inertia[i] * change[i] * perTime;
        if (static_cast<float>(fabs(turn)) >= m_strongest[i]) {
            if (turn < 0.0f) {
                change[i] = -m_strongest[i] * step->m_time * core->m_inverseInertia[i];
            }
            else {
                change[i] = m_strongest[i] * step->m_time * core->m_inverseInertia[i];
            }
        }
    }
    core->m_turning.Add(change);
}
