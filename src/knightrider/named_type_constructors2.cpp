// More constructors of types that pass their name to the base. The class names are the game's (from its RTTI); the order of the classes is ours.

#include "davi_string.h"

// Declared only as far as needed here: its constructor is not matched yet.
class CDGOOverlayElementType {
public:
    CDGOOverlayElementType(const DaviString& p_name);
    virtual ~CDGOOverlayElementType();
};

// Declared only as far as needed here: its constructor is not matched yet.
class CDaviCameraProperty {
public:
    CDaviCameraProperty(const DaviString& p_name);
    virtual ~CDaviCameraProperty();
};

// Declared only as far as needed here: its constructor is not matched yet.
class CDaviCameraPropertyStatic {
public:
    CDaviCameraPropertyStatic(const DaviString& p_name);
    virtual ~CDaviCameraPropertyStatic();
};

// Declared only as far as needed here: its constructor is not matched yet.
class CDaviGameObjectPhantomType {
public:
    CDaviGameObjectPhantomType(const DaviString& p_name);
    virtual ~CDaviGameObjectPhantomType();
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

// Declared only as far as needed here: its constructor is not matched yet.
class CRaceMenuWindowType {
public:
    CRaceMenuWindowType(const DaviString& p_name);
    virtual ~CRaceMenuWindowType();
};

// VTABLE: KNIGHTRIDER 0x0060ee24
class CDaviCameraPropertyDynamic : public CDaviCameraProperty {
public:
    CDaviCameraPropertyDynamic();
};

// FUNCTION: KNIGHTRIDER 0x0041e460
CDaviCameraPropertyDynamic::CDaviCameraPropertyDynamic() : CDaviCameraProperty("")
{
}

// VTABLE: KNIGHTRIDER 0x0060ef10
class CDaviCameraPropertyStaticSkyBox : public CDaviCameraPropertyStatic {
public:
    CDaviCameraPropertyStaticSkyBox();
};

// FUNCTION: KNIGHTRIDER 0x0041f9f0
CDaviCameraPropertyStaticSkyBox::CDaviCameraPropertyStaticSkyBox() : CDaviCameraPropertyStatic("")
{
}

// VTABLE: KNIGHTRIDER 0x00614078
class CEffectAnimationControllerType : public CDaviGameObjectType {
public:
    CEffectAnimationControllerType();
};

// FUNCTION: KNIGHTRIDER 0x004e9a20
CEffectAnimationControllerType::CEffectAnimationControllerType() : CDaviGameObjectType("EffectAnimationController")
{
}

// VTABLE: KNIGHTRIDER 0x006141fc
class CEffectAnimatedSoundType : public CDaviGameObjectType {
public:
    CEffectAnimatedSoundType();
};

// FUNCTION: KNIGHTRIDER 0x004eb960
CEffectAnimatedSoundType::CEffectAnimatedSoundType() : CDaviGameObjectType("EffectAnimatedSound")
{
}

// VTABLE: KNIGHTRIDER 0x00614280
class CEffectBoltType : public CDaviGameObjectType {
public:
    CEffectBoltType();
};

// FUNCTION: KNIGHTRIDER 0x004ebd60
CEffectBoltType::CEffectBoltType() : CDaviGameObjectType("EffectBolt")
{
}

// VTABLE: KNIGHTRIDER 0x00614324
class CEffectDeformerBendType : public CDaviGameObjectType {
public:
    CEffectDeformerBendType();
};

// FUNCTION: KNIGHTRIDER 0x004eee50
CEffectDeformerBendType::CEffectDeformerBendType() : CDaviGameObjectType("EffectDeformerBend")
{
}

// VTABLE: KNIGHTRIDER 0x00614414
class CEffectDummyType : public CDaviGameObjectType {
public:
    CEffectDummyType();
};

// FUNCTION: KNIGHTRIDER 0x004ef990
CEffectDummyType::CEffectDummyType() : CDaviGameObjectType("EffectDummy")
{
}

// VTABLE: KNIGHTRIDER 0x006146d0
class CEffectPhysicsType : public CDaviGameObjectWithPhysicsType {
public:
    CEffectPhysicsType();
};

// FUNCTION: KNIGHTRIDER 0x004f8b70
CEffectPhysicsType::CEffectPhysicsType() : CDaviGameObjectWithPhysicsType("EffectPhysics")
{
}

// VTABLE: KNIGHTRIDER 0x00616404
class CEnvironmentalSoundTriggerType : public CDaviGameObjectPhantomType {
public:
    CEnvironmentalSoundTriggerType();
};

// FUNCTION: KNIGHTRIDER 0x0052e370
CEnvironmentalSoundTriggerType::CEnvironmentalSoundTriggerType() : CDaviGameObjectPhantomType("EnvironmentalSoundTrigger")
{
}

// VTABLE: KNIGHTRIDER 0x006164cc
class CDaviGameObjectCollisionFilterType : public CDaviGameObjectWithPhysicsType {
public:
    CDaviGameObjectCollisionFilterType();
};

// FUNCTION: KNIGHTRIDER 0x0052e670
CDaviGameObjectCollisionFilterType::CDaviGameObjectCollisionFilterType() : CDaviGameObjectWithPhysicsType("CollisionFilter")
{
}

// VTABLE: KNIGHTRIDER 0x0061713c
class CFormNavigationType : public CRaceMenuWindowType {
public:
    CFormNavigationType();
};

// FUNCTION: KNIGHTRIDER 0x0053ef80
CFormNavigationType::CFormNavigationType() : CRaceMenuWindowType("MenuNavigation")
{
}

// VTABLE: KNIGHTRIDER 0x0061810c
class CAppMCMessageWindowType : public CDaviMenuWindowType {
public:
    CAppMCMessageWindowType();
};

// FUNCTION: KNIGHTRIDER 0x00549840
CAppMCMessageWindowType::CAppMCMessageWindowType() : CDaviMenuWindowType("M_MemoryMenu")
{
}

// VTABLE: KNIGHTRIDER 0x006187f0
class CDGOOverlayElementAnimableType : public CDGOOverlayElementType {
public:
    CDGOOverlayElementAnimableType();
    CDGOOverlayElementAnimableType(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x00552900
CDGOOverlayElementAnimableType::CDGOOverlayElementAnimableType() : CDGOOverlayElementType("OverlayElementAnimable")
{
}

// VTABLE: KNIGHTRIDER 0x00618764
class CDGOOverlayElementAnimableTextType : public CDGOOverlayElementAnimableType {
public:
    CDGOOverlayElementAnimableTextType();
};

// FUNCTION: KNIGHTRIDER 0x00552640
CDGOOverlayElementAnimableTextType::CDGOOverlayElementAnimableTextType() : CDGOOverlayElementAnimableType("OverlayElementAnimableText")
{
}
