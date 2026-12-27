// Global numbers, alone or in groups of four, that are set to zero before main. The type and variable names
// are ours, and that they are floating point numbers is LIKELY: an integer would not need code.

struct CUnkOne {
    CUnkOne() : m_unk0x00(0.0f) {}

    float m_unk0x00;
};

struct CUnkFour {
    CUnkFour() : m_unk0x00(0.0f), m_unk0x04(0.0f), m_unk0x08(0.0f), m_unk0x0c(0.0f) {}

    float m_unk0x00;
    float m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
};

// GLOBAL: KNIGHTRIDER 0x00659114
// g_unk0x00659114
CUnkOne g_unk0x00659114;

// GLOBAL: KNIGHTRIDER 0x006590ec
// g_unk0x006590ec
CUnkOne g_unk0x006590ec;

// GLOBAL: KNIGHTRIDER 0x006590cc
// g_unk0x006590cc
CUnkOne g_unk0x006590cc;

// GLOBAL: KNIGHTRIDER 0x006591e4
// g_unk0x006591e4
CUnkOne g_unk0x006591e4;

// GLOBAL: KNIGHTRIDER 0x0065ad58
// g_unk0x0065ad58
CUnkOne g_unk0x0065ad58;

// GLOBAL: KNIGHTRIDER 0x0065bc80
// g_unk0x0065bc80
CUnkOne g_unk0x0065bc80;

// GLOBAL: KNIGHTRIDER 0x006590d0
// g_unk0x006590d0
CUnkFour g_unk0x006590d0;

// GLOBAL: KNIGHTRIDER 0x00659318
// g_unk0x00659318
CUnkFour g_unk0x00659318;

// GLOBAL: KNIGHTRIDER 0x00659308
// g_unk0x00659308
CUnkFour g_unk0x00659308;

// GLOBAL: KNIGHTRIDER 0x00659138
// g_unk0x00659138
CUnkFour g_unk0x00659138;
