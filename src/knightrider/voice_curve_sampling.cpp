// Reading the curves of a voice at one value. The names are ours.

#include <stdlib.h>

struct CUnkTimedValue;

class CUnkValueCurve {
public:
    int Unk0x004d4be0(int p_time); // leaf_methods_three.cpp

    CUnkTimedValue* m_points; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

class CUnkVoiceCurves {
public:
    void Unk0x004d51d0(int p_value, int p_unk, bool p_first, bool p_all, int* p_out);

    CUnkValueCurve m_first[2];  // 0x00
    CUnkValueCurve m_last[2];   // 0x18
    CUnkValueCurve m_more[12];  // 0x30, the two sets take turns
    int m_threshold;            // 0xc0
    int m_dropChance;           // 0xc4
    int m_dropPercent;          // 0xc8
    int m_secondChance;         // 0xcc
    int m_secondPercent;        // 0xd0
    int m_spread;               // 0xd4
};

// FUNCTION: KNIGHTRIDER 0x004d51d0
void CUnkVoiceCurves::Unk0x004d51d0(int p_value, int p_unk, bool p_first, bool p_all, int* p_out)
{
    if (p_first) {
        p_out[0] = m_first[0].Unk0x004d4be0(p_value);
        p_out[7] = m_last[0].Unk0x004d4be0(p_value);
    }
    else {
        p_out[0] = m_first[1].Unk0x004d4be0(p_value);
        p_out[7] = m_last[1].Unk0x004d4be0(p_value);
    }
    if (p_all) {
        if (p_first) {
            p_out[1] = m_more[0].Unk0x004d4be0(p_value);
            p_out[2] = m_more[2].Unk0x004d4be0(p_value);
            p_out[3] = m_more[4].Unk0x004d4be0(p_value);
            p_out[4] = m_more[6].Unk0x004d4be0(p_value);
            p_out[5] = m_more[8].Unk0x004d4be0(p_value);
            p_out[6] = m_more[10].Unk0x004d4be0(p_value);
        }
        else {
            p_out[1] = m_more[1].Unk0x004d4be0(p_value);
            p_out[2] = m_more[3].Unk0x004d4be0(p_value);
            p_out[3] = m_more[5].Unk0x004d4be0(p_value);
            p_out[4] = m_more[7].Unk0x004d4be0(p_value);
            p_out[5] = m_more[9].Unk0x004d4be0(p_value);
            p_out[6] = m_more[11].Unk0x004d4be0(p_value);
        }
        if (p_value > m_threshold) {
            if ((rand() & 0xff) > m_dropChance) {
                p_out[1] = m_dropPercent * p_out[1] / 100;
            }
        }
        if (!p_first) {
            if ((rand() & 0xff) > m_secondChance) {
                p_out[1] = m_secondPercent * p_out[1] / 100;
            }
        }
        if (m_spread) {
            p_out[1] += rand() % m_spread;
        }
    }
}
