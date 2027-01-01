// How a controller picks the gear, and brakes before it goes the other way. SetBrake and
// the like are named after vehicle_controller_strategy.h; all names are ours.

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0
extern const float g_unk0x0060f548; // float_constants.cpp: 10.0
extern const float g_unk0x0060f610; // leaf_getters_50.cpp: 0.2777778, from km/h to m/s
extern const float g_unk0x0060f730; // float_constants.cpp: 0.1

int Unk0x004c5070(float p_first, float p_second, float p_tolerance, float* p_difference); // leaf_methods_eleven.cpp

struct CUnkDrivenCar {
    char m_unk0x00[0x240];
    float m_speed;       // 0x240
    float m_speedWanted; // 0x244: in km/h
};

struct CUnkDrivenHolder {
    char m_unk0x00[8];
    CUnkDrivenCar* m_car; // 0x08
};

class CUnkGearShifter {
public:
    void Unk0x00433180(int p_gear, float p_difference, int p_time);

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void SetGas(float p_gas);     // vtable+0x10
    virtual void SetBrake(float p_brake); // vtable+0x14
    virtual void V18();
    virtual void V1c();
    virtual void SetGear(int p_gear); // vtable+0x20

    char m_unk0x04[0x10 - 0x04];
    float m_gas; // 0x10
    char m_unk0x14[0x28 - 0x14];
    CUnkDrivenHolder* m_holder; // 0x28
    char m_unk0x2c[0xcc - 0x2c];
    bool m_reverse; // 0xcc: LIKELY that it drives backwards
};

// FUNCTION: KNIGHTRIDER 0x00433180
void CUnkGearShifter::Unk0x00433180(int p_gear, float p_difference, int p_time)
{
    float speed = m_holder->m_car->m_speed;
    if (speed < 0.0f) {
        speed = -speed;
    }
    if (p_difference > 20.0f && ((m_reverse && p_gear == 1) || (!m_reverse && m_gas > 0.005f && p_gear == -1))) {
        SetBrake(1.0f);
        SetGas(0.0f);
        SetGear(1);
        return;
    }
    if (m_reverse) {
        SetGear(0);
    }
    else if (m_gas > 0.005f) {
        SetGear(2);
    }
    else if (speed > 2.0f) {
        SetGear(2);
    }
    else {
        SetGear(1);
    }
    float wanted = m_holder->m_car->m_speedWanted;
    wanted *= g_unk0x0060f610;
    float difference = 0.0f;
    if (Unk0x004c5070(speed, wanted - g_unk0x0060f548, 0.0f, &difference) >= 0) {
        float less = difference;
        less *= g_unk0x0060f730;
        float gas = (g_unk0x0060e420 - less) * m_gas;
        if (gas < 0.0f) {
            gas = 0.0f;
        }
        SetGas(gas);
    }
}
