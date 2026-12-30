// How strongly the spots around a point light it. All names are ours.

class CUnk0x00502af0 {
public:
    CUnk0x00502af0(); // leaf_methods_three.cpp

    char m_unk0x00[0x09];
    bool m_full; // 0x09
    char m_unk0x0a[0x1c - 0x0a];
};

extern CUnk0x00502af0* g_unk0x0065bcc8; // name_table_lookups.cpp
extern const float g_unk0x0060e420;     // 1

static inline CUnk0x00502af0* Options()
{
    if (!g_unk0x0065bcc8) {
        g_unk0x0065bcc8 = new CUnk0x00502af0;
    }
    return g_unk0x0065bcc8;
}

struct CUnkSpotPoint {
    float x, y, z;
};

struct CUnkLightSpot {
    float m_reach;         // 0x00: the square of how far it reaches
    float m_strength;      // 0x04
    int m_unk0x08;         // 0x08
    CUnkSpotPoint m_place; // 0x0c
    int m_unk0x18;
};

class CUnkLightSpots {
public:
    float Unk0x00512840(const CUnkSpotPoint* p_point);

    int m_unk0x00;
    CUnkLightSpot* m_spots; // 0x04
    int m_count;            // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00512840
float CUnkLightSpots::Unk0x00512840(const CUnkSpotPoint* p_point)
{
    float total = 0;
    for (int i = 0; i < m_count; i++) {
        float x = p_point->x - m_spots[i].m_place.x;
        float y = p_point->y - m_spots[i].m_place.y;
        float z = p_point->z - m_spots[i].m_place.z;
        float distance = x * x + y * y + z * z;
        if (m_spots[i].m_reach > distance) {
            float share;
            if (Options()->m_full) {
                share = g_unk0x0060e420;
            }
            else {
                share = (g_unk0x0060e420 - distance / m_spots[i].m_reach) * 2.0f;
                if (share > g_unk0x0060e420) {
                    share = g_unk0x0060e420;
                }
                else if (share < 0.0f) {
                    share = 0.0f;
                }
            }
            total += m_spots[i].m_strength * share;
        }
    }
    if (total > g_unk0x0060e420) {
        return g_unk0x0060e420;
    }
    if (total < 0.0f) {
        return 0.0f;
    }
    return total;
}
