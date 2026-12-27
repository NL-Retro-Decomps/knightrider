// Constructors that only pass their argument on to the base. The class names are the game's (from its RTTI);
// the argument is LIKELY the name of the type, and classes between a class and the named base are left out.

#include "davi_string.h"

// Kept apart: the constructors call each other in the program.
#pragma auto_inline(off)

class CDaviCameraProperty {
public:
    CDaviCameraProperty(const DaviString& p_name);
    virtual ~CDaviCameraProperty();
};

// VTABLE: KNIGHTRIDER 0x0060eef8
class CDaviCameraPropertyStatic : public CDaviCameraProperty {
public:
    CDaviCameraPropertyStatic(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x0041f920
CDaviCameraPropertyStatic::CDaviCameraPropertyStatic(const DaviString& p_name) : CDaviCameraProperty(p_name)
{
}

class CVehicleController {
public:
    CVehicleController(const DaviString& p_name);
    virtual ~CVehicleController();
};

class CKRVehicleController : public CVehicleController {
public:
    CKRVehicleController(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x00432df0
CKRVehicleController::CKRVehicleController(const DaviString& p_name) : CVehicleController(p_name)
{
}

class CDaviGameObjectType {
public:
    CDaviGameObjectType(const DaviString& p_name);
    virtual ~CDaviGameObjectType();
};

class CDaviMenuNodeType : public CDaviGameObjectType {
public:
    CDaviMenuNodeType(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x004a0f60
CDaviMenuNodeType::CDaviMenuNodeType(const DaviString& p_name) : CDaviGameObjectType(p_name)
{
}

// VTABLE: KNIGHTRIDER 0x00612528
class CDaviMenuWindowType : public CDaviGameObjectType {
public:
    CDaviMenuWindowType(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x004a5320
CDaviMenuWindowType::CDaviMenuWindowType(const DaviString& p_name) : CDaviGameObjectType(p_name)
{
}

class CSteeringStrategy {
public:
    CSteeringStrategy(const DaviString& p_name);
    virtual ~CSteeringStrategy();
};

// VTABLE: KNIGHTRIDER 0x00614ad4
class CAdvancedSteeringStrategy : public CSteeringStrategy {
public:
    CAdvancedSteeringStrategy(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x004fb900
CAdvancedSteeringStrategy::CAdvancedSteeringStrategy(const DaviString& p_name) : CSteeringStrategy(p_name)
{
}

// VTABLE: KNIGHTRIDER 0x00614ae0
class CAidedSteeringStrategy : public CSteeringStrategy {
public:
    CAidedSteeringStrategy(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x004fb920
CAidedSteeringStrategy::CAidedSteeringStrategy(const DaviString& p_name) : CSteeringStrategy(p_name)
{
}

class CDaviRaceGameObjectAnimationType : public CDaviGameObjectType {
public:
    CDaviRaceGameObjectAnimationType(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x0052c600
CDaviRaceGameObjectAnimationType::CDaviRaceGameObjectAnimationType(const DaviString& p_name) : CDaviGameObjectType(p_name)
{
}

class CGOControllerType : public CDaviGameObjectType {
public:
    CGOControllerType(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x0052db30
CGOControllerType::CGOControllerType(const DaviString& p_name) : CDaviGameObjectType(p_name)
{
}

class CDaviGameObjectPhantomType {
public:
    CDaviGameObjectPhantomType(const DaviString& p_name);
    virtual ~CDaviGameObjectPhantomType();
};

// VTABLE: KNIGHTRIDER 0x006163cc
class CDGOTriggerVehicleType : public CDaviGameObjectPhantomType {
public:
    CDGOTriggerVehicleType(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x0052e1d0
CDGOTriggerVehicleType::CDGOTriggerVehicleType(const DaviString& p_name) : CDaviGameObjectPhantomType(p_name)
{
}

class CDaviGameObjectTriggerType {
public:
    CDaviGameObjectTriggerType(const DaviString& p_name);
    virtual ~CDaviGameObjectTriggerType();
};

// VTABLE: KNIGHTRIDER 0x00616508
class CDaviGameObjectPlayerTriggerType : public CDaviGameObjectTriggerType {
public:
    CDaviGameObjectPlayerTriggerType(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x0052e8e0
CDaviGameObjectPlayerTriggerType::CDaviGameObjectPlayerTriggerType(const DaviString& p_name) : CDaviGameObjectTriggerType(p_name)
{
}

// VTABLE: KNIGHTRIDER 0x00616594
class CDaviGameObjectDestinationTriggerType : public CDaviGameObjectPlayerTriggerType {
public:
    CDaviGameObjectDestinationTriggerType(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x0052eb80
CDaviGameObjectDestinationTriggerType::CDaviGameObjectDestinationTriggerType(const DaviString& p_name) : CDaviGameObjectPlayerTriggerType(p_name)
{
}

class CRaceMenuWindowType {
public:
    CRaceMenuWindowType(const DaviString& p_name);
    virtual ~CRaceMenuWindowType();
};

// VTABLE: KNIGHTRIDER 0x00616e18
class CAppMenuWindowBaseType : public CRaceMenuWindowType {
public:
    CAppMenuWindowBaseType(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x0053e160
CAppMenuWindowBaseType::CAppMenuWindowBaseType(const DaviString& p_name) : CRaceMenuWindowType(p_name)
{
}

// VTABLE: KNIGHTRIDER 0x0061887c
class CDGOOverlayElementType : public CDaviMenuNodeType {
public:
    CDGOOverlayElementType(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x00552b90
CDGOOverlayElementType::CDGOOverlayElementType(const DaviString& p_name) : CDaviMenuNodeType(p_name)
{
}

class CDGOOverlayElementAnimableType : public CDGOOverlayElementType {
public:
    CDGOOverlayElementAnimableType(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x00552940
CDGOOverlayElementAnimableType::CDGOOverlayElementAnimableType(const DaviString& p_name) : CDGOOverlayElementType(p_name)
{
}
