// Emptying two lists, the step of a dial and the force of an engine. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkClearList {
public:
    void Unk0x004c6a40(); // tiny_methods.cpp
};

class CUnkTwoRows {
public:
    void Unk0x004c67f0();

    char m_unk0x00[0x1c];
    DaviArray<CDaviRCPtr<CDaviRC> > m_first; // 0x1c
    char m_unk0x28[0x2c - 0x28];
    DaviArray<CDaviRCPtr<CDaviRC> > m_second; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004c67f0
void CUnkTwoRows::Unk0x004c67f0()
{
    reinterpret_cast<CUnkClearList*>(this)->Unk0x004c6a40();
    m_first.Clear(true);
    m_second.Clear(true);
}

class CUnk0x00552a40 {
public:
    void Unk0x00552a40(int p_unk);
};

class CUnkDialOwner {
public:
    void Unk0x00552ad0(float p_value);
};

class CUnkSweepingDial {
public:
    void Unk0x00552820(const float* p_time);
    void SetStarted(float p_time) { m_started = p_time; }

    char m_unk0x00[0x180];
    bool m_sweeping; // 0x180
    float m_period;  // 0x184
    bool m_starting; // 0x188
    float m_started; // 0x18c
    int m_steps;     // 0x190
};

// FUNCTION: KNIGHTRIDER 0x00552820
void CUnkSweepingDial::Unk0x00552820(const float* p_time)
{
    reinterpret_cast<CUnk0x00552a40*>(this)->Unk0x00552a40(reinterpret_cast<int>(p_time));
    if (m_starting) {
        m_starting = false;
        SetStarted(*p_time);
    }
    if (m_sweeping) {
        if (m_period == 0.0f) {
            m_period = 0.001f;
        }
        float passed = (*p_time - m_started) / m_period;
        int steps = static_cast<int>(passed);
        if (steps >= m_steps && m_steps > -1) {
            m_sweeping = false;
            reinterpret_cast<CUnkDialOwner*>(this)->Unk0x00552ad0(0.0f);
            return;
        }
        reinterpret_cast<CUnkDialOwner*>(this)->Unk0x00552ad0(passed - steps);
    }
}

class CLeaf0x004ca6e0 {
public:
    void Unk0x004ca6e0(int p_unk1, int p_unk2);
};

class CUnkRevs {
public:
    void Unk0x004ca650(float p_unk, float p_value, float p_override, float p_step);
};

float Unk0x004cbad0(float p_value, float p_low, float p_high);

class CUnkFormula {
public:
    float Unk0x004ded10(float p_value); // sibling_shapes.cpp
};

// GLOBAL: KNIGHTRIDER 0x00613544
static const float c_limit = 400.0f;
// GLOBAL: KNIGHTRIDER 0x00613550
static const float c_idle = -125.0f;
extern const float g_unk0x00613538; // float_constants.cpp: 60.0
// GLOBAL: KNIGHTRIDER 0x00613534
static const float c_horsepower = 745.7f;
// GLOBAL: KNIGHTRIDER 0x0061353c
static const float c_ten = 10.0f;

class CUnkEngine {
public:
    void Unk0x004ca560(float p_first, float p_second, float p_third);

    float m_throttle;  // 0x00
    float m_ratio;     // 0x04
    float m_unk0x08;   // 0x08
    float m_speed;     // 0x0c
    float m_boost;     // 0x10
    float m_load;      // 0x14
    float m_unk0x18;   // 0x18
    char m_unk0x1c[0x20 - 0x1c];
    float m_target; // 0x20
    char m_unk0x24[0x28 - 0x24];
    CUnkFormula m_curve; // 0x28
};

// The force of the engine at its speed; 745.7 is the number of watts in a horsepower.
// FUNCTION: KNIGHTRIDER 0x004ca560
void CUnkEngine::Unk0x004ca560(float p_first, float p_second, float p_third)
{
    char* state = m_unk0x1c;
    reinterpret_cast<CLeaf0x004ca6e0*>(state)->Unk0x004ca6e0(
        *reinterpret_cast<int*>(&m_unk0x08),
        *reinterpret_cast<int*>(&m_speed));
    reinterpret_cast<CUnkRevs*>(state)->Unk0x004ca650(p_first, m_load, p_second, p_third);
    m_speed = m_target;
    if (m_speed < c_limit) {
        m_speed = c_limit;
    }
    float revs = m_speed / m_ratio;
    float part = Unk0x004cbad0(revs, 0.0f, 1.0f);
    float force = m_curve.Unk0x004ded10(part);
    if (m_throttle > 0.0001f) {
        force *= m_boost;
        force *= m_throttle;
    }
    else {
        force = c_idle;
    }
    m_load = c_ten * c_horsepower * g_unk0x00613538 * force / m_ratio;
}
