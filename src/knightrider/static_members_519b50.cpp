// Strings that are static members of one class: the destructor that runs when the program ends tests a
// bit of a guard byte, and the constructor does not. The members that share the byte 0x0065bce8 are from
// one code file. The names of the class and of its members are ours.

#include "davi_string.h"

// As in static_names_split.cpp: the constructor and atexit are two functions of their own.
#pragma inline_depth(0)

struct CUnkStatics0x00519b50 {
	static DaviString s_unk0x0065bd14;
};

// GLOBAL: KNIGHTRIDER 0x0065bd14
// CUnkStatics0x00519b50::s_unk0x0065bd14
DaviString CUnkStatics0x00519b50::s_unk0x0065bd14("CurveData.INI");

// The guard byte that the destructors test. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x0065bce8
// $S6
