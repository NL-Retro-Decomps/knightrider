// Small searches, hashes and lists. All names are ours.

#include <string.h>

#include "davi_rc_ptr.h"
#include "davi_array.h"

struct CUnkRingEntry {
    void AddRef() { m_refs++; }
    void Release();

    int m_unk0x00;
    int m_refs; // 0x04
};

class CUnkRing {
public:
    CDaviRCPtr<CUnkRingEntry> Unk0x00420b60();
    CDaviRCPtr<CUnkRingEntry> Unk0x00420bb0();

    char m_unk0x00[0x08];
    DaviArray<CUnkRingEntry*> m_items; // 0x08
    char m_unk0x14[0x90 - 0x14];
    int m_current; // 0x90
};

// FUNCTION: KNIGHTRIDER 0x00420b60
CDaviRCPtr<CUnkRingEntry> CUnkRing::Unk0x00420b60()
{
    if (!m_items.Count()) {
        return 0;
    }
    m_current++;
    if (m_current >= m_items.Count()) {
        m_current = 0;
    }
    return m_items[m_current];
}

// FUNCTION: KNIGHTRIDER 0x00420bb0
CDaviRCPtr<CUnkRingEntry> CUnkRing::Unk0x00420bb0()
{
    if (!m_items.Count()) {
        return 0;
    }
    m_current--;
    if (m_current < 0) {
        m_current = m_items.Count() - 1;
    }
    return m_items[m_current];
}

struct CUnkKey4 {
    int m_a;
    int m_b;
    int m_c;
    int m_d;
};

class CUnkKeyEquals {
public:
    int Unk0x004599f0(const CUnkKey4* p_a, const CUnkKey4* p_b);
};

// FUNCTION: KNIGHTRIDER 0x004599f0
int CUnkKeyEquals::Unk0x004599f0(const CUnkKey4* p_a, const CUnkKey4* p_b)
{
    if (p_a->m_d != p_b->m_d) {
        return 0;
    }
    if (p_a->m_a != p_b->m_a) {
        return 0;
    }
    if (p_a->m_b != p_b->m_b) {
        return 0;
    }
    return p_a->m_c == p_b->m_c;
}

struct CUnkLink {
    char m_unk0x00[0x28];
    int m_from; // 0x28
    int m_to;   // 0x2c
};

class CUnkLinks {
public:
    CUnkLink* Unk0x0044d270(int p_a, int p_b);
    CUnkLink* Unk0x0044dda0(int p_from, int p_to);

    char m_unk0x00[0x36];
    unsigned short m_count; // 0x36
    CUnkLink** m_items;     // 0x38
};

// FUNCTION: KNIGHTRIDER 0x0044d270
CUnkLink* CUnkLinks::Unk0x0044d270(int p_a, int p_b)
{
    for (int i = m_count - 1; i >= 0; i--) {
        CUnkLink* link = m_items[i];
        if (link->m_from == p_a || link->m_to == p_a) {
            if (link->m_from == p_b || link->m_to == p_b) {
                return link;
            }
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x0044dda0
CUnkLink* CUnkLinks::Unk0x0044dda0(int p_from, int p_to)
{
    for (int i = m_count - 1; i >= 0; i--) {
        CUnkLink* link = m_items[i];
        if ((link->m_from == p_from && link->m_to == p_to) || (link->m_from == p_to && link->m_to == p_from)) {
            return link;
        }
    }
    return 0;
}

struct CUnkHeapEntry {
    char m_unk0x00[0x0c];
    int m_index; // 0x0c
    int m_other; // 0x10
};

class CUnkHeap {
public:
    void Unk0x00456200(int p_a, int p_b);

    int m_unk0x00;
    CUnkHeapEntry** m_items; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x00456200
void CUnkHeap::Unk0x00456200(int p_a, int p_b)
{
    CUnkHeapEntry* a = m_items[p_a];
    CUnkHeapEntry* b = m_items[p_b];
    m_items[p_a] = b;
    m_items[p_b] = a;
    if (a->m_index == p_a) {
        a->m_index = p_b;
    }
    else {
        a->m_other = p_b;
    }
    if (b->m_index == p_b) {
        b->m_index = p_a;
    }
    else {
        b->m_other = p_a;
    }
}

// The table of the CRC-32 of bytes.
// GLOBAL: KNIGHTRIDER 0x00636f68
unsigned int g_unk0x00636f68[256];

struct CUnkNamed {
    int m_unk0x00;
    const char* m_name; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x00465620
unsigned int __stdcall Unk0x00465620(const CUnkNamed* p_named)
{
    unsigned int hash = 0xffffffff;
    const char* text = p_named->m_name;
    for (int i = (int) strlen(text) - 1; i >= 0; i--) {
        int byte = (unsigned char) *text++;
        hash = g_unk0x00636f68[(hash ^ byte) & 0xff] ^ (hash >> 8);
    }
    return hash | 0x80000000;
}
