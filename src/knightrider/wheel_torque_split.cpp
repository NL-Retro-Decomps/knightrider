// Sharing the drive of a car between its front and rear wheels, by its speed. The names are ours; the object is
// part of CDefaultDriveSystemStrategy (a game name).

#include <math.h>

float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp

extern const float g_unk0x00614928; // 0
extern const float g_unk0x0061492c; // 1

class CLeaf0x004cec70 {
public:
    float Unk0x004cec70(float p_unk); // leaf_getters_100c.cpp
};

struct CUnkGearing {
    char m_unk0x00[0x124];
    float m_ratio; // 0x124
    char m_unk0x128[0x198 - 0x128];
    float m_slowShare; // 0x198
    float m_fastShare; // 0x19c
    float m_slow;      // 0x1a0
    float m_fast;      // 0x1a4
};

struct CUnkGearingHolder {
    char m_unk0x00[0x14];
    CUnkGearing* m_gearing; // 0x14
};

struct CUnkGearedBody {
    char m_unk0x00[0x58];
    float m_drive[4]; // 0x58
    char m_unk0x68[0xc4 - 0x68];
    CUnkGearingHolder* m_holder; // 0xc4
    char m_unk0xc8[0x240 - 0xc8];
    float m_speed; // 0x240
};

struct CUnkGearedCar {
    char m_unk0x00[0x08];
    CUnkGearedBody* m_body; // 0x08
};

struct CUnkDriveOwner {
    char m_unk0x00[0x28];
    CUnkGearedCar* m_car; // 0x28
};

class CUnk0x005029a0 {
public:
    void Unk0x005029a0(void* p_unk);

    char m_unk0x00[0x08];
    CUnkDriveOwner* m_owner; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x005029a0
void CUnk0x005029a0::Unk0x005029a0(void* p_unk)
{
    CUnkGearing* gearing = m_owner->m_car->m_body->m_holder->m_gearing;
    float slowShare = gearing->m_slowShare;
    float fastShare = gearing->m_fastShare;
    float slow = gearing->m_slow;
    float fast = gearing->m_fast;
    float share = static_cast<float>(fabs(
        m_owner->m_car->m_body->m_speed
        / reinterpret_cast<CLeaf0x004cec70*>(gearing)->Unk0x004cec70(gearing->m_ratio)));
    if (share < slow) {
        share = slowShare;
    }
    else if (share > fast) {
        share = fastShare;
    }
    else {
        share = slowShare - (share - slow) / static_cast<float>(fabs(fast - slow))
                                * static_cast<float>(fabs(slowShare - fastShare));
    }
    for (int i = 0; i < 4; i++) {
        CUnkGearedBody* body = m_owner->m_car->m_body;
        body->m_drive[i] = Unk0x004cbad0(i < 2 ? share : (1.0f - share) * 0.5f, g_unk0x00614928, g_unk0x0061492c);
    }
}
