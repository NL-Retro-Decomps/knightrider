// Strings that are static members of one class: the destructor that runs when the program ends tests a
// bit of a guard byte, and the constructor does not. The members that share the byte 0x0065a8e0 are from
// one code file. The names of the class and of its members are ours.

#include "davi_string.h"

struct CUnkStatics0x0049d820 {
	static DaviString s_unk0x0065aa60;
};

// GLOBAL: KNIGHTRIDER 0x0065aa60
// CUnkStatics0x0049d820::s_unk0x0065aa60
DaviString CUnkStatics0x0049d820::s_unk0x0065aa60("Pressed");

// The guard byte that the destructors test. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x0065a8e0
// $S6
