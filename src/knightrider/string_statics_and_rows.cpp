// Two fixed rows of texts that are emptied when the program ends. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

// The two rows are declared here as other files have them: a pointer, a number and the room.
extern char** g_unk0x0065a848; // table_lookups.cpp
extern int g_unk0x0065a84c;    // trivial_methods.cpp
extern char** g_unk0x0065a888; // table_lookups.cpp
extern int g_unk0x0065a88c;    // trivial_methods.cpp

// GLOBAL: KNIGHTRIDER 0x0065a850
int g_unk0x0065a850;

// GLOBAL: KNIGHTRIDER 0x0065a890
int g_unk0x0065a890;

// FUNCTION: KNIGHTRIDER 0x0048fa70
void Unk0x0048fa70()
{
    DaviString* items = reinterpret_cast<DaviString*>(g_unk0x0065a848);
    DestroyItems(items, items + g_unk0x0065a84c);
    operator delete(g_unk0x0065a848);
    g_unk0x0065a850 = 0;
    g_unk0x0065a84c = 0;
    g_unk0x0065a848 = 0;
}

// FUNCTION: KNIGHTRIDER 0x0048fb10
void Unk0x0048fb10()
{
    DaviString* items = reinterpret_cast<DaviString*>(g_unk0x0065a888);
    DestroyItems(items, items + g_unk0x0065a88c);
    operator delete(g_unk0x0065a888);
    g_unk0x0065a890 = 0;
    g_unk0x0065a88c = 0;
    g_unk0x0065a888 = 0;
}
