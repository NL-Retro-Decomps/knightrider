// A debug print that goes nowhere, a car's steps of one frame and two string comparisons for sorting. The names
// are ours.

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "davi_string.h"

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004d0290
void Unk0x004d0290(const char* p_format, ...)
{
    char text[0x800];
    va_list arguments;
    va_start(arguments, p_format);
    text[0x7ff] = 0;
    _vsnprintf(text, 0x7ff, p_format, arguments);
    va_end(arguments);
}

struct CUnkNamedRow {
    DaviString m_name; // 0x00
};

// FUNCTION: KNIGHTRIDER 0x004d0410
int Unk0x004d0410(const CUnkNamedRow* p_left, const CUnkNamedRow* p_right)
{
    return _strcmpi(p_left->m_name.Text(), p_right->m_name.Text());
}

struct CUnkLaterNamedRow {
    char m_unk0x00[0x1c];
    DaviString m_name; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004d0430
int Unk0x004d0430(const CUnkLaterNamedRow* p_left, const CUnkNamedRow* p_right)
{
    return _strcmpi(p_left->m_name.Text(), p_right->m_name.Text());
}

class CUnkFrameParts {
public:
    void Unk0x004c98e0();
};

class CUnkWheelSpeeds {
public:
    void Unk0x004ca080();
};

class CUnkEffectSetup {
public:
    void Unk0x004ca2a0();
};

class CLeaf0x004c98d0 {
public:
    int* Unk0x004c98d0(int p_unk); // leaf_getters_50.cpp

    char m_unk0x00[0x18];
};

class CLeaf0x004c9d60 {
public:
    int* Unk0x004c9d60(int p_unk); // leaf_getters_50.cpp

    char m_unk0x00[0x30];
};

class CUnkFrameShown {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24(int p_row, float p_value);
    virtual void V28();
};

struct CUnkFrameEngine {
    char m_unk0x00[0xc4];
    CUnkFrameShown* m_shown; // 0xc4
};

struct CIntPtr;

class CLeaf0x004c9d70 {
public:
    void Unk0x004c9d70(CIntPtr* p_unk); // leaf_getters_100b.cpp
};

class CUnkSamples {
public:
    void Unk0x004c9d20(); // tiny_methods2.cpp
};

class CUnk0x004cafe0 {
public:
    void Unk0x004cafe0(const int& p_value); // small_methods.cpp

    char m_unk0x00[0x28];
};

class CLeaf0x004cafc0 {
public:
    void Unk0x004cafc0(); // leaf_getters_50.cpp
};

class CUnk0x004caff0 {
public:
    void* Unk0x004caff0(); // trivial_methods.cpp
};

class CUnk0x004c9ab0 {
public:
    void Unk0x004c9ab0(const int& p_value); // small_methods.cpp

    char m_unk0x00[0x14];
};

class CLeaf0x004c9aa0 {
public:
    void Unk0x004c9aa0(); // leaf_getters_50.cpp
};

class CUnk0x004c9ac0 {
public:
    void* Unk0x004c9ac0(); // trivial_methods.cpp
};

class CUnk0x004ca630 {
public:
    void Unk0x004ca630(const int& p_value); // small_methods.cpp

    char m_unk0x00[0x64];
};

class CUnk0x004ca620 {
public:
    void Unk0x004ca620(); // leaf_getters.cpp
};

class CUnkFrameCar {
public:
    void Unk0x004ca040(int p_value);
    void Unk0x004ca0c0();
    void Unk0x004ca160(int p_value);
    void Unk0x004ca210();
    float& Value(int p_row) { return m_values[p_row]; }

    int m_count; // 0x00
    char m_unk0x04[0x1c - 4];
    CUnkFrameEngine* m_engine; // 0x1c
    float* m_values;           // 0x20
    char m_unk0x24[0x2c - 0x24];
    char m_unk0x2c[0x38 - 0x2c];
    CUnk0x004ca630 m_total;  // 0x38
    CUnk0x004c9ab0 m_second; // 0x9c
    CUnk0x004cafe0 m_first;  // 0xb0
    CLeaf0x004c9d60 m_source; // 0xd8
    CUnkFrameParts m_parts; // 0x108
};

int Unk0x004c5070(float p_first, float p_second, float p_tolerance, float* p_difference); // leaf_methods_eleven.cpp

class CUnkDeviceUser {
public:
    void Unk0x004cddd0(int p_value); // tiny_calls2.cpp: engages the brake of a wheel
    void Unk0x004cddf0(int p_value); // tiny_calls2.cpp: releases it
};

class CUnkSpinner {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual float Unk0x10(); // the speed of the wheel
    virtual void v05();
    virtual void v06();
    virtual float Unk0x1c();
};

struct CUnkBrakedCar {
    char m_unk0x00[0xd8];
    CUnkSpinner* m_wheels[(0x1a8 - 0xd8) / 4]; // 0xd8
    float m_torques[2];                        // 0x1a8, front and rear
};

struct CUnkBrakes {
    bool IsRear(int p_wheel) const { return (m_count == 4 && p_wheel > 1) || (m_count == 2 && p_wheel > 0); }

    void Engage(int p_wheel)
    {
        if (m_states[p_wheel] == 0) {
            reinterpret_cast<CUnkDeviceUser*>(m_car)->Unk0x004cddd0(p_wheel);
            m_states[p_wheel] = 1;
        }
    }

    void Release(int p_wheel)
    {
        if (m_states[p_wheel] == 1) {
            reinterpret_cast<CUnkDeviceUser*>(m_car)->Unk0x004cddf0(p_wheel);
            m_states[p_wheel] = 0;
        }
    }

    CUnkBrakedCar* m_car; // 0x00
    int m_count;          // 0x04
    float m_strength;     // 0x08
    float m_unk0x0c;
    bool m_handBrake; // 0x10
    char m_unk0x11[3];
    float* m_results; // 0x14
    char m_unk0x18[0x20 - 0x18];
    float* m_pedals; // 0x20
    char m_unk0x24[0x2c - 0x24];
    int* m_states; // 0x2c
};

// Does not match yet: two locals have each other's place on the stack.
// FUNCTION: KNIGHTRIDER 0x004c98e0
void CUnkFrameParts::Unk0x004c98e0()
{
    CUnkBrakes* brakes = reinterpret_cast<CUnkBrakes*>(this);
    for (int i = 0; i < brakes->m_count; i++) {
        float torque = 0.0f;
        if (brakes->m_pedals[i] > 0.0f) {
            if (brakes->m_states[i] != 0) {
                goto engage;
            }
            float difference = 0.0f;
            int direction = Unk0x004c5070(brakes->m_car->m_wheels[i]->Unk0x10(), 0.0f, 4.5f, &difference);
            if (direction) {
                int axle = 0;
                if (brakes->IsRear(i)) {
                    axle = 1;
                }
                float pedal = brakes->m_pedals[i];
                torque = brakes->m_car->m_torques[axle];
                float held = brakes->m_car->m_wheels[i]->Unk0x1c() * brakes->m_strength * torque;
                torque = pedal * held * 0.5f;
                torque *= direction;
            }
            else if (brakes->m_unk0x0c != 0.0f) {
                goto release;
            }
            else {
                goto engage;
            }
        }
        else if (brakes->m_handBrake && brakes->IsRear(i)) {
            goto engage;
        }
    release:
        brakes->Release(i);
        goto store;
    engage:
        brakes->Engage(i);
    store:
        brakes->m_results[i] = torque;
    }
}

// FUNCTION: KNIGHTRIDER 0x004ca0c0
void CUnkFrameCar::Unk0x004ca0c0()
{
    reinterpret_cast<CLeaf0x004c9d70*>(&m_source)->Unk0x004c9d70(reinterpret_cast<CIntPtr*>(m_unk0x2c));
    reinterpret_cast<CUnkSamples*>(&m_source)->Unk0x004c9d20();
    m_first.Unk0x004cafe0(*reinterpret_cast<int*>(m_source.m_unk0x00 + 4));
    reinterpret_cast<CLeaf0x004cafc0*>(&m_first)->Unk0x004cafc0();
    m_second.Unk0x004c9ab0(*static_cast<int*>(reinterpret_cast<CUnk0x004caff0*>(&m_first)->Unk0x004caff0()));
    reinterpret_cast<CLeaf0x004c9aa0*>(&m_second)->Unk0x004c9aa0();
    m_total.Unk0x004ca630(*static_cast<int*>(reinterpret_cast<CUnk0x004c9ac0*>(&m_second)->Unk0x004c9ac0()));
    reinterpret_cast<CUnk0x004ca620*>(&m_total)->Unk0x004ca620();
}

class CUnkEngine {
public:
    void Unk0x004ca560(float p_first, float p_second, float p_third); // dial_engine_and_clear.cpp
};

class CUnkDrivenValue {
public:
    float Unk0x004ca300(float p_value); // throttle_sign.cpp
};

class CUnk0x004c9d50 {
public:
    void Unk0x004c9d50(const int& p_value); // small_methods.cpp
};

class CLeaf0x004c9a90 {
public:
    void Unk0x004c9a90(); // leaf_getters_50.cpp
};

class CLeaf0x004cafa0 {
public:
    void Unk0x004cafa0(); // leaf_getters_50.cpp
};

class CLeaf0x004c9d00 {
public:
    void Unk0x004c9d00(); // leaf_getters_100b.cpp
};

struct CUnkDrivenCar {
    float Ratio() const { return m_gearRatios[m_gear]; }
    int Torque() const { return m_torque; }
    int WheelTorque() const { return m_wheelTorque; }

    char m_unk0x00[0x0c];
    float m_ratio; // 0x0c
    char m_unk0x10[0x4c - 0x10];
    float m_speed; // 0x4c
    char m_unk0x50[0xa0 - 0x50];
    int m_torque; // 0xa0
    char m_unk0xa4[0xb0 - 0xa4];
    int m_gear; // 0xb0
    char m_unk0xb4[0xc0 - 0xb4];
    int m_wheelTorque; // 0xc0
    char m_unk0xc4[0xcc - 0xc4];
    float* m_gearRatios; // 0xcc
};

struct CUnkAmount {
    void Set(float p_value) { m_value = p_value; }
    float m_value;
};

// One step of the drive train, from the engine down to the wheels.
// FUNCTION: KNIGHTRIDER 0x004ca160
void CUnkFrameCar::Unk0x004ca160(int p_value)
{
    CUnkDrivenCar* car = reinterpret_cast<CUnkDrivenCar*>(this);
    reinterpret_cast<CUnkEngine*>(&m_total)->Unk0x004ca560(car->m_ratio, car->Ratio(),
                                                           *reinterpret_cast<float*>(&p_value));
    CUnkAmount force;
    force.Set(car->m_speed);
    force.Set(reinterpret_cast<CUnkDrivenValue*>(this)->Unk0x004ca300(force.m_value));
    reinterpret_cast<CUnk0x004c9d50*>(&m_second)->Unk0x004c9d50(reinterpret_cast<int&>(force.m_value));
    reinterpret_cast<CLeaf0x004c9a90*>(&m_second)->Unk0x004c9a90();
    int torque = car->m_torque;
    reinterpret_cast<CUnk0x004c9ab0*>(&m_first)->Unk0x004c9ab0(torque);
    reinterpret_cast<CLeaf0x004cafa0*>(&m_first)->Unk0x004cafa0();
    int wheel = car->m_wheelTorque;
    reinterpret_cast<CUnk0x004c9d50*>(&m_source)->Unk0x004c9d50(wheel);
    reinterpret_cast<CLeaf0x004c9d00*>(&m_source)->Unk0x004c9d00();
}

// FUNCTION: KNIGHTRIDER 0x004ca210
void CUnkFrameCar::Unk0x004ca210()
{
    for (int i = 0; i < m_count; i++) {
        Value(i) = *reinterpret_cast<float*>(m_source.Unk0x004c9d60(i));
        Value(i) *= 0.07957747f;
        Value(i) += *reinterpret_cast<float*>(reinterpret_cast<CLeaf0x004c98d0*>(&m_parts)->Unk0x004c98d0(i));
        m_engine->m_shown->V24(i, Value(i));
    }
    m_engine->m_shown->V28();
}

// FUNCTION: KNIGHTRIDER 0x004ca040
void CUnkFrameCar::Unk0x004ca040(int p_value)
{
    reinterpret_cast<CUnkWheelSpeeds*>(this)->Unk0x004ca080();
    Unk0x004ca0c0();
    reinterpret_cast<CUnkEffectSetup*>(this)->Unk0x004ca2a0();
    Unk0x004ca160(p_value);
    m_parts.Unk0x004c98e0();
    Unk0x004ca210();
}

class CUnkTwoWays {
public:
    void Unk0x004ce600(int p_value);
    void Unk0x004ce7d0(int p_value);
    void Unk0x004cea20(int p_value);

    char m_unk0x00[0x30c];
    bool m_off; // 0x30c
};

// STUB: KNIGHTRIDER 0x004ce7d0
void CUnkTwoWays::Unk0x004ce7d0(int p_value)
{
}

// STUB: KNIGHTRIDER 0x004cea20
void CUnkTwoWays::Unk0x004cea20(int p_value)
{
}

// FUNCTION: KNIGHTRIDER 0x004ce600
void CUnkTwoWays::Unk0x004ce600(int p_value)
{
    if (!m_off) {
        Unk0x004ce7d0(p_value);
        Unk0x004cea20(p_value);
    }
}

struct CUnkVector3;

class CUnkSlot {
public:
    void Unk0x004cbdb0(const CUnkVector3* p_push); // vehicle_steps_two.cpp
};

class CUnkSlotTable {
public:
    void Unk0x004cd300(int p_value, int p_index);

    char m_unk0x00[0x14];
    CUnkSlot** m_slots; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004cd300
void CUnkSlotTable::Unk0x004cd300(int p_value, int p_index)
{
    if (m_slots[p_index]) {
        m_slots[p_index]->Unk0x004cbdb0(reinterpret_cast<const CUnkVector3*>(p_value));
    }
}
