// Global strings that the program builds before main: the names of classes. The original has a copy in
// each code file that uses one. The names of the variables are ours, and so is collecting them here.

#include "davi_string.h"

// The original calls the constructor and atexit in two functions of their own. This pragma makes
// our compiler do the same (LIKELY how those code files were built, not confirmed).
#pragma inline_depth(0)

// GLOBAL: KNIGHTRIDER 0x0065933c
// g_unk0x0065933c
DaviString g_unk0x0065933c("CFixedProperty");

// GLOBAL: KNIGHTRIDER 0x00659148
// g_unk0x00659148
DaviString g_unk0x00659148("CFixedPropInt");

// GLOBAL: KNIGHTRIDER 0x00659168
// g_unk0x00659168
DaviString g_unk0x00659168("CFixedPropIntList");

// GLOBAL: KNIGHTRIDER 0x00659244
// g_unk0x00659244
DaviString g_unk0x00659244("CFixedPropFloat");

// GLOBAL: KNIGHTRIDER 0x00659188
// g_unk0x00659188
DaviString g_unk0x00659188("CFixedPropFloatList");

// GLOBAL: KNIGHTRIDER 0x006593ec
// g_unk0x006593ec
DaviString g_unk0x006593ec("CFixedPropString");
