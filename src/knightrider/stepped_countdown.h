#ifndef STEPPED_COUNTDOWN_H
#define STEPPED_COUNTDOWN_H

#include "countdown.h"

// A countdown with its step. The names are ours. sibling_shapes.cpp declares this struct for itself, without the
// constructor and Left, and CUnkEffectFader::Run (effect_fader.h) is the same step once more.
struct CUnkSteppedCountdown : public CUnkCountdown {
    CUnkSteppedCountdown(float p_length) : CUnkCountdown(p_length) {}

    // Brings the part that is left up to date. The first step sets the end. Gives false when the time is up. A length
    // of -1 never ends.
    bool Step(float p_now)
    {
        bool running = true;
        if (m_length != g_unk0x00613b5c) {
            if (m_end == g_unk0x00613b5c) {
                m_end = p_now + m_length;
                m_left = 1.0f;
            }
            else if (p_now > m_end) {
                m_left = 0.0f;
                running = false;
            }
            else if (m_length > 0.0f) {
                m_left = (m_end - p_now) / m_length;
            }
            else {
                m_left = 0.0f;
            }
        }
        m_running = running;
        return running;
    }
    // 0x00529640 and 0x0052c430 match only when they read the part through a method.
    float Left() const { return m_left; }
};

#endif
