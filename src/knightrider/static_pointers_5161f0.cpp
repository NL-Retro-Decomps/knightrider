// Counted pointers that are static members of one class. The original sets them to 0 before main, and
// releases them when the program ends, behind a bit of a guard byte: the sign of a static member
// (docs/COMPILER.md). The names of the classes and members are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

// The original zeroes each pointer in a function of its own, which this pragma makes our compiler do
// too (LIKELY how the code file was built, not confirmed).
#pragma auto_inline(off)

class CUnkStatics0x005161f0 {
public:
	static CDaviRCPtr<CDaviRC> s_unk0x0065bc80;
};

// GLOBAL: KNIGHTRIDER 0x0065bc80
// CUnkStatics0x005161f0::s_unk0x0065bc80
CDaviRCPtr<CDaviRC> CUnkStatics0x005161f0::s_unk0x0065bc80;

// The guard byte that the destructors test. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x0065bc68
// $S4
