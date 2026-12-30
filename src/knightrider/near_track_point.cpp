// The nearest of the points around the one found last. The names are ours.

#include <float.h>

struct CUnkPlace {
    char m_unk0x00[0x20];
    int m_kind; // 0x20
    float m_x;  // 0x24
    float m_y;  // 0x28
};

struct CUnkTrackPlace {
    int m_unk0x00;
    int m_index; // 0x04
};

class CUnkPlaces {
public:
    CUnkPlace* Unk0x004b1690(const float* p_at, int p_kind) const;
    CUnkPlace* Unk0x004b1710(const float* p_at, const CUnkTrackPlace* p_last, int p_kind);

    char m_unk0x00[0x08];
    CUnkPlace** m_points; // 0x08
    int m_count;               // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004b1710
CUnkPlace* CUnkPlaces::Unk0x004b1710(const float* p_at, const CUnkTrackPlace* p_last, int p_kind)
{
    CUnkPlace* best = 0;
    int start = p_last->m_index;
    float nearest = FLT_MAX;
    if (m_count < 30) {
        return Unk0x004b1690(p_at, -1);
    }
    int i;
    for (i = 0; i < 15; i++) {
        int index = start + i;
        if (index >= m_count) {
            index -= m_count;
        }
        if (p_kind == -1 || p_kind == m_points[index]->m_kind) {
            CUnkPlace* point = m_points[index];
            float x = p_at[0] - point->m_x;
            float y = p_at[1] - point->m_y;
            float distance = x * x + y * y;
            if (distance < nearest) {
                nearest = distance;
                best = point;
            }
        }
    }
    for (i = -1; i > -15; i--) {
        int index = start + i;
        if (index < 0) {
            index += m_count;
        }
        if (p_kind == -1 || p_kind == m_points[index]->m_kind) {
            CUnkPlace* point = m_points[index];
            float x = p_at[0] - point->m_x;
            float y = p_at[1] - point->m_y;
            float distance = x * x + y * y;
            if (distance < nearest) {
                nearest = distance;
                best = point;
            }
        }
    }
    return best;
}
