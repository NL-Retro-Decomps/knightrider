// An effect that runs at a rate from a curve and keeps its last two placements. The names are ours.

extern const float g_unk0x0060e420; // 1.0

struct CUnkCurveData {
    char m_unk0x00[0x20];
    float* m_values; // 0x20
};

class CUnkPowered {
public:
    void Unk0x004b83d0(float p_time); // effect_updates.cpp

    float Value() const
    {
        short to = m_to;
        const CUnkCurveData* data = m_data;
        if (to < 0) {
            return data->m_values[m_from];
        }
        return (data->m_values[to] - data->m_values[m_from]) * m_blend + data->m_values[m_from];
    }

    char m_unk0x00[0x08];
    CUnkCurveData* m_data; // 0x08
    short m_from;          // 0x0c
    short m_to;            // 0x0e
    float m_blend;         // 0x10
};

struct CUnkPlacement {
    float m_values[13];
};

struct CUnkStep {
    float Time() const { return m_time; }

    float m_unk0x00;
    float m_time; // 0x04
};

class CUnkRatedEffect {
public:
    virtual void Unk0x00();
    virtual const CUnkPlacement& Placement(); // vtable+0x04

    void Unk0x004f14a0(const CUnkStep* p_step);

    char m_unk0x04[0x08 - 0x04];
    CUnkPlacement m_before; // 0x08
    CUnkPlacement m_now;    // 0x3c
    float m_time;           // 0x70
    float m_rate;           // 0x74
    float m_phase;          // 0x78
    CUnkPowered* m_curve;   // 0x7c
};

// FUNCTION: KNIGHTRIDER 0x004f14a0
void CUnkRatedEffect::Unk0x004f14a0(const CUnkStep* p_step)
{
    if (m_phase > g_unk0x0060e420) {
        m_phase -= static_cast<int>(m_phase);
    }
    if (m_curve) {
        m_curve->Unk0x004b83d0(p_step->Time());
        m_rate = m_curve->Value();
    }
    m_phase += p_step->Time() * m_rate;
    if (m_time < 0.0f) {
        const CUnkPlacement& placement = Placement();
        m_now = placement;
        m_before = placement;
    }
    else {
        m_before = m_now;
        m_now = Placement();
    }
    m_time = p_step->Time();
}
