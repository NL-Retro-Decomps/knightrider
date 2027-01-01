// A table of sines, the brakes of a controller and two getters of a body's vectors. CDaviGameObjectWater is the game's
// name (from its RTTI), the others are ours.

#include <math.h>

#pragma auto_inline(off)

// GLOBAL: KNIGHTRIDER 0x0065c39c
bool g_unk0x0065c39c;
// GLOBAL: KNIGHTRIDER 0x0065bdc4
float g_unk0x0065bdc4[360];

// The whole class is in davi_game_object_water.h.
class CDaviGameObjectWater {
public:
    void Unk0x0052c210();
};

// Fills the table of sines once. It does not use its object, but the constructor of the water (0x0052c100) gives it one.
// FUNCTION: KNIGHTRIDER 0x0052c210
void CDaviGameObjectWater::Unk0x0052c210()
{
    if (!g_unk0x0065c39c) {
        for (int i = 0; i < 360; i++) {
            float turn = i * 0.0055555557f;
            g_unk0x0065bdc4[i] = sin(turn * 3.14f);
        }
        g_unk0x0065c39c = true;
    }
}

extern const float g_unk0x00614928;
extern const float g_unk0x0061492c;

float Unk0x004cbad0(float p_value, float p_low, float p_high);

// The controller: CVehicleControllerStrategy of vehicle_controller_strategy.h, where this is SetBrake.
class CUnkFactors0x0050c030 {
public:
    void Unk0x0050c030(float p_value);

    char m_unk0x00[0x14];
    float m_brake; // 0x14
    char m_unk0x18[0x48 - 0x18];
    float m_brakes[4]; // 0x48: the same for each wheel, from 0 to 1
};

// FUNCTION: KNIGHTRIDER 0x0050c030
void CUnkFactors0x0050c030::Unk0x0050c030(float p_value)
{
    m_brake = p_value;
    for (int i = 0; i < 4; i++) {
        m_brakes[i] = Unk0x004cbad0(m_brake, g_unk0x00614928, g_unk0x0061492c);
    }
}

struct CUnkVector3 {
    CUnkVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

void Unk0x004d09a0(CUnkVector3& p_vector);

struct CUnkBodyState {
    char m_unk0x00[0x10];
    float m_unk0x10[3];
    char m_unk0x1c[4];
    float m_unk0x20[3];
};

struct CUnkBodyCore {
    int m_unk0x00[2];
    CUnkBodyState* m_state; // 0x08
};

class CUnkBody {
public:
    CUnkVector3 Unk0x004cbfb0() const;
    CUnkVector3 Unk0x004cc000() const;

    CUnkBodyCore* m_core; // 0x00
};

// FUNCTION: KNIGHTRIDER 0x004cbfb0
CUnkVector3 CUnkBody::Unk0x004cbfb0() const
{
    CUnkBodyState* state = m_core->m_state;
    CUnkVector3 result(state->m_unk0x20[0], state->m_unk0x20[1], state->m_unk0x20[2]);
    Unk0x004d09a0(result);
    return result;
}

// FUNCTION: KNIGHTRIDER 0x004cc000
CUnkVector3 CUnkBody::Unk0x004cc000() const
{
    CUnkBodyState* state = m_core->m_state;
    CUnkVector3 result(state->m_unk0x10[0], state->m_unk0x10[1], state->m_unk0x10[2]);
    Unk0x004d09a0(result);
    return result;
}
