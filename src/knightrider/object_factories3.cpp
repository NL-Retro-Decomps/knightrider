// The object types create their objects. The class names are the game's (from its RTTI), except those
// that start with CUnk; the function and parameter names are ours. Classes are declared only as far as
// needed here: the constructors are not matched yet. The sizes are what the program passes to operator new.

// LIBRARY: KNIGHTRIDER 0x0055753e
// operator new

class CEffectAnimationControllerType;

class CEffectAnimationController {
public:
    CEffectAnimationController(void* p_unk, CEffectAnimationControllerType* p_type);

private:
    char m_unk0x00[0x11c];
};

class CEffectAnimationControllerType {
public:
    CEffectAnimationController* Unk0x004e9b30(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004e9b30
CEffectAnimationController* CEffectAnimationControllerType::Unk0x004e9b30(void* p_unk)
{
    return new CEffectAnimationController(p_unk, this);
}

class CEffectAnimatedCoronaType;

class CEffectAnimatedCorona {
public:
    CEffectAnimatedCorona(void* p_unk, CEffectAnimatedCoronaType* p_type);

private:
    char m_unk0x00[0xdc];
};

class CEffectAnimatedCoronaType {
public:
    CEffectAnimatedCorona* Unk0x004eab30(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004eab30
CEffectAnimatedCorona* CEffectAnimatedCoronaType::Unk0x004eab30(void* p_unk)
{
    return new CEffectAnimatedCorona(p_unk, this);
}

class CEffectAnimatedLightType;

class CEffectAnimatedLight {
public:
    CEffectAnimatedLight(void* p_unk, CEffectAnimatedLightType* p_type);

private:
    char m_unk0x00[0xf4];
};

class CEffectAnimatedLightType {
public:
    CEffectAnimatedLight* Unk0x004eaff0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004eaff0
CEffectAnimatedLight* CEffectAnimatedLightType::Unk0x004eaff0(void* p_unk)
{
    return new CEffectAnimatedLight(p_unk, this);
}

class CEffectAnimatedSoundType;

class CEffectAnimatedSound {
public:
    CEffectAnimatedSound(void* p_unk, CEffectAnimatedSoundType* p_type);

private:
    char m_unk0x00[0xe4];
};

class CEffectAnimatedSoundType {
public:
    CEffectAnimatedSound* Unk0x004eb9a0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004eb9a0
CEffectAnimatedSound* CEffectAnimatedSoundType::Unk0x004eb9a0(void* p_unk)
{
    return new CEffectAnimatedSound(p_unk, this);
}

class CEffectBoltType;

class CEffectBolt {
public:
    CEffectBolt(void* p_unk, CEffectBoltType* p_type);

private:
    char m_unk0x00[0x144];
};

class CEffectBoltType {
public:
    CEffectBolt* Unk0x004ebe70(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004ebe70
CEffectBolt* CEffectBoltType::Unk0x004ebe70(void* p_unk)
{
    return new CEffectBolt(p_unk, this);
}

class CEffectDeformerBendType;

class CEffectDeformerBend {
public:
    CEffectDeformerBend(void* p_unk, CEffectDeformerBendType* p_type);

private:
    char m_unk0x00[0x118];
};

class CEffectDeformerBendType {
public:
    CEffectDeformerBend* Unk0x004eef10(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004eef10
CEffectDeformerBend* CEffectDeformerBendType::Unk0x004eef10(void* p_unk)
{
    return new CEffectDeformerBend(p_unk, this);
}

class CEffectDummyType;

class CEffectDummy {
public:
    CEffectDummy(void* p_unk, CEffectDummyType* p_type);

private:
    char m_unk0x00[0xd4];
};

class CEffectDummyType {
public:
    CEffectDummy* Unk0x004ef9d0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004ef9d0
CEffectDummy* CEffectDummyType::Unk0x004ef9d0(void* p_unk)
{
    return new CEffectDummy(p_unk, this);
}

class CEffectGlowableTextureType;

class CEffectGlowableTexture {
public:
    CEffectGlowableTexture(void* p_unk, CEffectGlowableTextureType* p_type);

private:
    char m_unk0x00[0xe4];
};

class CEffectGlowableTextureType {
public:
    CEffectGlowableTexture* Unk0x004f0950(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004f0950
CEffectGlowableTexture* CEffectGlowableTextureType::Unk0x004f0950(void* p_unk)
{
    return new CEffectGlowableTexture(p_unk, this);
}

class CEffectParticleSystemType;

class CEffectParticleSystem {
public:
    CEffectParticleSystem(void* p_unk, CEffectParticleSystemType* p_type);

private:
    char m_unk0x00[0x100];
};

class CEffectParticleSystemType {
public:
    CEffectParticleSystem* Unk0x004f2db0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004f2db0
CEffectParticleSystem* CEffectParticleSystemType::Unk0x004f2db0(void* p_unk)
{
    return new CEffectParticleSystem(p_unk, this);
}

class CEffectPhysicsType;

class CEffectPhysics {
public:
    CEffectPhysics(void* p_unk, CEffectPhysicsType* p_type);

private:
    char m_unk0x00[0x11c];
};

class CEffectPhysicsType {
public:
    CEffectPhysics* Unk0x004f8c60(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004f8c60
CEffectPhysics* CEffectPhysicsType::Unk0x004f8c60(void* p_unk)
{
    return new CEffectPhysics(p_unk, this);
}

class CEffectPlanetoidType;

class CEffectPlanetoid {
public:
    CEffectPlanetoid(void* p_unk, CEffectPlanetoidType* p_type);

private:
    char m_unk0x00[0xe4];
};

class CEffectPlanetoidType {
public:
    CEffectPlanetoid* Unk0x004f90a0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004f90a0
CEffectPlanetoid* CEffectPlanetoidType::Unk0x004f90a0(void* p_unk)
{
    return new CEffectPlanetoid(p_unk, this);
}

class CEffectRealTimeEnvMapType;

class CEffectRealTimeEnvMap {
public:
    CEffectRealTimeEnvMap(void* p_unk, CEffectRealTimeEnvMapType* p_type);

private:
    char m_unk0x00[0xd8];
};

class CEffectRealTimeEnvMapType {
public:
    CEffectRealTimeEnvMap* Unk0x004f95b0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004f95b0
CEffectRealTimeEnvMap* CEffectRealTimeEnvMapType::Unk0x004f95b0(void* p_unk)
{
    return new CEffectRealTimeEnvMap(p_unk, this);
}

class CEffectTrailType;

class CEffectTrail {
public:
    CEffectTrail(void* p_unk, CEffectTrailType* p_type);

private:
    char m_unk0x00[0x11c];
};

class CEffectTrailType {
public:
    CEffectTrail* Unk0x004f9f10(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004f9f10
CEffectTrail* CEffectTrailType::Unk0x004f9f10(void* p_unk)
{
    return new CEffectTrail(p_unk, this);
}

class CDaviGameObjectGraphicalVehicleType;

class CDaviGameObjectGraphicalVehicle {
public:
    CDaviGameObjectGraphicalVehicle(void* p_unk, CDaviGameObjectGraphicalVehicleType* p_type);

private:
    char m_unk0x00[0x274];
};

class CDaviGameObjectGraphicalVehicleType {
public:
    CDaviGameObjectGraphicalVehicle* Unk0x00503990(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00503990
CDaviGameObjectGraphicalVehicle* CDaviGameObjectGraphicalVehicleType::Unk0x00503990(void* p_unk)
{
    return new CDaviGameObjectGraphicalVehicle(p_unk, this);
}

class CPlayerVehicleType;

class CPlayerVehicle {
public:
    CPlayerVehicle(void* p_unk, CPlayerVehicleType* p_type);

private:
    char m_unk0x00[0x3b0];
};

class CPlayerVehicleType {
public:
    CPlayerVehicle* Unk0x00509700(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00509700
CPlayerVehicle* CPlayerVehicleType::Unk0x00509700(void* p_unk)
{
    return new CPlayerVehicle(p_unk, this);
}

class CVehicleType;

class CVehicle {
public:
    CVehicle(void* p_unk, CVehicleType* p_type);

private:
    char m_unk0x00[0x318];
};

class CVehicleType {
public:
    CVehicle* Unk0x0050ed60(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050ed60
CVehicle* CVehicleType::Unk0x0050ed60(void* p_unk)
{
    return new CVehicle(p_unk, this);
}

class CAICheapTrafficVehicleType;

class CAICheapTrafficVehicle {
public:
    CAICheapTrafficVehicle(void* p_unk, CAICheapTrafficVehicleType* p_type);

private:
    char m_unk0x00[0x2f0];
};

class CAICheapTrafficVehicleType {
public:
    CAICheapTrafficVehicle* Unk0x0051fac0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0051fac0
CAICheapTrafficVehicle* CAICheapTrafficVehicleType::Unk0x0051fac0(void* p_unk)
{
    return new CAICheapTrafficVehicle(p_unk, this);
}

class CDGOTriggerVehicleRespawnType;

class CDGOTriggerVehicleRespawn {
public:
    CDGOTriggerVehicleRespawn(void* p_unk, CDGOTriggerVehicleRespawnType* p_type);

private:
    char m_unk0x00[0xf4];
};

class CDGOTriggerVehicleRespawnType {
public:
    CDGOTriggerVehicleRespawn* Unk0x00527e80(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00527e80
CDGOTriggerVehicleRespawn* CDGOTriggerVehicleRespawnType::Unk0x00527e80(void* p_unk)
{
    return new CDGOTriggerVehicleRespawn(p_unk, this);
}

class CAppGameObjectDedicatedType;

class CAppGameObjectDedicated {
public:
    CAppGameObjectDedicated(void* p_unk, CAppGameObjectDedicatedType* p_type);

private:
    char m_unk0x00[0x138];
};

class CAppGameObjectDedicatedType {
public:
    CAppGameObjectDedicated* Unk0x00528270(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00528270
CAppGameObjectDedicated* CAppGameObjectDedicatedType::Unk0x00528270(void* p_unk)
{
    return new CAppGameObjectDedicated(p_unk, this);
}

class CDaviGameObjectSPOSimWaitType;

class CDaviGameObjectSPOSimWait {
public:
    CDaviGameObjectSPOSimWait(void* p_unk, CDaviGameObjectSPOSimWaitType* p_type);

private:
    char m_unk0x00[0x100];
};

class CDaviGameObjectSPOSimWaitType {
public:
    CDaviGameObjectSPOSimWait* Unk0x0052a9d0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0052a9d0
CDaviGameObjectSPOSimWait* CDaviGameObjectSPOSimWaitType::Unk0x0052a9d0(void* p_unk)
{
    return new CDaviGameObjectSPOSimWait(p_unk, this);
}
