// Making the physics of a vehicle. CGOPhysicalVehicle, CDaviGameObjectPhysics, CDaviGameObject, CDaviGameLevelMaterialHandler
// and CPhysicalVehicleTemplate are the game's names (from its RTTI), the others are ours.

#include "physics_data_sets.h"

class CDaviGameObject;
class CPhysicalMaterial;

extern const char* g_unk0x0063b088; // "DefaultMaterial", game_level_materials_reading.cpp

// GLOBAL: KNIGHTRIDER 0x0063b0c0
const char* g_unk0x0063b0c0 = "vehicle_body";

class CUnk0x004d0f80 {
public:
    void* Unk0x004d0f80(const DaviString& p_name); // name_lookups.cpp: the material with this name
};

// As far as this file uses it; game_level_materials_reading.cpp has the class.
class CDaviGameLevelMaterialHandler {
public:
    char m_unk0x00[0x08];
    CUnk0x004d0f80* m_shelf; // 0x08
};

// The level, as far as this file uses it.
struct CUnkWheelLevel {
    char m_unk0x00[0x44];
    CDaviGameLevelMaterialHandler* m_materials; // 0x44; before it, at 0x40, is the CPhysicalWorldManager
};

// Only what this file uses; physical_vehicle_template.cpp has the members.
class CPhysicalVehicleTemplate {
public:
    CPhysicalVehicleTemplate();
    virtual ~CPhysicalVehicleTemplate();

    char m_unk0x04[0x18 - 0x04];
    void* m_material; // 0x18
    char m_unk0x1c[0x650 - 0x1c];
};

struct CUnkOne {
    int m_unk0x00;
};

extern CUnkOne g_unk0x0065ad58; // zeroed_globals.cpp

bool Unk0x004c0d40(const DaviString& p_vehicle, int p_number, DaviString& p_template); // vehicle_file_readers.cpp

class CLeaf0x004c0d20 {
public:
    bool Unk0x004c0d20(int p_unk); // leaf_getters_100.cpp: is there a template with this number
};

class CUnk0x004c4b20Data;

class CUnk0x004c4b20 {
public:
    bool Unk0x004c4b20(CUnk0x004c4b20Data* p_to, CUnk0x004c4b20Data* p_from); // physics_data_copy.cpp
};

inline CPhysicalVehicleTemplate* CUnkPhysicsSets::Template(const DaviString& p_name, int p_upgrade) const
{
    int index = Find(p_name);
    if (index >= 0 && index < m_sets.m_count) {
        CUnkPhysicsSet* set = m_sets.m_items[index];
        if (set && reinterpret_cast<CLeaf0x004c0d20*>(set)->Unk0x004c0d20(p_upgrade)) {
            return set->m_templates.m_items[p_upgrade];
        }
    }
    return 0;
}

class CUnkVehicleSetup {
public:
    void Unk0x004c0f90(); // vehicle_defaults.cpp
};

class CDaviGameObjectPhysics {
public:
    virtual void V00(CUnkWheelLevel* p_level);
    // 0x004bb510
    virtual void V04(CDaviGameObject* p_owner, int p_unk1, CUnkWheelLevel* p_level, int p_unk3, int p_unk4);
    virtual void V08();
    virtual void V0c();

    CDaviGameObject* m_owner; // 0x04
    void* m_unk0x08;
    CPhysicalVehicleTemplate* m_template; // 0x0c
    void* m_unk0x10;
    void* m_unk0x14;
};

// object_constructors_two.cpp has the constructor.
class CGOPhysicalVehicle : public CDaviGameObjectPhysics {
public:
    virtual void V00(CUnkWheelLevel* p_level); // 0x004c0860
    virtual void V10(CDaviGameObject* p_owner, int p_unk1, CUnkWheelLevel* p_level, int p_unk3, int p_unk4, int p_upgrade);

    void Unk0x004c0900(int p_unk0, int p_unk1, CUnkWheelLevel* p_level, int p_unk2, int p_unk3);

    char m_wheels[0x48 - 0x18]; // 0x18
    DaviString m_unk0x48;       // 0x48
    DaviString m_unk0x4c;       // 0x4c
    int m_unk0x50;              // 0x50: the number of wheels
    int m_unk0x54;              // 0x54
    bool m_unk0x58;             // 0x58
};

// Makes the template, fills it from the values of the vehicle or else with the values that every vehicle starts with,
// makes the vehicle from it and deletes it again. The material is the one with the name "vehicle_body", or else
// "DefaultMaterial"; the bits of p_unk4 from 0x800 up are added to those in 0x0065ad58.
// FUNCTION: KNIGHTRIDER 0x004c0ab0
void CGOPhysicalVehicle::V10(CDaviGameObject* p_owner, int p_unk1, CUnkWheelLevel* p_level, int p_unk3, int p_unk4,
                             int p_upgrade)
{
    m_owner = p_owner;
    m_template = new CPhysicalVehicleTemplate;
    CDaviGameObjectPhysics::V04(p_owner, p_unk1, p_level, p_unk3, p_unk4);
    // The block ends the life of the name here: the original destroys it before it touches 0x0065ad58. The level's
    // materials are in a variable because the original reads them once for both searches.
    {
        DaviString name(g_unk0x0063b0c0);
        CDaviGameLevelMaterialHandler* materials = p_level->m_materials;
        void* material = materials->m_shelf->Unk0x004d0f80(name);
        if (!material) {
            material = materials->m_shelf->Unk0x004d0f80(g_unk0x0063b088);
        }
        m_template->m_material = material;
    }
    g_unk0x0065ad58.m_unk0x00 |= p_unk4 & 0xfffff800;
    DaviString physics;
    if (Unk0x004c0d40(m_unk0x4c, m_unk0x54, physics)) {
        CPhysicalVehicleTemplate* values = CUnkPhysicsSets::Get()->Template(physics, p_upgrade);
        if (!values) {
            reinterpret_cast<CUnkVehicleSetup*>(this)->Unk0x004c0f90();
        }
        else {
            reinterpret_cast<CUnk0x004c4b20*>(CUnkPhysicsSets::Get())
                ->Unk0x004c4b20(reinterpret_cast<CUnk0x004c4b20Data*>(m_template),
                                reinterpret_cast<CUnk0x004c4b20Data*>(values));
        }
    }
    else {
        reinterpret_cast<CUnkVehicleSetup*>(this)->Unk0x004c0f90();
    }
    Unk0x004c0900(reinterpret_cast<int>(p_owner), p_unk1, p_level, p_unk3, p_unk4);
    V00(p_level);
    delete m_template;
    m_template = 0;
}
