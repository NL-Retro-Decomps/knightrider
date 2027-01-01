// How an actuator pushes the body it belongs to. CPhysicalActuatorForce is the name in the program's RTTI; the others
// are ours.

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

    float m_x;
    float m_y;
    float m_z;
    float m_unk0x0c;
};

class CUnkEngineMatrix {
public:
    void Unk0x00445e20(const CUnkEngineAxis& p_from, CUnkEngineAxis& p_to) const; // vectors_and_motions.cpp
    float At(int p_row, int p_index) const { return m_rows[p_row][p_index]; }

    // The same turn without the place.
    void Turn(const CUnkEngineAxis& p_from, CUnkEngineAxis& p_to) const
    {
        float x = At(0, 0) * p_from.m_x + At(0, 1) * p_from.m_y + At(0, 2) * p_from.m_z;
        float y1 = At(1, 0) * p_from.m_x;
        float y = At(1, 1) * p_from.m_y + At(1, 2) * p_from.m_z + y1;
        float z1 = At(2, 0) * p_from.m_x;
        float z = At(2, 1) * p_from.m_y + At(2, 2) * p_from.m_z + z1;
        p_to.m_x = x;
        p_to.m_y = y;
        p_to.m_z = z;
    }

    float m_rows[4][4];
};

// What moves in the engine.
class CUnkEngineCore {
public:
    void Unk0x00443990(const CUnkEngineAxis& p_place, const CUnkEngineAxis& p_push); // the engine's: pushes it there

    char m_unk0x00[0x7c];
    int m_moving : 8; // 0x7c
    char m_unk0x80[0x110 - 0x80];
    CUnkEngineMatrix m_matrix; // 0x110
};

struct CUnkEngineObject {
    char m_unk0x00[0x98];
    CUnkEngineCore* m_core; // 0x98
};

// The step of time of the engine.
struct CUnkEngineStep {
    float m_time;    // 0x00
    float m_perTime; // 0x04: one over it
};

class CPhysicalActuatorForce {
public:
    virtual void Unk0x00();
    void Unk0x004cbe70(const CUnkEngineStep* p_step, void* p_unk);

    char m_unk0x04[0x14 - 0x04];
    CUnkEngineObject* m_object; // 0x14
    char m_unk0x18[0x28 - 0x18];
    CUnkEngineAxis m_place; // 0x28
    char m_unk0x38[0x80 - 0x38];
    CUnkEngineAxis m_force; // 0x80
    bool m_active;          // 0x90
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00443990
// CUnkEngineCore::Unk0x00443990

void CUnkEngineCore::Unk0x00443990(const CUnkEngineAxis& p_place, const CUnkEngineAxis& p_push)
{
}
#pragma auto_inline(on)

// Pushes at the place of the actuator; the force turns with the body. The separate products in Turn were found by
// searching.
// FUNCTION: KNIGHTRIDER 0x004cbe70
void CPhysicalActuatorForce::Unk0x004cbe70(const CUnkEngineStep* p_step, void* p_unk)
{
    if (!m_active) {
        return;
    }
    CUnkEngineCore* core = m_object->m_core;
    CUnkEngineAxis place;
    core->m_matrix.Unk0x00445e20(m_place, place);
    CUnkEngineAxis push;
    core->m_matrix.Turn(m_force, push);
    push.Scale(p_step->m_time);
    if (core->m_moving < 8) {
        core->Unk0x00443990(place, push);
    }
}
