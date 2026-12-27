// The class names are the game's (from its RTTI). The other names are ours.

class CHumanVehicleDriver {
public:
    void Unk0x005083e0(int p_unk);

private:
    void Unk0x0050e070(int p_unk, float p_value);
};

// FUNCTION: KNIGHTRIDER 0x005083e0
void CHumanVehicleDriver::Unk0x005083e0(int p_unk)
{
    Unk0x0050e070(p_unk, -1.0f);
}
