// The name that belongs to a number, from a table. The names are ours.

#include "davi_string.h"

struct CUnkNumberName {
    int m_number;
    const char* m_name;
};

// GLOBAL: KNIGHTRIDER 0x0063c8d8
// g_unk0x0063c8d8
extern const CUnkNumberName g_unk0x0063c8d8[31];

class CUnk0x004c63e0 {
public:
    DaviString Unk0x004c63e0(int p_number) const;
};

// FUNCTION: KNIGHTRIDER 0x004c63e0
DaviString CUnk0x004c63e0::Unk0x004c63e0(int p_number) const
{
    for (int i = 0; i < 31; i++) {
        if (g_unk0x0063c8d8[i].m_number == p_number) {
            return DaviString(g_unk0x0063c8d8[i].m_name);
        }
    }
    return DaviString("Unknown DI error occured!");
}
