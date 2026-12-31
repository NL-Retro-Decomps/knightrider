// A timer's progress, the priority of the break free goal, the box around a row of points and a copy of flags.
// CAIGoalBreakFree is the game's name (from its RTTI); the other names and all member names are ours.

extern const float g_unk0x00613b5c;

extern const float g_unk0x0060e420; // 1.0

class CUnk0x00532710 {
public:
    bool Unk0x00532710(float p_time);

    char m_unk0x00[0x38];
    float m_length; // 0x38
    float m_end;    // 0x3c
    float m_left;   // 0x40
    bool m_running; // 0x44
};

// FUNCTION: KNIGHTRIDER 0x00532710
bool CUnk0x00532710::Unk0x00532710(float p_time)
{
    bool running = true;
    if (m_length != g_unk0x00613b5c) {
        if (m_end == g_unk0x00613b5c) {
            m_end = p_time + m_length;
            m_left = 1.0f;
        }
        else if (p_time > m_end) {
            running = false;
            m_left = 0.0f;
        }
        else if (m_length > 0.0f) {
            m_left = (m_end - p_time) / m_length;
        }
        else {
            m_left = 0.0f;
        }
    }
    m_running = running;
    return !running;
}

struct CUnkStuckTimes {
    char m_unk0x00[0xcc];
    float m_allowed; // 0xcc
    float m_longest; // 0xd0
    char m_unk0xd4[0x1c];
    float m_stuck; // 0xf0

    float TooLong() const { return m_stuck > m_allowed ? m_stuck - m_allowed : 0.0f; }
};

class CAIGoalBreakFree {
public:
    float Unk0x005236a0(int p_unused);

    char m_unk0x00[8];
    bool m_busy;            // 0x08
    CUnkStuckTimes* m_times; // 0x0c
    char m_unk0x10[0x34];
    int m_state; // 0x44
};

// FUNCTION: KNIGHTRIDER 0x005236a0
float CAIGoalBreakFree::Unk0x005236a0(int p_unused)
{
    float priority = 0.0f;
    if (m_busy) {
        if (m_state != 4) {
            priority = g_unk0x0060e420;
        }
        else if (m_times->TooLong() > m_times->m_longest) {
            priority = g_unk0x0060e420;
        }
        else {
            priority = 0.0f;
        }
        return priority;
    }
    if (m_times->TooLong() > m_times->m_longest) {
        priority = g_unk0x0060e420;
    }
    return priority;
}

struct CUnkPoint0x00482a70 {
    float m_x;
    float m_y;
    float m_z;
};

class CUnk0x00482a70 {
public:
    void Unk0x00482a70();

    char m_unk0x00[8];
    float m_minX; // 0x08
    float m_maxX; // 0x0c
    float m_minY; // 0x10
    float m_maxY; // 0x14
    char m_unk0x18[0x0c];
    CUnkPoint0x00482a70* m_points; // 0x24
    int m_count;                   // 0x28
};

// FUNCTION: KNIGHTRIDER 0x00482a70
void CUnk0x00482a70::Unk0x00482a70()
{
    for (int i = 0; i < m_count; i++) {
        const CUnkPoint0x00482a70* point = &m_points[i];
        if (point->m_x < m_minX) {
            m_minX = point->m_x;
        }
        if (point->m_y < m_minY) {
            m_minY = point->m_y;
        }
        if (point->m_x > m_maxX) {
            m_maxX = point->m_x;
        }
        if (point->m_y > m_maxY) {
            m_maxY = point->m_y;
        }
    }
    m_minX -= 0.0f;
    m_minY -= 0.0f;
    m_maxX += 0.0f;
    m_maxY += 0.0f;
}

extern const float g_unk0x0060f554;

struct CUnkPadState {
    char m_unk0x00[0x10];
    int m_unk0x10;
    int m_unk0x14;
    float m_unk0x18;
    int m_unk0x1c;
    bool m_unk0x20;
    bool m_unk0x21;
};

class CUnk0x00506070 {
public:
    void Unk0x00506070(const CUnkPadState* p_state, void* p_unused);

    char m_unk0x000[0x230];
    int m_unk0x230;
    int m_unk0x234;
    int m_unk0x238;
    int m_unk0x23c;
    int m_unk0x240;
    int m_unk0x244;
    int m_unk0x248;
};

// FUNCTION: KNIGHTRIDER 0x00506070
void CUnk0x00506070::Unk0x00506070(const CUnkPadState* p_state, void* p_unused)
{
    bool pushed = p_state->m_unk0x18 > g_unk0x0060f554;
    m_unk0x234 = pushed != 0;
    m_unk0x238 = p_state->m_unk0x20 != 0;
    int either = p_state->m_unk0x20 || pushed;
    m_unk0x23c = static_cast<char>(either) != 0;
    m_unk0x240 = p_state->m_unk0x10 == 0;
    m_unk0x230 = p_state->m_unk0x21 != 0;
    m_unk0x244 = 0;
    m_unk0x248 = 0;
}
