// Making the vehicles of a mission while it is loaded: first that of the player, then those that the parts of the mission
// name. CONFIRMED: 0x0040f920 is a method of CAppGameStateLoading; 0x00412e10, slot 1 of its vtable (0x0060e7b8), calls it
// with its own this pointer. Which names are the game's is in loading_state.h; CGeneralVehicleType::CCreateArgs,
// CDaviGameObjectType, CDaviGameObjectStartPositionType, CRecordedVehicle and CPlayedBackVehicle are so too (from its RTTI).
//
// This file does not use loading_state.h: the two descriptions of a vehicle are made here, with a constructor and with
// ways to release that vehicle_making.h does not declare. Its name has to sort after that of member_destructors_three.cpp:
// the linker keeps the first deleting destructor of CGeneralVehicleType::CCreateArgs (0x00410230), and the one made here
// differs.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS

#include "briefing_state.h"

#include <string.h>

// GLOBAL: KNIGHTRIDER 0x00633488
// ??_R0?AVCDaviGameObjectStartPositionType@@@8

class NiNode;

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050

    NiNode* m_object; // 0x00
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: lets go of it
};

// The release that the linker kept for this kind of pointer (target_settings.cpp).
class CUnkHullPartPtr {
public:
    ~CUnkHullPartPtr(); // 0x00490a00

    void* m_object;
};

class CVehicleType {
public:
    // As in vehicle_making.h.
    class CCreateArgs : public CDaviObjectVirtual {
    public:
        CCreateArgs(); // 0x0050f4b0, member_destructors_two.cpp

        char m_unk0x04[0x0c - 0x04];
        DaviString m_name; // 0x0c
        char m_unk0x10[0x18 - 0x10];
        CUnkHullPartPtr m_scene; // 0x18: the node that the vehicle is put in
        char m_unk0x1c[0x64 - 0x1c];
    };
};

// The same description, released in place: for that of the player the original has the release of the node in place, for
// the others it calls it.
class CUnkPlayerArgs {
public:
    CUnkPlayerArgs() { Get()->CCreateArgs::CCreateArgs(); } // 0x0050f4b0
    ~CUnkPlayerArgs()
    {
        if (Get()->m_scene.m_object) {
            static_cast<CUnkOwnCounted*>(Get()->m_scene.m_object)->Unk0x00403d90();
        }
        Get()->m_name.DaviString::~DaviString();
        Get()->CDaviObjectVirtual::~CDaviObjectVirtual();
    }

    CVehicleType::CCreateArgs* Get() { return reinterpret_cast<CVehicleType::CCreateArgs*>(m_args); }

    int m_args[0x64 / 4];
};

class CGeneralVehicleType : public CVehicleType {
public:
    // As in vehicle_general_making.cpp.
    // VTABLE: KNIGHTRIDER 0x0060e840
    class CCreateArgs : public CVehicleType::CCreateArgs {
    public:
        DaviString m_unk0x64; // 0x64: LIKELY the name that the scripts give the vehicle
    };
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp: makes m_proxy when there is none
};

class CPlayerVehicle : public CVehicle {
public:
    NiNode* Proxy()
    {
        reinterpret_cast<CDaviObjectWithRefProp*>(this)->Unk0x004da6b0();
        return m_proxy;
    }

    NiNode* m_proxy; // 0x04: a CDaviObjectRefProp
    char m_unk0x08[0x278 - 0x08];
    class CUnkPlayedList* m_sounds; // 0x278: a CAudibleVehicle (vehicle_sounds_step.cpp)
};

class CRecordedVehicle : public CVehicle {
public:
    char m_unk0x04[0x594 - 0x04];
    DaviString m_recording; // 0x594
};

class CPlayedBackVehicle : public CVehicle {
public:
    char m_unk0x04[0x3c8 - 0x04];
    DaviString m_recording; // 0x3c8
};

class CUnkPlayedList {
public:
    bool Unk0x004fc2d0(bool p_flat); // leaf_methods_three.cpp
};

class CUnk0x0050a790 {
public:
    void Unk0x0050a790(bool p_on); // leaf_methods_requesters.cpp
};

// A named place in the scene, as in loading_state.h.
struct CUnkNamedRecord {
    CUnkNamedRecord(const CUnkNamedRecord& p_other); // 0x004101e0

    int m_unk0x00[6];
};

class CLeaf0x0043b0f0 {
public:
    void* Unk0x0043b0f0(int p_index); // leaf_getters_50.cpp: a CUnkNamedRecord

    void* m_unk0x00;
};

class CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectType();
};

class CDaviGameObjectStartPositionType : public CDaviGameObjectType {
public:
    char m_unk0x04[0x34 - 0x04];
    CLeaf0x0043b0f0 m_places; // 0x34
};

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp: the type of that name
};

// name_lookups.cpp: the types CKittVehicle, CGeneralVehicle, CBattleVehicle and CRecordedVehicle
void* Unk0x0043c160(CUnk0x004b5270* p_level);
void* Unk0x0043c190(CUnk0x004b5270* p_level);
void* Unk0x0043c1c0(CUnk0x004b5270* p_level);
void* Unk0x0043c1f0(CUnk0x004b5270* p_level);

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // level_object_adding.cpp
};

struct CUnkVehiclesLevel {
    char m_unk0x00[0xcc];
    CVehicle* m_vehicle; // 0xcc: that of the player
};

// The row of numbers that loading_mission_vehicles.cpp fills.
struct CUnkMissionVehicleRows {
    CUnkMissionVehicleRows() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkMissionVehicleRows() { operator delete(m_items); }

    int* m_items;   // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

void Unk0x00410040(CUnkMissionVehicleRows& p_rows, CUnkTables* p_tables, int p_mission); // loading_mission_vehicles.cpp

struct CUnkPlayerRow {
    char m_unk0x00[0x20];
    CUnk0x00530cd0* m_vehicle; // 0x20: the number of the vehicle of the player
};

// A row of the table of vehicles, with more than CUnkPartVehicleRow has.
struct CUnkMadeVehicleRow {
    char m_unk0x00[0x18];
    CUnk0x0043fcc0* m_scriptName; // 0x18
    CUnk0x0043fcc0* m_name;       // 0x1c
    CUnk0x00530cd0* m_driver;     // 0x20: the number of its driver
    CUnk0x0043fcc0* m_kind;       // 0x24: "KittCar", "NormalCar", "BattleCar", "RecordedCar" or "PlayedBackCar"
    char m_unk0x28[0x2c - 0x28];
    CUnk0x0043fcc0* m_recording; // 0x2c: for a vehicle that is recorded or played back
};

// In these two the table is a local first: found by trying, it is loaded before the other arguments, as in the original.
static inline CUnkMadeVehicleRow* VehicleRow(CUnkTables& p_tables, int p_number)
{
    CUnk0x0043fc80* table = p_tables.m_vehicles;
    return reinterpret_cast<CUnkMadeVehicleRow*>(table->Unk0x0043fc80(p_number).Get());
}

static inline CUnkPlayerRow* MissionRow(CUnkTables& p_tables, int p_mission)
{
    CUnk0x0043fc80* table = p_tables.m_missions;
    return reinterpret_cast<CUnkPlayerRow*>(table->Unk0x0043fc80(p_mission).Get());
}

static inline const DaviString& Text(CUnk0x0043fcc0* p_property)
{
    return *static_cast<DaviString*>(p_property->Unk0x0043fcc0());
}

class CUnkLinkedItem;

template <>
class CDaviRCPtr<CUnkLinkedItem> : public CDaviRCPtr<NiNode> {
public:
    // That it is made from the vehicle itself was found by trying.
    CDaviRCPtr(CPlayerVehicle* p_vehicle) : CDaviRCPtr<NiNode>(!p_vehicle ? 0 : p_vehicle->Proxy()) {}
};

class CDaviGameObject;

// menu_window_focus.cpp has its destructor.
template <class T>
class CDaviObjectPtr {
public:
    ~CDaviObjectPtr(); // 0x0043b680

    void* m_proxy;
};

// A number and a pointer to a vehicle.
class CUnkKeyedPointer {
public:
    CUnkKeyedPointer(int p_key, CDaviRCPtr<CUnkLinkedItem> p_item); // 0x0043b100

    int m_key;                              // 0x00
    CDaviObjectPtr<CDaviGameObject> m_item; // 0x04
};

struct CUnkKeyAndRef;

template <>
class DaviArray<CUnkKeyAndRef> {
public:
    void Add(const CUnkKeyAndRef& p_item); // 0x0043b850
};

struct CUnkKeyedRow {
    void Add(const CUnkKeyedPointer& p_item)
    {
        reinterpret_cast<DaviArray<CUnkKeyAndRef>*>(this)->Add(reinterpret_cast<const CUnkKeyAndRef&>(p_item));
    }
};

// The part of the class in loading_state.h that is needed here.
class CAppGameStateLoading : public CAppGameState {
public:
    virtual void Unk0x00412e10(CUnkPlayStep* p_step);
    virtual void VUnk0x08();
    virtual void VUnk0x0c();
    virtual void VUnk0x10();
    virtual void VUnk0x14();
    virtual void VUnk0x18();
    virtual void VUnk0x1c();
    virtual void VUnk0x20();
    virtual void VUnk0x24();
    virtual void VUnk0x28();
    virtual void VUnk0x2c();
    virtual void VUnk0x30();
    virtual void VUnk0x34();
    virtual void VUnk0x38();
    virtual void VUnk0x3c();
    virtual CPlayerVehicle* Unk0x0040f740(CVehicleType::CCreateArgs* p_args, CUnkPlayStep* p_step, CUnkNamedRecord p_place,
        const DaviString& p_name, CVehicleType* p_type); // vtable+0x40

    void Unk0x0040f920(CUnkPlayStep* p_step);
    void Unk0x00410280(CUnkPlayStep* p_step, CPlayerVehicle* p_vehicle); // loading_player_driver_making.cpp
    void Unk0x00410900(CUnkPlayStep* p_step, CPlayerVehicle* p_vehicle, const DaviString* p_name,
        int p_number); // loading_opponent_making.cpp

    static int Mission(CUnkPlayApp* p_app)
    {
        return *reinterpret_cast<const int*>(&p_app->m_setup->m_unk0x6c[0x8c - 0x6c]);
    }

    CDaviRCPtr<CDaviGameState> ParentCopy() const { return m_parent; }
    CAppGameStateGame* Game()
    {
        if (!m_game) {
            m_game = dynamic_cast<CAppGameStateGame*>(ParentCopy().Get());
        }
        return m_game;
    }
    CAppGameStateGame* GameByCall()
    {
        if (!m_game) {
            m_game = dynamic_cast<CAppGameStateGame*>(CUnkParentByCall(m_parent).Get());
        }
        return m_game;
    }
    CAppGameStateGame* GameByGetter()
    {
        if (!m_game) {
            typedef CDaviRCPtr<CDaviGameState> (CLeaf0x0040bd90::*Getter)() const;
            Getter get = reinterpret_cast<Getter>(&CLeaf0x0040bd90::Unk0x0040bd90);
            m_game = dynamic_cast<CAppGameStateGame*>((reinterpret_cast<const CLeaf0x0040bd90*>(this)->*get)().Get());
        }
        return m_game;
    }

    int m_unk0x2c;
    int m_unk0x30;
    CAppGameStateGame* m_game; // 0x34
};

static inline bool SoundIsOn()
{
    return reinterpret_cast<const bool*>(g_unk0x0065b5f4)[0x38];
}

// The vehicle of the player is the one that the row of the mission names; each of the others also gets the name for the
// scripts and a driver. Each stands at the start position with its number in this loop. Until a vehicle has turned out to be
// KITT, the vehicle that was just made becomes that of the player, in the level and in the state of the game; after that
// they go to the row of vehicles. So in a mission without KITT the last one made would be it: what the code says, not seen
// in the game. An unknown kind leaves the type 0, and it is used all the same.
// FUNCTION: KNIGHTRIDER 0x0040f920
void CAppGameStateLoading::Unk0x0040f920(CUnkPlayStep* p_step)
{
    CUnkPlayApp* app = p_step->m_app;
    // The local for the application and the reference were found by trying: without them the registers are others.
    CUnkTables& tables = app->m_setup->m_tables;
    int mission = Mission(app);
    CUnk0x004b5270* level = reinterpret_cast<CUnk0x004b5270*>(GameByGetter()->m_triggers);
    CDaviGameObjectStartPositionType* starts = dynamic_cast<CDaviGameObjectStartPositionType*>(
        static_cast<CDaviGameObjectType*>(level->Unk0x004b5270("PlayerStart")));
    CUnkMissionVehicleRows rows;
    Unk0x00410040(rows, &tables, mission);
    CKittVehicle* kitt = 0;
    int count = rows.m_count + 1;
    for (int i = 0; i < count; i++) {
        bool first = i == 0;
        int number;
        if (first) {
            number = MissionRow(tables, mission)->m_vehicle->Unk0x00530cd0();
        }
        else {
            number = rows.m_items[i - 1];
        }
        DaviString scriptName(Text(VehicleRow(tables, number)->m_scriptName));
        DaviString name(Text(VehicleRow(tables, number)->m_name));
        DaviString kind(Text(VehicleRow(tables, number)->m_kind));
        void* type = 0;
        if (_strcmpi(kind.Text(), "KittCar") == 0) {
            type = Unk0x0043c160(level);
        }
        else if (_strcmpi(kind.Text(), "NormalCar") == 0) {
            type = Unk0x0043c190(level);
        }
        else if (_strcmpi(kind.Text(), "BattleCar") == 0) {
            type = Unk0x0043c1c0(level);
        }
        else if (_strcmpi(kind.Text(), "RecordedCar") == 0) {
            type = Unk0x0043c1f0(level);
        }
        else if (_strcmpi(kind.Text(), "PlayedBackCar") == 0) {
            type = level->Unk0x004b5270("CPlayedBackVehicle");
        }
        CPlayerVehicle* vehicle;
        if (first) {
            CUnkPlayerArgs args;
            // A cast and not Get(): found by trying, with Get() the function does not match.
            vehicle = Unk0x0040f740(reinterpret_cast<CVehicleType::CCreateArgs*>(&args), p_step,
                *static_cast<CUnkNamedRecord*>(starts->m_places.Unk0x0043b0f0(i)), name, static_cast<CVehicleType*>(type));
            Unk0x00410280(p_step, vehicle);
            if (SoundIsOn()) {
                vehicle->m_sounds->Unk0x004fc2d0(true);
            }
        }
        else {
            CGeneralVehicleType::CCreateArgs args;
            args.m_unk0x64 = scriptName;
            vehicle = Unk0x0040f740(&args, p_step, *static_cast<CUnkNamedRecord*>(starts->m_places.Unk0x0043b0f0(i)), name,
                static_cast<CVehicleType*>(type));
            DaviString driver = DaviString::Format("Driver%d", i);
            Unk0x00410900(p_step, vehicle, &driver, VehicleRow(tables, number)->m_driver->Unk0x00530cd0());
            if (SoundIsOn()) {
                vehicle->m_sounds->Unk0x004fc2d0(false);
            }
        }
        reinterpret_cast<CUnk0x0050a790*>(vehicle)->Unk0x0050a790(true);
        if (!kitt) {
            kitt = dynamic_cast<CKittVehicle*>(vehicle);
            reinterpret_cast<CUnkVehiclesLevel*>(GameByCall()->m_triggers)->m_vehicle = vehicle;
            Game()->m_vehicle = vehicle;
            *reinterpret_cast<bool*>(Game()->m_unk0x3c) = true;
        }
        else {
            CAppGameStateGame* game = Game();
            reinterpret_cast<CUnkKeyedRow*>(game->m_vehicles)->Add(CUnkKeyedPointer(number, vehicle));
        }
        DaviString recording(Text(VehicleRow(tables, number)->m_recording));
        if (recording.Length() != 0) {
            CPlayedBackVehicle* playedBack = dynamic_cast<CPlayedBackVehicle*>(vehicle);
            if (playedBack) {
                playedBack->m_recording = recording;
            }
            CRecordedVehicle* recorded = dynamic_cast<CRecordedVehicle*>(vehicle);
            if (recorded) {
                recorded->m_recording = recording;
            }
        }
        reinterpret_cast<CUnkLevelObjects*>(level)->Unk0x004b5560(vehicle);
    }
}
