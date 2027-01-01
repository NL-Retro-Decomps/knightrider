#ifndef LOADING_DRIVER_MAKING_H
#define LOADING_DRIVER_MAKING_H

// What the two functions that make the drivers of a level share: loading_opponent_making.cpp (0x00410900) and
// loading_player_driver_making.cpp (0x00410280). The class names without Unk are the game's (from its RTTI), the others are
// ours. The drivers, controllers and strategies are described only as far as they are made and filled here; each says where
// its constructor is, and vehicle_controller_strategy.h has more of the members.

#include "loading_state.h"

struct IniSection;
struct CUnkAttachedPtr;
class NiNode;

// What the linker kept for all rows of this size. Only declared, so that the compiler calls it.
template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // 0x0052ef10
};

template <>
class DaviArray<CUnkAttachedPtr> {
public:
    void Reserve(int p_capacity); // 0x0043c220
};

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050

    NiNode* m_object; // 0x00
};

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp: the type of that name
};

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // level_object_adding.cpp
};

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp: the object of a counted pointer
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp: makes m_proxy when there is none
};

// counted_setters.cpp and leaf_methods_nine.cpp
class CUnk0x00410820 {
public:
    void Unk0x00410820(CDaviRCPtr<CDaviRC> p_object); // gives a controller its strategy
};

class CUnk0x00432f50 {
public:
    void Unk0x00432f50(CDaviRCPtr<CDaviRC> p_object); // gives a strategy its way of steering
};

class CUnk0x00432fb0 {
public:
    void Unk0x00432fb0(CDaviRCPtr<CDaviRC> p_object); // its way of braking
};

class CUnk0x00433010 {
public:
    void Unk0x00433010(CDaviRCPtr<CDaviRC> p_object); // its drive system
};

class CUnkSeat : public CDaviRC {};

class CUnkSeatOwner {
public:
    void Unk0x00410880(CDaviRCPtr<CUnkSeat> p_seat); // gives a driver its controller, and the vehicle the driver
};

class CUnkMadeDriver;

// As CUnkLevelDriverProxy in briefing_vehicles.cpp.
class CUnkMadeDriverProxy : public CUnkReleased {
public:
    CUnkMadeDriver* m_driver; // 0x08
};

// What both drivers have of their base CVehicleDriver, with the names of CUnkLevelDriver in briefing_vehicles.cpp.
class CUnkMadeDriver {
public:
    virtual void Delete(int p_flags);

    CUnkMadeDriverProxy* Proxy()
    {
        reinterpret_cast<CDaviObjectWithRefProp*>(this)->Unk0x004da6b0();
        return m_proxy;
    }
    // Found by trying: without this function other registers are chosen in both makers.
    int Controller() const { return m_controller; }

    CUnkMadeDriverProxy* m_proxy; // 0x04
    char m_unk0x08[0xdc - 0x08];
    int m_controller; // 0xdc: a CVehicleController; the strategies take it as a number
};

// The reference that is added to a row of drivers; the last one but one deletes the driver.
struct CUnkNewDriverRef : public CDaviRCPtr<NiNode> {
    CUnkNewDriverRef(CUnkMadeDriverProxy* p_proxy) : CDaviRCPtr<NiNode>(reinterpret_cast<NiNode*>(p_proxy)) {}
    ~CUnkNewDriverRef()
    {
        CUnkMadeDriverProxy* proxy = reinterpret_cast<CUnkMadeDriverProxy*>(m_object);
        if (proxy && proxy->m_driver) {
            CUnkMadeDriver* driver = proxy->m_driver;
            if (driver->m_proxy && driver->m_proxy->Refs() - 1 == 1) {
                driver->Delete(1);
            }
        }
        reinterpret_cast<CUnkPointerByCall*>(this)->CUnkPointerByCall::~CUnkPointerByCall();
    }
};

struct CUnkMadeDriverRow {
    void Add(const CUnkNewDriverRef& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CUnkAttachedPtr>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        m_count++;
    }

    CUnkMadeDriverProxy** m_items; // 0x00
    int m_count;                   // 0x04
    int m_capacity;                // 0x08
};

// The level, as CUnkDriverLevel in briefing_vehicles.cpp.
struct CUnkDriversLevel {
    char m_unk0x00[0x80];
    CUnkMadeDriverRow m_drivers; // 0x80: all of them
    CUnkMadeDriverRow m_players; // 0x8c: those of the player
};

class CVehicleController : public CDaviRC {
public:
    CVehicleController(const DaviString& p_vehicle); // leaf_methods_one.cpp, which takes the vehicle for a name

    int m_unk0x08[2];
};

class CKRVehicleController : public CVehicleController {
public:
    CKRVehicleController(const DaviString& p_vehicle); // forwarding_constructors.cpp
};

class CKRVehicleControllerStrategy : public CDaviRC {
public:
    CKRVehicleControllerStrategy(int p_controller); // partner_vehicle_and_fills.cpp

    char m_unk0x08[0xd0 - 0x08];
};

class CDefaultBrakingStrategy : public CDaviRC {
public:
    CDefaultBrakingStrategy(int p_owner); // member_constructors2.cpp

    int m_unk0x08[2];
};

class CDefaultDriveSystemStrategy : public CDaviRC {
public:
    CDefaultDriveSystemStrategy(int p_owner); // leaf_getters_100c.cpp

    int m_unk0x08[3];
};

// A counted pointer to one of these, released with a call of DeleteThis. Both functions read m_object itself: with an inline
// Get that returns it the score was lower (found by trying).
template <class T>
struct CUnkStrategyPtr {
    CUnkStrategyPtr(T* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkStrategyPtr()
    {
        if (m_object) {
            reinterpret_cast<CUnkReleased*>(m_object)->ReleaseByDeleteThis();
        }
    }

    T* m_object; // 0x00
};

// The level of the game, as each of the classes that it is called with here.
static inline CUnkDriversLevel* Drivers(CAppGameStateGame* p_game)
{
    return reinterpret_cast<CUnkDriversLevel*>(p_game->m_triggers);
}

static inline CUnk0x004b5270* Types(CAppGameStateGame* p_game)
{
    return reinterpret_cast<CUnk0x004b5270*>(p_game->m_triggers);
}

static inline CUnkLevelObjects* Objects(CAppGameStateGame* p_game)
{
    return reinterpret_cast<CUnkLevelObjects*>(p_game->m_triggers);
}

struct CUnkDrivenVehicle {
    char m_unk0x00[0x2a0];
    bool m_unk0x2a0; // while it is not set the vehicle leaves no skid marks (0x0050e270, vehicle_wheel_skidding.cpp)
};

#endif
