// Global pairs and fours of floats that the program builds before main: LIKELY points and colours. The names
// are ours.

// The original reaches these initializers through a jump of their own, with the constructor put into them.
// Keeping the initializer out of the jump does both.
#pragma auto_inline(off)

struct CUnkFloatPair {
    __forceinline CUnkFloatPair(float p_a, float p_b) : m_a(p_a), m_b(p_b) {}

    float m_a;
    float m_b;
};

struct CUnkFloatFour {
    __forceinline CUnkFloatFour(float p_a, float p_b, float p_c, float p_d) : m_a(p_a), m_b(p_b), m_c(p_c), m_d(p_d) {}

    float m_a;
    float m_b;
    float m_c;
    float m_d;
};

// GLOBAL: KNIGHTRIDER 0x00659180
// g_unk0x00659180
CUnkFloatPair g_unk0x00659180 = CUnkFloatPair(0.0f, 0.189999998f);

// GLOBAL: KNIGHTRIDER 0x006593c8
// g_unk0x006593c8
CUnkFloatPair g_unk0x006593c8 = CUnkFloatPair(0.0500000007f, 0.0666666701f);

// GLOBAL: KNIGHTRIDER 0x00659400
// g_unk0x00659400
CUnkFloatPair g_unk0x00659400 = CUnkFloatPair(0.0500000007f, 0.0666666701f);

// GLOBAL: KNIGHTRIDER 0x006590e0
// g_unk0x006590e0
CUnkFloatPair g_unk0x006590e0 = CUnkFloatPair(0.0500000007f, 0.0666666701f);

// GLOBAL: KNIGHTRIDER 0x00659288
// g_unk0x00659288
CUnkFloatPair g_unk0x00659288 = CUnkFloatPair(0.0250000004f, 0.0333333351f);

// GLOBAL: KNIGHTRIDER 0x00659418
// g_unk0x00659418
CUnkFloatFour g_unk0x00659418 = CUnkFloatFour(1.0f, 1.0f, 1.0f, 1.0f);

// GLOBAL: KNIGHTRIDER 0x006592b8
// g_unk0x006592b8
CUnkFloatFour g_unk0x006592b8 = CUnkFloatFour(1.0f, 0.0f, 0.0f, 1.0f);

// GLOBAL: KNIGHTRIDER 0x006592d0
// g_unk0x006592d0
CUnkFloatFour g_unk0x006592d0 = CUnkFloatFour(0.84375f, 0.84375f, 0.84375f, 1.0f);

// GLOBAL: KNIGHTRIDER 0x0065bcb8
// g_unk0x0065bcb8
CUnkFloatFour g_unk0x0065bcb8 = CUnkFloatFour(0.0f, 0.0f, 1.0f, 1.0f);

// GLOBAL: KNIGHTRIDER 0x0065bcd0
// g_unk0x0065bcd0
CUnkFloatFour g_unk0x0065bcd0 = CUnkFloatFour(1.0f, 1.0f, 1.0f, 1.0f);


#pragma auto_inline(on)
