// One step of an effect that plays an animation. CEffectAnimationController is the game's name (from its RTTI), the
// others are ours.

#include "effect_animation_controller.h"
#include "effect_node_controller.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

// Moves the time of the animation on, as its type says. It stops at an end, or starts again when it is looped. Gives
// whether the time is to be shown, which it always is, also for an animation that stands still.
static inline int StepTime(CEffectAnimationController* p_effect, float p_passed, float p_frequency)
{
    if (p_effect->m_type == c_animationGameTime) {
        p_effect->m_time += p_passed;
        return 1;
    }
    switch (p_effect->m_type) {
    case c_animationForwards:
        p_effect->m_time += p_passed;
        if (p_effect->m_time * p_frequency >= p_effect->m_end) {
            p_effect->m_time = p_effect->m_end / p_frequency;
            p_effect->m_type = c_animationStill;
        }
        return 1;
    case c_animationBackwards:
        p_effect->m_time -= p_passed;
        if (p_effect->m_time * p_frequency <= p_effect->m_start) {
            p_effect->m_time = p_effect->m_start / p_frequency;
            p_effect->m_type = c_animationStill;
        }
        return 1;
    case c_animationLooped: {
        float length = p_effect->m_end - p_effect->m_start;
        p_effect->m_time += p_passed;
        while (p_effect->m_time * p_frequency >= p_effect->m_end) {
            p_effect->m_time -= length / p_frequency;
        }
        return 1;
    }
    }
    return 1;
}

// The animation can slow down in the last phase and speed up in the first; otherwise it stands still in them. Gives
// whether the time is to be shown.
static inline int MoveTime(CEffectAnimationController* p_effect, float p_passed, float p_frequency)
{
    if (p_effect->m_phase == c_phaseOut) {
        if (!p_effect->m_stopProgressive) {
            return 0;
        }
        p_passed *= p_effect->m_countdown.m_left;
    }
    else if (p_effect->m_phase == c_phaseIn) {
        if (!p_effect->m_startProgressive) {
            return 0;
        }
        float left = p_effect->m_countdown.m_left;
        left = g_unk0x0060e420 - left;
        p_passed *= left;
    }
    if (p_passed > 0.0f) {
        return StepTime(p_effect, p_passed, p_frequency);
    }
    return 0;
}

// Only the first step at a moment counts.
// Does not match yet: the end of an animation that runs backwards is written out (the division, the two stores and the
// result), where the original jumps into that of one that runs forwards. The jumps differ in length because of it.
// FUNCTION: KNIGHTRIDER 0x004ea810
void CEffectAnimationController::Unk0x004ea810(const CUnkEffectStep* p_step)
{
    if (m_phase == c_phaseGone || !m_running || p_step->Now() == m_lastStep) {
        return;
    }
    m_lastStep = p_step->Now();
    const CUnkEffectControllers& controllers = m_controllers;
    float frequency = 1.0f;
    if (controllers.m_count > 0) {
        frequency = controllers.m_items[0]->m_frequency;
    }
    int show = MoveTime(this, p_step->m_passed, frequency);
    Unk0x004ea5d0(m_time, p_step->Now(), show);
    if (m_phase == c_phaseFull) {
        m_fullTime += p_step->m_passed;
        if (m_maxTime > 0.0f && m_fullTime > m_maxTime) {
            Unk0x004ea450();
        }
    }
}
