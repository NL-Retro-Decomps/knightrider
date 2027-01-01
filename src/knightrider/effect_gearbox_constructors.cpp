// Constructors of effects, a gearbox strategy and a menu window type, whose bases are written elsewhere. The
// class names are the game's (from its RTTI); the member names are ours and many types are not known.

#include "davi_string.h"
#include "effect_fader.h"
#include "zeroed.h"

class CEffectAnimatedSoundType;
class CEffectDeformerBendType;
class CEffectPhysicsType;
class CEffectDeformerType;
class CDaviGameObjectSPOStartEndType;

class CEffect {
public:
    CEffect(void* p_unk, void* p_type);
    virtual ~CEffect();

    char m_unk0x04[0xd0];
};

// VTABLE: KNIGHTRIDER 0x00614230
class CEffectAnimatedSound : public CEffect {
public:
    CEffectAnimatedSound(void* p_unk, CEffectAnimatedSoundType* p_type);
    virtual ~CEffectAnimatedSound();

    int m_unk0xd4;
    int m_unk0xd8;
    int m_unk0xdc;
    int m_unk0xe0;
};

// FUNCTION: KNIGHTRIDER 0x004ebb10
CEffectAnimatedSound::CEffectAnimatedSound(void* p_unk, CEffectAnimatedSoundType* p_type)
    : CEffect(p_unk, p_type), m_unk0xd4(-1), m_unk0xe0(0)
{
}

class CEffectDeformer : public CEffect {
public:
    CEffectDeformer(void* p_unk, CEffectDeformerType* p_type);

    char m_unk0xd4[0x34];
};

class CEffectDeformerBend : public CEffectDeformer {
public:
    CEffectDeformerBend(void* p_unk, CEffectDeformerBendType* p_type);
    virtual ~CEffectDeformerBend();

    int m_unk0x108;
    int m_unk0x10c;
    int m_unk0x110;
    bool m_unk0x114;
};

// FUNCTION: KNIGHTRIDER 0x004eefb0
CEffectDeformerBend::CEffectDeformerBend(void* p_unk, CEffectDeformerBendType* p_type)
    : CEffectDeformer(p_unk, reinterpret_cast<CEffectDeformerType*>(p_type)), m_unk0x108(0), m_unk0x10c(0), m_unk0x114(true)
{
}

class CDaviGameObjectWithPhysics {
public:
    CDaviGameObjectWithPhysics(void* p_unk, CDaviGameObjectSPOStartEndType* p_type);
    virtual ~CDaviGameObjectWithPhysics();

    char m_unk0x04[0xd8];
};

// VTABLE: KNIGHTRIDER 0x00614708
class CEffectPhysics : public CDaviGameObjectWithPhysics {
public:
    CEffectPhysics(void* p_unk, CEffectPhysicsType* p_type);
    virtual ~CEffectPhysics();

    int m_unk0xdc;
    CUnkEffectFader m_fader; // 0xe0
};

// FUNCTION: KNIGHTRIDER 0x004f8da0
CEffectPhysics::CEffectPhysics(void* p_unk, CEffectPhysicsType* p_type)
    : CDaviGameObjectWithPhysics(p_unk, reinterpret_cast<CDaviGameObjectSPOStartEndType*>(p_type)), m_unk0xdc(0)
{
}

class CGearboxStrategy {
public:
    CGearboxStrategy(void* p_unk);
    virtual ~CGearboxStrategy();

    int m_unk0x04;
    int m_unk0x08;
};

extern const float g_unk0x00613b5c;

// VTABLE: KNIGHTRIDER 0x00614be8
class CAutomaticGearboxStrategy : public CGearboxStrategy {
public:
    CAutomaticGearboxStrategy(void* p_unk);
    virtual ~CAutomaticGearboxStrategy();

    bool m_unk0x0c;
    int m_unk0x10;
    float m_unk0x14;
    float m_unk0x18;
    bool m_unk0x1c;
};

// FUNCTION: KNIGHTRIDER 0x004ff510
CAutomaticGearboxStrategy::CAutomaticGearboxStrategy(void* p_unk)
    : CGearboxStrategy(p_unk), m_unk0x0c(false), m_unk0x10(0), m_unk0x14(g_unk0x00613b5c), m_unk0x18(1.0f),
      m_unk0x1c(true)
{
}

class CDaviMenuWindowType {
public:
    CDaviMenuWindowType(const DaviString& p_name);
    virtual ~CDaviMenuWindowType();

    char m_unk0x04[0x30];
};

// VTABLE: KNIGHTRIDER 0x00615930
class CRaceMenuWindowBaseType : public CDaviMenuWindowType {
public:
    CRaceMenuWindowBaseType(const DaviString& p_name);
    virtual ~CRaceMenuWindowBaseType();

    int m_unk0x34;
    bool m_unk0x38;
    DaviString m_unk0x3c;
    int m_unk0x40;
};

// FUNCTION: KNIGHTRIDER 0x0051dda0
CRaceMenuWindowBaseType::CRaceMenuWindowBaseType(const DaviString& p_name)
    : CDaviMenuWindowType(p_name), m_unk0x34(0), m_unk0x38(false), m_unk0x40(0)
{
}

class CEffectParticleSystemType;

// 0x004b7a00 is annotated as a method of CDaviGameObjectSPOSimWait; this class calls it too.
class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7a00(int p_unk);
};

// VTABLE: KNIGHTRIDER 0x00614648
class CEffectParticleSystem : public CEffect {
public:
    CEffectParticleSystem(void* p_unk, CEffectParticleSystemType* p_type);

    int m_unk0xd4;
    int m_unk0xd8;
    int m_unk0xdc;
    int m_unk0xe0;
    int m_unk0xe4;
    int m_unk0xe8;
    int m_unk0xec;
    int m_unk0xf0;
    CUnkPreset<int> m_unk0xf4;
    int m_unk0xf8;
    int m_unk0xfc;
};

// FUNCTION: KNIGHTRIDER 0x004f3dc0
CEffectParticleSystem::CEffectParticleSystem(void* p_unk, CEffectParticleSystemType* p_type)
    : CEffect(p_unk, p_type), m_unk0xd4(0), m_unk0xd8(0), m_unk0xdc(0), m_unk0xe0(0), m_unk0xe4(0), m_unk0xe8(0),
      m_unk0xec(0), m_unk0xf0(0), m_unk0xf4(0), m_unk0xf8(0), m_unk0xfc(0)
{
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(this)->Unk0x004b7a00(1);
}

class CEffectBoltType;

// The settings of a bolt; launch_settings.cpp has the constructor and the members.
class CUnk0x004ec160 {
public:
    CUnk0x004ec160();

    char m_unk0x00[0x2c];
};

// VTABLE: KNIGHTRIDER 0x006142b4
class CEffectBolt : public CEffect {
public:
    CEffectBolt(void* p_unk, CEffectBoltType* p_type);
    virtual ~CEffectBolt();

    int m_unk0xd4;
    int m_unk0xd8;
    int m_unk0xdc;
    float m_unk0xe0;
    int m_unk0xe4;
    int m_unk0xe8;
    int m_unk0xec;
    int m_unk0xf0;
    int m_unk0xf4;
    int m_unk0xf8;
    int m_unk0xfc;
    int m_unk0x100;
    int m_unk0x104;
    int m_unk0x108;
    int m_unk0x10c;
    int m_unk0x110;
    int m_unk0x114;
    CUnk0x004ec160 m_unk0x118; // 0x118
};

// FUNCTION: KNIGHTRIDER 0x004ec680
CEffectBolt::CEffectBolt(void* p_unk, CEffectBoltType* p_type)
    : CEffect(p_unk, p_type), m_unk0xd4(0), m_unk0xd8(0), m_unk0xdc(0), m_unk0xe0(-1.0f), m_unk0xe4(0),
      m_unk0xe8(0), m_unk0xec(0), m_unk0xf0(0), m_unk0xf4(0), m_unk0xf8(0), m_unk0xfc(0), m_unk0x100(0),
      m_unk0x104(0), m_unk0x108(0), m_unk0x10c(0), m_unk0x110(0), m_unk0x114(0)
{
}
