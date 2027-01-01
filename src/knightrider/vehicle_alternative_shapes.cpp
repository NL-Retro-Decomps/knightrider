// The other shapes that a vehicle can have in the physics of the level. CVehicle, CGOPhysicalVehicle, CPhysicalVehicle and
// CPhysicalWorldManager are the game's names (from its RTTI), the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"

#include <string.h>

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

struct IniEntry;
struct IniSection;

// The rows grow with the functions that the linker kept for the rows of an ini file. The classes are specialized as a
// whole, so that those stay calls.
template <class T>
class DaviArray;

template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity); // 0x0043bd00
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // 0x0052ef10
};

// As ini_file.h has them: that file would bring the bodies of the rows.
class CDaviIniFile : public CDaviRC {
public:
    virtual ~CDaviIniFile();

    IniSection* FindSection(const char* p_name) const;
};

class CDaviIniFileSystem {
public:
    CDaviIniFileSystem();

    CDaviIniFile* Open(const DaviString& p_name);

    static CDaviIniFileSystem* Default()
    {
        if (!s_default) {
            s_default = new CDaviIniFileSystem;
        }
        return s_default;
    }

private:
    static CDaviIniFileSystem* s_default;

    char m_unk0x00[0x2c];
};

// A node of a scene.
class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();

    void Release()
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    int m_refCount; // 0x04
};

class NiNode;

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050

    NiNode* m_object;
};

struct CUnkPart {
    CUnkPart() : m_object(0) {}
    ~CUnkPart()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkOwnCounted* m_object;
};

class CUnkKindObject;
bool Unk0x0048e130(const DaviString& p_path, CDaviRCPtr<CUnkKindObject> p_parent, const DaviString& p_name,
    CDaviRCPtr<CUnkKindObject>& p_part); // named_part_attaching.cpp
typedef bool (*CUnkPartLoad)(
    const DaviString& p_path, CDaviRCPtr<NiNode> p_parent, const DaviString& p_name, CUnkPart& p_part);

// The row of davi_array.h, of numbers.
struct CUnkNumberRow {
    ~CUnkNumberRow()
    {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    int* m_items;   // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// The triangles below a node, as in shadow_skin_point_collecting.cpp.
class CUnkNamedTables {
public:
    CUnkNamedTables(int p_owner); // named_tables.cpp

    int m_owner;             // 0x00
    DaviString m_name;       // 0x04
    CUnkNumberRow m_first;   // 0x08
    CUnkNumberRow m_second;  // 0x14
    bool m_dirty;            // 0x20
};

class CUnkLazyLists {
public:
    void* Unk0x004c5660(); // leaf_methods_three.cpp
};

struct CUnkTriple3;

struct CUnkPointRow {
    const CUnkTriple3* m_items; // 0x00
    int m_count;                // 0x04

    // Found by trying: a call for the count alone gives the order of the original.
    int Count() const { return m_count; }
};

// LIKELY this class: the object at 0x40 of the level.
class CPhysicalWorldManager {
public:
    // Makes a solid around the points and gives it.
    int Unk0x004d0cc0(const DaviString& p_name, int p_count, const CUnkTriple3* p_points);
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

// The level, as far as it is used here. level_object_adding.cpp has its function.
class CUnkLevelObjects {
public:
    char m_unk0x00[0x40];
    CPhysicalWorldManager* m_physics; // 0x40
};

// The same as in vehicle_wheel_objects.cpp.
struct CUnkMakeContext {
    int m_unk0x00[2];
    CUnk0x004844c0* m_application; // 0x08
    CUnkLevelObjects* m_level;     // 0x0c

    CUnk0x004844c0* Application() const { return m_application; }
    CUnkLevelObjects* Level() const { return m_level; }
};

struct CUnkVehicleDescription {
    char m_unk0x00[0x0c];
    DaviString m_name; // 0x0c
    char m_unk0x10[0x54 - 0x10];
    int m_number; // 0x54
};

// A row of skins. The first add uses the functions that the linker kept for the rows of an ini file, the other one has
// them in place.
class CUnkSkinRow {
public:
    void Add(const int& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) int(p_item);
        m_count++;
    }

    __forceinline int NextCapacity() const
    {
        int capacity = m_count + (1 < m_count ? m_count : 1);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }
    __forceinline void Reserve(int p_capacity)
    {
        int* items = (int*) operator new(p_capacity * sizeof(int));
        int* to = items;
        int* end = m_items + m_count;
        for (int* from = m_items; from != end; from++) {
            new (to) int(*from);
            to++;
        }
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }
    __forceinline void Append(const int& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity());
        }
        new (m_items + m_count) int(p_item);
        m_count++;
    }

    int* m_items;   // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CPhysicalVehicle {
public:
    int m_unk0x00[2];
    int m_skin; // 0x08: LIKELY the solid of the vehicle, for it goes into one row with those that 0x004d0cc0 makes
};

// What 0x0050fc20 makes for the vehicle.
class CGOPhysicalVehicle {
public:
    char m_unk0x00[0x14];
    CPhysicalVehicle* m_body; // 0x14: type LIKELY, as in gop_physical_vehicle.cpp
};

class CVehicle {
public:
    void Unk0x0050ff20(CUnkVehicleDescription* p_description, CUnkMakeContext* p_context, const DaviString& p_name);

    char m_unk0x000[0xc4];
    CGOPhysicalVehicle* m_physics; // 0xc4
    char m_unk0x0c8[0x288 - 0xc8];
    CUnkSkinRow m_skins; // 0x288
};

// Slot 0x74 of the vtable of CVehicle (0x00615270).
// Keeps the skin that the vehicle has, and then adds one for each file that the section "physics" of its settings names, until
// a name is missing or "None". A file that does not load is passed over. A skin is a solid around the points of the file; the
// word comes from the name that it gets ("%sSkin%d"). The original asks every file for the part "Car_Humvee", whatever the
// vehicle is.
// FUNCTION: KNIGHTRIDER 0x0050ff20
void CVehicle::Unk0x0050ff20(
    CUnkVehicleDescription* p_description, CUnkMakeContext* p_context, const DaviString& p_name)
{
    char sectionName[] = "physics";
    CUnkPart part;
    CDaviIniFileSystem* system = CDaviIniFileSystem::Default();
    DaviString fileName = DaviString::Format("%s_%d.ini", p_description->m_name.Text(), p_description->m_number);
    CDaviIniFile* file = system->Open(p_context->Application()->Unk0x004844c0(fileName, "vehicle"));
    CDaviSettingCategory* section = reinterpret_cast<CDaviSettingCategory*>(file->FindSection(sectionName));
    DaviString path;
    DaviString key;
    bool found = true;
    int i = 0;
    if (!section) {
        return;
    }
    int skin = m_physics->m_body->m_skin;
    m_skins.Add(skin);
    do {
        key = DaviString::Format("PhysicsAltNifFilename%d", i);
        path = section->Unk0x004dca10(key.Text(), "None")->Unk0x004dd850();
        if (!_strcmpi(path.Text(), "None")) {
            found = false;
        }
        else {
            path = p_context->Application()->Unk0x004844c0(path, "vehicle");
            bool loaded = reinterpret_cast<CUnkPartLoad>(Unk0x0048e130)(path, (NiNode*) 0, "Car_Humvee", part);
            if (loaded == true) {
                CUnkNamedTables tables(reinterpret_cast<int>(part.m_object));
                CUnkPointRow* points =
                    static_cast<CUnkPointRow*>(reinterpret_cast<CUnkLazyLists*>(&tables)->Unk0x004c5660());
                DaviString name = DaviString::Format("%sSkin%d", p_name.Text(), i);
                m_skins.Append(p_context->Level()->m_physics->Unk0x004d0cc0(name, points->Count(), points->m_items));
            }
        }
        i++;
    } while (found == true);
}
