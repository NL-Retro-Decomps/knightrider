// Constructors of three classes whose own members are small. The class names are the game's (from its RTTI, with the
// tables that the constructors set); members and method names are ours.

#include "davi_rc.h"

// VTABLE: KNIGHTRIDER 0x006134ac
class CDaviIOProperty : public CDaviRC {
public:
    CDaviIOProperty(int p_unk1, int p_unk2);
    virtual ~CDaviIOProperty(); // deleting_destructors.cpp

    int m_unk0x08;
    int m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x004c7860
CDaviIOProperty::CDaviIOProperty(int p_unk1, int p_unk2) : m_unk0x08(p_unk2), m_unk0x0c(p_unk1)
{
}

// Its own table is in inline_destructors.cpp. That the number is set here, by the base, follows from the order: it comes
// before the table, and the member of the callback after it.
class __declspec(novtable) IVP_Listener_Collision {
public:
    IVP_Listener_Collision(int p_unk) : m_unk0x04(p_unk) {}
    virtual void Unk0x00(void* p_event);
    virtual void Unk0x04(void* p_event);
    virtual void Unk0x08(void* p_event);
    virtual void Unk0x0c(void* p_event);
    virtual ~IVP_Listener_Collision() {}

    int m_unk0x04;
};

// Listens to one body. What it does when things touch is in leaf_methods_four.cpp (0x004cd410, 0x004cd480 and 0x004cd510).
// VTABLE: KNIGHTRIDER 0x00613678
class CPhysicalObjectCollisionCallback : public IVP_Listener_Collision {
public:
    CPhysicalObjectCollisionCallback(int p_body);

    int m_body; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004cd3d0
CPhysicalObjectCollisionCallback::CPhysicalObjectCollisionCallback(int p_body) : IVP_Listener_Collision(5)
{
    m_body = p_body;
}

// Nothing but the numbers that CRealWheelInfo and CRayCastWheelInfo share: every function in its table is pure.
// VTABLE: KNIGHTRIDER 0x006137b8
class CWheelInfo {
public:
    CWheelInfo(int p_unk1, int p_unk2);

    virtual void Unk0x00() = 0;
    virtual void Unk0x04() = 0;
    virtual void Unk0x08() = 0;
    virtual void Unk0x0c() = 0;
    virtual void Unk0x10() = 0;
    virtual void Unk0x14() = 0;
    virtual void Unk0x18() = 0;
    virtual void Unk0x1c() = 0;
    virtual void Unk0x20() = 0;
    virtual void Unk0x24() = 0;
    virtual void Unk0x28() = 0;
    virtual void Unk0x2c() = 0;
    virtual void Unk0x30() = 0;
    virtual void Unk0x34() = 0;
    virtual void Unk0x38() = 0;
    virtual void Unk0x3c() = 0;
    virtual void Unk0x40() = 0;

    int m_unk0x04;
    int m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x004d1700
CWheelInfo::CWheelInfo(int p_unk1, int p_unk2) 
{
    m_unk0x04 = p_unk1;
    m_unk0x08 = p_unk2;
}
