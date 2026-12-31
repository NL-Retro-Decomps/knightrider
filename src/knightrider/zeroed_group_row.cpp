// Four groups of numbers that are set to zero before main. The names are ours, and that they are floating point numbers
// is LIKELY: integers would not need code. The file holds one object only, so that its initializer can be found.

// The original reaches this initializer through a jump of its own.
#pragma auto_inline(off)

struct CUnkFour {
    CUnkFour() : m_unk0x00(0.0f), m_unk0x04(0.0f), m_unk0x08(0.0f), m_unk0x0c(0.0f) {}

    float m_unk0x00;
    float m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
};

// SYNTHETIC: KNIGHTRIDER 0x00408250
// $CRT_CPP_Initializer

// GLOBAL: KNIGHTRIDER 0x006591f8
// g_unk0x006591f8
CUnkFour g_unk0x006591f8[4];
