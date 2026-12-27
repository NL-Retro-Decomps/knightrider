// Constructors of types that pass their name to the base. The class names are the game's (from its RTTI); the order of the classes is ours.

#include "davi_string.h"

// Declared only as far as needed here: its constructor is not matched yet.
class CDGOTriggerVehicleType {
public:
    CDGOTriggerVehicleType(const DaviString& p_name);
    virtual ~CDGOTriggerVehicleType();
};

// Declared only as far as needed here: its constructor is not matched yet.
class CDaviGameObjectPlayerTriggerType {
public:
    CDaviGameObjectPlayerTriggerType(const DaviString& p_name);
    virtual ~CDaviGameObjectPlayerTriggerType();
};

// Declared only as far as needed here: its constructor is not matched yet.
class CDaviGameObjectType {
public:
    CDaviGameObjectType(const DaviString& p_name);
    virtual ~CDaviGameObjectType();
};

// Declared only as far as needed here: its constructor is not matched yet.
class CDaviGameObjectWithPhysicsType {
public:
    CDaviGameObjectWithPhysicsType(const DaviString& p_name);
    virtual ~CDaviGameObjectWithPhysicsType();
};

// Declared only as far as needed here: its constructor is not matched yet.
class CDaviMenuWindowType {
public:
    CDaviMenuWindowType(const DaviString& p_name);
    virtual ~CDaviMenuWindowType();
};

// VTABLE: KNIGHTRIDER 0x0060ea04
class CAppLegalTextWindowType : public CDaviMenuWindowType {
public:
    CAppLegalTextWindowType();
};

// FUNCTION: KNIGHTRIDER 0x004193c0
CAppLegalTextWindowType::CAppLegalTextWindowType() : CDaviMenuWindowType("M_MemoryMenu")
{
}

// VTABLE: KNIGHTRIDER 0x0060ebf8
class CAppMenuWindowInGameType : public CDaviMenuWindowType {
public:
    CAppMenuWindowInGameType();
};

// FUNCTION: KNIGHTRIDER 0x0041afa0
CAppMenuWindowInGameType::CAppMenuWindowInGameType() : CDaviMenuWindowType("WinRequesterInGame")
{
}

// VTABLE: KNIGHTRIDER 0x0060ecd8
class CAppMenuWindowLoadingScreenType : public CDaviMenuWindowType {
public:
    CAppMenuWindowLoadingScreenType();
};

// FUNCTION: KNIGHTRIDER 0x0041b5c0
CAppMenuWindowLoadingScreenType::CAppMenuWindowLoadingScreenType() : CDaviMenuWindowType("M_LoadScreen")
{
}

// VTABLE: KNIGHTRIDER 0x0060f1e4
class CGOPopUpMarkerType : public CDaviGameObjectType {
public:
    CGOPopUpMarkerType();
};

// FUNCTION: KNIGHTRIDER 0x00424dc0
CGOPopUpMarkerType::CGOPopUpMarkerType() : CDaviGameObjectType("PopUpMarker")
{
}

// VTABLE: KNIGHTRIDER 0x0060f260
class CGOSpawnerType : public CDaviGameObjectType {
public:
    CGOSpawnerType();
};

// FUNCTION: KNIGHTRIDER 0x00425ce0
CGOSpawnerType::CGOSpawnerType() : CDaviGameObjectType("Spawner")
{
}

// VTABLE: KNIGHTRIDER 0x0060f2d8
class CGOSafepointTriggerType : public CDGOTriggerVehicleType {
public:
    CGOSafepointTriggerType();
};

// FUNCTION: KNIGHTRIDER 0x004264e0
CGOSafepointTriggerType::CGOSafepointTriggerType() : CDGOTriggerVehicleType("TriggerSafepoint")
{
}

// VTABLE: KNIGHTRIDER 0x0060f3c8
class CGOSoundTriggerType : public CDaviGameObjectPlayerTriggerType {
public:
    CGOSoundTriggerType();
};

// FUNCTION: KNIGHTRIDER 0x00426710
CGOSoundTriggerType::CGOSoundTriggerType() : CDaviGameObjectPlayerTriggerType("SoundTrigger")
{
}

// VTABLE: KNIGHTRIDER 0x0060f454
class CGOSpecialZoneTriggerType : public CDaviGameObjectPlayerTriggerType {
public:
    CGOSpecialZoneTriggerType();
};

// FUNCTION: KNIGHTRIDER 0x004269d0
CGOSpecialZoneTriggerType::CGOSpecialZoneTriggerType() : CDaviGameObjectPlayerTriggerType("SpecialZoneTrigger")
{
}

// VTABLE: KNIGHTRIDER 0x0060f7e4
class CStaticCameraType : public CDaviGameObjectType {
public:
    CStaticCameraType();
};

// FUNCTION: KNIGHTRIDER 0x004323f0
CStaticCameraType::CStaticCameraType() : CDaviGameObjectType("StaticCamera")
{
}

// VTABLE: KNIGHTRIDER 0x0060f858
class CStaticCameraTargetType : public CDaviGameObjectType {
public:
    CStaticCameraTargetType();
};

// FUNCTION: KNIGHTRIDER 0x004326e0
CStaticCameraTargetType::CStaticCameraTargetType() : CDaviGameObjectType("StaticCameraTarget")
{
}

// VTABLE: KNIGHTRIDER 0x0060f914
class CGOTargetType : public CDaviGameObjectType {
public:
    CGOTargetType();
};

// FUNCTION: KNIGHTRIDER 0x004332e0
CGOTargetType::CGOTargetType() : CDaviGameObjectType("Target")
{
}

// VTABLE: KNIGHTRIDER 0x00616350
class CGOControllerType : public CDaviGameObjectType {
public:
    CGOControllerType();
    CGOControllerType(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x0052daf0
CGOControllerType::CGOControllerType() : CDaviGameObjectType("GOController")
{
}

// VTABLE: KNIGHTRIDER 0x0060f9dc
class CGOControllerChopperType : public CGOControllerType {
public:
    CGOControllerChopperType();
};

// FUNCTION: KNIGHTRIDER 0x00435a70
CGOControllerChopperType::CGOControllerChopperType() : CGOControllerType("Chopper")
{
}

// VTABLE: KNIGHTRIDER 0x0060fad8
class CGOHullType : public CDaviGameObjectType {
public:
    CGOHullType();
};

// FUNCTION: KNIGHTRIDER 0x00436440
CGOHullType::CGOHullType() : CDaviGameObjectType("Hull")
{
}

// VTABLE: KNIGHTRIDER 0x00612a34
class CDaviRaceChunkDelimiterType : public CDaviGameObjectType {
public:
    CDaviRaceChunkDelimiterType();
};

// FUNCTION: KNIGHTRIDER 0x004ad650
CDaviRaceChunkDelimiterType::CDaviRaceChunkDelimiterType() : CDaviGameObjectType("DaviChunkDelimiter")
{
}

// VTABLE: KNIGHTRIDER 0x00616038
class CDaviGameObjectSPOSimWaitType : public CDaviGameObjectWithPhysicsType {
public:
    CDaviGameObjectSPOSimWaitType();
};

// FUNCTION: KNIGHTRIDER 0x0052a6a0
CDaviGameObjectSPOSimWaitType::CDaviGameObjectSPOSimWaitType() : CDaviGameObjectWithPhysicsType("SPOSimWait")
{
}

// VTABLE: KNIGHTRIDER 0x006160b0
class CDaviGameObjectSPOStartEndType : public CDaviGameObjectWithPhysicsType {
public:
    CDaviGameObjectSPOStartEndType();
};

// FUNCTION: KNIGHTRIDER 0x0052ace0
CDaviGameObjectSPOStartEndType::CDaviGameObjectSPOStartEndType() : CDaviGameObjectWithPhysicsType("SPOStartEnd")
{
}

// VTABLE: KNIGHTRIDER 0x006161b4
class CDaviGameObjectWaterType : public CDaviGameObjectType {
public:
    CDaviGameObjectWaterType();
};

// FUNCTION: KNIGHTRIDER 0x0052bfb0
CDaviGameObjectWaterType::CDaviGameObjectWaterType() : CDaviGameObjectType("Water")
{
}

// VTABLE: KNIGHTRIDER 0x0061622c
class CDaviRaceGameObjectAnimationType : public CDaviGameObjectType {
public:
    CDaviRaceGameObjectAnimationType();
};

// FUNCTION: KNIGHTRIDER 0x0052c620
CDaviRaceGameObjectAnimationType::CDaviRaceGameObjectAnimationType() : CDaviGameObjectType("Animation")
{
}

// VTABLE: KNIGHTRIDER 0x006162dc
class CGOTimeControllerAnimationType : public CDaviGameObjectType {
public:
    CGOTimeControllerAnimationType();
};

// FUNCTION: KNIGHTRIDER 0x0052d0a0
CGOTimeControllerAnimationType::CGOTimeControllerAnimationType() : CDaviGameObjectType("GOTimeControllerAnimation")
{
}
