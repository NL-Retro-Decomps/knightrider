// Letting points grow old and dropping the oldest ones. All names are ours.

#include "davi_array.h"

struct CUnkAgeingPoint {
    float m_life; // 0x00
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkAgeingInfo {
    char m_unk0x00[0x1c];
    float m_rate; // 0x1c
};

struct CUnkAgeingTime {
    float m_unk0x00;
    float m_elapsed; // 0x04
};

class CUnkAgeingEmitter {
public:
    void Unk0x004f9dd0(const CUnkAgeingTime* p_time);
};

class CUnkAgeingTrail {
public:
    void Unk0x004f7e00(const CUnkAgeingTime* p_time, int p_unk);

    char m_unk0x00[0x0c];
    CUnkAgeingInfo* m_info; // 0x0c
    DaviArray<CUnkAgeingPoint> m_points; // 0x10
    CUnkAgeingEmitter* m_emitter; // 0x1c
};

// The points are kept oldest first, so the ones that have run out are at the front.
// FUNCTION: KNIGHTRIDER 0x004f7e00
void CUnkAgeingTrail::Unk0x004f7e00(const CUnkAgeingTime* p_time, int p_unk)
{
    m_emitter->Unk0x004f9dd0(p_time);
    float step = m_info->m_rate * p_time->m_elapsed;
    int dead = 0;
    for (int i = 0; i < m_points.Count(); i++) {
        m_points[i].m_life -= step;
        if (m_points[i].m_life <= 0.0f) {
            dead++;
        }
    }
    if (dead > 0) {
        m_points.Remove(0, dead);
    }
}
