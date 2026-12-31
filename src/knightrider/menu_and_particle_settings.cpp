// The settings of the menus and of a particle system, as they start out. CGameData, CMenuSettings, CEffectParticleSystemSettings,
// CEffectParticleSkinSettings and CDaviRCCopyAble are the game's names (from its RTTI); the other names are ours.

#include "davi_rc.h"
#include "davi_string.h"

class CGameData {
public:
    CGameData(); // 0x0053a700
    virtual void Unk0x00();

    int m_unk0x04; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00616714
class CMenuSettings : public CGameData {
public:
    CMenuSettings();

    int m_unk0x08;        // 0x08
    int m_unk0x0c;        // 0x0c
    int m_unk0x10;        // 0x10
    DaviString m_unk0x14; // 0x14
    int m_unk0x18;        // 0x18
    int m_unk0x1c;        // 0x1c
    int m_unk0x20;        // 0x20
};

// FUNCTION: KNIGHTRIDER 0x00531fc0
CMenuSettings::CMenuSettings() : m_unk0x0c(1), m_unk0x10(0), m_unk0x18(0), m_unk0x1c(0), m_unk0x20(1)
{
}

class CDaviRCCopyAble : public CDaviRC {};

class CEffectParticleSkinSettings : public CDaviRC {
public:
    CEffectParticleSkinSettings() throw(); // 0x004f2a60

    char m_unk0x08[0x28 - 0x08];
};

// A counted pointer that takes its count and never gives it back.
template <class T>
class CUnkHeld {
public:
    CUnkHeld(T* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }

    T* m_object; // 0x00
};

// VTABLE: KNIGHTRIDER 0x0061469c
class CEffectParticleSystemSettings : public CDaviRCCopyAble {
public:
    CEffectParticleSystemSettings(CDaviRC* p_owner);

    CUnkHeld<CDaviRC> m_owner;           // 0x08
    int m_unk0x0c;                       // 0x0c
    float m_unk0x10;                     // 0x10
    int m_unk0x14;                       // 0x14
    int m_unk0x18;                       // 0x18
    int m_unk0x1c;                       // 0x1c
    int m_unk0x20;                       // 0x20
    int m_unk0x24;                       // 0x24
    int m_unk0x28;                       // 0x28
    int m_unk0x2c;                       // 0x2c
    int m_unk0x30;                       // 0x30
    CUnkHeld<CEffectParticleSkinSettings> m_skin; // 0x34
    int m_unk0x38;                       // 0x38
    float m_unk0x3c;                     // 0x3c
    float m_unk0x40;                     // 0x40
    float m_unk0x44;                     // 0x44
    float m_unk0x48;                     // 0x48
    float m_unk0x4c;                     // 0x4c
    float m_unk0x50;                     // 0x50
    float m_unk0x54;                     // 0x54
    float m_unk0x58;                     // 0x58
    float m_unk0x5c;                     // 0x5c
    int m_unk0x60;                       // 0x60
    int m_unk0x64;                       // 0x64
    int m_unk0x68;                       // 0x68
    int m_unk0x6c;                       // 0x6c
    bool m_unk0x70;                      // 0x70
    bool m_unk0x71;                      // 0x71
    bool m_unk0x72;                      // 0x72
    int m_unk0x74;                       // 0x74
    int m_unk0x78;                       // 0x78
    int m_unk0x7c;                       // 0x7c
    float m_unk0x80;                     // 0x80
    float m_unk0x84;                     // 0x84
    float m_unk0x88;                     // 0x88
    float m_unk0x8c;                     // 0x8c
    float m_unk0x90;                     // 0x90
    float m_unk0x94;                     // 0x94
    float m_unk0x98;                     // 0x98
    float m_unk0x9c;                     // 0x9c
    int m_unk0xa0;                       // 0xa0
    int m_unk0xa4;                       // 0xa4
    int m_unk0xa8;                       // 0xa8
    int m_unk0xac;                       // 0xac
};

// Does not match yet: registers and the order of a few instructions differ.
// FUNCTION: KNIGHTRIDER 0x004f61a0
CEffectParticleSystemSettings::CEffectParticleSystemSettings(CDaviRC* p_owner)
    : m_owner(p_owner), m_unk0x0c(50), m_unk0x10(50.0f), m_unk0x14(0), m_unk0x18(0), m_unk0x1c(0), m_unk0x20(0),
      m_unk0x24(0), m_unk0x28(0), m_unk0x2c(0), m_unk0x30(0), m_skin(new CEffectParticleSkinSettings), m_unk0x38(0), m_unk0x3c(1.0f),
      m_unk0x40(2.0f), m_unk0x44(0.8f), m_unk0x48(1.2f), m_unk0x4c(0.5f), m_unk0x50(1.0f), m_unk0x54(10.0f),
      m_unk0x58(20.0f), m_unk0x5c(-9.18f), m_unk0x60(0), m_unk0x64(0), m_unk0x68(0), m_unk0x6c(0), m_unk0x70(false),
      m_unk0x71(true), m_unk0x72(true), m_unk0x74(0), m_unk0x78(0), m_unk0x7c(0), m_unk0x80(10.0f), m_unk0x84(5.0f),
      m_unk0x88(1.0f), m_unk0x8c(1.0f), m_unk0x90(5.0f), m_unk0x94(10.0f), m_unk0x98(1.0f), m_unk0x9c(1.0f),
      m_unk0xa0(0), m_unk0xa4(0), m_unk0xa8(0), m_unk0xac(0)
{
}
