// What a cheap traffic vehicle shows after it has moved: its indicators and lamps, the light on it and its wheels.
// CAICheapTrafficVehicle, its CAICheapTrafficVehicleUpdateState and CCheapPhysicalVehicle are the game's names (from its
// RTTI); the other names are ours.

#include "davi_rc.h"
#include "cheap_traffic_parts.h"

int Unk0x00484500(); // trivial_methods.cpp: the application

static inline float AsFloat(int p_value)
{
    return reinterpret_cast<float&>(p_value);
}

// The moment that is shown, as in vehicle_state_update.cpp.
struct CUnkDriverStep : public CUnkThree {
    CUnkDriverStep(float p_time, float p_delta, CUnkTrafficLevel* p_level)
        : CUnkThree(p_time, p_delta, AsFloat(Unk0x00484500())), m_level(p_level), m_unk0x10(0)
    {
    }

    CUnkTrafficLevel* m_level; // 0x0c
    int m_unk0x10;
};

// The same, with everything put in place. LIKELY: where the wheels turn, the original asks for the application but does
// not use it (0x00521f38), which a step that is made and not used explains.
struct CUnkWheelStep {
    CUnkWheelStep(float p_time, float p_delta, CUnkTrafficLevel* p_level)
        : m_time(p_time), m_delta(p_delta), m_application(Unk0x00484500()), m_level(p_level), m_unk0x10(0)
    {
    }

    float m_time;              // 0x00
    float m_delta;             // 0x04
    int m_application;         // 0x08
    CUnkTrafficLevel* m_level; // 0x0c
    int m_unk0x10;
};

struct CUnkFollowState;
struct CUnkDrawContext;

class CUnkPassForwarder {
public:
    void Unk0x00506990(
        const CUnkFollowState* p_state, bool p_on, CUnkDrawContext* p_context); // leaf_methods_three.cpp: the light
};

class CUnkLampedVehicle {
public:
    void Unk0x00506100(); // vehicle_lamp_switching.cpp
};

class CUnkSpeedSource {
public:
    // leaf_methods_three.cpp: LIKELY the radius of a wheel, for the speed is divided by it here (0x00521f5c). That file
    // calls the value m_speed.
    float Unk0x004ffc30();
};

class CUnkPartRow {
public:
    void Unk0x004ffbb0(float p_angle); // rotation_results.cpp: turns the wheels
};

class CUnkUpdateNode {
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
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void Update(float p_time, bool p_unk); // vtable+0x60
};

// From which level of detail each thing is done: see vehicle_state_update.cpp.
struct CUnkDetailSettings {
    char m_unk0x00[0x44];
    int m_updateWheels; // 0x44
};

class CUnkStatics0x005161f0 {
public:
    static CDaviRCPtr<CDaviRC> s_unk0x0065bc80; // static_pointers_5161f0.cpp
};

static inline const CUnkDetailSettings* Levels()
{
    return *reinterpret_cast<CUnkDetailSettings**>(&CUnkStatics0x005161f0::s_unk0x0065bc80);
}

// A node of the scene: LIKELY the camera and the vehicle.
struct CUnkSeenNode {
    char m_unk0x00[0x84];
    CUnkTriple3 m_place; // 0x84
};

static inline float SquaredLength(const CUnkTriple3& p_way)
{
    return p_way.m_x * p_way.m_x + p_way.m_y * p_way.m_y + p_way.m_z * p_way.m_z;
}

static inline CUnkThree Between(const CUnkTriple3& a, const CUnkTriple3& b)
{
    return CUnkThree(a.m_x - b.m_x, a.m_y - b.m_y, a.m_z - b.m_z);
}

static inline CCheapPhysicalVehicle* Physics(CAICheapTrafficVehicle* p_vehicle)
{
    return dynamic_cast<CCheapPhysicalVehicle*>(p_vehicle->m_physics);
}

// Slot 1 of the vtable. Above detail 1, and otherwise within 2000 of the other node, the vehicle counts as seen: that
// puts m_unk0x2bc and m_unk0x2b8 at 0 and sets m_unk0x2b4, which 0x0051f660 looks at when it takes vehicles off the road.
// Always gives true. Found by searching: the separate delta for the wheels, next to the step that holds it too.
// FUNCTION: KNIGHTRIDER 0x00521d80
bool CAICheapTrafficVehicleUpdateState::Unk0x00521d80(const CUnkSeenNode* p_from, const CUnkSeenNode* p_to)
{
    CUnkTrafficShape* shape = m_cheapVehicle->m_shape;
    if (m_detail > 2 && m_unk0x49) {
        m_cheapVehicle->Unk0x005218a0();
        m_unk0x49 = false;
    }
    if (!shape->m_wanted.IsUnknown()) {
        reinterpret_cast<CUnkLampedVehicle*>(shape)->Unk0x00506100();
    }
    if (m_detail > 1 || SquaredLength(CUnkTriple3(Between(p_to->m_place, p_from->m_place))) < 4000000.0f) {
        m_cheapVehicle->m_unk0x2bc = 0.0f;
        m_cheapVehicle->m_unk0x2b8 = 0;
        m_cheapVehicle->m_unk0x2b4 = true;
    }
    if ((m_unk0x40 == 1 && m_time != m_unk0x44) || m_unk0x44 == -1.0f) {
        CUnkDriverStep step(m_time, m_delta, m_cheapVehicle->m_level);
        reinterpret_cast<CUnkPassForwarder*>(shape)->Unk0x00506990(
            reinterpret_cast<CUnkFollowState*>(m_cheapVehicle->m_info), true, reinterpret_cast<CUnkDrawContext*>(&step));
        m_unk0x44 = Time();
    }
    if (m_detail >= Levels()->m_updateWheels) {
        float radius = reinterpret_cast<CUnkSpeedSource*>(shape)->Unk0x004ffc30();
        if (radius > 0.0f) {
            radius = radius / m_cheapVehicle->m_level->m_scale->m_unitsPerMeter;
            float delta = m_delta;
            CUnkWheelStep step(m_time, m_delta, m_cheapVehicle->m_level);
            reinterpret_cast<CUnkPartRow*>(shape)->Unk0x004ffbb0(Physics(m_cheapVehicle)->Speed() * delta / radius);
        }
    }
    if (m_unk0x48) {
        reinterpret_cast<CUnkUpdateNode*>(m_cheapVehicle->Node())->Update(-1.0f, true);
        m_unk0x48 = false;
    }
    return true;
}
