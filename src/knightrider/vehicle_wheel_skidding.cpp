// The skid marks under the four wheels of a vehicle. CRayCastWheelInfo, CVehicleEffect, CGOPhysicalVehicle and
// CPhysicalVehicle are the game's names (from its RTTI), the others are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviGameObjectSkidMark;

// As skid_mark_laying.cpp has them.
class CUnkMarkReference : public CDaviRC {
public:
    CDaviGameObjectSkidMark* m_mark; // 0x08
};

class CRayCastWheelInfo {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual bool Unk0x14(); // vtable+0x14: whether the wheel is on the ground
};

struct CUnkPairOfValues;
struct CUnkSkidSource;

class CUnkSkidHold {
public:
    void Unk0x00509e90(bool p_on, CRayCastWheelInfo* p_wheel, CUnkPairOfValues* p_pair, CUnkSkidSource* p_source);

    bool HasMark() const { return m_ref.Get() && m_ref->m_mark; }

    CDaviRCPtr<CUnkMarkReference> m_ref; // 0x00
    int m_unk0x04[2];
    float m_time; // 0x0c
};

class CUnk0x00506a20 {
public:
    // small_families.cpp: keeps for each wheel (at 0x1dd) whether it skids on the ground
    void Unk0x00506b60(char p_value, int p_index);
};

class CPhysicalVehicle {
public:
    char m_unk0x00[0xd8];
    CRayCastWheelInfo* m_wheels[4]; // 0xd8
};

// What 0x0050fc20 makes for the vehicle.
class CGOPhysicalVehicle {
public:
    char m_unk0x00[0x14];
    CPhysicalVehicle* m_body; // 0x14: type LIKELY, as in gop_physical_vehicle.cpp
};

// The CUnkShownWheel of wheel_state_copying.cpp, which fills both (0x0050a670).
struct CUnkSkiddingWheel {
    char m_unk0x00[0x38];
    float m_noise; // 0x38: half the slip, without its sign, and half a value of the axle; 0 below 0.15 (0x004ce370)
    float m_slip;  // 0x3c: not used here
};

// The vehicle: CVehicle of object_factories3.cpp.
struct CUnkSkiddingVehicle {
    char m_unk0x000[0xc4];
    CGOPhysicalVehicle* m_physics; // 0xc4
    char m_unk0x0c8[0xd0 - 0xc8];
    CUnk0x00506a20* m_graphics; // 0xd0
    char m_unk0x0d4[0xf8 - 0xd4];
    CUnkSkiddingWheel m_wheels[4]; // 0xf8
    char m_unk0x1f8[0x2a0 - 0x1f8];
    bool m_unk0x2a0; // the m_running of leaf_methods_three.cpp, which 0x00520580 clears
};

// CONFIRMED: 0x0050fca0 makes one with 0x0050e160, which gives it the vtable of this class (0x00615210) and its four holds;
// 0x0050fa40 keeps it at 0x27c of the vehicle, where 0x00515710 takes it. leaf_methods_three.cpp and vehicle_step.cpp call
// this class CUnkEngineEffects.
class CVehicleEffect : public CDaviRC {
public:
    int Unk0x0050e270(CUnkSkidSource* p_step, CUnkSkiddingVehicle* p_vehicle, int p_mode, CUnkPairOfValues* p_pair);

    bool m_unk0x08;
    CUnkSkidHold m_holds[4]; // 0x0c
};

// Lays or ends the marks and gives how many wheels have one. CVehicleUpdateState asks for it with mode 2 when a new mark may
// start, with 1 when a mark may only go on, and with 0 when all of them end. While m_unk0x2a0 of the vehicle is not set the
// mode is always 0.
// FUNCTION: KNIGHTRIDER 0x0050e270
int CVehicleEffect::Unk0x0050e270(
    CUnkSkidSource* p_step, CUnkSkiddingVehicle* p_vehicle, int p_mode, CUnkPairOfValues* p_pair)
{
    int count = 0;
    if (!p_vehicle->m_unk0x2a0) {
        p_mode = 0;
    }
    for (int i = 0; i < 4; i++) {
        bool on;
        switch (p_mode) {
        case 0:
            on = false;
            break;
        case 1:
            on = m_holds[i].HasMark() && p_vehicle->m_wheels[i].m_noise > 0.37f;
            break;
        case 2:
            on = p_vehicle->m_wheels[i].m_noise > 0.37f;
            break;
        default:
            on = false;
            break;
        }
        m_holds[i].Unk0x00509e90(on, p_vehicle->m_physics->m_body->m_wheels[i], p_pair, p_step);
        p_vehicle->m_graphics->Unk0x00506b60(p_vehicle->m_physics->m_body->m_wheels[i]->Unk0x14() && on, i);
        if (m_holds[i].HasMark()) {
            count++;
        }
    }
    return count;
}
