// Constructors of types that pass their name to the base. The class names are the game's (from its RTTI); the order of the classes is ours.

#include "object_types.h"

// FUNCTION: KNIGHTRIDER 0x004193c0
CAppLegalTextWindowType::CAppLegalTextWindowType() : CDaviMenuWindowType("M_MemoryMenu")
{
}

// FUNCTION: KNIGHTRIDER 0x0041afa0
CAppMenuWindowInGameType::CAppMenuWindowInGameType() : CDaviMenuWindowType("WinRequesterInGame")
{
}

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

// FUNCTION: KNIGHTRIDER 0x004264e0
CGOSafepointTriggerType::CGOSafepointTriggerType() : CDGOTriggerVehicleType("TriggerSafepoint")
{
}

// FUNCTION: KNIGHTRIDER 0x00426710
CGOSoundTriggerType::CGOSoundTriggerType() : CDaviGameObjectPlayerTriggerType("SoundTrigger")
{
}

// FUNCTION: KNIGHTRIDER 0x004269d0
CGOSpecialZoneTriggerType::CGOSpecialZoneTriggerType() : CDaviGameObjectPlayerTriggerType("SpecialZoneTrigger")
{
}

// FUNCTION: KNIGHTRIDER 0x004323f0
CStaticCameraType::CStaticCameraType() : CDaviGameObjectType("StaticCamera")
{
}

// FUNCTION: KNIGHTRIDER 0x004326e0
CStaticCameraTargetType::CStaticCameraTargetType() : CDaviGameObjectType("StaticCameraTarget")
{
}

// FUNCTION: KNIGHTRIDER 0x004332e0
CGOTargetType::CGOTargetType() : CDaviGameObjectType("Target")
{
}

// FUNCTION: KNIGHTRIDER 0x0052daf0
CGOControllerType::CGOControllerType() : CDaviGameObjectType("GOController")
{
}

// FUNCTION: KNIGHTRIDER 0x00435a70
CGOControllerChopperType::CGOControllerChopperType() : CGOControllerType("Chopper")
{
}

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
