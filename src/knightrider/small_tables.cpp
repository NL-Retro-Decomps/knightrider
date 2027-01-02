// Small functions on tables, lists and counted entries. All names are ours.

#include "davi_array.h"

extern unsigned int g_unk0x00636f68[256];

// Put in place in both of the functions below.
static __forceinline unsigned int HashBytes(const unsigned char* p_bytes, int p_count)
{
    unsigned int hash = 0xffffffff;
    do {
        int byte = *p_bytes++;
        hash = g_unk0x00636f68[(hash ^ byte) & 0xff] ^ (hash >> 8);
    } while (--p_count);
    return hash;
}

// FUNCTION: KNIGHTRIDER 0x004599b0
unsigned int __stdcall Unk0x004599b0(const unsigned char* p_bytes)
{
    return HashBytes(p_bytes, 0x14) | 0x80000000;
}

// FUNCTION: KNIGHTRIDER 0x00460c60
unsigned int __stdcall Unk0x00460c60(int p_value)
{
    int value = p_value;
    return HashBytes((const unsigned char*) &value, 4) | 0x80000000;
}

struct CUnkCounted {
    int m_unk0x00;
    int m_refs; // 0x04
};

class CUnkCountedRef {
public:
    CUnkCountedRef() : m_object(0) {}
    CUnkCountedRef(CUnkCounted* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }

    CUnkCounted* m_object;
};

class CUnkCursor {
public:
    CUnkCountedRef Unk0x00420c00();

    char m_unk0x00[0x08];
    CUnkCounted** m_items; // 0x08
    int m_count;           // 0x0c
    char m_unk0x10[0x90 - 0x10];
    int m_current; // 0x90
};

// FUNCTION: KNIGHTRIDER 0x00420c00
CUnkCountedRef CUnkCursor::Unk0x00420c00()
{
    if (m_count && m_current >= 0 && m_current < m_count) {
        return m_items[m_current];
    }
    return 0;
}

struct CUnkKeyed {
    int m_key;
};

class CUnkKeyList {
public:
    int Unk0x00441930(int p_key);

    char m_unk0x00[0x1e];
    unsigned short m_count; // 0x1e
    CUnkKeyed** m_items;    // 0x20
};

// FUNCTION: KNIGHTRIDER 0x00441930
int CUnkKeyList::Unk0x00441930(int p_key)
{
    for (int i = m_count - 1; i >= 0; i--) {
        if (m_items[i]->m_key == p_key) {
            return 1;
        }
    }
    return 0;
}

struct CUnkTriple {
    int m_unk0x00[2];
    int m_first;  // 0x08
    int m_second; // 0x0c
    int m_third;  // 0x10
};

class CUnkTripleUser {
public:
    int Unk0x0046d490(int* p_first, int* p_third);
    void Unk0x0047bf60(int p_first, int p_second, int p_third);

    char m_unk0x00[0x08];
    int m_unk0x08; // 0x08
    int m_unk0x0c; // 0x0c
    int m_unk0x10; // 0x10
    char m_unk0x14[0x3c - 0x14];
    CUnkTriple* m_triple; // 0x3c
};

// Does not match yet.
// FUNCTION: KNIGHTRIDER 0x0046d490
int CUnkTripleUser::Unk0x0046d490(int* p_first, int* p_third)
{
    if (m_triple) {
        *p_first = m_triple->m_first;
        *p_third = m_triple->m_third;
        return m_triple->m_second;
    }
    *p_first = 0;
    *p_third = 0;
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x0047bf60
void CUnkTripleUser::Unk0x0047bf60(int p_first, int p_second, int p_third)
{
    if (p_first && p_second) {
        m_unk0x08 = p_second;
        m_unk0x0c = p_first;
        m_unk0x10 = p_third;
    }
    else {
        m_unk0x08 = 0;
        m_unk0x0c = 0;
        m_unk0x10 = 0;
    }
}

class CUnkStream {
public:
    bool Unk0x004bfaa0(char* p_to, int p_count);

    char m_unk0x00[0x08];
    const char* m_data; // 0x08
    char m_unk0x0c[0x14 - 0x0c];
    int m_position; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004bfaa0
bool CUnkStream::Unk0x004bfaa0(char* p_to, int p_count)
{
    for (int i = 0; i < p_count; i++) {
        int position = m_position++;
        p_to[i] = m_data[position];
    }
    return true;
}

struct CUnkListNode {
    int m_unk0x00;
    CUnkListNode* m_next; // 0x04
    CUnkListNode* m_previous; // 0x08
};

class CUnkList {
public:
    void Unk0x004c57f0(CUnkListNode* p_node);

    CUnkListNode* m_head; // 0x00
};

// FUNCTION: KNIGHTRIDER 0x004c57f0
void CUnkList::Unk0x004c57f0(CUnkListNode* p_node)
{
    if (!m_head) {
        p_node->m_next = 0;
        p_node->m_previous = 0;
        m_head = p_node;
    }
    else {
        p_node->m_next = m_head;
        p_node->m_previous = 0;
        m_head->m_previous = p_node;
        m_head = p_node;
    }
}

struct CUnkSetting16 {
    bool m_value; // 0x00
    int m_key;    // 0x04
    int m_unk0x08[2];
};

class CUnkKeyTable {
public:
    static CUnkSetting16 s_keys[106]; // keyboard_keys.cpp
};

class CUnkSettingTable {
public:
    bool Unk0x004c8b80(int p_key);

    char m_unk0x00[0x80];
    int m_count; // 0x80
};

// FUNCTION: KNIGHTRIDER 0x004c8b80
bool CUnkSettingTable::Unk0x004c8b80(int p_key)
{
    for (int i = 0; i < m_count; i++) {
        if (CUnkKeyTable::s_keys[i].m_key == p_key) {
            return CUnkKeyTable::s_keys[i].m_value;
        }
    }
    return false;
}

class CUnkFill {
public:
    void Unk0x004c9a40(const int* p_from, bool p_flag, int p_value);

    int m_unk0x00;
    int m_count; // 0x04
    char m_unk0x08[0x0c - 0x08];
    int m_unk0x0c;  // 0x0c
    bool m_unk0x10; // 0x10
    char m_unk0x11[0x20 - 0x11];
    int* m_items; // 0x20
};

// Does not match yet.
// FUNCTION: KNIGHTRIDER 0x004c9a40
void CUnkFill::Unk0x004c9a40(const int* p_from, bool p_flag, int p_value)
{
    for (int i = 0; i < m_count; i++) {
        m_items[i] = *p_from++;
    }
    m_unk0x0c = p_value;
    m_unk0x10 = p_flag;
}

struct CUnkFlagged {
    char m_unk0x00[0x14];
    unsigned char m_flags; // 0x14
};

struct CUnkEntry24 {
    int m_unk0x00;
    CUnkFlagged* m_object; // 0x04
    int m_unk0x08[4];
};

class CUnkMarks {
public:
    void Unk0x004ecc00();

    char m_unk0x00[0xe8];
    CUnkEntry24* m_items; // 0xe8
    int m_count;          // 0xec
};

// FUNCTION: KNIGHTRIDER 0x004ecc00
void CUnkMarks::Unk0x004ecc00()
{
    for (int i = 0; i < m_count; i++) {
        if (m_items[i].m_object) {
            m_items[i].m_object->m_flags |= 1;
        }
    }
}

struct CUnkGroups {
    char m_unk0x00[0x28];
    int m_mask; // 0x28
};

struct CUnkGrouped {
    char m_unk0x00[0xa4];
    CUnkGroups* m_groups; // 0xa4
};

class CUnkGroupTest {
public:
    int Unk0x004cc0b0(const CUnkGrouped* p_a, const CUnkGrouped* p_b);
};

// FUNCTION: KNIGHTRIDER 0x004cc0b0
int CUnkGroupTest::Unk0x004cc0b0(const CUnkGrouped* p_a, const CUnkGrouped* p_b)
{
    CUnkGroups* a = p_a->m_groups;
    CUnkGroups* b = p_b->m_groups;
    if (a && b) {
        return !(b->m_mask & a->m_mask);
    }
    return 0;
}

struct CUnkBlock24 {
    int m_unk0x00[6];
};

// FUNCTION: KNIGHTRIDER 0x004df960
CUnkBlock24* Unk0x004df960(const CUnkBlock24* p_first, const CUnkBlock24* p_last, CUnkBlock24* p_to)
{
    for (; p_first != p_last; ++p_first, ++p_to) {
        new (p_to) CUnkBlock24(*p_first);
    }
    return p_to;
}

struct CUnkBlock12 {
    int m_unk0x00[3];
};

// FUNCTION: KNIGHTRIDER 0x00490790
CUnkBlock12* Unk0x00490790(const CUnkBlock12* p_first, const CUnkBlock12* p_last, CUnkBlock12* p_to)
{
    for (; p_first != p_last; ++p_first, ++p_to) {
        new (p_to) CUnkBlock12(*p_first);
    }
    return p_to;
}

#pragma pack(push, 2)
struct CUnkBlock10 {
    int m_unk0x00[2];
    short m_unk0x08;
};
#pragma pack(pop)

// FUNCTION: KNIGHTRIDER 0x004b41f0
CUnkBlock10* Unk0x004b41f0(const CUnkBlock10* p_first, const CUnkBlock10* p_last, CUnkBlock10* p_to)
{
    for (; p_first != p_last; ++p_first, ++p_to) {
        new (p_to) CUnkBlock10(*p_first);
    }
    return p_to;
}

// FUNCTION: KNIGHTRIDER 0x004b43c0
CUnkCountedRef* Unk0x004b43c0(const CUnkCountedRef* p_first, const CUnkCountedRef* p_last, CUnkCountedRef* p_to)
{
    for (; p_first != p_last; ++p_first, ++p_to) {
        new (p_to) CUnkCountedRef(p_first->m_object);
    }
    return p_to;
}

struct CUnkPlace {
    int m_x;
    int m_y;
    int m_z;
};

class CUnkPlaced {
public:
    void Unk0x004e7ab0(const CUnkPlace& p_place);

    char m_unk0x00[0x1a8];
    CUnkPlace m_position; // 0x1a8
    char m_unk0x1b4[0x1c0 - 0x1b4];
    CUnkPlace m_previous; // 0x1c0
};

// FUNCTION: KNIGHTRIDER 0x004e7ab0
void CUnkPlaced::Unk0x004e7ab0(const CUnkPlace& p_place)
{
    m_position = p_place;
    m_previous = p_place;
}
