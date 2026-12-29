// The set of a shown string, the update of a special zone and a timed fill. CGOSpecialZoneTrigger is the game's
// name (from its RTTI); members and method names are ours.

#include "davi_string.h"

#pragma auto_inline(off)

class CUnkStringValue {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual bool Unk0x14(DaviString p_value);

    void Unk0x0043bd80(DaviString p_value);

    char m_unk0x04[0x2c - 4];
    DaviString m_unk0x2c;
    DaviString m_unk0x30;
};

// FUNCTION: KNIGHTRIDER 0x0043bd80
void CUnkStringValue::Unk0x0043bd80(DaviString p_value)
{
    if (Unk0x14(p_value)) {
        m_unk0x2c = m_unk0x30;
        m_unk0x30 = p_value;
    }
}

class CDaviGameObjectDestinationTrigger {
public:
    void Unk0x0052eb20(int p_unk);
};

class CUnk0x00426e50 {
public:
    void Unk0x00426e50(struct CUnkDriverEvent* p_event);
};

struct CUnkDriverEvent {
    int m_unk0x00;
    float m_time; // 0x04
};

class CGOSpecialZoneTrigger {
public:
    void Unk0x00426dc0(CUnkDriverEvent* p_event);

    char m_unk0x00[0x11c];
    bool m_unk0x11c;
    bool m_unk0x11d;
    float m_unk0x120;
};

// FUNCTION: KNIGHTRIDER 0x00426dc0
void CGOSpecialZoneTrigger::Unk0x00426dc0(CUnkDriverEvent* p_event)
{
    if (m_unk0x11c && m_unk0x11d) {
        reinterpret_cast<CDaviGameObjectDestinationTrigger*>(this)->Unk0x0052eb20(reinterpret_cast<int>(p_event));
        reinterpret_cast<CUnk0x00426e50*>(this)->Unk0x00426e50(p_event);
        m_unk0x120 += p_event->m_time;
    }
}

class CUnkTimedFill {
public:
    void Unk0x00508410(const CUnkDriverEvent* p_event, float* p_share);

    char m_unk0x00[0x14c];
    float m_unk0x14c;
};

// FUNCTION: KNIGHTRIDER 0x00508410
void CUnkTimedFill::Unk0x00508410(const CUnkDriverEvent* p_event, float* p_share)
{
    m_unk0x14c += p_event->m_time;
    if (m_unk0x14c > 0.35f) {
        *p_share = 1.0f;
    }
    else {
        *p_share = m_unk0x14c * 2.857143f;
    }
}
