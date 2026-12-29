// Constructors of types of game objects and force systems. The class names are the game's (from its RTTI), the
// member names are ours. The vtables are annotated where the destructors are.

#include "shared_bases.h"

// GLOBAL: KNIGHTRIDER 0x0063a770
const char* g_unk0x0063a770 = "Waypoint"; // the name of the waypoint type

struct CUnkObject0x00488e60 {
    CUnkObject0x00488e60(bool p_first, bool p_second); // in leaf_methods_three.cpp

    char m_unk0x00[0x24];
};

struct CUnk0x0048f090 {
    CUnk0x0048f090(); // in small_families.cpp

    char m_unk0x00[0x18];
};

class CGOMineType : public CDaviGameObjectType {
public:
    CGOMineType();
    virtual ~CGOMineType();

    CUnkObject0x00488e60 m_unk0x34;
};

// FUNCTION: KNIGHTRIDER 0x00423140
CGOMineType::CGOMineType() : CDaviGameObjectType("Mine"), m_unk0x34(false, false)
{
}

// VTABLE: KNIGHTRIDER 0x006129cc
class CDaviGameObjectWaypointType : public CDaviGameObjectType {
public:
    CDaviGameObjectWaypointType();
    virtual ~CDaviGameObjectWaypointType() {}
};

// SYNTHETIC: KNIGHTRIDER 0x004ab4b0
// CDaviGameObjectWaypointType::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004ab450
CDaviGameObjectWaypointType::CDaviGameObjectWaypointType() : CDaviGameObjectType(g_unk0x0063a770)
{
}

class CAICheapTrafficVehicleType : public CDaviGameObjectType {
public:
    CAICheapTrafficVehicleType();
    virtual ~CAICheapTrafficVehicleType();

    int m_unk0x34;
    CUnk0x0048f090 m_unk0x38;
    bool m_unk0x50;
};

// FUNCTION: KNIGHTRIDER 0x0051f920
CAICheapTrafficVehicleType::CAICheapTrafficVehicleType()
    : CDaviGameObjectType("CheapTrafficVehicle"), m_unk0x34(0), m_unk0x50(false)
{
}

class CDaviRaceGameObjectAnimationType : public CDaviGameObjectType {
public:
    CDaviRaceGameObjectAnimationType(const DaviString& p_name);
};

// VTABLE: KNIGHTRIDER 0x0060fde8
class CDaviGameObjectIntroCameraAnimationType : public CDaviRaceGameObjectAnimationType {
public:
    CDaviGameObjectIntroCameraAnimationType();
    virtual ~CDaviGameObjectIntroCameraAnimationType();

    int m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    bool m_unk0x40;
};

// FUNCTION: KNIGHTRIDER 0x0043a8c0
CDaviGameObjectIntroCameraAnimationType::CDaviGameObjectIntroCameraAnimationType()
    : CDaviRaceGameObjectAnimationType("IntroCameraAnimation"), m_unk0x34(0), m_unk0x38(0), m_unk0x3c(0),
      m_unk0x40(false)
{
}

class CMovieCameraTriggerType : public CDaviGameObjectPhantomType {
public:
    CMovieCameraTriggerType();
    virtual ~CMovieCameraTriggerType();

    int m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    int m_unk0x40;
    int m_unk0x44;
    int m_unk0x48;
    int m_unk0x4c;
    int m_unk0x50;
    int m_unk0x54;
    int m_unk0x58;
    DaviString m_unk0x5c;
    int m_unk0x60;
    bool m_unk0x64;
    int m_unk0x68;
    int m_unk0x6c;
};

// FUNCTION: KNIGHTRIDER 0x00431310
CMovieCameraTriggerType::CMovieCameraTriggerType()
    : CDaviGameObjectPhantomType("MovieCameraTrigger"), m_unk0x34(0), m_unk0x38(0), m_unk0x3c(0), m_unk0x40(0), m_unk0x44(0), m_unk0x48(0), m_unk0x4c(0), m_unk0x50(0), m_unk0x54(0), m_unk0x58(0),
      m_unk0x60(0), m_unk0x64(false), m_unk0x68(-1), m_unk0x6c(0)
{
}

class CForceSystemType {
public:
    CForceSystemType(const DaviString& p_name);
    virtual ~CForceSystemType();

    DaviString m_name; // 0x04
    int m_unk0x08;
    int m_unk0x0c;
    bool m_unk0x10;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004caa70
CForceSystemType::CForceSystemType(const DaviString& p_name)
    : m_name(p_name), m_unk0x08(0), m_unk0x0c(0), m_unk0x10(false)
{
}
#pragma auto_inline(on)

class CGVDownForceSystemType : public CForceSystemType {
public:
    CGVDownForceSystemType();
    virtual ~CGVDownForceSystemType();
};

// FUNCTION: KNIGHTRIDER 0x00427120
CGVDownForceSystemType::CGVDownForceSystemType() : CForceSystemType("GVDownForce")
{
}

class CKITTDownForceSystemType : public CForceSystemType {
public:
    CKITTDownForceSystemType();
    virtual ~CKITTDownForceSystemType();
};

// FUNCTION: KNIGHTRIDER 0x00427980
CKITTDownForceSystemType::CKITTDownForceSystemType() : CForceSystemType("KITTDownForce")
{
}

class CKITTTurboBoostSystemType : public CForceSystemType {
public:
    CKITTTurboBoostSystemType();
    virtual ~CKITTTurboBoostSystemType();
};

// FUNCTION: KNIGHTRIDER 0x0042b240
CKITTTurboBoostSystemType::CKITTTurboBoostSystemType() : CForceSystemType("KITTTurboBoost")
{
}
