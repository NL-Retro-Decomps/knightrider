// The class name CAIVehicleDriver is the game's (from its RTTI). The other names are ours.

class AIVehicleDriverPart {
public:
    void Unk0x00519ad0(void* p_unk);
};

class CAIVehicleDriver {
public:
    void Unk0x0051ad50(void* p_unk);

private:
    char m_unk0x04[0x108];
    AIVehicleDriverPart m_unk0x10c;

public:
    virtual ~CAIVehicleDriver();
};

// FUNCTION: KNIGHTRIDER 0x0051ad50
void CAIVehicleDriver::Unk0x0051ad50(void* p_unk)
{
    m_unk0x10c.Unk0x00519ad0(p_unk);
}

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00519e10
CAIVehicleDriver::~CAIVehicleDriver()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00519df0
// CAIVehicleDriver::`scalar deleting destructor'

#pragma auto_inline(on)
