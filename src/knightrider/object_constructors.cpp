// Constructors that hand their arguments to a base and set a few members. Class names with "Unk" are ours, the
// others are the game's (from its RTTI); member names are ours. The classes are declared here with their base,
// and with their size only in the files that create them.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "davi_rc.h"
#include "davi_string.h"
#include "zeroed.h"

class CDaviGameObjectSPOStartEndType;
class CDaviGameObjectTriggerType;
class CEnvironmentalSoundTriggerType;
class CDGOTriggerVehicleType;

class CDaviGameObject {
public:
    CDaviGameObject(void* p_a, void* p_b);
    virtual ~CDaviGameObject();

    char m_unk0x04[4];
    bool m_unk0x08;
    char m_unk0x09[0xbb];
};

class CDaviGameObjectPhantom {
public:
    CDaviGameObjectPhantom(void* p_unk, void* p_type);
    virtual ~CDaviGameObjectPhantom();

    char m_unk0x04[4];
    bool m_unk0x08;
    char m_unk0x09[0xdf];
};

class CDaviGameObjectWithPhysics {
public:
    CDaviGameObjectWithPhysics(void* p_unk, CDaviGameObjectSPOStartEndType* p_type);
    virtual ~CDaviGameObjectWithPhysics();

    char m_unk0x04[0xd8];
};

class CDaviGameObjectTrigger {
public:
    CDaviGameObjectTrigger(void* p_unk, CDaviGameObjectTriggerType* p_type);
    virtual ~CDaviGameObjectTrigger();

    char m_unk0x04[0x108];
};

class CDaviGameObjectEntity : public CDaviGameObject {
public:
    CDaviGameObjectEntity(void* p_unk, void* p_type);

    CUnkZeroed<int> m_unk0xc4;
    int m_unk0xc8;
};

class CFixedProperty;

// The counted pointer to a property; its destructor is called, not put in place.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    CFixedProperty* m_object;
};

// VTABLE: KNIGHTRIDER 0x0061402c
class CEffect : public CDaviGameObject {
public:
    CEffect(void* p_unk, void* p_type);

    bool m_unk0xc4;
    DaviString m_unk0xc8;
    int m_unk0xcc;
    CDaviRCPtr<CDaviRC> m_unk0xd0;
};

// The game calls it CGOController (from its RTTI).
// VTABLE: KNIGHTRIDER 0x00616388
class CGOController : public CDaviGameObject {
public:
    CGOController(int p_unk, void* p_owner);

    DaviString m_unk0xc4;
    CUnkZeroed<int> m_unk0xc8;
    bool m_unk0xcc;
};

// VTABLE: KNIGHTRIDER 0x0061648c
class CDaviGameObjectCollisionFilter : public CDaviGameObjectWithPhysics {
public:
    CDaviGameObjectCollisionFilter(int p_unk, void* p_owner);
};

// VTABLE: KNIGHTRIDER 0x0060f36c
class CDGOTriggerVehicle : public CDaviGameObjectPhantom {
public:
    CDGOTriggerVehicle(void* p_unk, CDGOTriggerVehicleType* p_type);
    virtual ~CDGOTriggerVehicle() {}
};

class CEnvironmentalSoundTrigger : public CDaviGameObjectPhantom {
public:
    CEnvironmentalSoundTrigger(void* p_unk, CEnvironmentalSoundTriggerType* p_type);

    int m_unk0xe8;
};

// VTABLE: KNIGHTRIDER 0x00616540
class CUnkObject0x0052e9e0 : public CDaviGameObjectTrigger {
public:
    CUnkObject0x0052e9e0(int p_unk, void* p_owner);

    int m_unk0x10c;
    bool m_unk0x110;
    int m_unk0x114;
    int m_unk0x118;
};

// FUNCTION: KNIGHTRIDER 0x004b9ca0
CDaviGameObjectEntity::CDaviGameObjectEntity(void* p_unk, void* p_type)
    : CDaviGameObject(p_unk, p_type), m_unk0xc8(0)
{
}

// SYNTHETIC: KNIGHTRIDER 0x004efa90
// CEffect::`scalar deleting destructor'

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004e9000
CEffect::CEffect(void* p_unk, void* p_type) : CDaviGameObject(p_unk, p_type), m_unk0xc4(false), m_unk0xcc(2), m_unk0xd0(0)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0052de90
CGOController::CGOController(int p_unk, void* p_owner)
    : CDaviGameObject(reinterpret_cast<void*>(p_unk), p_owner), m_unk0xcc(false)
{
}

// FUNCTION: KNIGHTRIDER 0x0052e610
CDaviGameObjectCollisionFilter::CDaviGameObjectCollisionFilter(int p_unk, void* p_owner)
    : CDaviGameObjectWithPhysics(reinterpret_cast<void*>(p_unk),
                                 static_cast<CDaviGameObjectSPOStartEndType*>(p_owner))
{
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0052e2c0
CDGOTriggerVehicle::CDGOTriggerVehicle(void* p_unk, CDGOTriggerVehicleType* p_type)
    : CDaviGameObjectPhantom(p_unk, p_type)
{
    m_unk0x08 = false;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0052e580
CEnvironmentalSoundTrigger::CEnvironmentalSoundTrigger(void* p_unk, CEnvironmentalSoundTriggerType* p_type)
    : CDaviGameObjectPhantom(p_unk, p_type), m_unk0xe8(0)
{
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0052e9e0
CUnkObject0x0052e9e0::CUnkObject0x0052e9e0(int p_unk, void* p_owner)
    : CDaviGameObjectTrigger(reinterpret_cast<void*>(p_unk), static_cast<CDaviGameObjectTriggerType*>(p_owner)),
      m_unk0x10c(0), m_unk0x110(false), m_unk0x114(0), m_unk0x118(0)
{
}
#pragma auto_inline(on)

class CEffectGlowableTextureType;
class CDGOTriggerVehicleRespawnType;

// SYNTHETIC: KNIGHTRIDER 0x004f0ad0
// CEffectGlowableTexture::`scalar deleting destructor'

// The two class names are the game's (from its RTTI); the factories in object_factories3.cpp make them.
// VTABLE: KNIGHTRIDER 0x006144d8
class CEffectGlowableTexture : public CEffect {
public:
    CEffectGlowableTexture(void* p_unk, CEffectGlowableTextureType* p_type);

    CDaviRCPtr<CDaviRC> m_unk0xd4;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0xd8;
};

// FUNCTION: KNIGHTRIDER 0x004f0a90
CEffectGlowableTexture::CEffectGlowableTexture(void* p_unk, CEffectGlowableTextureType* p_type)
    : CEffect(p_unk, p_type), m_unk0xd4(0)
{
}

// VTABLE: KNIGHTRIDER 0x00615efc
class CDGOTriggerVehicleRespawn : public CDGOTriggerVehicle {
public:
    CDGOTriggerVehicleRespawn(void* p_unk, CDGOTriggerVehicleRespawnType* p_type);

    int m_unk0xe8;
    int m_unk0xec;
    bool m_unk0xf0;
};

// FUNCTION: KNIGHTRIDER 0x00527ec0
CDGOTriggerVehicleRespawn::CDGOTriggerVehicleRespawn(void* p_unk, CDGOTriggerVehicleRespawnType* p_type)
    : CDGOTriggerVehicle(p_unk, reinterpret_cast<CDGOTriggerVehicleType*>(p_type)), m_unk0xe8(-1), m_unk0xec(-1), m_unk0xf0(true)
{
    m_unk0x08 = false;
}

class CEffectAnimatedLightType;

// VTABLE: KNIGHTRIDER 0x006141ac
class CEffectAnimatedLight : public CEffect {
public:
    CEffectAnimatedLight(void* p_unk, CEffectAnimatedLightType* p_type);

    CUnkZeroed<int> m_unk0xd4;
    int m_unk0xd8;
    int m_unk0xdc;
    int m_unk0xe0;
    int m_unk0xe4;
    int m_unk0xe8;
    int m_unk0xec;
    int m_unk0xf0;
};

// FUNCTION: KNIGHTRIDER 0x004eb1f0
CEffectAnimatedLight::CEffectAnimatedLight(void* p_unk, CEffectAnimatedLightType* p_type)
    : CEffect(p_unk, p_type), m_unk0xd8(0), m_unk0xdc(0), m_unk0xe0(0), m_unk0xe4(0), m_unk0xe8(0),
      m_unk0xec(0), m_unk0xf0(0)
{
}

class CGOSpecialZoneTriggerType;

// VTABLE: KNIGHTRIDER 0x0060f48c
class CGOSpecialZoneTrigger : public CUnkObject0x0052e9e0 {
public:
    CGOSpecialZoneTrigger(void* p_unk, CGOSpecialZoneTriggerType* p_type);

    bool m_unk0x11c;
    bool m_unk0x11d;
    int m_unk0x120;
    int m_unk0x124; // the constructor does not set it
    int m_unk0x128;
    int m_unk0x12c;
    DaviString m_unk0x130;
    int m_unk0x134;
    char m_unk0x138[0x144 - 0x138];
};

// FUNCTION: KNIGHTRIDER 0x00426c60
CGOSpecialZoneTrigger::CGOSpecialZoneTrigger(void* p_unk, CGOSpecialZoneTriggerType* p_type)
    : CUnkObject0x0052e9e0(reinterpret_cast<int>(p_unk), p_type), m_unk0x11c(false), m_unk0x11d(false),
      m_unk0x120(0), m_unk0x128(0), m_unk0x12c(0), m_unk0x134(0)
{
}

class CGOHullType;

class CGOHull : public CDaviGameObject {
public:
    CGOHull(void* p_unk, CGOHullType* p_type);

    DaviString m_unk0xc4;
    bool m_unk0xc8;
    int m_unk0xcc;
    bool m_unk0xd0;
    int m_unk0xd4;
    float m_unk0xd8;
    int m_unk0xdc;
    float m_unk0xe0;
    float m_unk0xe4;
    float m_unk0xe8;
    float m_unk0xec;
};

// FUNCTION: KNIGHTRIDER 0x00436b20
CGOHull::CGOHull(void* p_unk, CGOHullType* p_type)
    : CDaviGameObject(p_unk, p_type), m_unk0xc4("NoName"), m_unk0xc8(true), m_unk0xcc(0), m_unk0xd0(false),
      m_unk0xd4(0), m_unk0xd8(0.75f), m_unk0xdc(0), m_unk0xe0(5.0f), m_unk0xe4(1.0f), m_unk0xe8(1.0f),
      m_unk0xec(1.0f)
{
}

extern const float g_unk0x00613b5c;

class CEffectAnimationControllerType;

// VTABLE: KNIGHTRIDER 0x006140ac
// VTABLE: KNIGHTRIDER 0x006140ac
class CEffectAnimationController : public CEffect {
public:
    CEffectAnimationController(void* p_unk, CEffectAnimationControllerType* p_type);

    int m_unk0xd4;
    int m_unk0xd8;
    int m_unk0xdc;
    bool m_unk0xe0;
    bool m_unk0xe1;
    bool m_unk0xe2;
    bool m_unk0xe3;
    int m_unk0xe4;
    float m_unk0xe8;
    float m_unk0xec;
    float m_unk0xf0;
    bool m_unk0xf4;
    int m_unk0xf8;
    int m_unk0xfc;
    int m_unk0x100;
    int m_unk0x104;
    int m_unk0x108;
    int m_unk0x10c;
    int m_unk0x110;
    int m_unk0x114;
    int m_unk0x118;
};

// FUNCTION: KNIGHTRIDER 0x004e9b60
CEffectAnimationController::CEffectAnimationController(void* p_unk, CEffectAnimationControllerType* p_type)
    : CEffect(p_unk, p_type), m_unk0xd4(0), m_unk0xd8(0), m_unk0xdc(0), m_unk0xe0(true), m_unk0xe1(true),
      m_unk0xe2(true), m_unk0xe3(false), m_unk0xe4(0), m_unk0xe8(g_unk0x00613b5c), m_unk0xec(g_unk0x00613b5c),
      m_unk0xf0(1.0f), m_unk0xf4(true), m_unk0xf8(0), m_unk0xfc(0), m_unk0x100(0), m_unk0x104(-1), m_unk0x108(0),
      m_unk0x10c(-1), m_unk0x110(4), m_unk0x114(0), m_unk0x118(0)
{
}

// SYNTHETIC: KNIGHTRIDER 0x00426690
// CDGOTriggerVehicle::`scalar deleting destructor'

class CDaviRaceGameObjectAnimationType;

// VTABLE: KNIGHTRIDER 0x00616260
class CDaviRaceGameObjectAnimation : public CDaviGameObject {
public:
    CDaviRaceGameObjectAnimation(void* p_unk, CDaviRaceGameObjectAnimationType* p_type);
};

// FUNCTION: KNIGHTRIDER 0x0052c730
CDaviRaceGameObjectAnimation::CDaviRaceGameObjectAnimation(void* p_unk, CDaviRaceGameObjectAnimationType* p_type)
    : CDaviGameObject(p_unk, p_type)
{
    m_unk0x08 = true;
}

// The zero vector, defined in small_vectors.cpp.
struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;
};
extern CUnkTriple3 g_unk0x0065ce60;

class CEffectDeformerType;

// VTABLE: KNIGHTRIDER 0x006143bc
class CEffectDeformer : public CEffect {
public:
    CEffectDeformer(void* p_unk, CEffectDeformerType* p_type);
    virtual ~CEffectDeformer();

    char m_unk0xd4[0x18];
    CUnkZeroed<int> m_unk0xec;
    int m_unk0xf0;
    int m_unk0xf4;
    int m_unk0xf8;
    int m_unk0xfc;
    int m_unk0x100;
    int m_unk0x104;
};

// FUNCTION: KNIGHTRIDER 0x004ef3f0
CEffectDeformer::CEffectDeformer(void* p_unk, CEffectDeformerType* p_type)
    : CEffect(p_unk, p_type), m_unk0xf0(0), m_unk0xf4(0), m_unk0xf8(0), m_unk0xfc(0), m_unk0x100(0), m_unk0x104(0)
{
}

// What this holds on to counts its references itself; its release does not mark the count.
class CUnkPlanetPart {
public:
    virtual ~CUnkPlanetPart();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CEffectPlanetoidType;

// VTABLE: KNIGHTRIDER 0x00614780
class CEffectPlanetoid : public CEffect {
public:
    CEffectPlanetoid(void* p_unk, CEffectPlanetoidType* p_type);

    CDaviRCPtr<CUnkPlanetPart> m_unk0xd4;
    CUnkTriple3 m_unk0xd8;
};

// SYNTHETIC: KNIGHTRIDER 0x004f9230
// CEffectPlanetoid::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004f91e0
CEffectPlanetoid::CEffectPlanetoid(void* p_unk, CEffectPlanetoidType* p_type)
    : CEffect(p_unk, p_type), m_unk0xd8(g_unk0x0065ce60)
{
}
