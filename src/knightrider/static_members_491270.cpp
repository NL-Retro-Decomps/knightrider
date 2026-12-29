// Strings that are static members of one class: the destructor that runs when the program ends tests a
// bit of a guard byte, and the constructor does not. The members that share the byte 0x0065a8c1 are from
// one code file. The names of the class and of its members are ours.

#include "davi_string.h"

struct CUnkStatics0x00491270 {
	static DaviString s_unk0x0065a940;
	static DaviString s_unk0x0065a920;
	static DaviString s_unk0x0065aa14;
};

// GLOBAL: KNIGHTRIDER 0x0065a940
// CUnkStatics0x00491270::s_unk0x0065a940
DaviString CUnkStatics0x00491270::s_unk0x0065a940("Invisible");

// GLOBAL: KNIGHTRIDER 0x0065a920
// CUnkStatics0x00491270::s_unk0x0065a920
DaviString CUnkStatics0x00491270::s_unk0x0065a920("Visible");

// GLOBAL: KNIGHTRIDER 0x0065aa14
// CUnkStatics0x00491270::s_unk0x0065aa14
DaviString CUnkStatics0x00491270::s_unk0x0065aa14("Enabled");

// The guard byte that the destructors test. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x0065a8c1
// $S8

class CUnk0x00492140 {
public:
    DaviString Unk0x00492140(int p_index) const;

    char m_unk0x00[0x114];
    bool m_enabled[0x60]; // 0x114
    bool m_visible[0x60]; // 0x174
};

// FUNCTION: KNIGHTRIDER 0x00492140
DaviString CUnk0x00492140::Unk0x00492140(int p_index) const
{
    if (m_visible[p_index]) {
        if (m_enabled[p_index]) {
            return CUnkStatics0x00491270::s_unk0x0065aa14;
        }
        return CUnkStatics0x00491270::s_unk0x0065a920;
    }
    return CUnkStatics0x00491270::s_unk0x0065a940;
}
