// CGOPhysicalVehicle: the game's name (data/classes.tsv). Only the members this pass needs
// are declared; the ones before offset 0x14 are padding so that m_unk0x14 lands at its offset.

// Keeps the call to the empty STUB at 0x004cde70 out of line; /Ob2 would delete it.
#pragma auto_inline(off)

class CPhysicalVehicleTemplate { // name guessed: the object at offset 0x14 of CGOPhysicalVehicle
public:
    void Unk0x004cde70(int p_unk0, int p_unk1); // name guessed
};

class CGOPhysicalVehicle {
public:
    void* m_unk0x00;
    void* m_unk0x04;
    void* m_unk0x08;
    void* m_unk0x0c;
    void* m_unk0x10;
    CPhysicalVehicleTemplate* m_unk0x14; // name guessed

    void VUnk0x18(int p_unk0, int p_unk1); // name guessed: vtable 0x006133cc slot 6
};

// FUNCTION: KNIGHTRIDER 0x004c0f40
void CGOPhysicalVehicle::VUnk0x18(int p_unk0, int p_unk1)
{
    m_unk0x14->Unk0x004cde70(p_unk0, p_unk1);
}

// STUB: KNIGHTRIDER 0x004cde70
void CPhysicalVehicleTemplate::Unk0x004cde70(int p_unk0, int p_unk1)
{
}