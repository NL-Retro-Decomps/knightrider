// Making the driver of a vehicle that the computer drives, while a mission is loaded. Which names are the game's is in
// loading_driver_making.h.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS

#include "loading_driver_making.h"

class CAIVehicleDriverOpponent : public CUnkMadeDriver {
public:
    CAIVehicleDriverOpponent(void* p_name, void* p_type, void* p_number, void* p_skill); // member_deleting_destructors.cpp

    char m_unk0xe0[0x134 - 0xe0];
    int m_driveSystem; // 0x134: as in ai_vehicle_driver.h
    char m_unk0x138[0x1c8 - 0x138];
};

class CUnkDriverSettings {
public:
    void Unk0x00519e70(const DaviString& p_name); // medium_passers.cpp
};

struct CUnkTemplatedVehicle;
DaviString Unk0x00410d00(CUnkTemplatedVehicle* p_vehicle, bool p_numbered); // vehicle_file_readers.cpp

class CPlayerVehicleControllerStrategy : public CDaviRC {
public:
    // engine_and_menu_constructors.cpp
    CPlayerVehicleControllerStrategy(int p_controller, int p_steering, int p_gearbox, int p_braking, int p_drive);

    char m_unk0x08[0xa0 - 0x08];
};

// Makes the driver, adds it to the drivers of the level, and gives it a controller for the vehicle. The vehicle of the game
// state gets a CKRVehicleControllerStrategy, every other one a CPlayerVehicleControllerStrategy with the drive system of the
// driver. 0x0040f920 makes p_name with 0x004d9700 from "Driver%d" and the place of the vehicle in its loop, in which 0 is the
// vehicle of the player, and takes p_number from the row of the vehicle (+0x20, through 0x00530cd0): both CONFIRMED. That
// the number made from the difficulty is how well the driver drives is LIKELY. Any difficulty but 0, 1 and 2 leaves it
// without a value, and the driver is used before the test whether there is one: both are so in the game.
// FUNCTION: KNIGHTRIDER 0x00410900
void CAppGameStateLoading::Unk0x00410900(CUnkPlayStep* p_step, CPlayerVehicle* p_vehicle, const DaviString* p_name,
    int p_number)
{
    CUnkPlayApp* app = p_step->m_app;
    void* type = Types(GameByGetter())->Unk0x004b5270("VehicleDriverType");
    int skill;
    switch (app->m_setup->m_difficulty) {
    case 0:
        skill = 1;
        break;
    case 1:
        skill = 2;
        break;
    case 2:
        skill = 3;
        break;
    }
    CAIVehicleDriverOpponent* driver = new CAIVehicleDriverOpponent(const_cast<DaviString*>(p_name), type,
        reinterpret_cast<void*>(p_number), reinterpret_cast<void*>(skill));
    reinterpret_cast<CUnkDriverSettings*>(driver)->Unk0x00519e70(
        Unk0x00410d00(reinterpret_cast<CUnkTemplatedVehicle*>(p_vehicle), false));
    int drive = driver->m_driveSystem;
    reinterpret_cast<CUnkDrivenVehicle*>(p_vehicle)->m_unk0x2a0 = false;
    Drivers(GameByCopy())->m_drivers.Add(CUnkNewDriverRef(!driver ? 0 : driver->Proxy()));

    CVehicleController* controller = new CVehicleController(*reinterpret_cast<const DaviString*>(p_vehicle));
    reinterpret_cast<CUnkSeatOwner*>(driver)->Unk0x00410880(reinterpret_cast<CUnkSeat*>(controller));
    if (p_vehicle == GameByGetter()->m_vehicle) {
        CUnkStrategyPtr<CKRVehicleControllerStrategy> strategy = new CKRVehicleControllerStrategy(driver->Controller());
        CUnkStrategyPtr<CDefaultBrakingStrategy> braking =
            new CDefaultBrakingStrategy(reinterpret_cast<int>(strategy.m_object));
        CUnkStrategyPtr<CDefaultDriveSystemStrategy> system =
            new CDefaultDriveSystemStrategy(reinterpret_cast<int>(strategy.m_object));
        CUnk0x004a6b10& getter = reinterpret_cast<CUnk0x004a6b10&>(strategy);
        reinterpret_cast<CUnk0x00432fb0*>(getter.Unk0x004a6b10())->Unk0x00432fb0(braking.m_object);
        reinterpret_cast<CUnk0x00433010*>(getter.Unk0x004a6b10())->Unk0x00433010(system.m_object);
        reinterpret_cast<CUnk0x00410820*>(controller)->Unk0x00410820(strategy.m_object);
    }
    else {
        reinterpret_cast<CUnk0x00410820*>(controller)->Unk0x00410820(
            new CPlayerVehicleControllerStrategy(driver->Controller(), 0, 1, 0, drive));
    }
    Objects(GameByCopy())->Unk0x004b5560(driver);
}
