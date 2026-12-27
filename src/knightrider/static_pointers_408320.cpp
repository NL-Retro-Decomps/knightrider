// Counted pointers that are static members of one class. The original sets them to 0 before main, and
// releases them when the program ends, behind a bit of a guard byte: the sign of a static member
// (docs/COMPILER.md). The names of the classes and members are ours.

#include "davi_rc_ptr.h"

// The original zeroes each pointer in a function of its own, which this pragma makes our compiler do
// too (LIKELY how the code file was built, not confirmed).
#pragma auto_inline(off)

// A counted object that does not mark its count when it deletes itself, unlike CDaviRC.
class CUnkCounted0x00408320 {
public:
	virtual ~CUnkCounted0x00408320();

	void AddRef() { m_refs++; }
	void Release()
	{
		if (--m_refs == 0) {
			delete this;
		}
	}

	int m_refs; // 0x04
};

class CUnkStatics0x00408320 {
public:
	static CDaviRCPtr<CUnkCounted0x00408320> s_unk0x00659114;
	static CDaviRCPtr<CUnkCounted0x00408320> s_unk0x006590ec;
	static CDaviRCPtr<CUnkCounted0x00408320> s_unk0x006590cc;
};

// GLOBAL: KNIGHTRIDER 0x00659114
// CUnkStatics0x00408320::s_unk0x00659114
CDaviRCPtr<CUnkCounted0x00408320> CUnkStatics0x00408320::s_unk0x00659114;

// GLOBAL: KNIGHTRIDER 0x006590ec
// CUnkStatics0x00408320::s_unk0x006590ec
CDaviRCPtr<CUnkCounted0x00408320> CUnkStatics0x00408320::s_unk0x006590ec;

// GLOBAL: KNIGHTRIDER 0x006590cc
// CUnkStatics0x00408320::s_unk0x006590cc
CDaviRCPtr<CUnkCounted0x00408320> CUnkStatics0x00408320::s_unk0x006590cc;

// The guard byte that the destructors test. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x00659119
// $S6
