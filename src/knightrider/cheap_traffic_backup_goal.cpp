// The driver that backs up when it is stuck behind another car. CAIGoalBackup is the game's name (from its RTTI), the
// others are ours.

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}
    float m_x, m_y, m_z;
};

inline CUnkVector operator+(const CUnkVector& a, const CUnkVector& b)
{
    return CUnkVector(a.m_x + b.m_x, a.m_y + b.m_y, a.m_z + b.m_z);
}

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

class CUnkBody {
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
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c(int p_unk0, int p_unk1, int p_unk2);

    float Speed() const { return m_speed; }

    char m_unk0x04[0x1f8 - 0x04];
    CUnkVector m_place; // 0x1f8
    CUnkTurn m_turn;    // 0x204
    char m_unk0x228[0x240 - 0x228];
    float m_speed; // 0x240
};

struct CUnkBodyHolder {
    char m_unk0x00[8];
    CUnkBody* m_body; // 0x08
};

struct CUnkGoalTick {
    int m_unk0x00;
    float Step() const { return m_step; }
    float m_step; // 0x04
    int m_unk0x08;
    struct CUnkChain51e070* m_unk0x0c;
};

class CUnkBackedCar {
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
    virtual void V64(CUnkGoalTick* p_tick, const CUnkVector& p_place, const CUnkVector& p_ahead, float p_speed,
        float p_wanted, bool p_a, bool p_b);

    void Stop()
    {
        m_unk0xf4 = 0.0f;
        m_unk0xf0 = 0.0f;
    }

    char m_unk0x04[0xdc - 0x04];
    CUnkBodyHolder* m_holder; // 0xdc
    char m_unk0xe0[0xf0 - 0xe0];
    float m_unk0xf0;
    float m_unk0xf4;
    char m_unk0xf8[0x1a8 - 0xf8];
    bool m_unk0x1a8;
};

int Unk0x0051e060(void* p_car);                  // leaf_getters_50e.cpp: the body of a car
int Unk0x0051e070(CUnkChain51e070* p_unk);       // small_passers.cpp: the car of the player
int Unk0x0051e080(void* p_first, void* p_second); // leaf_getters_50e.cpp: how far the first is ahead of the second

class CAIGoalBackup {
public:
    void Unk0x00522580(CUnkGoalTick* p_tick);

    enum { c_backing = 1, c_stopping = 3, c_waiting = 4 };

    int m_unk0x00[3];
    CUnkBackedCar* m_car; // 0x0c
    int m_unk0x10[2];
    float m_longest; // 0x18
    float m_wanted;  // 0x1c
    bool m_judges;   // 0x20
    int m_ahead;     // 0x24
    int m_behind;    // 0x28
    float m_unk0x2c;
    float m_unk0x30;
    float m_unk0x34;
    float m_passed; // 0x38
    float m_total;  // 0x3c
    int m_unk0x40;
    int m_state; // 0x44
};

// FUNCTION: KNIGHTRIDER 0x00522580
void CAIGoalBackup::Unk0x00522580(CUnkGoalTick* p_tick)
{
    m_passed += p_tick->Step();
    switch (m_state) {
    case c_backing:
        if (m_passed > m_longest) {
            m_state = c_waiting;
        }
        break;
    case c_waiting:
        m_car->m_unk0x1a8 = false;
        m_passed = 0.0f;
        break;
    }
    if (m_judges) {
        m_total += p_tick->Step();
        CUnkBackedCar* car = m_car;
        int own = Unk0x0051e060(car);
        CUnkChain51e070* chain = p_tick->m_unk0x0c;
        int other = Unk0x0051e060(reinterpret_cast<void*>(Unk0x0051e070(chain)));
        int lead = Unk0x0051e080(reinterpret_cast<void*>(own), reinterpret_cast<void*>(other));
        if ((lead >= m_ahead && m_total >= m_unk0x2c) || (lead <= -m_behind && m_total >= m_unk0x34)
            || (lead > -m_behind && m_total >= m_unk0x30 && lead < m_ahead)) {
            m_state = c_stopping;
        }
    }
    switch (m_state) {
    case c_backing: {
        CUnkVector offset(0.0f, -100.0f, 0.0f);
        CUnkBody* body = m_car->m_holder->m_body;
        CUnkVector place = body->m_turn.Unk0x005b2e00(offset) + body->m_place;
        CUnkVector ahead;
        m_car->m_holder->m_body->m_turn.Column(ahead);
        m_car->V64(p_tick, place, ahead, m_car->m_holder->m_body->Speed(), m_wanted, false, true);
        break;
    }
    case c_stopping:
        m_car->m_holder->m_body->V7c(-1, 1, 1);
        m_car->Stop();
        m_state = c_waiting;
        break;
    }
}
