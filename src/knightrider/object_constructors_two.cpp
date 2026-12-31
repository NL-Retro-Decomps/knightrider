// More constructors that hand their arguments to a base and set a few members. Class names with "Unk" are ours,
// the others are the game's (from its RTTI); member names are ours. The base constructors are not written yet.

#include "davi_array.h"
#include "davi_string.h"

class CDaviGameObjectSPOStartEndType;

class CDaviDirectInputDevice {
public:
    CDaviDirectInputDevice();
    virtual ~CDaviDirectInputDevice();

    char m_unk0x04[0x7c];
};

class CAIGoalComponent {
public:
    CAIGoalComponent();
    virtual ~CAIGoalComponent();
};

class CDaviGameObject {
public:
    CDaviGameObject(void* p_a, void* p_b);
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

// The physics of an object: the table pointer is a member here, set by its own constructor.
// VTABLE: KNIGHTRIDER 0x00613004
class CDaviGameObjectPhysics {
public:
    CDaviGameObjectPhysics() : m_unk0x04(0), m_unk0x08(false), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0) {}
    virtual ~CDaviGameObjectPhysics();

    int m_unk0x04;
    bool m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
};

class CUnkObject0x0052e9e0 {
public:
    CUnkObject0x0052e9e0(int p_unk, void* p_owner);
    virtual ~CUnkObject0x0052e9e0();

    char m_unk0x04[0x118];
};

class CDaviKeyboardDevice : public CDaviDirectInputDevice {
public:
    CDaviKeyboardDevice();

    int m_unk0x80;
    char m_unk0x84[0x100];
    bool m_unk0x184;
};

// The game calls it CAIGoalComposite (from its RTTI).
// VTABLE: KNIGHTRIDER 0x00615470
class CAIGoalComposite : public CAIGoalComponent {
public:
    CAIGoalComposite();

    DaviArray<void*> m_unk0x04;
    DaviArray<void*> m_unk0x10;
};

// VTABLE: KNIGHTRIDER 0x00613264
class CDaviGameObjectWithPhysics : public CDaviGameObject {
public:
    CDaviGameObjectWithPhysics(void* p_unk, CDaviGameObjectSPOStartEndType* p_type);

    CDaviGameObjectPhysics m_physics; // 0xc4
};

// VTABLE: KNIGHTRIDER 0x006165cc
class CUnkObject0x0052ece0 : public CUnkObject0x0052e9e0 {
public:
    CUnkObject0x0052ece0(int p_unk, void* p_owner);

    bool m_unk0x11c;
    int m_unk0x120;
    bool m_unk0x124;
    float m_unk0x128;
    DaviString m_unk0x12c;
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004c87d0
CDaviKeyboardDevice::CDaviKeyboardDevice() : m_unk0x80(0), m_unk0x184(false)
{
}

// FUNCTION: KNIGHTRIDER 0x00519350
CAIGoalComposite::CAIGoalComposite()
{
}

// FUNCTION: KNIGHTRIDER 0x004be3b0
CDaviGameObjectWithPhysics::CDaviGameObjectWithPhysics(void* p_unk, CDaviGameObjectSPOStartEndType* p_type)
    : CDaviGameObject(p_unk, p_type)
{
}

// FUNCTION: KNIGHTRIDER 0x0052ece0
CUnkObject0x0052ece0::CUnkObject0x0052ece0(int p_unk, void* p_owner)
    : CUnkObject0x0052e9e0(p_unk, p_owner), m_unk0x11c(false), m_unk0x124(false), m_unk0x128(99999.0f), m_unk0x12c("")
{
}

struct CUnkWheelPoint {
    CUnkWheelPoint() {}
    CUnkWheelPoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

// VTABLE: KNIGHTRIDER 0x006133cc
class CGOPhysicalVehicle : public CDaviGameObjectPhysics {
public:
    CGOPhysicalVehicle();
    virtual ~CGOPhysicalVehicle();

    CUnkWheelPoint m_wheels[4]; // 0x18
    DaviString m_unk0x48;
    DaviString m_unk0x4c;
    int m_unk0x50;
    int m_unk0x54;
    bool m_unk0x58;
};

// FUNCTION: KNIGHTRIDER 0x004c0560
CGOPhysicalVehicle::CGOPhysicalVehicle() : m_unk0x4c(""), m_unk0x50(4), m_unk0x54(0), m_unk0x58(false)
{
    for (int i = 0; i < 4; i++) {
        m_wheels[i] = CUnkWheelPoint(0, 0, 0);
    }
}
