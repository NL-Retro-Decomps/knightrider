// The constructor of the sound of a burning engine. The class names are the game's (from its RTTI); the members
// are ours.

#include "davi_string.h"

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

    int m_unk0x14;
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
