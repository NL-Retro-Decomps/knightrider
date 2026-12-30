// Constructors of a toggled presence, a wheel of a real car and a score list, and a second timed fill. The class
// names are the game's (from its RTTI); members and method names are ours.

#include "davi_rc_ptr.h"

#pragma auto_inline(off)

class CAppGameObjectDedicatedType;

class CAppGameObjectDedicated {
public:
    CAppGameObjectDedicated(void* p_unk, CAppGameObjectDedicatedType* p_type); // dedicated_object_constructor.cpp
    virtual ~CAppGameObjectDedicated();

    char m_unk0x04[0x134];
};

class CGOTogglePresenceType;

class CGOTogglePresence : public CAppGameObjectDedicated {
public:
    CGOTogglePresence(void* p_unk, CGOTogglePresenceType* p_type);
    virtual ~CGOTogglePresence();

    bool m_unk0x138;
};

// FUNCTION: KNIGHTRIDER 0x00436350
CGOTogglePresence::CGOTogglePresence(void* p_unk, CGOTogglePresenceType* p_type)
    : CAppGameObjectDedicated(p_unk, reinterpret_cast<CAppGameObjectDedicatedType*>(p_type)), m_unk0x138(true)
{
}

class CLeaf0x004d1700 {
public:
    CLeaf0x004d1700* Unk0x004d1700(int p_unk1, int p_unk2);
};

class __declspec(novtable) CUnkWheelInfoBase {
public:
    CUnkWheelInfoBase(int p_unk1, int p_unk2)
    {
        reinterpret_cast<CLeaf0x004d1700*>(this)->Unk0x004d1700(p_unk1, p_unk2);
    }
    virtual ~CUnkWheelInfoBase();

    int m_unk0x04;
    int m_unk0x08;
};

// VTABLE: KNIGHTRIDER 0x00613848
class CRealWheelInfo : public CUnkWheelInfoBase {
public:
    CRealWheelInfo(int p_unk1, int p_unk2);
    virtual ~CRealWheelInfo();

    bool m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x004d1ab0
CRealWheelInfo::CRealWheelInfo(int p_unk1, int p_unk2) : CUnkWheelInfoBase(p_unk1, p_unk2), m_unk0x0c(false)
{
}

class CUnkSorted;

// At 0x00531790.
int Unk0x00531790(CDaviRCPtr<CUnkSorted> p_entry, const int& p_key);

typedef int (*CUnkScoreOrder)(CDaviRCPtr<CUnkSorted> p_entry, const int& p_key);

class CGameScore {
public:
    CGameScore();
    virtual ~CGameScore();

    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    CUnkScoreOrder m_order; // 0x18
    bool m_unk0x1c;
};

// FUNCTION: KNIGHTRIDER 0x00531760
CGameScore::CGameScore()
    : m_unk0x04(0), m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0), m_order(Unk0x00531790), m_unk0x1c(false)
{
}

struct CUnkTimedEvent {
    int m_unk0x00;
    float m_time; // 0x04
};

class CUnkLateTimedFill {
public:
    void Unk0x00508450(const CUnkTimedEvent* p_event, float* p_share);

    char m_unk0x00[0x148];
    float m_unk0x148;
};

// FUNCTION: KNIGHTRIDER 0x00508450
void CUnkLateTimedFill::Unk0x00508450(const CUnkTimedEvent* p_event, float* p_share)
{
    m_unk0x148 += p_event->m_time;
    if (m_unk0x148 > 0.35f) {
        *p_share = 1.0f;
    }
    else {
        *p_share = m_unk0x148 * 2.857143f;
    }
}

// VTABLE: KNIGHTRIDER 0x00613800
class CRayCastWheelInfo : public CUnkWheelInfoBase {
public:
    CRayCastWheelInfo(int p_unk1, int p_unk2);
    virtual ~CRayCastWheelInfo();

    int m_unk0x0c;
    bool m_unk0x10;
    bool m_unk0x11;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20[3]; // 0x20
    int m_unk0x2c[3]; // 0x2c
    int m_unk0x38[3]; // 0x38
    int m_unk0x44;
    int m_unk0x48;
    int m_unk0x4c;
    int m_unk0x50;
    int m_unk0x54;
    int m_unk0x58;
    bool m_unk0x5c;
};

// FUNCTION: KNIGHTRIDER 0x004d1720
CRayCastWheelInfo::CRayCastWheelInfo(int p_unk1, int p_unk2)
    : CUnkWheelInfoBase(p_unk1, p_unk2), m_unk0x0c(0), m_unk0x10(false), m_unk0x11(false), m_unk0x14(0),
      m_unk0x18(0), m_unk0x1c(0), m_unk0x44(0), m_unk0x48(0), m_unk0x4c(0), m_unk0x50(0), m_unk0x54(0),
      m_unk0x58(0), m_unk0x5c(false)
{
    m_unk0x20[0] = 0;
    m_unk0x2c[0] = 0;
    m_unk0x38[0] = 0;
    m_unk0x20[1] = 0;
    m_unk0x2c[1] = 0;
    m_unk0x38[1] = 0;
    m_unk0x20[2] = 0;
    m_unk0x2c[2] = 0;
    m_unk0x38[2] = 0;
}
