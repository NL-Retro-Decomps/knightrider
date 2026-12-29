// Small calculations and a forward to four listeners. The class names are not known; they and the member names are
// ours.

#include <math.h>

struct CUnkVector0x004825a0 {
    float m_x;
    float m_y;
    float m_z;
};

// FUNCTION: KNIGHTRIDER 0x004825a0
int Unk0x004825a0(const CUnkVector0x004825a0* p_first, const CUnkVector0x004825a0* p_second, float p_margin)
{
    return static_cast<float>(fabs(p_first->m_x - p_second->m_x)) < p_margin && static_cast<float>(fabs(p_first->m_y - p_second->m_y)) < p_margin
           && static_cast<float>(fabs(p_first->m_z - p_second->m_z)) < p_margin;
}

class CUnkListener0x004330e0 {
public:
    virtual void V0();
    virtual void Unk0x04(int p_value);
};

class CUnk0x004330e0 {
public:
    void Unk0x004330e0(int p_value);

    char m_unk0x00[0xbc];
    CUnkListener0x004330e0* m_first;  // 0xbc
    CUnkListener0x004330e0* m_second; // 0xc0
    CUnkListener0x004330e0* m_third;  // 0xc4
    CUnkListener0x004330e0* m_fourth; // 0xc8
};

// FUNCTION: KNIGHTRIDER 0x004330e0
void CUnk0x004330e0::Unk0x004330e0(int p_value)
{
    if (m_first) {
        m_first->Unk0x04(p_value);
    }
    if (m_second) {
        m_second->Unk0x04(p_value);
    }
    if (m_third) {
        m_third->Unk0x04(p_value);
    }
    if (m_fourth) {
        m_fourth->Unk0x04(p_value);
    }
}
