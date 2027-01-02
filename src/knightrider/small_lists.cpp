// Small functions on lists, tables and copies. All names are ours.

#include <string.h>

#include "davi_array.h"

extern unsigned int g_unk0x00636f68[256];

struct CUnkSoundBank {
    void Unk0x004d7270(int p_quality, int* p_rate, int* p_bits, int* p_channels);
};

// FUNCTION: KNIGHTRIDER 0x004d7270
void CUnkSoundBank::Unk0x004d7270(int p_quality, int* p_rate, int* p_bits, int* p_channels)
{
    switch (p_quality) {
    case 2:
        *p_rate = 44100;
        *p_bits = 16;
        *p_channels = 2;
        break;
    case 1:
        *p_rate = 22050;
        *p_bits = 16;
        *p_channels = 2;
        break;
    case 0:
        *p_rate = 22050;
        *p_bits = 8;
        *p_channels = 2;
        break;
    }
}

struct CUnkSettings16 {
    CUnkSettings16(int p_a, int p_b, int p_c, int p_d, int p_e, int p_f, int p_g, int p_h, int p_i, int p_j, int p_k,
        int p_l, bool p_m, bool p_n, bool p_o, int p_p);

    int m_a;
    int m_b;
    int m_c;
    int m_d;
    int m_e;
    int m_f;
    int m_g;
    int m_h;
    int m_i;
    int m_j;
    int m_k;
    int m_l;
    bool m_m;
    bool m_n;
    bool m_o;
    int m_p;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00507840
CUnkSettings16::CUnkSettings16(int p_a, int p_b, int p_c, int p_d, int p_e, int p_f, int p_g, int p_h, int p_i, int p_j,
    int p_k, int p_l, bool p_m, bool p_n, bool p_o, int p_p)
    : m_a(p_a), m_b(p_b), m_c(p_c), m_d(p_d), m_e(p_e), m_f(p_f), m_g(p_g), m_h(p_h), m_i(p_i), m_j(p_j), m_k(p_k),
      m_l(p_l), m_m(p_m), m_n(p_n), m_o(p_o), m_p(p_p)
{
}
#pragma auto_inline(on)

// The settings with four numbers more. The last word is a float one in the game.
struct CUnkSettings20 : public CUnkSettings16 {
    CUnkSettings20(int p_first, int p_second, int p_third, int p_fourth, int p_a, int p_b, int p_c, int p_d, int p_e, int p_f, int p_g, int p_h, int p_i, int p_j, int p_k, int p_l,
        bool p_m, bool p_n);

    int m_first;  // 0x38
    int m_second; // 0x3c
    int m_third;  // 0x40
    int m_fourth; // 0x44
};

// FUNCTION: KNIGHTRIDER 0x004297f0
CUnkSettings20::CUnkSettings20(int p_first, int p_second, int p_third, int p_fourth, int p_a, int p_b, int p_c, int p_d, int p_e, int p_f, int p_g, int p_h, int p_i, int p_j, int p_k, int p_l,
    bool p_m, bool p_n)
    : CUnkSettings16(p_a, p_b, p_c, p_d, p_e, p_f, p_g, p_h, p_i, p_j, p_k, p_l, p_m, p_n, p_m, 0x3f800000),
      m_first(p_first), m_second(p_second), m_third(p_third), m_fourth(p_fourth)
{
}

struct CUnkVector3 {
    int m_x;
    int m_y;
    int m_z;
};

struct CUnkFrame {
    CUnkVector3 m_first;  // 0x00
    CUnkVector3 m_second; // 0x0c
    CUnkVector3 m_third;  // 0x18
    CUnkVector3 m_fourth; // 0x24
};

// The number of a frame. Its constructor is in table_lookups.cpp.
class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value);

    int m_index; // 0x00
};

class CUnkFrames {
public:
    void Unk0x004d2ae0(CUnkVector3* p_fourth, CUnkVector3* p_first, CUnkVector3* p_second, CUnkVector3* p_third,
        CUnk0x004cbf90 p_index);

    char m_unk0x00[0x28];
    CUnkFrame* m_frames; // 0x28
};

// FUNCTION: KNIGHTRIDER 0x004d2ae0
void CUnkFrames::Unk0x004d2ae0(
    CUnkVector3* p_fourth, CUnkVector3* p_first, CUnkVector3* p_second, CUnkVector3* p_third,
    CUnk0x004cbf90 p_index)
{
    *p_first = m_frames[p_index.m_index].m_first;
    *p_fourth = m_frames[p_index.m_index].m_fourth;
    *p_third = m_frames[p_index.m_index].m_third;
    *p_second = m_frames[p_index.m_index].m_second;
}

class CUnkCorners {
public:
    void Unk0x004d6f90(CUnkVector3* p_second, CUnkVector3* p_first, CUnkVector3* p_fourth, CUnkVector3* p_third);

    char m_unk0x00[0x234];
    CUnkVector3 m_first;  // 0x234
    CUnkVector3 m_second; // 0x240
    CUnkVector3 m_third;  // 0x24c
    CUnkVector3 m_fourth; // 0x258
};

// FUNCTION: KNIGHTRIDER 0x004d6f90
void CUnkCorners::Unk0x004d6f90(
    CUnkVector3* p_second, CUnkVector3* p_first, CUnkVector3* p_fourth, CUnkVector3* p_third)
{
    *p_second = m_second;
    *p_first = m_first;
    *p_third = m_third;
    *p_fourth = m_fourth;
}

// One member, given by its constructor (0x004c5880, table_lookups.cpp).
class CUnk0x004c5880 {
public:
    CUnk0x004c5880(int p_value);

    int m_unk0x00;
};

class CUnkSets {
public:
    bool Unk0x004b7250(CUnk0x004c5880 p_value, int p_set);

    char m_unk0x00[0x0c];
    DaviArray<int> m_sets[1]; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004b7250
bool CUnkSets::Unk0x004b7250(CUnk0x004c5880 p_value, int p_set)
{
    DaviArray<int>& set = m_sets[p_set];
    int found = -1;
    int last = set.Count() - 1;
    for (int i = 0; i <= last; i++) {
        if (set[i] == p_value.m_unk0x00) {
            found = i;
            break;
        }
    }
    if (found != -1) {
        set.Remove(found, 1);
        return true;
    }
    return false;
}

struct CUnkMarked {
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
};

struct CUnkPart {
    char m_unk0x00[0x0c];
    CUnkMarked* m_marked; // 0x0c
};

struct CUnkPiece {
    char m_unk0x00[0x08];
    CUnkPart** m_parts; // 0x08
    int m_count;        // 0x0c
};

struct CUnkModel {
    char m_unk0x00[0x08];
    CUnkPiece** m_pieces; // 0x08
    int m_count;          // 0x0c
};

struct CUnkInstance {
    char m_unk0x00[0x4c];
    CUnkModel* m_model; // 0x4c
};

class CUnkInstances {
public:
    void Unk0x004ab340();

    char m_unk0x00[0x08];
    CUnkInstance** m_items; // 0x08
    int m_count;            // 0x0c
};

// Does not match yet.
// FUNCTION: KNIGHTRIDER 0x004ab340
void CUnkInstances::Unk0x004ab340()
{
    CUnkModel* previous = 0;
    for (int i = 0; i < m_count; i++) {
        CUnkModel* model = m_items[i]->m_model;
        if (model != previous) {
            previous = model;
            if (previous) {
                for (int j = 0; j < previous->m_count; j++) {
                    CUnkPiece* piece = previous->m_pieces[j];
                    for (int k = 0; k < piece->m_count; k++) {
                        piece->m_parts[k]->m_marked->m_flags |= 1;
                    }
                }
            }
        }
    }
}

class CUnkSlots {
public:
    void Unk0x004906a0(unsigned int p_index, void* const& p_value);

    int m_unk0x00;
    void** m_items;          // 0x04
    unsigned int m_capacity; // 0x08
    unsigned int m_size;     // 0x0c
    int m_used;              // 0x10
};

// FUNCTION: KNIGHTRIDER 0x004906a0
void CUnkSlots::Unk0x004906a0(unsigned int p_index, void* const& p_value)
{
    if (p_index >= m_capacity) {
        return;
    }
    if (p_index >= m_size) {
        m_size = p_index + 1;
        if (p_value) {
            m_used++;
        }
    }
    else {
        if (p_value) {
            if (!m_items[p_index]) {
                m_used++;
            }
        }
        else if (m_items[p_index]) {
            m_used--;
        }
    }
    m_items[p_index] = p_value;
}

struct CUnkFlagHolder {
    unsigned int m_flags;
};

class CUnkHolders {
public:
    void Unk0x0044f650(CUnkFlagHolder* p_holder);

    char m_unk0x00[0xda];
    unsigned short m_count;   // 0xda
    CUnkFlagHolder** m_items; // 0xdc
};

// Does not match yet.
// FUNCTION: KNIGHTRIDER 0x0044f650
void CUnkHolders::Unk0x0044f650(CUnkFlagHolder* p_holder)
{
    int i;
    for (i = m_count - 1; i >= 0; i--) {
        if (m_items[i] == p_holder) {
            break;
        }
    }
    if (i >= 0) {
        for (; i < m_count - 1; i++) {
            m_items[i] = m_items[i + 1];
        }
        m_count--;
        p_holder->m_flags &= ~0x30;
    }
}

struct CUnkIdPair {
    int m_low;
    int m_high;
};

class CUnkPairSet {
public:
    int Unk0x00459a40(int p_a, int p_b, int p_c, int p_d);

    char m_unk0x00[0x18];
    CUnkIdPair m_pairs[256]; // 0x18
    int m_count;             // 0x818
};

// Does not match yet.
// FUNCTION: KNIGHTRIDER 0x00459a40
int CUnkPairSet::Unk0x00459a40(int p_a, int p_b, int p_c, int p_d)
{
    int low = p_a;
    int high = p_c;
    low |= p_b;
    high |= p_d;
    if (low < high) {
        int swap = low;
        low = high;
        high = swap;
    }
    for (int i = m_count - 1; i >= 0; i--) {
        if (m_pairs[i].m_low == low && m_pairs[i].m_high == high) {
            return 1;
        }
    }
    if (m_count >= 256) {
        return 1;
    }
    m_pairs[m_count].m_low = low;
    m_pairs[m_count].m_high = high;
    m_count++;
    return 0;
}

struct CUnkBucket {
    CUnkBucket* m_next; // 0x00
    void* m_value;      // 0x04
    char m_key[1];      // 0x08
};

class CUnkByteMap {
public:
    void* Unk0x0045c6f0(const char* p_key);

    int m_length;           // 0x00
    unsigned int m_count;   // 0x04
    void* m_default;        // 0x08
    CUnkBucket** m_buckets; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0045c6f0
void* CUnkByteMap::Unk0x0045c6f0(const char* p_key)
{
    unsigned int hash = 0xffffffff;
    const char* key = p_key;
    for (int i = m_length - 1; i >= 0; i--) {
        int byte = (unsigned char) *key++;
        hash = g_unk0x00636f68[(hash ^ byte) & 0xff] ^ (hash >> 8);
    }
    CUnkBucket* bucket = m_buckets[hash % m_count];
    while (bucket && memcmp(bucket->m_key, p_key, m_length)) {
        bucket = bucket->m_next;
    }
    return bucket ? bucket->m_value : m_default;
}

struct CUnkChainNode {
    int m_unk0x00;
    CUnkChainNode* m_next;     // 0x04
    CUnkChainNode* m_previous; // 0x08
};

struct CUnkChain {
    void Add(CUnkChainNode* p_node)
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

    void Remove(CUnkChainNode* p_node)
    {
        if (p_node->m_previous) {
            p_node->m_previous->m_next = p_node->m_next;
        }
        if (p_node->m_next) {
            p_node->m_next->m_previous = p_node->m_previous;
        }
        if (p_node == m_head) {
            m_head = p_node->m_next;
        }
    }

    char m_unk0x00[0x34];
    CUnkChainNode* m_head; // 0x34
};

class CUnkChained {
public:
    void Unk0x004b7c10(bool p_linked);

    char m_unk0x00[0x34];
    CUnkChain* m_chain; // 0x34
    char m_unk0x38[0x54 - 0x38];
    CUnkChainNode m_node; // 0x54
    char m_unk0x60[0xc0 - 0x60];
    bool m_linked; // 0xc0
};

// Does not match yet.
// FUNCTION: KNIGHTRIDER 0x004b7c10
void CUnkChained::Unk0x004b7c10(bool p_linked)
{
    if (p_linked == m_linked) {
        return;
    }
    CUnkChain* chain = m_chain;
    m_linked = p_linked;
    if (!chain) {
        return;
    }
    if (p_linked) {
        chain->Add(&m_node);
    }
    else {
        chain->Remove(&m_node);
    }
}
