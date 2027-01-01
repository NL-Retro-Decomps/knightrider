// A global number that is set to zero before main. The type and variable names are ours. That it holds bits is
// CONFIRMED by 0x004c0b6b (physical_vehicle_making.cpp), which sets some of them.

struct CUnkOne {
    CUnkOne() : m_unk0x00(0) {}

    int m_unk0x00;
};

// GLOBAL: KNIGHTRIDER 0x0065ad58
// g_unk0x0065ad58
CUnkOne g_unk0x0065ad58;

// FUNCTION: KNIGHTRIDER 0x004c05e0
void Unk0x004c05e0()
{
    g_unk0x0065ad58.m_unk0x00 = 0;
}
