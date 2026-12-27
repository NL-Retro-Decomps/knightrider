// Strings that are static members of one class: the destructor that runs when the program ends tests a
// bit of a guard byte, and the constructor does not. The members that share the byte 0x0065911b are from
// one code file. The names of the class and of its members are ours.

#include "davi_string.h"

// As in static_names_split.cpp: the constructor and atexit are two functions of their own.
#pragma inline_depth(0)

struct CUnkStatics0x00425cc0 {
	static DaviString s_unk0x00659398;
};

// GLOBAL: KNIGHTRIDER 0x00659398
// CUnkStatics0x00425cc0::s_unk0x00659398
DaviString CUnkStatics0x00425cc0::s_unk0x00659398("Spawner");

// The guard byte that the destructors test. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x0065911b
// $S6
