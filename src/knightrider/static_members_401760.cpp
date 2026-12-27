// Strings that are static members of one class: the destructor that runs when the program ends tests a
// bit of a guard byte, and the constructor does not. The members that share a byte are from one code
// file, and a ninth member starts a second byte. The names of the class and of its members are ours.

#include "davi_string.h"

// As in static_names_split.cpp: the constructor and atexit are two functions of their own.
#pragma inline_depth(0)

struct CUnkStatics0x00401760 {
	static DaviString s_unk0x00659370;
	static DaviString s_unk0x0065935c;
	static DaviString s_unk0x00659430;
	static DaviString s_unk0x00659290;
	static DaviString s_unk0x00659410;
	static DaviString s_unk0x006593dc;
	static DaviString s_unk0x0065915c;
	static DaviString s_unk0x006590c0;
	static DaviString s_unk0x00659130;
};

// GLOBAL: KNIGHTRIDER 0x00659370
// CUnkStatics0x00401760::s_unk0x00659370
DaviString CUnkStatics0x00401760::s_unk0x00659370("FollowVehicleCameraDefault");

// GLOBAL: KNIGHTRIDER 0x0065935c
// CUnkStatics0x00401760::s_unk0x0065935c
DaviString CUnkStatics0x00401760::s_unk0x0065935c("RelativePosition");

// GLOBAL: KNIGHTRIDER 0x00659430
// CUnkStatics0x00401760::s_unk0x00659430
DaviString CUnkStatics0x00401760::s_unk0x00659430("RelativeTarget");

// GLOBAL: KNIGHTRIDER 0x00659290
// CUnkStatics0x00401760::s_unk0x00659290
DaviString CUnkStatics0x00401760::s_unk0x00659290("RotationSpeed");

// GLOBAL: KNIGHTRIDER 0x00659410
// CUnkStatics0x00401760::s_unk0x00659410
DaviString CUnkStatics0x00401760::s_unk0x00659410("VerticalDeviationSpeedFactor");

// GLOBAL: KNIGHTRIDER 0x006593dc
// CUnkStatics0x00401760::s_unk0x006593dc
DaviString CUnkStatics0x00401760::s_unk0x006593dc("DisplacementSpeed");

// GLOBAL: KNIGHTRIDER 0x0065915c
// CUnkStatics0x00401760::s_unk0x0065915c
DaviString CUnkStatics0x00401760::s_unk0x0065915c("TakeEvasiveAction");

// GLOBAL: KNIGHTRIDER 0x006590c0
// CUnkStatics0x00401760::s_unk0x006590c0
DaviString CUnkStatics0x00401760::s_unk0x006590c0("EvasiveActionRadius");

// GLOBAL: KNIGHTRIDER 0x00659130
// CUnkStatics0x00401760::s_unk0x00659130
DaviString CUnkStatics0x00401760::s_unk0x00659130("EvasiveActionSpeed");

// The guard byte that the destructors test. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x00659118
// $S14

// The guard byte that the destructors test. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x00659108
// $S55
