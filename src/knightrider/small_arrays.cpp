// Small functions on arrays, vectors and strings. All names are ours.

#include <string.h>

// A method that does not use its object.
class CUnkPlaceSaver {
public:
    int Unk0x004180e0(int p_level);
};

// FUNCTION: KNIGHTRIDER 0x004180e0
int CUnkPlaceSaver::Unk0x004180e0(int p_level)
{
    switch (p_level) {
    case 0:
        return 100;
    case 1:
        return 150;
    case 2:
        return 200;
    case 3:
        return 250;
    case 4:
        return 300;
    case 5:
        return 500;
    default:
        return 100;
    }
}

struct CUnkShortArray {
    void Remove(void* p_item)
    {
        int i = m_count - 1;
        while (i >= 0 && m_items[i] != p_item) {
            i--;
        }
        m_count--;
        for (; i < m_count; i++) {
            m_items[i] = m_items[i + 1];
        }
    }

    unsigned short m_capacity; // 0x00
    unsigned short m_count;    // 0x02
    void** m_items;            // 0x04
};

class CUnkShortOwner {
public:
    void Unk0x0044ce40(void* p_item);
    void Unk0x00441fc0(void* p_item);
    void Unk0x0044d210(void* p_item);

    CUnkShortArray m_first; // 0x00
    char m_unk0x08[0x0c - 0x08];
    CUnkShortArray m_second; // 0x0c
    char m_unk0x14[0x34 - 0x14];
    CUnkShortArray m_third; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x0044ce40
void CUnkShortOwner::Unk0x0044ce40(void* p_item)
{
    m_first.Remove(p_item);
}

// FUNCTION: KNIGHTRIDER 0x00441fc0
void CUnkShortOwner::Unk0x00441fc0(void* p_item)
{
    m_second.Remove(p_item);
}

// FUNCTION: KNIGHTRIDER 0x0044d210
void CUnkShortOwner::Unk0x0044d210(void* p_item)
{
    m_third.Remove(p_item);
}

// Compares two strings of which either may be absent.
// FUNCTION: KNIGHTRIDER 0x00457b50
int Unk0x00457b50(const char* p_a, const char* p_b)
{
    if (!p_a) {
        return p_b != 0;
    }
    if (!p_b) {
        return -1;
    }
    return strcmp(p_a, p_b);
}

struct CUnkNamedSlot {
    const char* m_name; // 0x00
    int m_unk0x04[3];
};

// The table of table_lookups.cpp, which keeps its address as an int.
#include "global_lists.h"

extern CUnkOwnedEntries g_unk0x0065a730;

// FUNCTION: KNIGHTRIDER 0x00480f60
int Unk0x00480f60(const char* p_name)
{
    for (int i = 0; i < g_unk0x0065a730.m_count; i++) {
        if (!strcmp(reinterpret_cast<CUnkNamedSlot*>(g_unk0x0065a730.m_items)[i].m_name, p_name)) {
            return i;
        }
    }
    return -1;
}

struct CUnkLit {
    char m_unk0x00[0xe0];
    bool m_on; // 0xe0
};

class CUnkLights {
public:
    void Unk0x004eb190(bool p_on);

    char m_unk0x00[0xdc];
    CUnkLit** m_front; // 0xdc
    int m_frontCount;  // 0xe0
    char m_unk0xe4[0xe8 - 0xe4];
    CUnkLit** m_back; // 0xe8
    int m_backCount;  // 0xec
};

// FUNCTION: KNIGHTRIDER 0x004eb190
void CUnkLights::Unk0x004eb190(bool p_on)
{
    int i;
    for (i = 0; i < m_frontCount; i++) {
        if (m_front[i]) {
            m_front[i]->m_on = p_on;
        }
    }
    for (i = 0; i < m_backCount; i++) {
        if (m_back[i]) {
            m_back[i]->m_on = p_on;
        }
    }
}

struct CUnkMeshData {
    char m_unk0x00[0x14];
    int m_points; // 0x14
};

struct CUnkMesh {
    char m_unk0x00[0x8c];
    CUnkMeshData* m_data; // 0x8c
};

class CUnkMeshes {
public:
    void Unk0x004f82d0(int* p_points, int* p_triangles, int* p_meshes);

    char m_unk0x00[0xd4];
    CUnkMesh** m_items; // 0xd4
    int m_count;        // 0xd8
};

// FUNCTION: KNIGHTRIDER 0x004f82d0
void CUnkMeshes::Unk0x004f82d0(int* p_points, int* p_triangles, int* p_meshes)
{
    int points = 0;
    int triangles = 0;
    int meshes = 0;
    for (int i = 0; i < m_count; i++) {
        CUnkMeshData* data = m_items[i]->m_data;
        if (data && data->m_points > 1) {
            int added = data->m_points * 2;
            meshes++;
            points += added;
            triangles += added - 2;
        }
    }
    *p_points = points;
    *p_triangles = triangles;
    *p_meshes = meshes;
}

extern const float g_unk0x0060e420;

struct CUnkPoint3 {
    float m_x;
    float m_y;
    float m_z;

    CUnkPoint3() {}
    CUnkPoint3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkPoint3 operator-(const CUnkPoint3& p_other) const
    {
        return CUnkPoint3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }

    CUnkPoint3 operator*(float p_scale) const { return CUnkPoint3(m_x * p_scale, m_y * p_scale, m_z * p_scale); }

    CUnkPoint3 Unk0x00402e80(const CUnkPoint3& p_other) const;
    CUnkPoint3 Unk0x004034c0(float p_divisor) const;
};

// FUNCTION: KNIGHTRIDER 0x00402e80
CUnkPoint3 CUnkPoint3::Unk0x00402e80(const CUnkPoint3& p_other) const
{
    return *this - p_other;
}

// FUNCTION: KNIGHTRIDER 0x004034c0
CUnkPoint3 CUnkPoint3::Unk0x004034c0(float p_divisor) const
{
    return *this * (g_unk0x0060e420 / p_divisor);
}

struct CUnkWeights {
    int m_counts[3]; // 0x00
    int m_index;     // 0x0c
    int m_last;      // 0x10
};

class CUnkScales {
public:
    void Unk0x00449190(const CUnkWeights* p_weights, float* p_out, float* p_last);

    char m_unk0x00[0xa0];
    float m_scales[1]; // 0xa0
};

// Does not match yet: the order of the two float operands.
// FUNCTION: KNIGHTRIDER 0x00449190
void CUnkScales::Unk0x00449190(const CUnkWeights* p_weights, float* p_out, float* p_last)
{
    p_out[0] = m_scales[p_weights->m_index] * p_weights->m_counts[0];
    p_out[1] = m_scales[p_weights->m_index] * p_weights->m_counts[1];
    p_out[2] = m_scales[p_weights->m_index] * p_weights->m_counts[2];
    *p_last = m_scales[p_weights->m_last];
}
