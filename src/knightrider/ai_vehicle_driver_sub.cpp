// The class name CAIVehicleDriver is the game's (from its RTTI). The other names are ours.

class AIVehicleDriverPart {
public:
    void Unk0x00519ad0(void* p_unk);
};

class CAIVehicleDriver {
public:
    void Unk0x0051ad50(void* p_unk);

private:
    char m_unk0x00[0x10c];
    AIVehicleDriverPart m_unk0x10c;
};

// FUNCTION: KNIGHTRIDER 0x0051ad50
void CAIVehicleDriver::Unk0x0051ad50(void* p_unk)
{
    m_unk0x10c.Unk0x00519ad0(p_unk);
}
