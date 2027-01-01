// The step of the object that lets an animation run, stop or repeat. The names are ours, except CGOTimeControllerAnimation,
// which is the game's (from its RTTI).

struct CUnkPlayedAnimation {
    char m_unk0x00[0x0c];
    float m_rate; // 0x0c
};

struct CUnkControllerStep {
    float Now() const { return m_now; }

    float m_now;     // 0x00
    float m_elapsed; // 0x04
};

class CUnkFadingShown {
public:
    void Unk0x0052d840(float p_time); // legal_text_fade.cpp
};

class CGOTimeControllerAnimation {
public:
    void Unk0x0052d940(const CUnkControllerStep* p_step);

    void Show() { reinterpret_cast<CUnkFadingShown*>(this)->Unk0x0052d840(m_time); }

    void Step(float elapsed, float rate)
    {
        switch (m_mode) {
        case 0:
            m_time += elapsed;
            if (!(m_time * rate < m_end)) {
                m_mode = 3;
                m_time = m_end / rate;
            }
            break;
        case 1:
            m_time -= elapsed;
            if (!(m_time * rate > m_begin)) {
                m_mode = 3;
                m_time = m_begin / rate;
            }
            break;
        case 2: {
            float length = m_end - m_begin;
            m_time += elapsed;
            while (!(m_time * rate < m_end)) {
                m_time -= length / rate;
            }
            break;
        }
        }
    }

    char m_unk0x00[0xc4];
    CUnkPlayedAnimation** m_animations; // 0xc4
    int m_count;                        // 0xc8
    char m_unk0xcc[0xd0 - 0xcc];
    bool m_on; // 0xd0
    char m_unk0xd1[0xe8 - 0xd1];
    float m_time;  // 0xe8
    int m_mode;    // 0xec: 0 forward, 1 backward, 2 again and again, 3 stands still, 4 by the clock
    float m_begin; // 0xf0
    float m_end;   // 0xf4
};

// FUNCTION: KNIGHTRIDER 0x0052d940
void CGOTimeControllerAnimation::Unk0x0052d940(const CUnkControllerStep* p_step)
{
    if (m_on) {
        float rate = 1.0f;
        if (m_count > 0) {
            rate = m_animations[0]->m_rate;
        }
        if (m_mode == 4) {
            if (p_step->Now() != m_time) {
                m_time = p_step->Now();
            }
        }
        else {
            Step(p_step->m_elapsed, rate);
        }
        Show();
    }
}
