// CGOPhysicalVehicle: the game's name (data/classes.tsv). Only the members this pass needs
// are declared; the ones before offset 0x14 are padding so that m_unk0x14 lands at its offset.

class CPhysicalVehicle { // the game's name; LIKELY the object at offset 0x14 of CGOPhysicalVehicle
public:
    void Unk0x004cde70(int p_unk0, int p_unk1); // physvehicle_driving.cpp
};

class CGOPhysicalVehicle {
public:
    void* m_unk0x00;
    void* m_unk0x04;
    void* m_unk0x08;
    void* m_unk0x0c;
    void* m_unk0x10;
    CPhysicalVehicle* m_unk0x14; // type LIKELY

    void VUnk0x18(int p_unk0, int p_unk1); // name guessed: vtable 0x006133cc slot 6
};

// FUNCTION: KNIGHTRIDER 0x004c0f40
void CGOPhysicalVehicle::VUnk0x18(int p_unk0, int p_unk1)
{
    m_unk0x14->Unk0x004cde70(p_unk0, p_unk1);
}