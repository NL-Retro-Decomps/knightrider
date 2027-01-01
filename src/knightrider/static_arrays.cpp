// Global arrays and objects that the program builds before main. The names are ours; which classes they are
// of is not known, except where a comment says so.

#include "davi_string.h"

// The original reaches these initializers through a jump of their own.
#pragma auto_inline(off)

struct CUnkPoint3 {
    __forceinline CUnkPoint3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

// The places around the centre of a body where a force can act (CONFIRMED: 0x004d23d0 in force_actuator_making.cpp adds
// each to the centre and makes a force there). Nine different places, three by three in steps of 30 with z always 0; the
// last four are the corners once more.
// GLOBAL: KNIGHTRIDER 0x0065b530
// g_unk0x0065b530
CUnkPoint3 g_unk0x0065b530[13] = {
    CUnkPoint3(-30.0f, 30.0f, 0.0f),
    CUnkPoint3(0.0f, 30.0f, 0.0f),
    CUnkPoint3(30.0f, 30.0f, 0.0f),
    CUnkPoint3(-30.0f, 0.0f, 0.0f),
    CUnkPoint3(0.0f, 0.0f, 0.0f),
    CUnkPoint3(30.0f, 0.0f, 0.0f),
    CUnkPoint3(-30.0f, -30.0f, 0.0f),
    CUnkPoint3(0.0f, -30.0f, 0.0f),
    CUnkPoint3(30.0f, -30.0f, 0.0f),
    CUnkPoint3(-30.0f, 30.0f, 0.0f),
    CUnkPoint3(30.0f, 30.0f, 0.0f),
    CUnkPoint3(-30.0f, -30.0f, 0.0f),
    CUnkPoint3(30.0f, -30.0f, 0.0f)
};

struct CUnkPair8 {
    CUnkPair8();

    int m_unk0x00;
    int m_unk0x04;
};

// FUNCTION: KNIGHTRIDER 0x00607960
CUnkPair8::CUnkPair8() : m_unk0x00(0), m_unk0x04(0)
{
}

// GLOBAL: KNIGHTRIDER 0x00674f30
// g_unk0x00674f30
CUnkPair8 g_unk0x00674f30[256];

// The names of road surfaces.
// GLOBAL: KNIGHTRIDER 0x0065bc44
// g_unk0x0065bc44
DaviString g_unk0x0065bc44[4] = {"none", "sand", "asfalt", "grass"};

#pragma auto_inline(on)
