// Steps that run for a time, two calls of the sound bank and two writes of a value. The names are ours.

#pragma auto_inline(off)

struct CUnkStepEvent {
    int m_unk0x00;
    float m_time; // 0x04
};

struct CUnkPlayStep; // the same event, as briefing_state.h describes it

// These two are in briefing_steps.cpp; the other steps are below.
class CAppGameStateBriefing {
public:
    void Unk0x0040c1d0(CUnkPlayStep* p_step);
    void Unk0x0040d180(CUnkPlayStep* p_step);

    void Unk0x0040d5b0(const CUnkStepEvent* p_event);
    void Unk0x0040ba10(const CUnkStepEvent* p_event);
    void Unk0x0040bdb0(const CUnkStepEvent* p_event);
    void Unk0x0040c300(const CUnkStepEvent* p_event);
    void Unk0x0040c9d0(const CUnkStepEvent* p_event);
    void Unk0x0040d380(const CUnkStepEvent* p_event);

    char m_unk0x00[0x10];
    int m_step; // 0x10
};

inline CUnkPlayStep* PlayStep(const CUnkStepEvent* p_event)
{
    return reinterpret_cast<CUnkPlayStep*>(const_cast<CUnkStepEvent*>(p_event));
}

class CUnkTimedStep40cfc0 {
public:
    void Unk0x0040cfc0(const CUnkStepEvent* p_event);

    char m_unk0x00[0x38];
    float m_time;  // 0x38
    float m_limit; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x0040cfc0
void CUnkTimedStep40cfc0::Unk0x0040cfc0(const CUnkStepEvent* p_event)
{
    if (m_time >= m_limit) {
        reinterpret_cast<CAppGameStateBriefing*>(this)->Unk0x0040d180(PlayStep(p_event));
    }
    else {
        m_time += p_event->m_time;
    }
}

class CUnkTimedStep40d150 {
public:
    void Unk0x0040d150(const CUnkStepEvent* p_event);

    char m_unk0x00[0x38];
    float m_time;  // 0x38
    float m_limit; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x0040d150
void CUnkTimedStep40d150::Unk0x0040d150(const CUnkStepEvent* p_event)
{
    if (m_time >= m_limit) {
        reinterpret_cast<CAppGameStateBriefing*>(this)->Unk0x0040c1d0(PlayStep(p_event));
    }
    else {
        m_time += p_event->m_time;
    }
}

class CUnk0x004d2870 {
public:
    void Unk0x004d29f0(const char* p_name, int p_value);
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

class CUnkHornButton {
public:
    void Unk0x00415a20(int p_unk);
    void Unk0x00415a40(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00415a20
void CUnkHornButton::Unk0x00415a20(int p_unk)
{
    g_unk0x0065b5f4->Unk0x004d29f0("DIM_ON_SPEECH", 0);
}

// FUNCTION: KNIGHTRIDER 0x00415a40
void CUnkHornButton::Unk0x00415a40(int p_unk)
{
    g_unk0x0065b5f4->Unk0x004d29f0("DIM_ON_SPEECH", 100);
}

extern const float g_unk0x00613b5c; // -1.0

class CUnkGauge {
public:
    virtual float Now();

    void Unk0x004de390(float p_value);

    char m_unk0x04[8];
    float m_sum;  // 0x0c
    float m_last; // 0x10
    float m_rate; // 0x14
    float m_min;  // 0x18
    float m_max;  // 0x1c
};

struct CUnkGaugeOwner {
    char m_unk0x00[0x3b4];
    CUnkGauge m_gauge; // 0x3b4
    float Value() const { return m_gauge.m_rate; } // 0x3c8
};

struct CUnkGaugeEvent {
    int m_unk0x00[2];
    CUnkGaugeOwner* m_owner; // 0x08
};

class CUnkGaugeSaver {
public:
    void Unk0x00415b20(const CUnkGaugeEvent* p_event);
    void Unk0x00415b40(const CUnkGaugeEvent* p_event);

    char m_unk0x00[0x30];
    float Value() const { return m_value; }
    float m_value; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x00415b20
void CUnkGaugeSaver::Unk0x00415b20(const CUnkGaugeEvent* p_event)
{
    CUnkGaugeOwner* owner = p_event->m_owner;
    m_value = owner->Value();
    owner->m_gauge.Unk0x004de390(0.0f);
}

// FUNCTION: KNIGHTRIDER 0x00415b40
void CUnkGaugeSaver::Unk0x00415b40(const CUnkGaugeEvent* p_event)
{
    p_event->m_owner->m_gauge.Unk0x004de390(Value());
}

// FUNCTION: KNIGHTRIDER 0x004de390
void CUnkGauge::Unk0x004de390(float p_value)
{
    p_value = m_min > p_value ? m_min : static_cast<float>(m_max < p_value ? m_max : p_value);
    if (p_value != m_rate) {
        if (m_sum != g_unk0x00613b5c) {
            float now = Now();
            if (m_sum == g_unk0x00613b5c) {
                m_sum = now;
                m_last = now;
            }
            m_sum += (now - m_last) * m_rate;
            m_last = Now();
        }
        m_rate = p_value;
    }
}

// STUB: KNIGHTRIDER 0x0040ba10
void CAppGameStateBriefing::Unk0x0040ba10(const CUnkStepEvent* p_event)
{
}

// STUB: KNIGHTRIDER 0x0040bdb0
void CAppGameStateBriefing::Unk0x0040bdb0(const CUnkStepEvent* p_event)
{
}

// STUB: KNIGHTRIDER 0x0040c300
void CAppGameStateBriefing::Unk0x0040c300(const CUnkStepEvent* p_event)
{
}

// STUB: KNIGHTRIDER 0x0040c9d0
void CAppGameStateBriefing::Unk0x0040c9d0(const CUnkStepEvent* p_event)
{
}

// STUB: KNIGHTRIDER 0x0040d380
void CAppGameStateBriefing::Unk0x0040d380(const CUnkStepEvent* p_event)
{
}

// FUNCTION: KNIGHTRIDER 0x0040d5b0
void CAppGameStateBriefing::Unk0x0040d5b0(const CUnkStepEvent* p_event)
{
    switch (m_step) {
    case 1:
        Unk0x0040ba10(p_event);
        break;
    case 2:
        Unk0x0040bdb0(p_event);
        break;
    case 4:
        reinterpret_cast<CUnkTimedStep40d150*>(this)->Unk0x0040d150(p_event);
        break;
    case 3:
        Unk0x0040c300(p_event);
        break;
    case 5:
        Unk0x0040c9d0(p_event);
        break;
    case 6:
        reinterpret_cast<CUnkTimedStep40cfc0*>(this)->Unk0x0040cfc0(p_event);
        break;
    case 7:
        Unk0x0040d380(p_event);
        break;
    }
}
