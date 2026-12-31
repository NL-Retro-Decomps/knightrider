// Global numbers in small groups that get their first value before main. The type and variable names are ours. That
// the groups of zeros are floating point numbers is LIKELY: integers would not need code.

// The original reaches these initializers through a jump of their own.
#pragma auto_inline(off)

struct CUnkFour {
    CUnkFour() : m_unk0x00(0.0f), m_unk0x04(0.0f), m_unk0x08(0.0f), m_unk0x0c(0.0f) {}

    float m_unk0x00;
    float m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
};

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

struct CUnkMarkPair {
    CUnkMarkPair() : m_first(-1), m_second(-1) {}

    int m_first;
    int m_second;
};

// GLOBAL: KNIGHTRIDER 0x0065bc58
// g_unk0x0065bc58
CUnkMarkPair g_unk0x0065bc58;

struct CUnkFarPoint {
    CUnkFarPoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

// GLOBAL: KNIGHTRIDER 0x0065bda0
// g_unk0x0065bda0
CUnkFarPoint g_unk0x0065bda0(0.0f, 0.0f, -100000.0f);
