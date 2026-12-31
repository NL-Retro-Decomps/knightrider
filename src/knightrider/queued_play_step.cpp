// Moving a queued animation on in time, forward or backward. All the names here are ours.

struct CUnkTick {
    int m_unk0x00;
    float m_step; // 0x04
};

class CUnkQueuedPlay {
public:
    float Unk0x00491040(void* p_unk, bool p_looping, bool p_hurry);

    int m_unk0x00[3];
    bool m_forward;  // 0x0c
    bool m_finished; // 0x0d
    int m_from;      // 0x10
    int m_to;        // 0x14
    float m_speed;   // 0x18
    int m_unk0x1c;
    float m_time;  // 0x20
    float m_start; // 0x24
    float m_end;   // 0x28
};

// FUNCTION: KNIGHTRIDER 0x00491040
float CUnkQueuedPlay::Unk0x00491040(void* p_unk, bool p_looping, bool p_hurry)
{
    float speed = m_speed;
    if (p_hurry) {
        speed += speed;
    }
    float step = static_cast<CUnkTick*>(p_unk)->m_step;
    if (m_forward) {
        m_time = m_time + step * speed;
    }
    else {
        m_time = m_time - step * speed;
    }
    m_finished = m_forward ? m_time > m_end : m_time < m_end;
    if (m_finished) {
        if (p_looping) {
            if (m_from == m_to) {
                m_time = m_start;
            }
            else {
            if (m_forward) {
                if (m_time > m_end) {
                    float length = m_start - m_end;
                    do {
                        m_time += length;
                    } while (m_time > m_end);
                }
            }
            else {
                if (m_time < m_end) {
                    float length = m_start - m_end;
                    do {
                        m_time += length;
                    } while (m_time < m_end);
                }
            }
            }
        }
        else {
            m_time = m_end;
        }
    }
    return m_time;
}
