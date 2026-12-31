// The constructor of the sound of a burning engine. The class names are the game's (from its RTTI); the members
// are ours.

#include "davi_string.h"
#include "zeroed.h"

#pragma auto_inline(off)

class CDaviSoundProperty {
public:
    CDaviSoundProperty();
    virtual ~CDaviSoundProperty();

    char m_unk0x04[0x10];
};

class CAudibleVehicleEngineOnFire : public CDaviSoundProperty {
public:
    CAudibleVehicleEngineOnFire();

    CUnkPreset<int> m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    bool m_unk0x28;
};

// FUNCTION: KNIGHTRIDER 0x004fe8b0
CAudibleVehicleEngineOnFire::CAudibleVehicleEngineOnFire()
    : m_unk0x14(0), m_unk0x18(0), m_unk0x1c(0), m_unk0x20(-1), m_unk0x24(0), m_unk0x28(false)
{
}

// The sound of a running engine.
class CAudibleVehicleEngine : public CDaviSoundProperty {
public:
    CAudibleVehicleEngine();

    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
    int m_unk0x34;
    bool m_unk0x38;
    int m_unk0x3c;
    int m_unk0x40;
    int m_unk0x44;
    int m_unk0x48;
    float m_unk0x4c;
    CUnkPreset<int> m_unk0x50;
    int m_unk0x54;
    int m_unk0x58;
    int m_unk0x5c;
    int m_unk0x60;
    int m_unk0x64;
    int m_unk0x68;
    int m_unk0x6c;
    int m_unk0x70;
    int m_unk0x74;
    int m_unk0x78;
    int m_unk0x7c;
};

// FUNCTION: KNIGHTRIDER 0x004fd220
CAudibleVehicleEngine::CAudibleVehicleEngine()
    : m_unk0x14(-1), m_unk0x18(0), m_unk0x1c(0), m_unk0x20(0), m_unk0x24(0), m_unk0x28(0), m_unk0x2c(0),
      m_unk0x30(0), m_unk0x34(0), m_unk0x38(false), m_unk0x3c(0), m_unk0x40(0), m_unk0x44(0), m_unk0x48(0),
      m_unk0x4c(0.1f), m_unk0x50(-1), m_unk0x54(0), m_unk0x58(0), m_unk0x5c(0), m_unk0x60(0), m_unk0x64(0),
      m_unk0x68(0), m_unk0x6c(0), m_unk0x70(0), m_unk0x74(0), m_unk0x78(0), m_unk0x7c(0)
{
}
