// How far each wheel of a car is from the speed it is meant to have, as a number from -1 to 1. All names are ours.

int Unk0x004c5070(float p_first, float p_second, float p_tolerance, float* p_difference); // leaf_methods_eleven.cpp

extern const float g_unk0x0060e420; // 1

class CUnkSpinningWheel {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual float Unk0x10(); // 0x10
    virtual bool Unk0x14();  // 0x14
    virtual void V18();
    virtual float Unk0x1c(); // 0x1c
};

class CUnkWheelMonitor {
public:
    void Unk0x004ce290();

    char m_unk0x00[0xd8];
    CUnkSpinningWheel* m_wheels[18]; // 0xd8
    float m_target;                  // 0x120
    char m_unk0x124[0x1b4 - 0x124];
    int m_count;                     // 0x1b4
    char m_unk0x1b8[0x1e0 - 0x1b8];
    float m_slip[4];                 // 0x1e0
};

// FUNCTION: KNIGHTRIDER 0x004ce290
void CUnkWheelMonitor::Unk0x004ce290()
{
    int i = 0;
    for (; i < m_count; i++) {
        if (!m_wheels[i]->Unk0x14()) {
            m_slip[i] = 0;
        }
        else {
            CUnkSpinningWheel* wheel = m_wheels[i];
            float speed = -(wheel->Unk0x1c() * wheel->Unk0x10());
            float difference = 0;
            float target = m_target;
            int side = Unk0x004c5070(target, speed, 0.15f, &difference);
            if (side == 0) {
                m_slip[i] = 0;
            }
            else {
                difference = difference > 5.0f ? g_unk0x0060e420 : difference * 0.2f;
                m_slip[i] = side > 0 ? -difference : difference;
            }
        }
    }
}
