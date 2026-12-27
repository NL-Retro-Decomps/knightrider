// Strings that are static members of one class: the destructor that runs when the program ends tests a
// bit of a guard byte, and the constructor does not. The members that share the byte 0x0065a8d1 are from
// one code file. The names of the class and of its members are ours.

#include "davi_string.h"

struct CUnkStatics0x00497820 {
	static DaviString s_unk0x0065aa48;
	static DaviString s_unk0x0065aaa8;
	static DaviString s_unk0x0065aa0c;
};

// GLOBAL: KNIGHTRIDER 0x0065aa48
// CUnkStatics0x00497820::s_unk0x0065aa48
DaviString CUnkStatics0x00497820::s_unk0x0065aa48("Select");

// GLOBAL: KNIGHTRIDER 0x0065aaa8
// CUnkStatics0x00497820::s_unk0x0065aaa8
DaviString CUnkStatics0x00497820::s_unk0x0065aaa8("Deselect");

// GLOBAL: KNIGHTRIDER 0x0065aa0c
// CUnkStatics0x00497820::s_unk0x0065aa0c
DaviString CUnkStatics0x00497820::s_unk0x0065aa0c("Selected");

// The guard byte that the destructors test. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x0065a8d1
// $S8
