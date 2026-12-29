// Telling the objects that are near a point. The names are ours.

#include "davi_array.h"

struct CUnkPoint3 {
    CUnkPoint3() {}
    CUnkPoint3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkPoint3 operator-(const CUnkPoint3& p_other) const
    {
        return CUnkPoint3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }

    float SquaredLength() const { return m_x * m_x + m_y * m_y + m_z * m_z; }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkNearPoint {
    float m_radiusSquared; // 0x00
    char m_unk0x04[0x0c - 0x04];
    CUnkPoint3 m_position; // 0x0c
};

struct CUnkNearEntry {
    CUnkNearPoint* m_point; // 0x00
    float m_change;         // 0x04
};

class CUnkThrottle {
public:
    void Unk0x005022a0(float p_change); // vehicle_sound_switches.cpp
};

struct CUnkNearTarget {
    char m_unk0x00[0x3c];
    CUnkPoint3 m_position; // 0x3c
};

class CUnkNearWatcher {
public:
    void Unk0x005024e0(DaviArray<CUnkNearEntry>* p_points);

    char m_unk0x00[0x08];
    CUnkNearTarget** m_targets; // 0x08
    int m_count;                // 0x0c
    char m_unk0x10[0x15 - 0x10];
    bool m_changed; // 0x15
};

// Does not match yet: the original keeps the object and the counters in other registers.
// FUNCTION: KNIGHTRIDER 0x005024e0
void CUnkNearWatcher::Unk0x005024e0(DaviArray<CUnkNearEntry>* p_points)
{
    for (int i = 0; i < m_count; i++) {
        for (int j = 0; j < p_points->Count(); j++) {
            CUnkNearEntry& entry = (*p_points)[j];
            CUnkNearPoint* point = entry.m_point;
            if (point->m_radiusSquared > (m_targets[i]->m_position - point->m_position).SquaredLength()) {
                reinterpret_cast<CUnkThrottle*>(m_targets[i])->Unk0x005022a0(entry.m_change);
                m_changed = true;
            }
        }
    }
}
