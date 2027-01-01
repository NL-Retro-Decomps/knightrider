// The driver that is seen in a vehicle, and its steering wheel: two animations that follow the steering. CGraphicalDriver
// is the game's name (from its RTTI); the others are ours.

#include <math.h>

#include "davi_rc_ptr.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkShownPlace {
    float m_values[13];
};

struct CUnkShownBall {
    float m_x;
    float m_y;
    float m_z;
    float m_radius;
};

// A node of the scene. The release of most of the pointers to it is a call, that of the last ones is put in place.
class CUnkShownNode {
public:
    virtual ~CUnkShownNode();
    virtual void V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c(), V30(), V34(), V38();
    virtual void V3c(), V40(), V44(), V48(), V4c(), V50(), V54(), V58(), V5c();
    virtual void Update(float p_time, bool p_unk); // vtable+0x60
    virtual void V64(), V68(), V6c(), V70(), V74(), V78(), V7c(), V80(), V84(), V88(), V8c(), V90(), V94(), V98();
    virtual void Attach(CUnkShownNode* p_child, int p_unk);              // vtable+0x9c
    virtual CDaviRCPtr<CUnkShownNode> Detach(CUnkShownNode* p_child); // vtable+0xa0

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    CUnkShownNode* m_parent; // 0x18
    CUnkShownBall m_ball;    // 0x1c
    CUnkShownPlace m_own;    // 0x2c, the place as seen from the parent
    CUnkShownPlace m_place;  // 0x60
};

class CUnkMarkerNode : public CUnkShownNode {
public:
    CUnkMarkerNode(); // maker_factory_methods.cpp

    char m_unk0x94[0x110 - 0x94];
};

class CUnkRttiObject;
CUnkRttiObject* Unk0x00516e60(int p_unk0, int p_unk1); // lookups_and_marks.cpp: finds a group by its name
CUnkRttiObject* Unk0x00516eb0(int p_unk0, int p_unk1); // lookups_and_marks.cpp: finds a node of 0x0065cea8 by its name

inline CUnkShownNode* FindGroup(CUnkShownNode* p_node, const char* p_name)
{
    return reinterpret_cast<CUnkShownNode*>(
        Unk0x00516e60(reinterpret_cast<int>(p_node), reinterpret_cast<int>(p_name)));
}

inline CUnkShownNode* FindShape(CUnkShownNode* p_node, const char* p_name)
{
    return reinterpret_cast<CUnkShownNode*>(
        Unk0x00516eb0(reinterpret_cast<int>(p_node), reinterpret_cast<int>(p_name)));
}

struct CUnkDrivenGraphics {
    char m_unk0x00[0x174];
    CUnkShownNode* m_model; // 0x174
};

// The vehicle: the CUnkDrivenCar of vehicle_controller_strategy.h, where most of these names come from.
struct CUnkDrivenVehicle {
    float Steering() const { return m_steering; } // found by trying: 0x00516f00 reads it before the 1.0

    char m_unk0x00[0xd0];
    CUnkDrivenGraphics* m_graphics; // 0xd0
    float m_steering;               // 0xd4: as it was asked; 0x0050bdf0 keeps only the copy at 0x2a8 from -1 to 1
    char m_unk0xd8[0xdc - 0xd8];
    float m_throttle; // 0xdc: LIKELY the gas, as in engine_force_setting.cpp
    char m_unk0xe0[0xec - 0xe0];
    float m_brake; // 0xec
    char m_unk0xf0[0x240 - 0xf0];
    float m_speed; // 0x240: below 0 when it goes backwards (LIKELY)
    char m_unk0x244[0x270 - 0x244];
    int m_driver; // 0x270: a pointer to the driver (STRONGLY SUPPORTED there); only compared with 0 here
};

struct CUnkDriverStep {
    float m_time;
    float m_delta; // 0x04
};

// The part of the animation that belongs to one state.
struct CUnkDriverRange {
    float m_unk0x00; // only that of the first is used: how fast the animation goes from one state to the other
    float m_from;    // 0x04
    float m_to;      // 0x08

    float At(float p_part) const { return (m_to - m_from) * p_part + m_from; }
};

// A part that follows an animation: m_top hangs under m_target, which takes over the place of m_from, its first parent.
struct CUnkDriverPart {
    CDaviRCPtr<CUnkShownNode> m_top;    // 0x00
    CDaviRCPtr<CUnkShownNode> m_from;   // 0x04
    CDaviRCPtr<CUnkShownNode> m_target; // 0x08
    CUnkShownPlace m_own;               // 0x0c
    float m_time;                       // 0x40, the time that is shown
};

// The CUnkObject0x005168c0 of small_methods2.cpp, the CUnkShownPair of shown_pair.cpp and the CUnkDriverOfGraphics of
// driver_destructor.cpp. That one shows one more counted pointer, at 0xac, which is left out here.
class CGraphicalDriver {
public:
    void Unk0x00516c60(CUnkDrivenVehicle* p_vehicle);
    void Unk0x00516f00(const CUnkDriverStep* p_step, CUnkDrivenVehicle* p_vehicle);

    char m_unk0x00[0x08];
    CUnkDriverRange* m_ranges; // 0x08
    char m_unk0x0c[0x14 - 0x0c];
    bool m_ready;                      // 0x14
    float m_time;                      // 0x18
    // 0x1c, where the driver looks, and the range that is shown. 0: forwards, 1: backwards, 2: turning from one to the other.
    // STRONGLY SUPPORTED: 0x00516a00 fills the ranges with "LOOK_FORWARD", "LOOK_BACKWARD" and "TURN_BACKWARD".
    int m_state;
    CUnkDriverPart m_body;             // 0x20
    CDaviRCPtr<CUnkShownNode> m_shape; // 0x64
    CUnkDriverPart m_wheel;            // 0x68
};

// Looks for the driver and the steering wheel in the model, takes each of them off its parent and hangs it under a new
// node. 0x00516f00 gives that node the place of the parent.
// FUNCTION: KNIGHTRIDER 0x00516c60
void CGraphicalDriver::Unk0x00516c60(CUnkDrivenVehicle* p_vehicle)
{
    m_ready = true;
    CUnkShownNode* model = p_vehicle->m_graphics->m_model;
    m_body.m_top = FindGroup(model, "Bip01");
    if (m_body.m_top.Get()) {
        m_body.m_from = m_body.m_top->m_parent;
        m_body.m_own = m_body.m_top->m_own;
        m_body.m_from->Detach(m_body.m_top.Get());
        m_shape = FindShape(m_body.m_top.Get(), "driver");
        m_body.m_target = new CUnkMarkerNode;
        m_body.m_target->Attach(m_body.m_top.Get(), 0);
    }
    m_wheel.m_top = FindGroup(model, "Steer");
    if (m_wheel.m_top.Get()) {
        m_wheel.m_from = m_wheel.m_top->m_parent;
        m_wheel.m_own = m_wheel.m_top->m_own;
        m_wheel.m_from->Detach(m_wheel.m_top.Get());
        m_wheel.m_target = new CUnkMarkerNode;
        m_wheel.m_target->Attach(m_wheel.m_top.Get(), 0);
    }
}

// Shows the driver and the steering wheel at the steering of the vehicle. The driver has a range of the animation for
// each state; on the way from state 0 to 1 and back he goes through the third range at a fixed speed.
// A quirk of the original: when neither condition for a state holds on the way (for example a speed below 0 without gas),
// the state stays 2, and the time jumps to the place of the steering in the third range (0x00517080).
// FUNCTION: KNIGHTRIDER 0x00516f00
void CGraphicalDriver::Unk0x00516f00(const CUnkDriverStep* p_step, CUnkDrivenVehicle* p_vehicle)
{
    if (!p_vehicle->m_driver) {
        return;
    }
    if (!m_ready) {
        Unk0x00516c60(p_vehicle);
    }
    if (!m_body.m_top.Get() && !m_wheel.m_top.Get()) {
        return;
    }
    float part = (g_unk0x0060e420 - p_vehicle->Steering()) * 0.5f;
    int previous = m_state;
    float wheelTime = (m_ranges[0].m_to - m_ranges[0].m_from) * part;
    if (p_vehicle->m_speed < -0.25f && p_vehicle->m_throttle > 0.0f && p_vehicle->m_brake <= 0.0f) {
        m_state = 1;
    }
    else if (p_vehicle->m_speed >= 0.0f && p_vehicle->m_throttle >= 0.0f) {
        m_state = 0;
    }
    if (previous != m_state) {
        switch (previous) {
        case 2:
            switch (m_state) {
            case 1:
                m_time = p_step->m_delta * m_ranges[0].m_unk0x00 + m_time;
                break;
            case 0:
                m_time = m_time - p_step->m_delta * m_ranges[0].m_unk0x00;
                break;
            }
            if (m_time > m_ranges[2].m_to) {
                m_state = 1;
                m_time = m_ranges[1].At(part);
            }
            else if (m_time < m_ranges[2].m_from) {
                m_state = 0;
                m_time = m_ranges[0].At(part);
            }
            else {
                m_state = 2;
            }
            break;
        case 1:
            m_state = 2;
            m_time = m_ranges[2].m_to;
            break;
        case 0:
            m_state = 2;
            m_time = m_ranges[2].m_from;
            break;
        }
    }
    else {
        m_time = m_ranges[m_state].At(part);
    }
    if (m_body.m_top.Get()) {
        if (static_cast<float>(fabs(m_time - m_body.m_time)) > 0.02f
            || m_body.m_top->m_parent == m_body.m_target.Get()) {
            m_body.m_time = m_time;
            m_body.m_target->m_place = m_body.m_from->m_place;
            m_body.m_target->m_ball = m_body.m_from->m_ball;
            m_body.m_top->Update(m_time, true);
        }
    }
    if (m_wheel.m_top.Get()) {
        // The original compares with the time of the driver here, but shows and keeps that of the wheel.
        if (static_cast<float>(fabs(m_time - m_wheel.m_time)) > 0.02f
            || m_wheel.m_top->m_parent == m_wheel.m_target.Get()) {
            m_wheel.m_time = wheelTime;
            m_wheel.m_target->m_place = m_wheel.m_from->m_place;
            m_wheel.m_target->m_ball = m_wheel.m_from->m_ball;
            m_wheel.m_top->Update(m_wheel.m_time, true);
        }
    }
}
