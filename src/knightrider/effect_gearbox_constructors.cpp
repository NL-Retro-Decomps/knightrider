// Constructors of effects, a gearbox strategy and a menu window type, whose bases are written elsewhere. The
// class names are the game's (from its RTTI); the member names are ours and many types are not known.

#include "davi_string.h"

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

class CUnkFader {
public:
    CUnkFader();

    float m_unk0x00;
    int m_unk0x04[3];
};

// VTABLE: KNIGHTRIDER 0x00614708
class CEffectPhysics : public CDaviGameObjectWithPhysics {
public:
    CEffectPhysics(void* p_unk, CEffectPhysicsType* p_type);
    virtual ~CEffectPhysics();

    int m_unk0xdc;
    CUnkFader m_unk0xe0;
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
