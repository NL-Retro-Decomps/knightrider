// How an animation controller fades in and out. The class name CEffectAnimationController is the game's (from its
// RTTI); the other names are ours.

#include "effect_animation_controller.h"

#pragma auto_inline(off)

// Starts the first phase when the effect is on, and the last when it is off.
// Every instruction is that of the original. The score is low because the size of this function in
// data/knightrider.csv (224 bytes) takes in the next one, 0x004ea3a0.
// FUNCTION: KNIGHTRIDER 0x004ea370
void CEffectAnimationController::Unk0x004ea370()
{
    if (m_on) {
        if (m_running) {
            Unk0x004ea3a0();
        }
    }
    else if (m_running) {
        Unk0x004ea500();
    }
}

// Starts the first phase when the effect is in the last one or gone. In the last one the start delay is multiplied by
// the share of that phase that is left.
// FUNCTION: KNIGHTRIDER 0x004ea3a0
void CEffectAnimationController::Unk0x004ea3a0()
{
    if (m_phase >= c_phaseOut && m_phase <= c_phaseGone) {
        float time = m_startDelay;
        if (time > 0.0f) {
            if (m_phase == c_phaseOut) {
                time *= m_countdown.m_left;
            }
            if (time > 0.0f) {
                m_phase = c_phaseIn;
                m_countdown.Start(time);
                return;
            }
        }
        m_phase = c_phaseFull;
        m_fullTime = 0.0f;
        m_countdown.Start(g_unk0x00613b5c);
    }
}

// Whether the last phase has still to begin. That this is a function of its own was found by trying: only so does the
// compiler make the jump table of 0x004ea500.
static inline bool IsBeforeLastPhase(const CEffectAnimationController* p_effect)
{
    switch (p_effect->m_phase) {
    case c_phaseIn:
    case c_phaseFull:
        return true;
    case c_phaseOut:
    case c_phaseGone:
        return false;
    default:
        return true;
    }
}

// Starts the last phase, unless the effect is in it already or gone.
// Every instruction and the jump table at 0x004ea518 are those of the original. The score is lower because the size in
// data/knightrider.csv (24 bytes) leaves the table out.
// FUNCTION: KNIGHTRIDER 0x004ea500
void CEffectAnimationController::Unk0x004ea500()
{
    if (IsBeforeLastPhase(this)) {
        Unk0x004ea450();
    }
}
