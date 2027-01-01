// How a vehicle gets what its driver asks for, and how the player's gas and brake choose between forwards and backwards.
// The class names are the game's (from its RTTI), the others are ours.

#include "vehicle_controller_strategy.h"

#pragma auto_inline(off)

int Unk0x004c5070(float p_first, float p_second, float p_tolerance, float* p_difference); // leaf_methods_eleven.cpp

struct CUnkFrameTime;

class CUnkFading {
public:
    void Unk0x00509c20(const CUnkFrameTime* p_time); // game_state_constructors.cpp: lets the start go on
};

class CLeaf0x00509cc0 {
public:
    void Unk0x00509cc0(); // leaf_getters_100b.cpp: begins a start
};

class CUnk0x00509ce0 {
public:
    void Unk0x00509ce0(); // leaf_methods_forms.cpp: lets the gas and the brake change places
};

// Which way the car goes: 1 forwards, -1 backwards, 0 when it is slower than 2.5.
// FUNCTION: KNIGHTRIDER 0x00509a40
int CPlayerVehicleControllerStrategy::Unk0x00509a40()
{
    int way = 0;
    float difference = 0.0f;
    float speed = m_holder->m_car->m_speed;
    int result = Unk0x004c5070(speed, 0.0f, 2.5f, &difference);
    if (result > 0) {
        way = 1;
    }
    else if (result < 0) {
        way = -1;
    }
    return way;
}

#define PART(type) reinterpret_cast<type*>(this)

// Chooses the gear: 0 backwards, 1 none, 2 and up forwards (STRONGLY SUPPORTED by the cases below). Who goes backwards gets
// the brake for gas and the gas for brake.
// FUNCTION: KNIGHTRIDER 0x00509a90
void CPlayerVehicleControllerStrategy::Unk0x00509a90(int p_way, int p_unk)
{
    const CUnkFrameTime* time = reinterpret_cast<const CUnkFrameTime*>(p_unk);
    SetGear(m_holder->m_car->m_gear);
    SetUnk0x1c(1.0f);
    switch (p_way) {
    case 1:
        PART(CUnkFading)->Unk0x00509c20(time);
        if (m_holder->m_car->m_gear < 2 && m_unk0x10 > 0.001f) {
            PART(CLeaf0x00509cc0)->Unk0x00509cc0();
            SetGear(2);
        }
        break;
    case 0:
        if (m_unk0x10 > 0.0f) {
            PART(CUnkFading)->Unk0x00509c20(time);
            if (m_holder->m_car->m_gear < 2 && m_unk0x10 > 0.001f) {
                PART(CLeaf0x00509cc0)->Unk0x00509cc0();
                SetGear(2);
            }
        }
        else if (m_brake > 0.0f) {
            PART(CUnk0x00509ce0)->Unk0x00509ce0();
            PART(CUnkFading)->Unk0x00509c20(time);
            if (m_holder->m_car->m_gear > 0 && m_unk0x10 > 0.001f) {
                PART(CLeaf0x00509cc0)->Unk0x00509cc0();
                SetGear(0);
            }
        }
        else {
            SetGear(1);
        }
        break;
    case -1:
        PART(CUnk0x00509ce0)->Unk0x00509ce0();
        PART(CUnkFading)->Unk0x00509c20(time);
        if (m_holder->m_car->m_gear > 0 && m_unk0x10 > 0.001f) {
            PART(CLeaf0x00509cc0)->Unk0x00509cc0();
            SetGear(0);
        }
        break;
    }
}

// The comparison counts this one as effective: here the push of p_unk comes before the call of 0x00509a40, in the original
// after it.
// FUNCTION: KNIGHTRIDER 0x00509a00
void CPlayerVehicleControllerStrategy::Unk0x04(int p_unk)
{
    if (m_holder->m_car->m_driver->m_state) {
        Unk0x00509a90(Unk0x00509a40(), p_unk);
    }
    CVehicleControllerStrategy::Unk0x04(p_unk);
}

// Lets the four parts do their work, and hands the result to the vehicle twice: as it was asked, and kept within limits.
// Does not match yet: in the last loop the original moves on to its own shares (add esi, 0x58) before it loads the vehicle,
// not after it.
// FUNCTION: KNIGHTRIDER 0x0050bdf0
void CVehicleControllerStrategy::Unk0x04(int p_unk)
{
    if (m_steerer.Get()) {
        m_steerer->Unk0x04(p_unk);
    }
    if (m_gearbox.Get()) {
        m_gearbox->Unk0x04(p_unk);
    }
    if (m_braking.Get()) {
        m_braking->Unk0x04(p_unk);
    }
    if (m_drives[m_drive].Get()) {
        m_drives[m_drive]->Unk0x04(p_unk);
    }
    m_holder->m_car->SetSteering(m_steering);
    m_holder->m_car->SetForce(m_force);
    m_holder->m_car->SetUnk0x08(m_unk0x10);
    m_holder->m_car->SetBrake(m_brake);
    m_holder->m_car->m_input.m_unk0x14 = m_unk0x18;
    m_holder->m_car->SetUnk0x0c(m_unk0x1c);
    m_holder->m_car->m_input.m_gear = m_gear;
    m_holder->m_car->m_input.m_unk0x21 = m_unk0x24;
    m_holder->m_car->m_input.m_unk0x20 = m_unk0x25;
    m_holder->m_car->m_input.m_unk0x15 = m_unk0x26;
    m_holder->m_car->LimitSteering(m_steering);
    m_holder->m_car->LimitForce(m_force);
    m_holder->m_car->LimitUnk0x08(m_impact.Unk0x08());
    m_holder->m_car->LimitUnk0x0c(m_unk0x10);
    m_holder->m_car->m_impact.m_unk0x19 = m_unk0x18;
    m_holder->m_car->LimitUnk0x10(m_unk0x1c);
    m_holder->m_car->m_impact.m_gear = m_gear;
    m_holder->m_car->m_impact.m_unk0x18 = m_unk0x26;
    m_holder->m_car->LimitBrakes(m_impact.m_brakes);
    m_holder->m_car->LimitShares(m_impact.m_shares);
}
