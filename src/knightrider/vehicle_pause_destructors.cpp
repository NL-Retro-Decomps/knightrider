// The destructors of the general vehicle and of the pause state. The class names are the game's (from its RTTI);
// the other files declare these classes without their members. The member names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CPlayerVehicle {
public:
    virtual ~CPlayerVehicle();
};

class CAppGameState {
public:
    virtual ~CAppGameState();
};

// VTABLE: KNIGHTRIDER 0x0060f094
class CGeneralVehicle : public CPlayerVehicle {
public:
    virtual ~CGeneralVehicle();

    char m_unk0x04[0x3b8 - 4];
    CDaviRCPtr<CDaviRC> m_unk0x3b8;
    CDaviRCPtr<CDaviRC> m_unk0x3bc;
    CDaviRCPtr<CDaviRC> m_unk0x3c0;
    CDaviRCPtr<CDaviRC> m_unk0x3c4;
};

// VTABLE: KNIGHTRIDER 0x0060e8c4
class CAppGameStatePause : public CAppGameState {
public:
    virtual ~CAppGameStatePause();

    char m_unk0x04[0x2c - 4];
    CDaviRCPtr<CDaviRC> m_unk0x2c;
    char m_unk0x30[8];
    CDaviRCPtr<CDaviRC> m_unk0x38;
    int m_unk0x3c;
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004224c0
CGeneralVehicle::~CGeneralVehicle()
{
}

// FUNCTION: KNIGHTRIDER 0x00415390
CAppGameStatePause::~CAppGameStatePause()
{
    m_unk0x38 = 0;
    m_unk0x3c = 0;
}
