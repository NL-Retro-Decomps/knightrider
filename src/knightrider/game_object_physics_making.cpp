// Filling in what the physics needs to make an object, from the section "Physics" of its file. The names of the settings are
// the program's, and so are CDaviGameObjectPhysics, CPhysicalObjectTemplate, CPhysicalWorldManager, CPhysicalMaterial and
// CDaviGameLevelMaterialHandler (from its RTTI); the other names are ours.

#include "davi_array.h"
#include "davi_setting.h"
#include "game_object_physics.h"

#include <string.h>

// GLOBAL: KNIGHTRIDER 0x0065ad40
int g_unk0x0065ad40; // the number of descriptions that were filled in

// GLOBAL: KNIGHTRIDER 0x0065ad48
int g_unk0x0065ad48; // how often there was no solid with the name yet (a ball, which gets none, counts too)

// GLOBAL: KNIGHTRIDER 0x0065ad4c
int g_unk0x0065ad4c; // how many of those have more than 50 corners

// GLOBAL: KNIGHTRIDER 0x0065ad50
int g_unk0x0065ad50; // how often a solid was there already

extern const char* g_unk0x0063b088; // "DefaultMaterial", game_level_materials_reading.cpp

// GLOBAL: KNIGHTRIDER 0x0063b0ac
const char* g_unk0x0063b0ac = "rails";

// GLOBAL: KNIGHTRIDER 0x0063b0b0
const char* g_unk0x0063b0b0 = "debris";

// The functions of ini_file.cpp that this file uses. ini_file.h is not used: it would put the constructor of the row of
// shapes below in place, where the original calls it.
struct IniSection {
    bool GetBool(const char* p_key, bool p_default) const;
    float GetFloat(const char* p_key, float p_default) const;
    DaviString ReadString(const char* p_key, const char* p_default) const;
};

class CDaviIniFile {
public:
    IniSection* FindSection(const char* p_name) const;
};

class CUnk0x004dd880 {
public:
    float Unk0x004dd880(int p_unk); // small_families.cpp: one of the numbers of a setting
};

class CUnk0x004d0f80 {
public:
    void* Unk0x004d0f80(const DaviString& p_name); // name_lookups.cpp: the material with this name
};

// As far as this file uses it; game_level_materials_reading.cpp has the class.
class CDaviGameLevelMaterialHandler {
public:
    void* Find(const DaviString& p_name) const
    {
        void* material = m_shelf->Unk0x004d0f80(p_name);
        if (!material) {
            material = m_shelf->Unk0x004d0f80(g_unk0x0063b088);
        }
        return material;
    }

    char m_unk0x00[0x08];
    CUnk0x004d0f80* m_shelf; // 0x08
};

struct CUnkPointXyz {
    CUnkPointXyz(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
};

struct CUnkTriple3;
class CUnkSurfaceOwner;

// physical_world_shapes.cpp
class CPhysicalWorldManager {
public:
    void* Unk0x004d09e0(const DaviString& p_name); // name_lookups.cpp: the solid with this name
    CUnkSurfaceOwner* Unk0x004d0a70(const DaviString& p_name, int p_kind, CUnkPointXyz p_size, CUnkPointXyz p_first);
    int Unk0x004d0cc0(const DaviString& p_name, int p_count, const CUnkTriple3* p_points);
};

struct CUnkWheelLevel {
    CPhysicalWorldManager* Physics() const { return m_physics; }

    char m_unk0x00[0x40];
    CPhysicalWorldManager* m_physics;           // 0x40
    CDaviGameLevelMaterialHandler* m_materials; // 0x44
};

struct CUnkVector3 {
    float m_x;
    float m_y;
    float m_z;
};

// A named solid; physvehicle_solids.cpp has the class.
class CUnkShapeHolder {
public:
    void Unk0x004cb660(); // leaf_methods_three.cpp: begins to collect triangles
    void Unk0x004cb6b0(const CUnkVector3& p_first, const CUnkVector3& p_second, const CUnkVector3& p_third);
};

// The same by another name.
class CUnkSurfaceBuilder {
public:
    void Unk0x004cb850(); // surface_compile.cpp: makes the surface of them
};

// The constructor of a row that the linker kept (ini_statistics.cpp). Below it is a row of shapes: the type is borrowed, so
// that the call can be compared.
struct IniUse;
template <>
class DaviArray<IniUse*> {
public:
    DaviArray();
    ~DaviArray()
    {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    IniUse** m_items; // 0x00
    int m_count;      // 0x04
    int m_capacity;   // 0x08
};

class CUnkNamedTables {
public:
    void Unk0x004c52e0(int p_owner); // named_tables.cpp: empties it and keeps the node
};

class CUnkLazyLists {
public:
    void Unk0x004c56b0(int p_unk);  // shape_collecting.cpp: collects the shapes below a node
    void Unk0x004c5320(int p_item); // adds the corners of a shape
};

struct CUnkListedShape {
    void* Id() const { return m_unk0xe8; }

    char m_unk0x00[0xe8];
    void* m_unk0xe8;
};

// The shapes below a node and the corners of their triangles, collected when they are asked for. named_tables.cpp,
// shape_collecting.cpp and leaf_methods_three.cpp have parts of the class.
class CUnkNodeShapes {
public:
    CUnkNodeShapes(CUnkPhysicsNode* p_node)
    {
        reinterpret_cast<CUnkNamedTables*>(this)->Unk0x004c52e0(reinterpret_cast<int>(p_node));
    }

    void Collect()
    {
        if (!m_loaded) {
            reinterpret_cast<CUnkLazyLists*>(this)->Unk0x004c56b0(m_node);
            m_loaded = true;
        }
    }
    // LIKELY the same for two nodes with the same shapes: it is made of what the shapes have at 0xe8, as addresses.
    const DaviString& Name()
    {
        Collect();
        if (!m_name.Length()) {
            for (int i = 0; i < m_shapes.m_count; i++) {
                m_name += DaviString::Format("%p", reinterpret_cast<CUnkListedShape*>(m_shapes.m_items[i])->Id());
            }
        }
        return m_name;
    }
    const DaviArray<CUnkVector3>& Corners()
    {
        Collect();
        if (!m_corners.Count()) {
            for (int i = 0; i < m_shapes.m_count; i++) {
                reinterpret_cast<CUnkLazyLists*>(this)->Unk0x004c5320(reinterpret_cast<int>(m_shapes.m_items[i]));
            }
        }
        return m_corners;
    }

    int m_node;                       // 0x00
    DaviString m_name;                // 0x04
    DaviArray<CUnkVector3> m_corners; // 0x08
    DaviArray<IniUse*> m_shapes;      // 0x14
    bool m_loaded;                    // 0x20
};

class CUnkObjectName {
public:
    void Unk0x00464580(const char* p_name); // the engine's: frees the old text and keeps a copy of the new one

    char* m_text; // 0x00
};

class CUnkNumberedTemplate {
public:
    void Unk0x004cc4d0(int p_number); // physics_and_race_steps.cpp
};

struct CUnkListening;
typedef int (*CUnkPhysicsHandler)(void* p_event, const CUnkListening* p_listening);
int Unk0x004bbec0(void* p_event, const CUnkListening* p_listening); // these three are in tiny_calls2.cpp
int Unk0x004bbee0(void* p_event, const CUnkListening* p_listening);
int Unk0x004bbf00(void* p_event, const CUnkListening* p_listening);

// physical_vehicle_wheels.cpp says why this is the class.
class CPhysicalObjectTemplate {
public:
    void SetName(const DaviString& p_name)
    {
        m_label = p_name;
        m_name.Unk0x00464580(m_label.Text());
    }

    void* m_table;         // 0x00: of the virtual functions
    CUnkObjectName m_name; // 0x04
    char m_unk0x08[0x10 - 0x08];
    int m_unk0x10;
    int m_unk0x14;
    void* m_material; // 0x18
    float m_mass;     // 0x1c: "mass"
    int m_unk0x20;
    char m_unk0x24[0x38 - 0x24];
    float m_unk0x38;
    CUnkPhysicsVector m_unk0x3c;
    char m_unk0x48[0x58 - 0x48];
    DaviString m_label; // 0x58
    int m_number;       // 0x5c
    bool m_isBall;      // 0x60
    float m_radius;     // 0x64
    CUnkShapeHolder* m_shape; // 0x68
    char m_unk0x6c[0x78 - 0x6c];
    CUnkPhysicsTurn m_turn;    // 0x78
    CUnkPhysicsVector m_shift; // 0x9c: "MassCenterShift"
    bool m_collides;           // 0xa8: "CollisionEnabled"
    bool m_unk0xa9;            // 0xa9: false for the type "frozen"
    CUnkPhysicsHandler m_handler; // 0xac
    CDaviGameObject* m_owner;     // 0xb0
    CUnkPhysicsHandler m_unk0xb4;
    CUnkPhysicsHandler m_unk0xb8;
};

// Fills in the description in m_template and finds the solid, or makes it when there is none with its name. p_unk1 is the
// file of the object and p_unk3 is not used; p_unk4 is the number the description gets, with bit 2 set for an object
// that is not drivable and bit 4 for a solid one. An object of the type "floor" that is not drivable is of the material "rails", and any
// other one without a material of its own, except a floor, is of "debris". A material that is not found becomes
// "DefaultMaterial".
// The solid has the name in "TrackOptSkinID" with that in "feed" behind it, or else one made from the shapes below the node
// and "Geom". What is in "feed" says how it is made: "hull" from the corners, "box" from the radius of the node (LIKELY a
// radius: the box is twice as wide, and a ball gets it as it is), "triangles" from each three corners, and "ball" without
// a solid; any other text counts as "hull".
// Quirks of the original: "geometryname" and "ExcludeGeometry" are read, but not used here; 0x004c56b0 reads the second one
// itself.
// Found by trying: the second test of "missing" for the counters, the name of the shapes in a reference of its own, the
// manager through Physics() and the value at 0xe8 of a shape through Id().
// FUNCTION: KNIGHTRIDER 0x004bb510
void CDaviGameObjectPhysics::V04(CDaviGameObject* p_owner, int p_unk1, CUnkWheelLevel* p_level, int p_unk3, int p_unk4)
{
    CUnkPhysicsNode* node = p_owner->Node();
    IniSection* section = reinterpret_cast<CDaviIniFile*>(p_unk1)->FindSection("Physics");
    m_debug = section->GetBool("debug", m_debug);
    DaviString geometry = section->ReadString("geometryname", "");
    bool isBall = section->GetBool("isBall", false);
    bool collides = section->GetBool("CollisionEnabled", true);
    bool inPile = section->GetBool("isPartOfPile", false);
    float mass = section->GetFloat("mass", 10.0f);
    DaviString feed = section->ReadString("feed", "hull");
    DaviString type = section->ReadString("type", "none");
    bool drivable = section->GetBool("IsDrivable", true);
    bool solid = section->GetBool("IsSolid", false);
    CDaviSettingCategory* settings = reinterpret_cast<CDaviSettingCategory*>(section);
    DaviString materialName = settings->Unk0x004dca10("material", "")->Unk0x004dd850();
    DaviString skin = section->ReadString("TrackOptSkinID", "");
    section->GetBool("ExcludeGeometry", false);
    CUnkPhysicsVector shift;
    shift.m_x = 0.0f;
    shift.m_y = 0.0f;
    shift.m_z = 0.0f;
    CDaviSettingInfo* shiftSetting = settings->Unk0x004dca10("MassCenterShift", "0,0,0");
    if (shiftSetting->Unk0x004dd910() == 3) {
        shift.m_x = reinterpret_cast<CUnk0x004dd880*>(shiftSetting)->Unk0x004dd880(0);
        shift.m_y = reinterpret_cast<CUnk0x004dd880*>(shiftSetting)->Unk0x004dd880(1);
        shift.m_z = reinterpret_cast<CUnk0x004dd880*>(shiftSetting)->Unk0x004dd880(2);
    }
    if (skin.Length()) {
        skin += feed;
    }
    float radius = node->m_radius;
    bool isFloor = strcmpi(type.Text(), "floor") == 0;
    bool moves = strcmpi(type.Text(), "frozen") != 0;
    if (!drivable) {
        p_unk4 |= 2;
    }
    if (solid) {
        p_unk4 |= 4;
    }
    void* material = 0;
    if (p_level->m_materials) {
        bool rails = isFloor && !drivable;
        bool debris = materialName.Length() == 0 && !isFloor;
        if (rails) {
            material = p_level->m_materials->Find(g_unk0x0063b0ac);
        }
        else if (debris) {
            material = p_level->m_materials->Find(g_unk0x0063b0b0);
        }
        else {
            material = p_level->m_materials->Find(materialName);
        }
    }
    CUnkNodeShapes shapes(node);
    if (skin.Length()) {
        geometry = skin;
    }
    else {
        const DaviString& name = shapes.Name();
        geometry = name + DaviString("Geom");
    }
    m_shape = static_cast<CUnkShapeHolder*>(p_level->Physics()->Unk0x004d09e0(geometry));
    bool missing = m_shape == 0;
    int corners = 0;
    if (missing) {
        int kind = 1;
        if (strcmpi(feed.Text(), "hull") == 0) {
            kind = 1;
        }
        else if (strcmpi(feed.Text(), "box") == 0) {
            kind = 0;
        }
        else if (strcmpi(feed.Text(), "triangles") == 0) {
            kind = 3;
        }
        else if (strcmpi(feed.Text(), "ball") == 0) {
            kind = 2;
        }
        CUnkPointXyz size(radius + radius, radius + radius, radius + radius);
        switch (kind) {
        case 1: {
            const DaviArray<CUnkVector3>& row = shapes.Corners();
            m_shape = reinterpret_cast<CUnkShapeHolder*>(p_level->Physics()->Unk0x004d0cc0(
                geometry, row.Count(), reinterpret_cast<const CUnkTriple3*>(&row[0])));
            corners = row.Count();
            break;
        }
        case 0:
            m_shape = reinterpret_cast<CUnkShapeHolder*>(
                p_level->Physics()->Unk0x004d0a70(geometry, 0, size, CUnkPointXyz(1.0f, 1.0f, 1.0f)));
            break;
        case 3: {
            const DaviArray<CUnkVector3>& row = shapes.Corners();
            m_shape = reinterpret_cast<CUnkShapeHolder*>(p_level->Physics()->Unk0x004d0a70(
                geometry, 4, CUnkPointXyz(1.0f, 1.0f, 1.0f), CUnkPointXyz(1.0f, 1.0f, 1.0f)));
            m_shape->Unk0x004cb660();
            for (int i = 0; i < row.Count() / 3; i++) {
                m_shape->Unk0x004cb6b0(row[i * 3], row[i * 3 + 1], row[i * 3 + 2]);
            }
            reinterpret_cast<CUnkSurfaceBuilder*>(m_shape)->Unk0x004cb850();
            corners = row.Count();
            break;
        }
        case 2:
            m_shape = 0;
            isBall = true;
            break;
        }
    }
    if (missing) {
        g_unk0x0065ad48++;
        g_unk0x0065ad4c += corners > g_unk0x00612cb8;
    }
    else {
        g_unk0x0065ad50++;
    }
    DaviString label = DaviString::Format("%sTemplate", Unk0x0048dda0(m_owner->Node()).Text());
    m_template->SetName(label);
    m_template->m_owner = m_owner;
    m_template->m_mass = mass;
    m_template->m_material = material;
    m_template->m_shape = m_shape;
    m_template->m_isBall = isBall;
    m_template->m_radius = radius;
    m_template->m_turn = m_owner->Node()->m_turn;
    m_template->m_unk0x20 = 1;
    m_template->m_shift = shift;
    m_template->m_unk0x38 = 0.05f;
    m_template->m_unk0x3c.Set(0.6f, 0.6f, 0.6f);
    m_template->m_unk0xa9 = moves;
    m_template->m_unk0x10 = isFloor ? 1 : 0;
    m_template->m_unk0x14 = inPile ? 1 : 0;
    m_template->m_collides = collides;
    m_template->m_handler = Unk0x004bbec0;
    reinterpret_cast<CUnkNumberedTemplate*>(m_template)->Unk0x004cc4d0(p_unk4);
    m_template->m_unk0xb4 = Unk0x004bbee0;
    m_template->m_unk0xb8 = Unk0x004bbf00;
    g_unk0x0065ad40++;
}
