// How hard the engine turns the car in one of its modes. All names are ours.

#include <math.h>

inline float AbsF(float p_value)
{
    return fabsf(p_value);
}

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

class CUnkRevvingCar {
public:
    void Unk0x00429220(float p_first, int p_second, int p_third);
};

struct CUnkModeSound {
    char m_unk0x00[0x560];
    int m_gear;
};

struct CUnkModeCar {
    char m_unk0x00[0x30];
    CUnkModeSound* m_box;
    char m_unk0x34[0x130 - 0x34];
    int m_wheels;
    char m_unk0x134[0x15c - 0x134];
    float m_turn;
};

class CUnkModes {
public:
    void Unk0x00429290(int p_first, int p_second);
    char m_unk0x00[0x64];
    float m_power;
    char m_unk0x68[8];
    int m_enough;
    float m_longest;
    char m_unk0x78[8];
    float m_part;
    float m_turnTime;
    char m_unk0x88[0x10];
    float m_airTime;
    CUnkModeCar* m_owner;
    int m_mode;
    char m_unk0xa4[0xbc - 0xa4];
    float m_time;
    bool m_done;
    bool m_unk0xc1;
    float m_unk0xc4;
    float m_turning;
    float m_inAir;
};

// Counts how long the car turns and is in the air, and lowers the power when one of these takes too long.
// FUNCTION: KNIGHTRIDER 0x00429290
void CUnkModes::Unk0x00429290(int p_first, int p_second)
{
    const float* times = reinterpret_cast<const float*>(p_first);
    CUnkModeCar* car = m_owner;
    int gear = car->m_box->m_gear;
    float power = m_power;
    m_time += *times;
    if (AbsF(car->m_turn) > 0.06f) {
        m_turning = m_turning + *times;
    }
    else {
        m_turning = 0.0f;
    }
    if (car->m_wheels < m_enough) {
        m_inAir = m_inAir + *times;
    }
    else {
        m_inAir = 0.0f;
    }
    if (!m_done) {
        if (!gear || m_inAir > m_airTime || m_time > m_longest || m_turning > m_turnTime || m_mode != gear) {
            m_done = true;
            m_unk0xc1 = false;
            power *= m_part;
        }
        else if (m_turning > 0.0f) {
            power *= g_unk0x0060e420 - m_turning / m_turnTime * (g_unk0x0060e420 - m_part);
        }
    }
    else {
        power *= m_part;
    }
    reinterpret_cast<CUnkRevvingCar*>(this)->Unk0x00429220(power, p_first, p_second);
}
