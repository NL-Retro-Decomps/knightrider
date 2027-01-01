// Preparing the wheels of a physical vehicle. CGOPhysicalVehicle, CPhysicalObjectTemplate, CPhysicalVehicleTemplate,
// CPhysicalVehicle, CPhysicalMaterial, CPhysicsDataSet and CDaviGameObject are the game's names (from its RTTI and its
// texts), the other names are ours.

#include "davi_array.h"
#include "davi_string.h"

class CPhysicalMaterial;

class CUnkMaterialShelf {
public:
    // batched_deleting_destructors.cpp
    CPhysicalMaterial* Unk0x004d1010(const DaviString& p_name, float p_friction, float p_elasticity);
};

// The level, as far as this file uses it.
struct CUnkWheelLevel {
    // Found by trying forms: reading through this gives the registers of the original.
    CUnkMaterialShelf* Physics() const { return m_physics; }

    char m_unk0x00[0x40];
    CUnkMaterialShelf* m_physics; // 0x40: the CPhysicalWorldManager of the level (game_level_constructor.cpp)
};

// The name that the engine keeps of an object.
class CUnkObjectName {
public:
    void Unk0x00464580(const char* p_name); // the engine's: frees the old text and keeps a copy of the new one

    char* m_text; // 0x00
};

class CUnkNumberedTemplate {
public:
    void Unk0x004cc4d0(int p_number); // physics_and_race_steps.cpp
};

struct CUnkWheelTurn {
    float m_values[9];
};

struct CUnkWheelPoint {
    void Set(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }

    float m_x;
    float m_y;
    float m_z;
};

// The object of the game that the vehicle belongs to, as far as this file uses it; game_object_constructor.cpp has it.
class CDaviGameObject {
public:
    char m_unk0x00[0x70]; // begins with the table
    DaviString m_name;    // 0x70
};

// What the engine needs to make a body, here that of a wheel. CONFIRMED by 0x004cecb0, which makes the four wheels
// with 0x004cc400, the constructor of this class. release_destructors.cpp has the whole class; the members here are
// those that this file sets, and what 0x004bb510 puts in the same places.
class CPhysicalObjectTemplate {
public:
    virtual ~CPhysicalObjectTemplate();

    CUnkObjectName m_name; // 0x04
    char m_unk0x08[0x10 - 0x08];
    int m_unk0x10;                 // 0x10: 0 or 1 in 0x004bb510
    int m_unk0x14;                 // 0x14
    CPhysicalMaterial* m_material; // 0x18
    float m_unk0x1c;               // 0x1c
    int m_unk0x20;                 // 0x20
    CUnkWheelPoint m_unk0x24;      // 0x24
    char m_unk0x30[0x38 - 0x30];
    float m_unk0x38;          // 0x38
    CUnkWheelPoint m_unk0x3c; // 0x3c
    char m_unk0x48[0x58 - 0x48];
    DaviString m_label; // 0x58
    int m_number;       // 0x5c
    bool m_unk0x60;     // 0x60: set for a ball (physvehicle_body_making.cpp)
    float m_radius;     // 0x64
    char m_unk0x68[0x78 - 0x68];
    CUnkWheelTurn m_turn; // 0x78
    char m_unk0x9c[0xa8 - 0x9c];
    bool m_unk0xa8;           // 0xa8
    void* m_handler;          // 0xac: a function; 0x004bb510 puts 0x004bbec0 here
    CDaviGameObject* m_owner; // 0xb0
    char m_unk0xb4[0xbc - 0xb4];
};

// The description from which the vehicle is made: first that of its body, then those of its wheels. CONFIRMED by
// 0x004c0ab0, which makes one of 0x650 bytes with 0x004cecb0 and keeps it at 0x0c of CGOPhysicalVehicle.
class CPhysicalVehicleTemplate : public CPhysicalObjectTemplate {
public:
    virtual ~CPhysicalVehicleTemplate();

    CPhysicalObjectTemplate m_wheels[4]; // 0xbc
    CUnkWheelPoint m_places[4];          // 0x3ac
    char m_unk0x3dc[0x650 - 0x3dc];
};

bool Unk0x004c0d40(const DaviString& p_vehicle, int p_number, DaviString& p_template); // vehicle_file_readers.cpp

extern DaviString g_unk0x0065ac30; // "WHEELDATA"
extern DaviString g_unk0x0065ac88; // "WheelRadius"

// The values of one kind of vehicle. LIKELY the game's CPhysicsDataSet: 0x004c36e0 logs under that name.
class CUnkPhysicsSet {
public:
    float Unk0x004c36e0(int p_index, const DaviString& p_first, const DaviString& p_second); // physics_value_lookup.cpp

    const DaviString& Name() const { return m_name; }

    char m_unk0x00[0x114];
    DaviString m_name; // 0x114
};

// The constructor of a row of pointers that the linker kept (0x004a8570, annotated in ini_statistics.cpp). The row below
// holds sets of physics values; the item type is borrowed from there, so that the call pairs.
struct IniUse;
template <>
class DaviArray<IniUse*> {
public:
    DaviArray();

    int Count() const { return m_count; }
    IniUse* const& operator[](int p_index) const { return m_items[p_index]; }

    IniUse** m_items; // 0x00
    int m_count;      // 0x04
    int m_capacity;   // 0x08
};

// All sets, read when the first one is asked for. The same class as in physics_data_sets.h, which this file cannot use:
// 0x004c05f0 calls the constructor of the row, and 0x004c0ab0 has it in place.
class CUnkPhysicsSets {
public:
    CUnkPhysicsSets() : m_unk0x00(false), m_done(false) { Unk0x004c48a0(); }

    void Unk0x004c48a0(); // level_node_and_log_methods.cpp: reads the sets

    static CUnkPhysicsSets* Get();

    // Gives a reference: with a plain pointer 0x004c05f0 gets other registers.
    CUnkPhysicsSet* const& Set(int p_index) const
    {
        return reinterpret_cast<CUnkPhysicsSet* const&>(m_sets[p_index]);
    }

    int Find(const DaviString& p_name) const
    {
        for (int i = 0; i < m_sets.Count(); i++) {
            // Found by trying forms: the copy in a local of its own.
            DaviString name = Set(i)->Name();
            if (p_name == name) {
                return i;
            }
        }
        return -1;
    }

    float Value(const DaviString& p_name, int p_index, const DaviString& p_first, const DaviString& p_second) const
    {
        int set = Find(p_name);
        if (set >= 0 && set < m_sets.Count()) {
            return Set(set)->Unk0x004c36e0(p_index, p_first, p_second);
        }
        return 0.0f;
    }

    bool m_unk0x00;            // 0x00
    DaviArray<IniUse*> m_sets; // 0x04
    int m_unk0x10;             // 0x10
    bool m_done;               // 0x14
};

// GLOBAL: KNIGHTRIDER 0x0065ad5c
int g_unk0x0065ad5c; // the number of the next wheel

// GLOBAL: KNIGHTRIDER 0x0065ad60
CUnkPhysicsSets* g_unk0x0065ad60;

// GLOBAL: KNIGHTRIDER 0x0065ad64
bool g_unk0x0065ad64; // set when the sets are made; no reader found

inline CUnkPhysicsSets* CUnkPhysicsSets::Get()
{
    if (!g_unk0x0065ad60) {
        g_unk0x0065ad60 = new CUnkPhysicsSets;
        g_unk0x0065ad64 = true;
    }
    return g_unk0x0065ad60;
}

class CPhysicalVehicle;

// object_constructors_two.cpp has the constructor.
class CGOPhysicalVehicle {
public:
    void Unk0x004c05f0(CUnkWheelLevel* p_level, CPhysicalObjectTemplate* p_wheel, int p_number, void* p_handler);
    void Unk0x004c0900(int p_unk0, int p_unk1, CUnkWheelLevel* p_level, int p_unk2, int p_unk3);

    void* m_table;            // 0x00: of the virtual functions
    CDaviGameObject* m_owner; // 0x04
    void* m_unk0x08;
    CPhysicalVehicleTemplate* m_template; // 0x0c
    void* m_unk0x10;
    CPhysicalVehicle* m_unk0x14; // type LIKELY, as in gop_physical_vehicle.cpp
    CUnkWheelPoint m_wheels[4]; // 0x18
    DaviString m_unk0x48;       // 0x48
    DaviString m_unk0x4c;       // 0x4c
    int m_unk0x50;              // 0x50: the number of wheels
    int m_unk0x54;              // 0x54
    bool m_unk0x58;             // 0x58
};

// Fills in the description of one wheel. The radius comes from the physics values of the vehicle; it is 0 when there are
// none under that name and 5.5 when the settings of the vehicle have no section "physics".
// Quirk of the original: the number goes up between the name of the wheel and the name of its material, so the two
// differ by one.
// Found by trying forms: the two rows of three floats are set with a function. Set one by one, the stores to 0x1c,
// 0x20 and 0x38 come too late. That each row is one member is STRONGLY SUPPORTED: 0x004c4b20 loads the three floats at
// 0x24 before it stores them, and 0x004bb510 sets the three at 0x3c through the address of the first.
// FUNCTION: KNIGHTRIDER 0x004c05f0
void CGOPhysicalVehicle::Unk0x004c05f0(
    CUnkWheelLevel* p_level, CPhysicalObjectTemplate* p_wheel, int p_number, void* p_handler)
{
    DaviString name = DaviString::Format("wheel%d", g_unk0x0065ad5c++);
    DaviString material;
    material = DaviString::Format("Mat_Vehicle%sWheel%d", m_owner->m_name.Text(), g_unk0x0065ad5c);
    p_wheel->m_material = p_level->Physics()->Unk0x004d1010(material, 1.0f, 0.1f);
    p_wheel->m_unk0x60 = true;
    DaviString physics;
    if (Unk0x004c0d40(m_unk0x4c, m_unk0x54, physics)) {
        p_wheel->m_radius = CUnkPhysicsSets::Get()->Value(physics, m_unk0x54, g_unk0x0065ac30, g_unk0x0065ac88);
    }
    else {
        p_wheel->m_radius = 5.5f;
    }
    p_wheel->m_unk0x1c = 150.0f;
    p_wheel->m_unk0x20 = 1;
    p_wheel->m_unk0x24.Set(0.35f, 0.35f, 0.35f);
    p_wheel->m_unk0x38 = 0.05f;
    p_wheel->m_unk0x3c.Set(0.6f, 0.6f, 0.6f);
    p_wheel->m_unk0x10 = 0;
    p_wheel->m_owner = 0;
    p_wheel->m_unk0xa8 = true;
    p_wheel->m_handler = p_handler;
    p_wheel->m_label = name;
    p_wheel->m_name.Unk0x00464580(p_wheel->m_label.Text());
    reinterpret_cast<CUnkNumberedTemplate*>(p_wheel)->Unk0x004cc4d0(p_number);
    p_wheel->m_turn = m_template->m_turn;
}

// Sets up the four wheels of a vehicle, or the first and the third for one with two wheels, and puts the points of the
// wheels in the description. With four wheels the signs of x and y choose the place of a point, with two only that of y.
// Quirk of the original: with two wheels, descriptions 0 and 2 are filled, but the points go to places 0 and 1.
// FUNCTION: KNIGHTRIDER 0x004c0900
void CGOPhysicalVehicle::Unk0x004c0900(int p_unk0, int p_unk1, CUnkWheelLevel* p_level, int p_unk2, int p_unk3)
{
    if (m_unk0x50 == 4) {
        Unk0x004c05f0(p_level, &m_template->m_wheels[0], m_template->m_number | 2, 0);
        Unk0x004c05f0(p_level, &m_template->m_wheels[1], m_template->m_number | 2, 0);
        Unk0x004c05f0(p_level, &m_template->m_wheels[2], m_template->m_number | 2, 0);
        Unk0x004c05f0(p_level, &m_template->m_wheels[3], m_template->m_number | 2, 0);
    }
    else if (m_unk0x50 == 2) {
        Unk0x004c05f0(p_level, &m_template->m_wheels[0], m_template->m_number | 2, 0);
        Unk0x004c05f0(p_level, &m_template->m_wheels[2], m_template->m_number | 2, 0);
    }
    if (m_unk0x50 == 4) {
        for (int i = 0; i < 4; i++) {
            CUnkWheelPoint point = m_wheels[i];
            int place;
            if (point.m_x < 0.0f) {
                place = point.m_y < 0.0f ? 2 : 0;
            }
            else {
                place = point.m_y < 0.0f ? 3 : 1;
            }
            m_template->m_places[place] = point;
        }
    }
    else if (m_unk0x50 == 2) {
        for (int i = 0; i < m_unk0x50; i++) {
            CUnkWheelPoint point = m_wheels[i];
            m_template->m_places[point.m_y < 0.0f ? 1 : 0] = point;
        }
    }
}
