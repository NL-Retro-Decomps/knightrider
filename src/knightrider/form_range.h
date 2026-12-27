#ifndef FORM_RANGE_H
#define FORM_RANGE_H

#include "form_bases.h"

// Four values that the constructor writes together. That one comes in as a value and one straight from the
// constant follows from the two ways they are copied (0x545383 and 0x4194d0; LIKELY, this form is the one that matches).
struct CUnkFormRange {
    CUnkFormRange(float p_first) : m_unk0x45c(p_first), m_unk0x460(g_unk0x00613b5c), m_unk0x464(1.0f), m_unk0x468(true)
    {
    }

    float m_unk0x45c;
    float m_unk0x460;
    float m_unk0x464;
    bool m_unk0x468;
};

#endif
