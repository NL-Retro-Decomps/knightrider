// A global number that is set to zero before main. The type and variable names are ours, and that it is a floating
// point number is LIKELY: an integer would not need code.

struct CUnkOne {
    CUnkOne() : m_unk0x00(0.0f) {}

    float m_unk0x00;
};

// GLOBAL: KNIGHTRIDER 0x0065ad58
// g_unk0x0065ad58
CUnkOne g_unk0x0065ad58;

// FUNCTION: KNIGHTRIDER 0x004c05e0
void Unk0x004c05e0()
{
    g_unk0x0065ad58.m_unk0x00 = 0.0f;
}
