// Making the driver of the vehicle of the player, while a mission is loaded. Which names are the game's is in
// loading_driver_making.h.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS

#include "loading_driver_making.h"

// The settings of small_lists.cpp: the numbers of the actions, in the order that human_vehicle_driver.h gives them.
struct CUnkSettings16 {
    CUnkSettings16(int p_a, int p_b, int p_c, int p_d, int p_e, int p_f, int p_g, int p_h, int p_i, int p_j, int p_k,
        int p_l, bool p_m, bool p_n, bool p_o, int p_p);

    int m_numbers[12];
    bool m_flags[3];
    int m_p; // the bits of a float
};

struct CUnkSettings20 : public CUnkSettings16 {
    CUnkSettings20(int p_first, int p_second, int p_third, int p_fourth, int p_a, int p_b, int p_c, int p_d, int p_e,
        int p_f, int p_g, int p_h, int p_i, int p_j, int p_k, int p_l, bool p_m, bool p_n);

    int m_more[4]; // 0x38: the four actions that only KITT has (kitt_driver_step.cpp)
};

// CHumanVehicleDriver, under the name that it has in effect_settings_object.cpp, which has its constructor 0x005078c0.
class CUnkSettingsBase : public CUnkMadeDriver {
public:
    CUnkSettingsBase(int p_number, int p_name, int p_type);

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
    virtual void V60();
    virtual void Unk0x00429900(const CUnkSettings16& p_actions); // vtable+0x64, small_fills.cpp

    char m_unk0xe0[0x198 - 0xe0];
    bool m_unk0x198; // 0x198
    bool m_unk0x199; // 0x199
    char m_unk0x19a[0x1ac - 0x19a];
};

// CKITTHumanVehicleDriver in the same way, with the constructor 0x00429870.
class CUnkSettingsObject : public CUnkSettingsBase {
public:
    CUnkSettingsObject(int p_number, int p_name, int p_type);

    virtual void Unk0x004299a0(const CUnkSettings20& p_actions); // vtable+0x68, driver_settings_setting.cpp

    char m_unk0x1ac[0x20c - 0x1ac];
};

class CUnk0x0050a7b0 {
public:
    void Unk0x0050a7b0(char p_value); // leaf_methods_choices.cpp
};

class CKITTSteeringStrategy : public CUnkReleased {
public:
    CKITTSteeringStrategy(int p_owner); // derived_classes.cpp

    char m_unk0x08[0x44 - 0x08];
};

// As CUnkStrategyPtr, but the release is written out here.
struct CUnkSteeringPtr {
    CUnkSteeringPtr(CKITTSteeringStrategy* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkSteeringPtr()
    {
        if (m_object) {
            m_object->ReleaseInPlace();
        }
    }

    CKITTSteeringStrategy* m_object; // 0x00
};

// The constructors above take the address of their text as a number.
static inline int Address(const DaviString& p_text)
{
    return reinterpret_cast<int>(&p_text);
}

// Makes the driver, tells it the numbers of its actions, adds it to both rows of drivers of the level and gives it a
// controller for the vehicle. Only the driver depends on whether the vehicle is KITT: every vehicle gets the
// CKRVehicleControllerStrategy and the CKITTSteeringStrategy.
// FUNCTION: KNIGHTRIDER 0x00410280
void CAppGameStateLoading::Unk0x00410280(CUnkPlayStep* p_step, CPlayerVehicle* p_vehicle)
{
    CUnkPlayApp* app = p_step->m_app;
    void* type = Types(GameByGetter())->Unk0x004b5270("VehicleDriverType");
    CUnkSettingsBase* driver;
    if (dynamic_cast<CKittVehicle*>(p_vehicle)) {
        driver = new CUnkSettingsObject(1, Address("Human Driver"), reinterpret_cast<int>(type));
        // 0x004297f0 makes the three flags true, false and true of these two: it passes the first one again as the third.
        static_cast<CUnkSettingsObject*>(driver)->Unk0x004299a0(
            CUnkSettings20(0xb, 0xc, 0xd, 0xe, 3, 4, 5, 6, 7, 8, 0xa, 9, 0x17, 0x18, 0x1a, 0x19, true, false));
    }
    else {
        driver = new CUnkSettingsBase(1, Address("Human Driver"), reinterpret_cast<int>(type));
        driver->Unk0x00429900(
            CUnkSettings16(3, 4, 5, 6, 7, 8, 0xa, 9, 0x17, 0x18, 0x1a, 0x19, true, false, false, 0x3f800000)); // 1.0
    }
    driver->m_unk0x198 = true;
    driver->m_unk0x199 = app->m_setup->m_unk0x16c == 1;
    Drivers(GameByCopy())->m_players.Add(CUnkNewDriverRef(!driver ? 0 : driver->Proxy()));
    reinterpret_cast<CUnk0x0050a7b0*>(p_vehicle)->Unk0x0050a7b0(1);
    reinterpret_cast<CUnkDrivenVehicle*>(p_vehicle)->m_unk0x2a0 = true;
    Drivers(GameByCopy())->m_drivers.Add(CUnkNewDriverRef(!driver ? 0 : driver->Proxy()));

    CVehicleController* controller = new CKRVehicleController(*reinterpret_cast<const DaviString*>(p_vehicle));
    reinterpret_cast<CUnkSeatOwner*>(driver)->Unk0x00410880(reinterpret_cast<CUnkSeat*>(controller));
    CUnkStrategyPtr<CKRVehicleControllerStrategy> strategy = new CKRVehicleControllerStrategy(driver->Controller());
    CUnkStrategyPtr<CDefaultBrakingStrategy> braking = new CDefaultBrakingStrategy(reinterpret_cast<int>(strategy.m_object));
    CUnkStrategyPtr<CDefaultDriveSystemStrategy> system =
        new CDefaultDriveSystemStrategy(reinterpret_cast<int>(strategy.m_object));
    CUnkSteeringPtr steering = new CKITTSteeringStrategy(reinterpret_cast<int>(strategy.m_object));
    CUnk0x004a6b10& getter = reinterpret_cast<CUnk0x004a6b10&>(strategy);
    reinterpret_cast<CUnk0x00432fb0*>(getter.Unk0x004a6b10())->Unk0x00432fb0(braking.m_object);
    reinterpret_cast<CUnk0x00433010*>(getter.Unk0x004a6b10())->Unk0x00433010(system.m_object);
    reinterpret_cast<CUnk0x00432f50*>(getter.Unk0x004a6b10())->Unk0x00432f50(steering.m_object);
    reinterpret_cast<CUnk0x00410820*>(controller)->Unk0x00410820(strategy.m_object);
    Objects(GameByCopy())->Unk0x004b5560(driver);
}
