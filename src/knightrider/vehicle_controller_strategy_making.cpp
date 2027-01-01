// Making the strategy of a vehicle's controller with the parts that the settings ask for. The class names are the game's
// (from its RTTI), the others are ours.

#include "vehicle_controller_strategy.h"

class DaviString;

class CAdvancedSteeringStrategy : public CSteeringStrategy {
public:
    CAdvancedSteeringStrategy(const DaviString& p_name); // forwarding_constructors.cpp, which has another type for it
};

class CAidedSteeringStrategy : public CSteeringStrategy {
public:
    CAidedSteeringStrategy(const DaviString& p_name); // forwarding_constructors.cpp, which has another type for it
};

class CManualGearboxStrategy : public CGearboxStrategy {
public:
    CManualGearboxStrategy(void* p_owner); // derived_constructors.cpp
};

class CAutomaticGearboxStrategy : public CGearboxStrategy {
public:
    CAutomaticGearboxStrategy(void* p_owner); // effect_gearbox_constructors.cpp

    int m_unk0x0c[5];
};

class CDefaultBrakingStrategy : public CBrakingStrategy {
public:
    CDefaultBrakingStrategy(int p_owner); // member_constructors2.cpp

    bool m_unk0x0c;
};

class CABSBrakingStrategy : public CBrakingStrategy {
public:
    CABSBrakingStrategy(int p_owner); // member_constructors2.cpp

    bool m_unk0x0c;
    bool m_unk0x0d;
};

class CDefaultDriveSystemStrategy : public CDriveSystemStrategy {
public:
    CDefaultDriveSystemStrategy(int p_owner); // leaf_getters_100c.cpp

    bool m_unk0x10;
};

class CUnkPickRow {
public:
    int Unk0x0050c0e0(int p_index); // tiny_methods3.cpp: picks the drive system
};

// That the drives are emptied with a pointer object, not with 0, was found by searching: it decides which releases are put
// in place.
// Does not match yet: the constructor of CDaviObjectVirtual is called here, where the original has it in place, which also
// moves the load of the first argument and one push.
// FUNCTION: KNIGHTRIDER 0x0050bab0
CVehicleControllerStrategy::CVehicleControllerStrategy(
    int p_holder, int p_steering, int p_gearbox, int p_braking, int p_drive)
    : m_steering(0.0f), m_force(0.0f), m_unk0x10(0.0f), m_brake(0.0f), m_unk0x18(false), m_unk0x1c(1.0f), m_gear(0),
      m_unk0x24(false), m_unk0x25(false), m_unk0x26(false), m_holder(reinterpret_cast<CUnkDrivenHolder*>(p_holder)),
      m_drive(1)
{
    if (p_steering == 0) {
        m_steerer = new CAdvancedSteeringStrategy(*reinterpret_cast<const DaviString*>(this));
    }
    else if (p_steering == 2) {
        m_steerer = new CAidedSteeringStrategy(*reinterpret_cast<const DaviString*>(this));
    }
    if (p_gearbox == 1) {
        m_gearbox = new CAutomaticGearboxStrategy(this);
    }
    else if (p_gearbox == 0) {
        m_gearbox = new CManualGearboxStrategy(this);
    }
    if (p_braking == 0) {
        m_braking = new CABSBrakingStrategy(reinterpret_cast<int>(this));
    }
    else {
        m_braking = new CDefaultBrakingStrategy(reinterpret_cast<int>(this));
    }
    for (int i = 0; i < 2; i++) {
        m_drives[i] = CDaviRCPtr<CDriveSystemStrategy>(0);
    }
    m_drives[1] = new CTCSDriveSystemStrategy(reinterpret_cast<int>(this));
    m_drives[0] = new CDefaultDriveSystemStrategy(reinterpret_cast<int>(this));
    reinterpret_cast<CUnkPickRow*>(this)->Unk0x0050c0e0(p_drive);
}
