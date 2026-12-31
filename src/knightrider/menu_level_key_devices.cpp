// The numbers of two kinds of input device; that of the keyboard is in table_lookups.cpp. They are not in the file that
// uses them, because the compiler would put the values in place there. The names are ours.

// The second kind; steering_update.cpp declares it without const.
// GLOBAL: KNIGHTRIDER 0x006133fe
unsigned short g_unk0x006133fe = 2;

// The game pad.
// GLOBAL: KNIGHTRIDER 0x00613400
extern const unsigned short g_unk0x00613400 = 3;
