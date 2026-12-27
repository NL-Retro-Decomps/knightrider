// Strings that are static members of one class: the destructor that runs when the program ends tests a
// bit of a guard byte, and the constructor does not. The members that share the byte 0x0065c364 are from
// one code file. The names of the class and of its members are ours.

#include "davi_string.h"

// As in static_names_split.cpp: the constructor and atexit are two functions of their own.
#pragma inline_depth(0)

struct CUnkStatics0x0052be50 {
	static DaviString s_unk0x0065c37c;
	static DaviString s_unk0x0065c384;
	static DaviString s_unk0x0065c398;
	static DaviString s_unk0x0065c368;
	static DaviString s_unk0x0065c378;
};

// GLOBAL: KNIGHTRIDER 0x0065c37c
// CUnkStatics0x0052be50::s_unk0x0065c37c
DaviString CUnkStatics0x0052be50::s_unk0x0065c37c("Water");

// GLOBAL: KNIGHTRIDER 0x0065c384
// CUnkStatics0x0052be50::s_unk0x0065c384
DaviString CUnkStatics0x0052be50::s_unk0x0065c384("WaveAmp");

// GLOBAL: KNIGHTRIDER 0x0065c398
// CUnkStatics0x0052be50::s_unk0x0065c398
DaviString CUnkStatics0x0052be50::s_unk0x0065c398("WaveTime");

// GLOBAL: KNIGHTRIDER 0x0065c368
// CUnkStatics0x0052be50::s_unk0x0065c368
DaviString CUnkStatics0x0052be50::s_unk0x0065c368("waveperiodX");

// GLOBAL: KNIGHTRIDER 0x0065c378
// CUnkStatics0x0052be50::s_unk0x0065c378
DaviString CUnkStatics0x0052be50::s_unk0x0065c378("waveperiodY");

// The guard byte that the destructors test. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x0065c364
// $S10
