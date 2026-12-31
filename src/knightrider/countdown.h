#ifndef COUNTDOWN_H
#define COUNTDOWN_H

extern const float g_unk0x00613b5c; // -1.0

// A time to wait. The names are ours. That this is a class with a constructor of its own is STRONGLY SUPPORTED: only so
// do the constructors at 0x004e9b60, 0x005323f0 and 0x00523990 load the length as the original does.
struct CUnkCountdown {
    CUnkCountdown(float p_length) : m_length(p_length), m_end(g_unk0x00613b5c), m_left(1.0f), m_running(true) {}

    void Start(float p_length)
    {
        m_length = p_length;
        m_end = g_unk0x00613b5c;
        m_left = 1.0f;
        m_running = true;
    }

    float m_length; // 0x00, -1 for one that never ends
    float m_end;    // 0x04, -1 until the first step
    float m_left;   // 0x08, from 1 to 0
    bool m_running; // 0x0c
};

#endif
