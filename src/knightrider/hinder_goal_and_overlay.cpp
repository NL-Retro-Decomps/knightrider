// The driver that hinders another car, and an overlay that blinks. CAIGoalHinder is the game's name (from its RTTI),
// the others are ours.

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}
    float m_x, m_y, m_z;
};

struct CUnkTurn {
    CUnkVector Unk0x005b2e00(const CUnkVector& p_point) const;
    void Column(CUnkVector& p_to) const
    {
        p_to.m_x = m_entry[0][1];
        p_to.m_y = m_entry[1][1];
        p_to.m_z = m_entry[2][1];
    }
    float m_entry[3][3];
};

struct CUnkBody {
    char m_unk0x00[0x1f8];
    CUnkVector m_place;
    CUnkTurn m_turn;
    char m_unk0x228[0x240 - 0x228];
    float Speed() const { return m_speed; }
    float m_speed;
};

struct CUnkBodyHolder {
    char m_unk0x00[8];
    CUnkBody* m_body;
};

struct CUnkCar {
    char m_unk0x00[0xdc];
    CUnkBodyHolder* m_holder;
};

class CUnkSteerer {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64(int p_time, const CUnkVector& p_place, const CUnkVector& p_ahead, float p_speed, float p_wanted,
        bool p_a, bool p_b);
};

class CAIGoalHinder {
public:
    void Unk0x00526190(int p_time);
    int m_unk0x00[3];
    CUnkSteerer* m_steerer;
    int m_unk0x10[7];
    float m_ahead;
    float m_slower;
    CUnkCar* m_car;
};

inline CUnkVector operator+(const CUnkVector& a, const CUnkVector& b)
{
    return CUnkVector(a.m_x + b.m_x, a.m_y + b.m_y, a.m_z + b.m_z);
}

// FUNCTION: KNIGHTRIDER 0x00526190
void CAIGoalHinder::Unk0x00526190(int p_time)
{
    CUnkVector offset(0.0f, m_ahead, 0.0f);
    CUnkBody* body = m_car->m_holder->m_body;
    CUnkVector place = body->m_turn.Unk0x005b2e00(offset) + body->m_place;
    CUnkVector ahead;
    m_car->m_holder->m_body->m_turn.Column(ahead);
    CUnkSteerer* steerer = m_steerer;
    steerer->V64(p_time, place, ahead, m_car->m_holder->m_body->Speed(), m_car->m_holder->m_body->Speed() - m_slower,
        false, true);
}

class CUnkOverlayNode {
public:
    char m_unk0x00[0x14];
    unsigned short m_flags;
    void Hide() { m_flags |= 1; }
    void Show() { m_flags &= ~1; }
};

struct CUnkTime {
    float Now() const { return m_now; }
    float m_now;
};

class CUnk0x00552a40 {
public:
    bool IsShown(bool p_off, bool p_over) const { return m_shown && (!m_blinks || p_off || p_over); }
    void Unk0x00552d20(int p_unk);
    char m_unk0x00[0x94];
    bool m_ready;
    CUnkOverlayNode* m_node;
    char m_unk0x9c[0xcc - 0x9c];
    bool m_shown;
    bool m_blinks;
    float m_period;
    float m_start;
    int m_times;
    bool m_starting;
};

// FUNCTION: KNIGHTRIDER 0x00552d20
void CUnk0x00552a40::Unk0x00552d20(int p_unk)
{
    if (m_ready && m_node) {
        const CUnkTime* time = reinterpret_cast<const CUnkTime*>(p_unk);
        if (m_starting) {
            m_starting = false;
            m_start = time->Now();
        }
        bool off = false;
        bool over = false;
        if (m_blinks) {
            if (m_period == 0.0f) {
                m_period = 0.001f;
            }
            float passed = (time->Now() - m_start) / m_period;
            int count = (int) passed;
            off = passed - count <= 0.5f ? true : false;
            over = count >= m_times && m_times > -1;
        }
        if (!IsShown(off, over)) {
            m_node->Hide();
        }
        else {
            m_node->Show();
        }
    }
}
