// Strings that are static members of one class: the destructor that runs when the program ends tests a
// bit of a guard byte, and the constructor does not. The members that share the byte 0x0065a8c0 are from
// one code file. The names of the class and of its members are ours.

#include "davi_string.h"

struct CUnkStatics0x00492d50 {
	static DaviString s_unk0x0065a978;
};

// GLOBAL: KNIGHTRIDER 0x0065a978
// CUnkStatics0x00492d50::s_unk0x0065a978
DaviString CUnkStatics0x00492d50::s_unk0x0065a978("ITEM");

// The guard byte that the destructors test. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x0065a8c0
// $S6
