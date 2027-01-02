// Global arrays and objects that the program builds before main. The names are ours; which classes they are
// of is not known, except where a comment says so.

#include "davi_string.h"

extern const float g_unk0x0060f548; // float_constants.cpp: 10.0
extern const float g_unk0x0061496c;

// The original reaches these initializers through a jump of their own.
#pragma auto_inline(off)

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

// Directly behind the names of road surfaces: our compiler puts the last one that it meets first.
// GLOBAL: KNIGHTRIDER 0x0065bc54
float g_unk0x0065bc54 = g_unk0x0060f548 * g_unk0x0061496c;

// The names of road surfaces.
// GLOBAL: KNIGHTRIDER 0x0065bc44
// g_surfaceNames
DaviString g_surfaceNames[4] = {"none", "sand", "asfalt", "grass"}; // name guessed

#pragma auto_inline(on)
