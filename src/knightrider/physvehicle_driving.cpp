// One step of the driving of a car: what the driver asks for goes to the drive train, the wheels and the body.
// CPhysicalVehicle is the game's name (from its RTTI); the other names are ours.

struct CUnkTriple3 {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp

// One value for each wheel.
struct CUnkWheelValues {
    CUnkWheelValues(float p_first, float p_second, float p_third, float p_fourth)
    {
        m_values[0] = p_first;
        m_values[1] = p_second;
        m_values[2] = p_third;
        m_values[3] = p_fourth;
    }

    float m_values[4];
};

// LIKELY what a driver asks for: 0x004cde70 hands it to the drive train and the car system.
struct CUnkDriverInput {
    float m_steering; // 0x00: STRONGLY SUPPORTED, 0x004ce420 turns the axles with it
    float m_unk0x04;  // to vtable+0x20 of the car system, which does nothing in CPhysicalRayController (0x004b9a60)
    float m_unk0x08;
    float m_unk0x0c;
    int m_gear;     // 0x10: SPECULATIVE
    bool m_unk0x14; // when it is set, 0x004ce140 may push the car
    bool m_unk0x15;
    char m_unk0x16[2];
    float m_brake; // 0x18: the same for every wheel

    float Steering() const { return m_steering; }
    float Unk0x04() const { return m_unk0x04; }
    float Unk0x08() const { return m_unk0x08; }
    float Unk0x0c() const { return m_unk0x0c; }
};

// The same with its own value for each wheel, and a push (0x004ce210). Not an impact: the name is the one that
// leaf_methods_three.cpp uses.
struct CUnkImpact {
    float m_steering; // 0x00
    float m_force;    // 0x04
    float m_unk0x08;  // as m_unk0x04 above
    float m_unk0x0c;
    float m_unk0x10;
    int m_gear; // 0x14: SPECULATIVE
    bool m_unk0x18;
    bool m_unk0x19; // as m_unk0x14 above
    char m_unk0x1a[2];
    float m_brakes[4]; // 0x1c
    float m_unk0x2c[4];

    float Steering() const { return m_steering; }
    float Unk0x08() const { return m_unk0x08; }
    float Unk0x0c() const { return m_unk0x0c; }
    float Unk0x10() const { return m_unk0x10; }
};

class CUnkSlotTable {
public:
    void Unk0x004cd300(int p_value, int p_index); // frame_steps_and_comparisons.cpp
};

class CUnkDeviceUser {
public:
    void Unk0x004cde10(); // tiny_calls2.cpp: takes the speed from the car system
};

class CUnk0x004cde30 {
public:
    void Unk0x004cde30(); // leaf_methods_values.cpp
};

class CUnk0x004ca3c0 {
public:
    void Unk0x004ca3c0(float p_unk); // trivial_methods.cpp
};

class CUnk0x004ca3d0 {
public:
    void Unk0x004ca3d0(float p_unk); // trivial_methods.cpp
};

class CUnk0x004ca3e0 {
public:
    void Unk0x004ca3e0(int p_unk); // trivial_methods.cpp
};

class CUnk0x004ca3f0 {
public:
    void Unk0x004ca3f0(int p_unk); // trivial_methods.cpp
};

class CUnk0x004ca420 {
public:
    void Unk0x004ca420(char p_unk); // trivial_methods.cpp
};

class CLeaf0x004ca400 {
public:
    void Unk0x004ca400(int p_unk1, unsigned char p_unk2); // leaf_getters_50.cpp
};

class CUnkFrameCar {
public:
    void Unk0x004ca040(int p_value); // frame_steps_and_comparisons.cpp
};

class CUnkImpactReceiver {
public:
    void Unk0x004ce210(const CUnkImpact* p_impact, int p_part); // leaf_methods_three.cpp
    void Unk0x004ce140(bool p_kind, int p_part, float p_amount);
};

class CUnkSteeredVehicle {
public:
    void Unk0x004ce420(float p_steering, bool p_unk); // leaf_methods_five.cpp
};

class CUnkTwoWays {
public:
    void Unk0x004ce600(int p_value); // frame_steps_and_comparisons.cpp
};

class CUnkWheelMonitor {
public:
    void Unk0x004ce290(); // wheel_slip_values.cpp
};

class CUnkBrakedCar {
public:
    void Unk0x004ce370(); // vehicle_steps_two.cpp
};

class CUnkSlipping {
public:
    float Unk0x004ce500(int p_wheel); // slip_angle.cpp
};

class CUnkAxleCurves {
public:
    float Unk0x004ce460(float p_value, int p_wheel); // row_measures_and_search.cpp
};

int Unk0x004c5070(float p_first, float p_second, float p_tolerance, float* p_difference); // leaf_methods_eleven.cpp

class CUnkDrivenWheel {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c(float p_grip); // CRayCastWheelInfo keeps it in the spring (0x004d18c0)
    virtual void Unk0x40();
};

// The car system of the engine.
class CUnkCarSystem {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20(float p_unk);
};

// Other parts of this class were written under other names, each with the members it needs: the casts of PART.
class CPhysicalVehicle {
public:
    void Unk0x004cde70(int p_unk0, int p_unk1);
    void Unk0x004cdff0(int p_unk0, int p_unk1);
    void Unk0x004ce630();

    CUnkDrivenWheel* Wheel(int p_wheel) { return m_wheels[p_wheel]; }

    char m_unk0x00[0xc4];
    CUnkCarSystem* m_system; // 0xc4
    char m_unk0xc8[0xd8 - 0xc8];
    CUnkDrivenWheel* m_wheels[4]; // 0xd8
    char m_unk0xe8[0x118 - 0xe8];
    void* m_train; // 0x118
    char m_unk0x11c[0x1b4 - 0x11c];
    int m_wheelCount; // 0x1b4
    char m_unk0x1b8[0x1cc - 0x1b8];
    float m_frontSlip; // 0x1cc
    float m_frontGrip; // 0x1d0
    float m_rearSlip;  // 0x1d4
    float m_rearGrip;  // 0x1d8
};

#define PART(type) reinterpret_cast<type*>(this)
#define TRAIN(type) reinterpret_cast<type*>(m_train)

// The drive train keeps the pointers to brakes and shares (0x004ca400, 0x004ca3f0), which are gone after this function.
// So it is in the original.
// FUNCTION: KNIGHTRIDER 0x004cde70
void CPhysicalVehicle::Unk0x004cde70(int p_unk0, int p_unk1)
{
    CUnkTriple3 zero = g_unk0x0065ce60;
    PART(CUnkSlotTable)->Unk0x004cd300(reinterpret_cast<int>(&zero), 0);
    PART(CUnkDeviceUser)->Unk0x004cde10();
    Unk0x004ce630();
    PART(CUnk0x004cde30)->Unk0x004cde30();
    const CUnkDriverInput* input = reinterpret_cast<const CUnkDriverInput*>(p_unk0);
    TRAIN(CUnk0x004ca3c0)->Unk0x004ca3c0(input->Unk0x08());
    CUnkWheelValues brakes(input->m_brake, input->m_brake, input->m_brake, input->m_brake);
    TRAIN(CLeaf0x004ca400)->Unk0x004ca400(reinterpret_cast<int>(&brakes), input->m_unk0x15);
    TRAIN(CUnk0x004ca3d0)->Unk0x004ca3d0(input->Unk0x0c());
    TRAIN(CUnk0x004ca3e0)->Unk0x004ca3e0(input->m_gear);
    TRAIN(CUnk0x004ca420)->Unk0x004ca420(input->m_unk0x14);
    CUnkWheelValues shares(0.25f, 0.25f, 0.25f, 0.25f);
    TRAIN(CUnk0x004ca3f0)->Unk0x004ca3f0(reinterpret_cast<int>(&shares));
    m_system->Unk0x20(input->Unk0x04());
    TRAIN(CUnkFrameCar)->Unk0x004ca040(p_unk1);
    PART(CUnkImpactReceiver)->Unk0x004ce140(input->m_unk0x14, p_unk1, 1.0f);
    PART(CUnkSteeredVehicle)->Unk0x004ce420(input->Steering(), input->m_unk0x15);
    for (int i = 0; i < m_wheelCount; i++) {
        m_wheels[i]->Unk0x00();
    }
    PART(CUnkTwoWays)->Unk0x004ce600(p_unk1);
    PART(CUnkWheelMonitor)->Unk0x004ce290();
    PART(CUnkBrakedCar)->Unk0x004ce370();
}

// FUNCTION: KNIGHTRIDER 0x004cdff0
void CPhysicalVehicle::Unk0x004cdff0(int p_unk0, int p_unk1)
{
    CUnkTriple3 zero = g_unk0x0065ce60;
    PART(CUnkSlotTable)->Unk0x004cd300(reinterpret_cast<int>(&zero), 0);
    PART(CUnkDeviceUser)->Unk0x004cde10();
    Unk0x004ce630();
    PART(CUnk0x004cde30)->Unk0x004cde30();
    const CUnkImpact* input = reinterpret_cast<const CUnkImpact*>(p_unk0);
    TRAIN(CUnk0x004ca3c0)->Unk0x004ca3c0(input->Unk0x0c());
    TRAIN(CLeaf0x004ca400)->Unk0x004ca400(reinterpret_cast<int>(input->m_brakes), input->m_unk0x18);
    TRAIN(CUnk0x004ca3d0)->Unk0x004ca3d0(input->Unk0x10());
    TRAIN(CUnk0x004ca3e0)->Unk0x004ca3e0(input->m_gear);
    TRAIN(CUnk0x004ca420)->Unk0x004ca420(input->m_unk0x19);
    TRAIN(CUnk0x004ca3f0)->Unk0x004ca3f0(reinterpret_cast<int>(input->m_unk0x2c));
    m_system->Unk0x20(input->Unk0x08());
    TRAIN(CUnkFrameCar)->Unk0x004ca040(p_unk1);
    PART(CUnkImpactReceiver)->Unk0x004ce210(input, p_unk1);
    PART(CUnkImpactReceiver)->Unk0x004ce140(input->m_unk0x19, p_unk1, 1.0f);
    PART(CUnkSteeredVehicle)->Unk0x004ce420(input->Steering(), input->m_unk0x18);
    for (int i = 0; i < m_wheelCount; i++) {
        m_wheels[i]->Unk0x00();
    }
    PART(CUnkTwoWays)->Unk0x004ce600(p_unk1);
    PART(CUnkWheelMonitor)->Unk0x004ce290();
    PART(CUnkBrakedCar)->Unk0x004ce370();
}

// Gives the wheels of an axle the grip that belongs to their slip angle, when that changed. The int that 0x004c5070
// answers goes into a float before it is compared; so it is in the original (fild).
// FUNCTION: KNIGHTRIDER 0x004ce630
void CPhysicalVehicle::Unk0x004ce630()
{
    float difference = 0.0f;
    int rear = (m_wheelCount == 4) + 1;
    float slip = PART(CUnkSlipping)->Unk0x004ce500(0);
    float changed = Unk0x004c5070(slip, m_frontSlip, 0.01f, &difference);
    if (changed != 0.0f) {
        m_frontSlip = slip;
        m_frontGrip = PART(CUnkAxleCurves)->Unk0x004ce460(slip, 0);
        if (m_wheelCount == 4) {
            Wheel(0)->Unk0x3c(m_frontGrip);
            Wheel(1)->Unk0x3c(m_frontGrip);
            Wheel(0)->Unk0x40();
            Wheel(1)->Unk0x40();
        }
        else {
            Wheel(0)->Unk0x3c(m_frontGrip);
            Wheel(0)->Unk0x40();
        }
    }
    slip = PART(CUnkSlipping)->Unk0x004ce500(rear);
    changed = Unk0x004c5070(slip, m_rearSlip, 0.01f, &difference);
    if (changed != 0.0f) {
        m_rearSlip = slip;
        m_rearGrip = PART(CUnkAxleCurves)->Unk0x004ce460(slip, rear);
        if (m_wheelCount == 4) {
            Wheel(2)->Unk0x3c(m_rearGrip);
            Wheel(3)->Unk0x3c(m_rearGrip);
            Wheel(2)->Unk0x40();
            Wheel(3)->Unk0x40();
        }
        else {
            Wheel(1)->Unk0x3c(m_rearGrip);
            Wheel(1)->Unk0x40();
        }
    }
}
