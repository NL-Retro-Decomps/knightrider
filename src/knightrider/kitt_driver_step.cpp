// One step of KITT while the player drives it: as CHumanVehicleDriver::Unk0x00507a60 (human_driver_step.cpp), with four
// actions more. CKITTHumanVehicleDriver, CKittVehicle and the names in human_vehicle_driver.h that are the game's come
// from its RTTI, the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "human_vehicle_driver.h"

float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp: keeps a value within limits

class CUnkNumberedB : public CDaviRC {};

class CUnkRoundRobinOwnerB {
public:
    CDaviRCPtr<CUnkNumberedB> Unk0x004c6f40(int p_number); // round_robin_rows.cpp: the action of this number
};

class CUnkWheelGroups : public CDaviRC {};

class CUnkGroupOfRows {
public:
    float Unk0x004c60d0(); // input_device_updates.cpp: how far it is pushed
};

// Found by trying: with it the brake is copied through the floating point unit, as in the game.
static inline float Same(const float& p_value)
{
    return p_value;
}

static inline float Pushed(const CDaviRCPtr<CUnkNumberedB>& p_action)
{
    return reinterpret_cast<CUnkGroupOfRows*>(p_action.Get())->Unk0x004c60d0();
}

// How far the wheels have to be turned.
static inline float Turned(CUnkNumberedB* p_left, CUnkNumberedB* p_right)
{
    return reinterpret_cast<CUnkGroupOfRows*>(p_right)->Unk0x004c60d0()
        - reinterpret_cast<CUnkGroupOfRows*>(p_left)->Unk0x004c60d0();
}

struct CUnkStepInfo;
struct CUnkSkidStep;

class CUnkPeriod {
public:
    void Unk0x0042a0b0(CUnkStepInfo* p_info); // leaf_methods_three.cpp
};

class CUnkSkidDriver {
public:
    // skid_sound_step.cpp: puts the car on the road again when the action asks for it; gives whether the car is held
    bool Unk0x0042a3d0(const CUnkSkidStep* p_step, CDaviRCPtr<CUnkWheelGroups> p_wheels);
};

class CUnkBrakeForce {
public:
    // leaf_methods_three.cpp: takes p_floor from the gas, and tells whether the car has to go back
    void Unk0x00429ff0(float p_floor, float* p_value, bool* p_reversed);
};

class CUnkThreeFlags {
public:
    bool Unk0x004306e0(int p_index) const; // tiny_methods.cpp: whether KITT has this ability (LIKELY)
};

class CUnk0x004308a0 {
public:
    void Unk0x004308a0(bool p_on); // record_constructors_small.cpp
};

// small_methods2.cpp
class CUnk0x0050b8f0 {
public:
    void Unk0x0050b8f0(float p_steering);
};

class CUnk0x0050b930 {
public:
    void Unk0x0050b930(float p_gas);
};

class CUnk0x0050b950 {
public:
    void Unk0x0050b950(float p_brake);
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0(); // trivial_methods.cpp: the member at 0x0c, here the strategy of the controller
};

// A CKRVehicleControllerStrategy (partner_vehicle_and_fills.cpp).
struct CUnkKittStrategy {
    // Found by trying: with a plain store the flag is read after the call that gives the strategy.
    void SetReversed(bool p_on) { m_reversed = p_on; }

    char m_unk0x00[0xcc];
    bool m_reversed; // 0xcc
};

// As in kind_and_state_steps.cpp.
struct CUnkSwitchState {
    char m_unk0x00[0x8c];
    int m_state; // 0x8c
};

class CKittVehicle : public CPlayerVehicle {
public:
    void Ski(int p_mode, float p_brake, float p_direction)
    {
        m_skiMode = p_mode;
        m_brake = p_brake;
        m_direction = p_direction;
    }

    char m_unk0x39c[0x560 - 0x39c];
    int m_skiMode;     // 0x560
    float m_brake;     // 0x564
    float m_direction; // 0x568
    int m_unk0x56c;    // 0x56c
    char m_unk0x570[4];
    CUnkSwitchState* m_switch; // 0x574
};

class CKITTHumanVehicleDriver : public CHumanVehicleDriver {
public:
    virtual void Unk0x00507a60(CUnkHumanStep* p_step); // vtable+0x58: 0x00429af0, overrides 0x00507a60 of the base

    void Steer(CUnkGroupOfRows* p_left, CUnkGroupOfRows* p_right)
    {
        // The variable was found by trying: the game reads m_car before the two calls.
        CUnk0x0050b8f0* car = reinterpret_cast<CUnk0x0050b8f0*>(m_car);
        car->Unk0x0050b8f0(p_right->Unk0x004c60d0() - p_left->Unk0x004c60d0());
    }
    CKittVehicle* Kitt() const { return static_cast<CKittVehicle*>(m_car->m_body); }
    bool Can(int p_index) const { return reinterpret_cast<CUnkThreeFlags*>(m_car->m_body)->Unk0x004306e0(p_index); }

    // The actions, filled by 0x004299a0 with the numbers that 0x00410280 gives: the first five are those of the base again,
    // and 0x004190a0 binds the last four to the texts behind them (CONFIRMED).
    char m_unk0x198[0x1ac - 0x198];
    int m_kittLeft;     // 0x1ac
    int m_kittRight;    // 0x1b0
    int m_kittThrottle; // 0x1b4
    int m_kittBrake;    // 0x1b8
    int m_kittReset;    // 0x1bc
    char m_unk0x1c0[0x1e4 - 0x1c0];
    int m_leftSki;  // 0x1e4: 11, "LSKI"
    int m_rightSki; // 0x1e8: 12, "RSKI"
    int m_boost;    // 0x1ec: 13, "BOOST"
    int m_reverse;  // 0x1f0: 14, "REVERSE"
    char m_unk0x1f4[0x1fd - 0x1f4];
    bool m_boostReady; // 0x1fd: in the last step that looked at it m_boost was not pushed, or Can(1) was false
};

// The pedals give full gas, brake and reverse when they are pushed half way. While KITT drives in its ski mode the car itself
// gets no gas and no brake: the ski mode reads them from the vehicle (car_turn_pushing.cpp). m_boost works once for every
// time that it is pushed. The result of Turned is not used: the game works it out and drops it.
// Found by trying: each pedal is doubled in a statement of its own. With the product in the call, or with only the brake
// doubled apart, the brake is loaded one instruction too early.
// FUNCTION: KNIGHTRIDER 0x00429af0
void CKITTHumanVehicleDriver::Unk0x00507a60(CUnkHumanStep* p_step)
{
    if (m_car) {
        CUnkRoundRobinOwnerB* actions = reinterpret_cast<CUnkRoundRobinOwnerB*>(p_step->m_world->m_actions);
        CDaviRCPtr<CUnkNumberedB> left = actions->Unk0x004c6f40(m_kittLeft);
        CDaviRCPtr<CUnkNumberedB> right = actions->Unk0x004c6f40(m_kittRight);
        CDaviRCPtr<CUnkNumberedB> throttle = actions->Unk0x004c6f40(m_kittThrottle);
        CDaviRCPtr<CUnkNumberedB> brakeAction = actions->Unk0x004c6f40(m_kittBrake);
        CDaviRCPtr<CUnkNumberedB> reverse = actions->Unk0x004c6f40(m_reverse);
        CDaviRCPtr<CUnkNumberedB> reset = actions->Unk0x004c6f40(m_kittReset);
        CDaviRCPtr<CUnkNumberedB> leftSki = actions->Unk0x004c6f40(m_leftSki);
        CDaviRCPtr<CUnkNumberedB> rightSki = actions->Unk0x004c6f40(m_rightSki);
        CDaviRCPtr<CUnkNumberedB> boost = actions->Unk0x004c6f40(m_boost);
        reinterpret_cast<CUnkPeriod*>(this)->Unk0x0042a0b0(reinterpret_cast<CUnkStepInfo*>(p_step));

        float gas = reinterpret_cast<CUnkGroupOfRows*>(throttle.Get())->Unk0x004c60d0();
        float brake = reinterpret_cast<CUnkGroupOfRows*>(brakeAction.Get())->Unk0x004c60d0();
        float back = reinterpret_cast<CUnkGroupOfRows*>(reverse.Get())->Unk0x004c60d0();
        gas *= 2.0f;
        gas = Unk0x004cbad0(gas, 0.0f, 1.0f);
        brake *= 2.0f;
        brake = Unk0x004cbad0(brake, 0.0f, 1.0f);
        back *= 2.0f;
        back = Unk0x004cbad0(back, 0.0f, 1.0f);
        float givenGas = 0.0f;
        bool reversed = false;
        float givenBrake = 0.0f;
        if (reinterpret_cast<CUnkSkidDriver*>(this)->Unk0x0042a3d0(reinterpret_cast<const CUnkSkidStep*>(p_step),
                reinterpret_cast<const CDaviRCPtr<CUnkWheelGroups>&>(reset))) {
            CKittVehicle* kitt = Kitt();
            kitt->m_skiMode = 0;
            kitt->m_brake = 0.0f;
            kitt->m_direction = 0.0f;
        }
        else if (Pushed(leftSki) > 0.0f && Can(2)) {
            Kitt()->Ski(1, Same(brake), gas - back);
        }
        else if (Pushed(rightSki) > 0.0f && Can(2)) {
            Kitt()->Ski(2, Same(brake), gas - back);
        }
        else {
            bool on = false;
            CKittVehicle* kitt = Kitt();
            kitt->m_skiMode = 0;
            kitt->m_brake = 0.0f;
            kitt->m_direction = 0.0f;
            if (Pushed(boost) > 0.0f && Can(1)) {
                if (m_boostReady) {
                    on = true;
                    m_boostReady = false;
                }
            }
            else {
                m_boostReady = true;
            }
            reinterpret_cast<CUnk0x004308a0*>(m_car->m_body)->Unk0x004308a0(on);
            if (!Kitt()->m_unk0x56c) {
                Turned(left.Get(), right.Get());
                givenBrake = brake;
                CUnkSwitchState* state = Kitt()->m_switch;
                if (state && state->m_state != 2) {
                    givenGas = gas;
                }
                reinterpret_cast<CUnkBrakeForce*>(this)->Unk0x00429ff0(back, &givenGas, &reversed);
            }
        }
        Steer(reinterpret_cast<CUnkGroupOfRows*>(left.Get()), reinterpret_cast<CUnkGroupOfRows*>(right.Get()));
        reinterpret_cast<CUnk0x0050b930*>(m_car)->Unk0x0050b930(givenGas);
        reinterpret_cast<CUnk0x0050b950*>(m_car)->Unk0x0050b950(givenBrake);
        reinterpret_cast<CUnkKittStrategy*>(reinterpret_cast<CUnk0x00530cd0*>(m_car)->Unk0x00530cd0())->SetReversed(reversed);
    }
}
