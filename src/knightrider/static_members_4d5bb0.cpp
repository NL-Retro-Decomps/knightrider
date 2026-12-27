// Strings that are static members of one class: the destructor that runs when the program ends tests a
// bit of a guard byte, and the constructor does not. The members that share the byte 0x0065b5ec are from
// one code file. The names of the class and of its members are ours.

#include "davi_string.h"

// As in static_names_split.cpp: the constructor and atexit are two functions of their own.
#pragma inline_depth(0)

struct CUnkStatics0x004d5bb0 {
	static DaviString s_unk0x0065b5f0;
};

// GLOBAL: KNIGHTRIDER 0x0065b5f0
// CUnkStatics0x004d5bb0::s_unk0x0065b5f0
DaviString CUnkStatics0x004d5bb0::s_unk0x0065b5f0("");

// The guard byte that the destructors test. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x0065b5ec
// $S6
