// Three rows that are empty before main and freed when the program ends: two of texts, and one of sets of bits. In the
// original they are global objects: the functions before main (0x0048fa50, 0x0048faf0 and 0x0048fb90) make them empty
// and give atexit the function that frees them. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "global_lists.h"

// A set of 128 bits.
struct CUnkBits128 {
    CUnkBits128()
    {
        m_bits[3] = 0;
        m_bits[2] = 0;
        m_bits[1] = 0;
        m_bits[0] = 0;
    }
    ~CUnkBits128() {}
    void Set(unsigned int p_bit) { m_bits[p_bit >> 5] |= 1u << (p_bit & 31); }

    unsigned int m_bits[4]; // 0x00
};

// GLOBAL: KNIGHTRIDER 0x0065a848
DaviArray<DaviString> g_unk0x0065a848;

// FUNCTION: KNIGHTRIDER 0x0048fac0
int Unk0x0048fac0()
{
    return g_unk0x0065a848.Count();
}

// FUNCTION: KNIGHTRIDER 0x0048fad0
const char* Unk0x0048fad0(int p_index)
{
    return g_unk0x0065a848[p_index].Text();
}

// GLOBAL: KNIGHTRIDER 0x0065a888
DaviArray<DaviString> g_unk0x0065a888;

// FUNCTION: KNIGHTRIDER 0x0048fb60
int Unk0x0048fb60()
{
    return g_unk0x0065a888.Count();
}

// FUNCTION: KNIGHTRIDER 0x0048fb70
const char* Unk0x0048fb70(int p_index)
{
    return g_unk0x0065a888[p_index].Text();
}

// GLOBAL: KNIGHTRIDER 0x0065a878
CUnkGlobalList g_unk0x0065a878;

// GLOBAL: KNIGHTRIDER 0x00638381
bool g_unk0x00638381 = true;

// GLOBAL: KNIGHTRIDER 0x0065a858
// ?s_first@?1??FirstBits@@YAAAUCUnkBits128@@XZ@4U2@A

// GLOBAL: KNIGHTRIDER 0x0065a874
// ??_B?1??FirstBits@@YAAAUCUnkBits128@@XZ@51

inline CUnkBits128& FirstBits()
{
    static CUnkBits128 s_first;
    return s_first;
}

// The last set of the row above, or else one with its first eight bits, filled when it is first asked for.
// FUNCTION: KNIGHTRIDER 0x0048fbd0
CUnkBits128& Unk0x0048fbd0()
{
    if (g_unk0x0065a878.m_count == 0) {
        CUnkBits128& s_first = FirstBits();
        if (g_unk0x00638381) {
            g_unk0x00638381 = false;
            for (int i = 0; i < 8; i++) {
                s_first.Set(i);
            }
        }
        return s_first;
    }
    return static_cast<CUnkBits128*>(g_unk0x0065a878.m_items)[g_unk0x0065a878.m_count - 1];
}
