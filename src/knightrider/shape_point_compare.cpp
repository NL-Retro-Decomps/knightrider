// Whether two shapes still have their points in the same places. The names are ours.

#include <math.h>

class CUnk0x00502af0 {
public:
    CUnk0x00502af0();

    char m_unk0x00[0x09];
    bool m_compare; // 0x09
    char m_unk0x0a[0x1c - 0x0a];
};

extern CUnk0x00502af0* g_unk0x0065bcc8; // name_table_lookups.cpp
extern const float g_unk0x0060f548;

struct CUnkPoint {
    float x, y, z;

    CUnkPoint operator-(const CUnkPoint& p_other) const
    {
        CUnkPoint result;
        result.x = x - p_other.x;
        result.y = y - p_other.y;
        result.z = z - p_other.z;
        return result;
    }

    float Length() const { return (float) sqrt(x * x + y * y + z * z); }
};

struct CUnkPointData {
    char m_unk0x00[0x08];
    unsigned short m_count; // 0x08
    char m_unk0x0a[0x1c - 0x0a];
    CUnkPoint* m_points; // 0x1c
};

struct CUnkPointShape {
    char m_unk0x00[0xe8];
    CUnkPointData* m_data; // 0xe8
};

class CUnkPaired {
public:
    bool Unk0x00511b70();
    bool Unk0x00511fa0();

    char m_unk0x00[0x10];
    CUnkPointShape* m_first;  // 0x10
    CUnkPointShape* m_second; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x00511fa0
bool CUnkPaired::Unk0x00511fa0()
{
    if (!g_unk0x0065bcc8) {
        g_unk0x0065bcc8 = new CUnk0x00502af0;
    }
    if (g_unk0x0065bcc8->m_compare) {
        const CUnkPoint* first = m_first->m_data->m_points;
        const CUnkPoint* second = m_second->m_data->m_points;
        if (!Unk0x00511b70()) {
            return false;
        }
        for (int i = 0; i < m_first->m_data->m_count; i++) {
            if ((first[i] - second[i]).Length() > g_unk0x0060f548) {
                return false;
            }
        }
    }
    return true;
}
