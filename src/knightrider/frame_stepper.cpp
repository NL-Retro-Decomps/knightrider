// Stepping the shown frame of an animation. The names are ours.

int Unk0x004de960(int p_low, int p_high); // a number between the two

struct CUnkFrameClock {
    float Time() const { return m_time; }
    float Elapsed() const { return m_elapsed; }

    float m_time;    // 0x00
    float m_elapsed; // 0x04
};

struct CUnkFrameSet {
    char m_unk0x00[0x08];
    int m_mode; // 0x08
    char m_unk0x0c[0x18 - 0x0c];
    int m_count; // 0x18
};

class CUnkFrameStepper {
public:
    void Unk0x004f9dd0(const CUnkFrameClock& p_clock);

    char m_unk0x00[0x08];
    float m_lastTime; // 0x08
    float m_left;     // 0x0c
    float m_interval; // 0x10
    short m_frame;    // 0x14
    bool m_upward;    // 0x16
    void* m_shown;    // 0x18
    CUnkFrameSet* m_set; // 0x1c
};

// Does not match yet: the original tests the three modes one by one.
// FUNCTION: KNIGHTRIDER 0x004f9dd0
void CUnkFrameStepper::Unk0x004f9dd0(const CUnkFrameClock& p_clock)
{
    if (!m_shown || p_clock.Time() == m_lastTime) {
        return;
    }
    m_lastTime = p_clock.Time();
    if (!m_set->m_mode) {
        return;
    }
    m_left -= p_clock.Elapsed();
    if (m_left < 0.0f) {
        m_left = m_interval;
        switch (m_set->m_mode) {
        case 3:
            if (m_upward) {
                if (++m_frame == m_set->m_count) {
                    m_upward = false;
                    m_frame = m_set->m_count - 2;
                }
            }
            else if (m_frame == 0) {
                m_frame = 1;
                m_upward = true;
            }
            else {
                m_frame--;
            }
            break;
        case 2:
        default:
            if (m_upward) {
                if (++m_frame == m_set->m_count) {
                    m_frame = 0;
                }
            }
            else if (m_frame == 0) {
                m_frame = m_set->m_count - 1;
            }
            else {
                m_frame--;
            }
            break;
        case 1:
            m_frame = Unk0x004de960(0, m_set->m_count - 1);
            break;
        }
    }
}
