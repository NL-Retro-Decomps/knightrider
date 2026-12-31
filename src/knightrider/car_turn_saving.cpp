// Keeping the state of a car while something else drives it, and turning its wheels to a side. All the names here are
// ours.

#include <math.h>

#include "read_value.h"

struct CUnkFour {
    float m_a;
    float m_b;
    float m_c;
    float m_d;
};

// Only the place of the function in the table matters.
class CUnkCarBody {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c(int p_which, float p_value);

    char m_unk0x04[0x2c - 0x04];
};

struct CUnkWheelPlace {
    CUnkFour m_turn; // 0x00
    char m_unk0x10[0x8c - 0x10];
};

struct CUnkBody {
    CUnkCarBody m_base;
    CUnkWheelPlace m_wheels[4]; // 0x2c
};

struct CUnkEngineBox {
    char m_unk0x00[0x584];
    float m_revs; // 0x584
};

struct CUnkModeCar {
    void Set(int p_which, float p_value)
    {
        m_body->m_base.V1c(p_which, p_value);
        m_pedals[p_which] = p_value;
    }

    char m_unk0x00[0x30];
    CUnkEngineBox* m_vehicle; // 0x30
    char m_unk0x34[0xc4 - 0x34];
    CUnkBody* m_body; // 0xc4
    char m_unk0xc8[0x1b4 - 0xc8];
    int m_wheels; // 0x1b4
    int m_unk0x1b8;
    float m_unk0x1bc; // 0x1bc
    float m_unk0x1c0; // 0x1c0
    char m_unk0x1c4[0x2a8 - 0x1c4];
    float m_pedals[2]; // 0x2a8
};

class CUnkModes {
public:
    void Unk0x00428bf0();

    char m_unk0x00[0x9c];
    CUnkModeCar* m_owner; // 0x9c
    char m_unk0xa0[0xac - 0xa0];
    float m_gas;     // 0xac
    float m_brake;   // 0xb0
    float m_unk0xb4; // 0xb4
    float m_revs;    // 0xb8
    char m_unk0xbc[0xd0 - 0xbc];
    CUnkFour m_turns[4]; // 0xd0
    float m_unk0x110;    // 0x110
    float m_unk0x114;    // 0x114
    float m_unk0x118;    // 0x118
};

// FUNCTION: KNIGHTRIDER 0x00428bf0
void CUnkModes::Unk0x00428bf0()
{
    CUnkModeCar* car = m_owner;
    m_gas = ReadValue(car->m_pedals[0]);
    m_brake = ReadValue(car->m_pedals[1]);
    m_unk0xb4 = ReadValue(car->m_unk0x1bc);
    m_revs = ReadValue(car->m_vehicle->m_revs);
    car->Set(0, 0.0f);
    car->Set(1, 0.0f);
    car->m_unk0x1bc = 0.0f;
    car->m_unk0x1c0 = 0.0f;
    CUnkBody* body = car->m_body;
    for (int i = 0; i < m_owner->m_wheels; i++) {
        m_turns[i] = body->m_wheels[i].m_turn;
    }
    m_unk0x110 = 0.0f;
    m_unk0x114 = 0.0f;
    m_unk0x118 = 1.0f;
}

struct CUnkVector3 {
    float x;
    float y;
    float z;
};

class CUnkSmokingCar {
public:
    CUnkVector3 Unk0x004290b0(); // vectors_and_motions.cpp
};

class CUnkAim {
public:
    CUnkVector3 Unk0x00429050(float p_x); // leaf_methods_four.cpp
};

class CUnkRevvingCar {
public:
    void Unk0x00429150();
    float Unk0x00428eb0(CUnkVector3 p_direction);

    char m_unk0x00[0x9c];
    CUnkModeCar* m_box; // 0x9c
    int m_state;        // 0xa0
    float m_angle;      // 0xa4
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00428eb0
float CUnkRevvingCar::Unk0x00428eb0(CUnkVector3 p_direction)
{
    return 0.0f;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00429150
void CUnkRevvingCar::Unk0x00429150()
{
    CUnkModeCar* box = m_box;
    float cosine = Unk0x00428eb0(reinterpret_cast<CUnkSmokingCar*>(this)->Unk0x004290b0());
    float angle = (float) acos(cosine);
    m_angle = angle;
    CUnkVector3 aim = reinterpret_cast<CUnkAim*>(this)->Unk0x00429050(cosine);
    CUnkFour plane;
    plane.m_a = aim.x;
    plane.m_b = aim.y;
    plane.m_c = aim.z;
    for (int i = 0; i < box->m_wheels; i++) {
        box->m_body->m_wheels[i].m_turn = plane;
    }
}
