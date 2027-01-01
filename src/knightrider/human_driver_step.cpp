// One step of a car that the player drives: what the keys and sticks ask for goes to the car. CHumanVehicleDriver,
// CVehicle and CPlayerVehicle are the game's names (from its RTTI), the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "human_vehicle_driver.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

class CUnkNumberedB : public CDaviRC {};

class CUnkRoundRobinOwnerB {
public:
    CDaviRCPtr<CUnkNumberedB> Unk0x004c6f40(int p_number); // round_robin_rows.cpp: the action of this number
};

class CUnkWheelGroups {
public:
    bool Unk0x004c5ff0(); // wheel_group_queries.cpp: whether the action is on
    int Unk0x004c6070();  // level_node_and_log_methods.cpp: LIKELY whether it has just come on
};

class CUnkGroupOfRows {
public:
    float Unk0x004c60d0(); // input_device_updates.cpp: how far it is pushed
};

static inline CUnkWheelGroups* Keys(const CDaviRCPtr<CUnkNumberedB>& p_action)
{
    return reinterpret_cast<CUnkWheelGroups*>(p_action.Get());
}

static inline bool ComesOn(const CDaviRCPtr<CUnkNumberedB>& p_action)
{
    return static_cast<char>(Keys(p_action)->Unk0x004c6070()) != 0;
}

static inline float Pushed(const CDaviRCPtr<CUnkNumberedB>& p_action)
{
    return reinterpret_cast<CUnkGroupOfRows*>(p_action.Get())->Unk0x004c60d0();
}

struct CUnkDriverEvent;
struct CUnkTimedEvent;

class CUnkTimedFill {
public:
    void Unk0x00508410(const CUnkDriverEvent* p_event, float* p_share); // string_value_and_zone.cpp: the gas grows
};

class CUnkLateTimedFill {
public:
    void Unk0x00508450(const CUnkTimedEvent* p_event, float* p_share); // the same for the brake
};

// small_methods2.cpp
class CUnk0x0050b8d0 {
public:
    void Unk0x0050b8d0(bool p_unk);
};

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

class CUnk0x0050b970 {
public:
    void Unk0x0050b970(bool p_boosted);
};

class CUnk0x0050b9d0 {
public:
    void Unk0x0050b9d0(int p_unk);
};

class CUnkSoundOwner {
public:
    void Unk0x0050a770(); // sibling_shapes.cpp: LIKELY sounds the horn
};

class CUnk0x00509280 {
public:
    void Unk0x00509280(float p_used); // leaf_methods_values.cpp: uses up some of the turbo
};

// FUNCTION: KNIGHTRIDER 0x00507a60
void CHumanVehicleDriver::Unk0x00507a60(CUnkHumanStep* p_step)
{
    if (m_car) {
        reinterpret_cast<CUnk0x0050b8d0*>(m_car)->Unk0x0050b8d0(m_owner->m_options->m_unk0x20);
        float gas = 0.0f;
        float brake = 0.0f;
        CUnkRoundRobinOwnerB* actions = reinterpret_cast<CUnkRoundRobinOwnerB*>(p_step->m_world->m_actions);
        CDaviRCPtr<CUnkNumberedB> left = actions->Unk0x004c6f40(m_left);
        CDaviRCPtr<CUnkNumberedB> right = actions->Unk0x004c6f40(m_right);
        CDaviRCPtr<CUnkNumberedB> throttle = actions->Unk0x004c6f40(m_throttle);
        CDaviRCPtr<CUnkNumberedB> brakeAction = actions->Unk0x004c6f40(m_brake);
        CDaviRCPtr<CUnkNumberedB> reset = actions->Unk0x004c6f40(m_reset);
        CDaviRCPtr<CUnkNumberedB> unused = actions->Unk0x004c6f40(m_unk0x174);
        CDaviRCPtr<CUnkNumberedB> turbo = actions->Unk0x004c6f40(m_turbo);
        CDaviRCPtr<CUnkNumberedB> horn = actions->Unk0x004c6f40(m_horn);

        float steering;
        if (m_analogSteering) {
            Unk0x005089a0(p_step);
            steering = -m_steering;
        }
        else {
            steering = Unk0x00508490(p_step, Keys(left)->Unk0x004c5ff0(), Keys(right)->Unk0x004c5ff0());
        }

        // Written out: with Pushed the second action is read before the gas is stored.
        gas = reinterpret_cast<CUnkGroupOfRows*>(throttle.Get())->Unk0x004c60d0();
        brake = reinterpret_cast<CUnkGroupOfRows*>(brakeAction.Get())->Unk0x004c60d0();
        if (!m_analogGas) {
            if (gas > 0.001f) {
                reinterpret_cast<CUnkTimedFill*>(this)->Unk0x00508410(
                    reinterpret_cast<const CUnkDriverEvent*>(p_step), &gas);
            }
            else {
                m_gasTime = 0.0f;
            }
        }
        else {
            gas = gas / GasRange();
            if (gas > g_unk0x0060e420) {
                gas = 1.0f;
            }
        }
        if (!m_analogBrake) {
            if (brake > 0.001f) {
                reinterpret_cast<CUnkLateTimedFill*>(this)->Unk0x00508450(
                    reinterpret_cast<const CUnkTimedEvent*>(p_step), &brake);
            }
            else {
                m_brakeTime = 0.0f;
            }
        }
        Keys(unused)->Unk0x004c5ff0();

        // LIKELY: a car that was put back on the road is held for one second: 1.0 is counted down with the time of the
        // step (0x00507c4c to 0x00507c91), and only then its body is switched on again.
        if (m_putBack) {
            if (m_waiting == -1.0f) {
                Physical()->Unk0x004cdb00(false);
                m_waiting = 1.0f;
            }
            m_waiting -= p_step->Delta();
            if (m_waiting <= 0.0f) {
                Physical()->Unk0x004cdb00(true);
                m_putBack = false;
                m_waiting = -1.0f;
            }
        }
        else if (!Physical()->m_on) {
            Physical()->Unk0x004cdb00(true);
        }
        if (ComesOn(reset) && p_step->m_level->m_unk0xa8) {
            m_car->m_body->Unk0x7c(-1, true, true);
            Physical()->Unk0x004cdb00(true);
            m_putBack = true;
            m_waiting = -1.0f;
        }

        bool boosted = false;
        CVehicle* body = m_car->m_body;
        CPlayerVehicle* player = dynamic_cast<CPlayerVehicle*>(body);
        if (player && Pushed(turbo) > 0.0f && player->m_turbo > 0.0f) {
            boosted = true;
            if (m_turboOn) {
                reinterpret_cast<CUnk0x00509280*>(player->m_raceInfo)->Unk0x00509280(p_step->Delta());
            }
            else {
                m_turboOn = true;
            }
        }
        else if (m_turboOn) {
            m_turboOn = false;
        }

        if (!m_hornOn && ComesOn(horn)) {
            reinterpret_cast<CUnkSoundOwner*>(m_car->m_body)->Unk0x0050a770();
        }
        m_hornOn = static_cast<char>(Keys(horn)->Unk0x004c6070());

        reinterpret_cast<CUnk0x0050b8f0*>(m_car)->Unk0x0050b8f0(steering);
        reinterpret_cast<CUnk0x0050b930*>(m_car)->Unk0x0050b930(gas);
        reinterpret_cast<CUnk0x0050b950*>(m_car)->Unk0x0050b950(brake);
        reinterpret_cast<CUnk0x0050b9d0*>(m_car)->Unk0x0050b9d0(0);
        reinterpret_cast<CUnk0x0050b970*>(m_car)->Unk0x0050b970(boosted);
    }
}
