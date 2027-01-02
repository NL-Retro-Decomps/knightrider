// Stepping the events of a particle effect and dropping those that are over. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct CUnkStepOfTime {
    float Seconds() const { return m_seconds; }

    int m_unk0x00;
    float m_seconds; // 0x04
};

class CUnkRunningEvent : public CDaviRC {
public:
    virtual void V04();
    virtual void V08();
    virtual void Step(const CUnkStepOfTime* p_step); // 0x0c
    virtual bool IsOver();                           // 0x10

    char m_unk0x08[0x80 - 0x08];
    bool m_mayEnd; // 0x80
};

struct CUnkCurveKey;

class CUnkCurve {
public:
    float Unk0x004fae90(const CUnkCurveKey* p_key) const; // leaf_methods_four.cpp
};

class CUnkPowered {
public:
    void Unk0x004b83d0(float p_seconds);

    char m_unk0x00[0x08];
    CUnkCurve* m_curve;   // 0x08
    char m_at[4];           // 0x0c
};

class CUnkEventRunner {
public:
    void Unk0x004f7520(const CUnkStepOfTime* p_step);

    char m_unk0x00[0x10];
    float m_rate;             // 0x10
    CUnkPowered* m_source;  // 0x14
    char m_unk0x18[0xa0 - 0x18];
    float m_gathered; // 0xa0
    DaviArray<CDaviRCPtr<CUnkRunningEvent> > m_events; // 0xa4
};

// FUNCTION: KNIGHTRIDER 0x004f7520
void CUnkEventRunner::Unk0x004f7520(const CUnkStepOfTime* p_step)
{
    if (m_source) {
        m_source->Unk0x004b83d0(p_step->Seconds());
        CUnkCurve* curve = m_source->m_curve;
        m_rate = curve->Unk0x004fae90(reinterpret_cast<CUnkCurveKey*>(m_source->m_at));
    }
    int i = 0;
    m_gathered += p_step->Seconds() * m_rate;
    while (i < m_events.Count()) {
        m_events[i]->Step(p_step);
        if (m_events[i]->m_mayEnd && m_events[i]->IsOver()) {
            m_events.Remove(i, 1);
        }
        else {
            i++;
        }
    }
}
