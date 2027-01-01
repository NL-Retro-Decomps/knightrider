#ifndef VEHICLE_MAKING_H
#define VEHICLE_MAKING_H

// The type of a vehicle and what a vehicle is made from, for vehicle_making_from_files.cpp (0x0050eed0) and its caller
// loading_vehicle_making.cpp (0x0040f740). CVehicleType, CVehicleType::CCreateArgs, CVehicle, CDaviGameState and
// CDaviIniFile are the game's names (from its RTTI); the other names are ours.

#include "graphical_object_nodes.h"
#include "shared_bases.h"

class CDaviGameState;
class CDaviIniFile;
class CVehicle;

class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value); // table_lookups.cpp

    void* m_unk0x00;
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

// As in played_back_vehicle_factory.cpp and vehicle_factory.cpp: what the functions of a type get besides the description.
// 0x0040f740 passes a CUnkLoadingStart (loading_state.h).
struct CUnkRaceContext {
    // A function only for the match: with the member itself in its place 0x0050eed0 differs.
    CUnk0x004844c0* Application() const { return m_application; }

    char m_unk0x00[0x08];
    CUnk0x004844c0* m_application; // 0x08
    void* m_level;                 // 0x0c
};

// A row of vehicles that has its growing in place.
class CUnkVehicleRow : public DaviArray<CVehicle*> {
public:
    void Push(CVehicle* const& p_vehicle)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            Reserve(capacity);
        }
        new (m_items + m_count) CVehicle*(p_vehicle);
        m_count++;
    }
};

// vehicle_type.cpp has the constructor and the destructor, with the members but without the virtual functions.
class CVehicleType : public CVehicleBaseType {
public:
    // member_destructors_two.cpp has its constructor 0x0050f4b0 and its destructor; vehicle_factory.cpp reads it as
    // CUnkVehicleSettings.
    class CCreateArgs : public CDaviObjectVirtual {
    public:
        int m_unk0x04;                       // 0x04: no count of pointers: 0x0040f740 sets it to 1 from a table
        int m_unk0x08;                       // 0x08
        DaviString m_name;                   // 0x0c
        CDaviIniFile* m_graphics;            // 0x10: as in cheap_traffic_vehicle_making.cpp
        CDaviIniFile* m_sounds;              // 0x14
        CDaviRCPtr<CUnkGraphicalNode> m_scene; // 0x18: what the vehicle is put in
        CUnkGraphicalPlace m_position;       // 0x1c
        CUnkGraphicalTurn m_turn;            // 0x28
        int m_unk0x4c;                       // 0x4c
        int m_level;                         // 0x50: how detailed the parts are, 0 to 2 (0x0050ee70)
        int m_number;                        // 0x54: of the settings file (0x0050eed0)
        int m_unk0x58;                       // 0x58
        int m_unk0x5c;                       // 0x5c
        void* m_unk0x60;                     // 0x60
    };

    virtual void VUnk0x30(); // vtable+0x30
    // vtable+0x34, vehicle_factory.cpp: makes the vehicle of this type. p_state is not a state of the game: CONFIRMED that
    // 0x0050eed0 passes the node "Car_Humvee", of which 0x0050f350 takes the name. LIKELY its type comes only from the copy
    // constructor 0x004b4340, which the linker folded with those of other pointers.
    virtual CVehicle* Unk0x0050f350(CCreateArgs* p_args, CUnkRaceContext* p_context, CDaviRCPtr<CDaviGameState> p_state,
        CDaviIniFile* p_settings);

    CVehicle* Unk0x0050eed0(CCreateArgs* p_args, CUnkRaceContext* p_context);
    DaviString Unk0x0050ee70(int p_kind); // leaf_methods_six.cpp: "low", "medium" or "high"

    bool m_unk0x34;                    // 0x34
    CUnkVehicleRow m_vehicles;         // 0x38: the vehicles that were made
    CDaviRCPtr<CDaviRC> m_unk0x44;     // 0x44: the cache of parts (lazy_holders.cpp)
};

#endif
