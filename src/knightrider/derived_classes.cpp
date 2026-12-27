/#include "davi_string.h"

/ Constructors and destructors of derived classes that only hand over to their base. The class names are the
// game's (from its RTTI). The parameter's type and the order of the classes are ours, and the classes are
// declared only as far as needed here.

class CAppGameState {
public:
    CAppGameState(int p_unk0x04);
    virtual ~CAppGameState();
};

// VTABLE: KNIGHTRIDER 0x0060e9b8
class CAppGameStateSubmission : public CAppGameState {
public:
    CAppGameStateSubmission(int p_unk0x04);
    virtual ~CAppGameStateSubmission();
};

class CDaviCameraPropertyDynamicFollow {
public:
    CDaviCameraPropertyDynamicFollow(int p_unk0x04);
    virtual ~CDaviCameraPropertyDynamicFollow();
};

// VTABLE: KNIGHTRIDER 0x0060ee5c
class CDaviCameraPropertyDynamicFollowInside : public CDaviCameraPropertyDynamicFollow {
public:
    CDaviCameraPropertyDynamicFollowInside(int p_unk0x04);
    virtual ~CDaviCameraPropertyDynamicFollowInside();
};

// VTABLE: KNIGHTRIDER 0x0060ee78
class CDaviCameraPropertyDynamicFollowOutside : public CDaviCameraPropertyDynamicFollow {
public:
    CDaviCameraPropertyDynamicFollowOutside(int p_unk0x04);
    virtual ~CDaviCameraPropertyDynamicFollowOutside();
};

class CForceSystemType {
public:
    CForceSystemType(int p_unk0x04);
    CForceSystemType(const DaviString& p_name);
    virtual ~CForceSystemType();
};

// VTABLE: KNIGHTRIDER 0x0060f4e0
class CGVDownForceSystemType : public CForceSystemType {
public:
    CGVDownForceSystemType(int p_unk0x04);
    CGVDownForceSystemType();
    virtual ~CGVDownForceSystemType();
};

class CForceSystem {
public:
    CForceSystem(int p_unk0x04);
    virtual ~CForceSystem();
};

// VTABLE: KNIGHTRIDER 0x0060f4f0
class CGVDownForceSystem : public CForceSystem {
public:
    CGVDownForceSystem(int p_unk0x04);
    virtual ~CGVDownForceSystem();
};

// VTABLE: KNIGHTRIDER 0x0060f4fc
class CKITTDownForceSystemType : public CForceSystemType {
public:
    CKITTDownForceSystemType(int p_unk0x04);
    CKITTDownForceSystemType();
    virtual ~CKITTDownForceSystemType();
};

// VTABLE: KNIGHTRIDER 0x0060f50c
class CKITTDownForceSystem : public CForceSystem {
public:
    CKITTDownForceSystem(int p_unk0x04);
    virtual ~CKITTDownForceSystem();
};

class CSteeringStrategy {
public:
    CSteeringStrategy(int p_unk0x04);
    virtual ~CSteeringStrategy();
};

// VTABLE: KNIGHTRIDER 0x0060f5f4
class CKRSteeringStrategy : public CSteeringStrategy {
public:
    CKRSteeringStrategy(int p_unk0x04);
    virtual ~CKRSteeringStrategy();
};

// VTABLE: KNIGHTRIDER 0x0060f618
class CKITTTurboBoostSystemType : public CForceSystemType {
public:
    CKITTTurboBoostSystemType(int p_unk0x04);
    CKITTTurboBoostSystemType();
    virtual ~CKITTTurboBoostSystemType();
};

class IVP_Controller_Motion {
public:
    IVP_Controller_Motion(int p_unk0x04);
    virtual ~IVP_Controller_Motion();
};

// VTABLE: KNIGHTRIDER 0x00613630
class CPhysicalControllerMotion : public IVP_Controller_Motion {
public:
    CPhysicalControllerMotion(int p_unk0x04);
    virtual ~CPhysicalControllerMotion();
};

// The original does not put these destructors inside the deleting destructors.
#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004181b0
CAppGameStateSubmission::~CAppGameStateSubmission()
{
}

// FUNCTION: KNIGHTRIDER 0x0041e6a0
CDaviCameraPropertyDynamicFollowInside::~CDaviCameraPropertyDynamicFollowInside()
{
}

// FUNCTION: KNIGHTRIDER 0x0041e880
CDaviCameraPropertyDynamicFollowOutside::~CDaviCameraPropertyDynamicFollowOutside()
{
}

// FUNCTION: KNIGHTRIDER 0x00427170
CGVDownForceSystemType::~CGVDownForceSystemType()
{
}

// FUNCTION: KNIGHTRIDER 0x00427260
CGVDownForceSystem::~CGVDownForceSystem()
{
}

// FUNCTION: KNIGHTRIDER 0x004279d0
CKITTDownForceSystemType::~CKITTDownForceSystemType()
{
}

// FUNCTION: KNIGHTRIDER 0x00427ad0
CKITTDownForceSystem::~CKITTDownForceSystem()
{
}

// FUNCTION: KNIGHTRIDER 0x0042a770
CKRSteeringStrategy::CKRSteeringStrategy(int p_unk0x04) : CSteeringStrategy(p_unk0x04)
{
}

// FUNCTION: KNIGHTRIDER 0x0042b290
CKITTTurboBoostSystemType::~CKITTTurboBoostSystemType()
{
}

// FUNCTION: KNIGHTRIDER 0x004cc1c0
CPhysicalControllerMotion::~CPhysicalControllerMotion()
{
}

// The destructors of the bases are not matched yet; these stubs only carry their addresses.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x0040b640
CAppGameState::~CAppGameState()
{
}

// STUB: KNIGHTRIDER 0x0041e510
CDaviCameraPropertyDynamicFollow::~CDaviCameraPropertyDynamicFollow()
{
}

// STUB: KNIGHTRIDER 0x004cab70
CForceSystem::~CForceSystem()
{
}

// STUB: KNIGHTRIDER 0x004caac0
CForceSystemType::~CForceSystemType()
{
}

// STUB: KNIGHTRIDER 0x00441620
IVP_Controller_Motion::~IVP_Controller_Motion()
{
}

#pragma auto_inline(on)

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// SYNTHETIC: KNIGHTRIDER 0x0040b620
// CAppGameState::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x00418190
// CAppGameStateSubmission::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x0041e4f0
// CDaviCameraPropertyDynamicFollow::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x0041e680
// CDaviCameraPropertyDynamicFollowInside::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x0041e860
// CDaviCameraPropertyDynamicFollowOutside::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x00427150
// CGVDownForceSystemType::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x00427240
// CGVDownForceSystem::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x004279b0
// CKITTDownForceSystemType::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x00427ab0
// CKITTDownForceSystem::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x0042b270
// CKITTTurboBoostSystemType::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x004caaa0
// CForceSystemType::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x004cab50
// CForceSystem::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x004cc1a0
// CPhysicalControllerMotion::`scalar deleting destructor'

#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00427120
CGVDownForceSystemType::CGVDownForceSystemType() : CForceSystemType("GVDownForce")
{
}

// FUNCTION: KNIGHTRIDER 0x00427980
CKITTDownForceSystemType::CKITTDownForceSystemType() : CForceSystemType("KITTDownForce")
{
}

// FUNCTION: KNIGHTRIDER 0x0042b240
CKITTTurboBoostSystemType::CKITTTurboBoostSystemType() : CForceSystemType("KITTTurboBoost")
{
}
