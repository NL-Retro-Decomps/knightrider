// The step of the object that runs the time of a row of animations. CGOTimeControllerAnimation is the game's name (from
// its RTTI); the other names are ours.

// As in time_controller.cpp, whose 0x0052dac0 writes the same value in all items.
struct TimeControllerItem {
    char m_unk0x00[0x0c];
    float m_unk0x0c; // the speed: 0x0052d510 fills it from the key "frequency", and 0x0052d940 multiplies the time by it
};

class CUnkFadingShown {
public:
    void Unk0x0052d840(float p_time); // legal_text_fade.cpp
};

struct CUnkAnimationTick {
    float m_time;  // 0x00
    float m_delta; // 0x04

    float Time() const { return m_time; }
    float Delta() const { return m_delta; }
};

class CGOTimeControllerAnimation {
public:
    void Unk0x0052d940(const CUnkAnimationTick* p_tick);

    // What the time does. CONFIRMED: 0x0052d510 reads the key "AnimType" and compares it with "Forwards", "Backwards" and
    // "Looped"; anything else gives 3. If "UseGameTime" is on, it gives 4 and does not read "AnimType".
    enum {
        c_forwards = 0,  // goes up, and stops at the end
        c_backwards = 1, // goes down, and stops at the beginning
        c_looped = 2,    // goes up, and begins again
        c_stopped = 3,   // stays
        c_gameTime = 4   // is the time of the tick
    };

    char m_unk0x00[0xc4];
    TimeControllerItem** m_items; // 0xc4
    int m_count;                  // 0xc8
    char m_unk0xcc[0xd0 - 0xcc];
    bool m_on; // 0xd0
    char m_unk0xd1[0xe8 - 0xd1];
    float m_time;  // 0xe8
    int m_mode;    // 0xec
    float m_first; // 0xf0: "Start" / 30
    float m_last;  // 0xf4: ("Duration" - 1) / 30 + m_first
};

// FUNCTION: KNIGHTRIDER 0x0052d940
void CGOTimeControllerAnimation::Unk0x0052d940(const CUnkAnimationTick* p_tick)
{
    if (m_on) {
        float speed = 1.0f;
        if (m_count > 0) {
            speed = m_items[0]->m_unk0x0c;
        }
        if (m_mode == c_gameTime) {
            if (p_tick->Time() != m_time) {
                m_time = p_tick->Time();
            }
        }
        else {
            float delta = p_tick->Delta();
            switch (m_mode) {
            case c_forwards:
                m_time += delta;
                if (m_time * speed >= m_last) {
                    m_mode = c_stopped;
                    m_time = m_last / speed;
                }
                break;
            case c_backwards:
                m_time -= delta;
                if (m_time * speed <= m_first) {
                    m_mode = c_stopped;
                    m_time = m_first / speed;
                }
                break;
            case c_looped: {
                float length = m_last - m_first;
                m_time += delta;
                while (m_time * speed >= m_last) {
                    m_time -= length / speed;
                }
                break;
            }
            }
        }
        reinterpret_cast<CUnkFadingShown*>(this)->Unk0x0052d840(m_time);
    }
}
