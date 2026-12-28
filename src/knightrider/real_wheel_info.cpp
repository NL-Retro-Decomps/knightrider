// The class name CRealWheelInfo is the game's (from its RTTI). The other names are ours.

#include "real_wheel.h"

struct WheelInfoLeaf {
    char m_unk0x00[0x0c];
    float m_unk0x0c;
    char m_unk0x10[0x10];
    float m_unk0x20;
};

struct WheelBody {
    char m_unk0x00[0x8c];
    WheelInfoLeaf* m_unk0x8c;
    char m_unk0x90[0x08];
    WheelInfoLeaf* m_unk0x98;
};

struct RealWheelVehicle {
    char m_unk0x00[0xc8];
    RealWheel* m_wheels[1]; // 0xc8
};

class CRealWheelInfo {
public:
    bool Unk0x004d1be0();
    float Unk0x004d1c00();
    float Unk0x004d1c40();
    int Unk0x004d1c60();
    int Unk0x004d1c80();
    void Unk0x004d1ca0(int p_value);
    void Unk0x004d1cc0(int p_value);
    void Unk0x004d1ce0(float p_value);

private:
    RealWheel* Wheel() { return m_vehicle->m_wheels[m_index]; }

    void* m_unk0x00;
    RealWheelVehicle* m_vehicle; // 0x04
    int m_index;                 // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004d1be0
bool CRealWheelInfo::Unk0x004d1be0()
{
    return Wheel()->Unk0x004cd380();
}

// FUNCTION: KNIGHTRIDER 0x004d1c00
float CRealWheelInfo::Unk0x004d1c00()
{
    return Wheel()->m_unk0x0c->m_unk0x98->m_unk0x20;
}

// FUNCTION: KNIGHTRIDER 0x004d1c40
float CRealWheelInfo::Unk0x004d1c40()
{
    return Wheel()->m_unk0x0c->m_unk0x8c->m_unk0x0c;
}

// FUNCTION: KNIGHTRIDER 0x004d1c60
int CRealWheelInfo::Unk0x004d1c60()
{
    return Wheel()->m_unk0x28;
}

// FUNCTION: KNIGHTRIDER 0x004d1c80
int CRealWheelInfo::Unk0x004d1c80()
{
    return Wheel()->m_unk0x30;
}

// FUNCTION: KNIGHTRIDER 0x004d1ca0
void CRealWheelInfo::Unk0x004d1ca0(int p_value)
{
    Wheel()->m_unk0x30 = p_value;
}

// FUNCTION: KNIGHTRIDER 0x004d1cc0
void CRealWheelInfo::Unk0x004d1cc0(int p_value)
{
    Wheel()->m_unk0x28 = p_value;
}

// Setter mirroring the getter Unk0x004d1c40; the float parameter is stored
// without conversion, so it is a float, not an int.
// FUNCTION: KNIGHTRIDER 0x004d1ce0
void CRealWheelInfo::Unk0x004d1ce0(float p_value)
{
    Wheel()->m_unk0x0c->m_unk0x8c->m_unk0x0c = p_value;
}
