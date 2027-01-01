// Moving the path of a bolt effect. CEffectBolt is the game's name (from its RTTI); members, functions and the
// other names are ours.

#include "bolt_effect.h"

float Unk0x004de9a0(float p_from, float p_to); // a random number in between
int Unk0x004de960(int p_from, int p_to);       // menu_pages_and_goal_steps.cpp: the same, whole

extern const float g_unk0x0060e420; // 1.0

static inline float Clamp(float p_value, float p_low, float p_high)
{
    if (p_value < p_low) {
        return p_low;
    }
    if (p_value > p_high) {
        return p_high;
    }
    return p_value;
}

// Gives the points between the two ends a new target at each interval, moves them there and works out the path.
// That the share is a value of its own was found by trying: it decides the order of a few instructions.
// FUNCTION: KNIGHTRIDER 0x004ecc40
void CEffectBolt::Unk0x004ecc40(float p_time, const CUnkVector3& p_from, const CUnkVector3& p_to,
    const CUnkVector3& p_line, const CUnkVector3& p_side)
{
    float interval = g_unk0x0060e420 / m_frequency;
    m_elapsed += p_time;
    if (m_elapsed > interval) {
        m_elapsed = 0.0f;
        for (int i = 1; i < m_points.Count() - 1; i++) {
            float along = i + Unk0x004de9a0(-m_shift, m_shift);
            m_targets[i].m_along = along;
            float amplitude = m_amplitude;
            float step;
            switch (Unk0x004de960(0, 2)) {
            case 1:
                step = Unk0x004de9a0(amplitude * 0.5f, amplitude);
                break;
            default:
                step = Unk0x004de9a0(0.0f, amplitude * 0.2f);
                break;
            }
            if (m_targets[i].m_rising) {
                m_targets[i].m_aside += step;
                if (m_targets[i].m_aside > amplitude) {
                    m_targets[i].m_rising = !m_targets[i].m_rising;
                }
            }
            else {
                m_targets[i].m_aside -= step;
                if (m_targets[i].m_aside < -amplitude) {
                    m_targets[i].m_rising = !m_targets[i].m_rising;
                }
            }
        }
    }
    if (m_smooth) {
        float part = Clamp(p_time / interval, 0.0f, g_unk0x0060e420);
        for (int i = 1; i < m_points.Count() - 1; i++) {
            m_points[i].m_along += (m_targets[i].m_along - m_points[i].m_along) * part;
            m_points[i].m_aside += (m_targets[i].m_aside - m_points[i].m_aside) * part;
            float share = g_unk0x0060e420 / (m_points.Count() - g_unk0x0060e420);
            m_path[i] = p_side * m_points[i].m_aside
                + (p_line * share * m_points[i].m_along + p_from);
        }
    }
    else {
        for (int i = 1; i < m_points.Count() - 1; i++) {
            m_points[i].m_along = m_targets[i].m_along;
            m_points[i].m_aside = m_targets[i].m_aside;
            float share = g_unk0x0060e420 / (m_points.Count() - g_unk0x0060e420);
            m_path[i] = p_side * m_points[i].m_aside
                + (p_line * share * m_points[i].m_along + p_from);
        }
    }
    if (m_points.Count() > 0) {
        m_path[0] = p_from;
        m_path[m_points.Count() - 1] = p_to;
    }
}
