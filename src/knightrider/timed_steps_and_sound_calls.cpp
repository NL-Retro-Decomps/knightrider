// Steps that run for a time, two calls of the sound bank and two writes of a value. The names are ours.

#pragma auto_inline(off)

struct CUnkStepEvent {
    int m_unk0x00;
    float m_time; // 0x04
};

class CUnkTimedStep40cfc0 {
public:
    void Unk0x0040cfc0(const CUnkStepEvent* p_event);
    void Unk0x0040d180(const CUnkStepEvent* p_event);

    char m_unk0x00[0x38];
    float m_time;  // 0x38
    float m_limit; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x0040cfc0
void CUnkTimedStep40cfc0::Unk0x0040cfc0(const CUnkStepEvent* p_event)
{
    if (m_time >= m_limit) {
        Unk0x0040d180(p_event);
    }
    else {
        m_time += p_event->m_time;
    }
}

// STUB: KNIGHTRIDER 0x0040d180
void CUnkTimedStep40cfc0::Unk0x0040d180(const CUnkStepEvent* p_event)
{
}

class CUnkTimedStep40d150 {
public:
    void Unk0x0040d150(const CUnkStepEvent* p_event);
    void Unk0x0040c1d0(const CUnkStepEvent* p_event);

    char m_unk0x00[0x38];
    float m_time;  // 0x38
    float m_limit; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x0040d150
void CUnkTimedStep40d150::Unk0x0040d150(const CUnkStepEvent* p_event)
{
    if (m_time >= m_limit) {
        Unk0x0040c1d0(p_event);
    }
    else {
        m_time += p_event->m_time;
    }
}

// STUB: KNIGHTRIDER 0x0040c1d0
void CUnkTimedStep40d150::Unk0x0040c1d0(const CUnkStepEvent* p_event)
{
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

class CUnkGauge {
public:
    void Unk0x004de390(float p_value);
};

struct CUnkGaugeOwner {
    char m_unk0x00[0x3b4];
    CUnkGauge m_gauge; // 0x3b4
    char m_unk0x3b5[0x3c8 - 0x3b5];
    float Value() const { return m_value; }
    float m_value; // 0x3c8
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

// STUB: KNIGHTRIDER 0x004de390
void CUnkGauge::Unk0x004de390(float p_value)
{
}
