// Making the physics of a level: the manager itself, and then the world of the engine with its materials.
// CPhysicalWorldManager, IVP_Universe_Manager, CCommonCreator, CBaseCreator, CMapObject, CRealObject, CPhysicalVehicle,
// CPhysicalObject and CPhysicalCollisionFilter are the game's names (from its RTTI), the other names are ours.

#include "davi_sorted_array.h"
#include "davi_string.h"

#include <string.h>

struct IniUse;
struct IniEntry;
struct IniSection;
class CDaviIniFile;

// The steps of the rows of pointers that the linker kept, under the names that they have there. The classes are
// specialized as a whole, so that they stay calls.
template <>
class DaviArray<IniUse*> {
public:
    DaviArray(); // 0x004a8570, ini_statistics.cpp

    IniUse** m_items; // 0x00
    int m_count;      // 0x04
    int m_capacity;   // 0x08
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // 0x0052ef10, ini_file.cpp
};

template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity); // 0x0043bd00, ini_file.cpp
};

template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item); // 0x00517fb0, row_appends.cpp
};

// What makes objects of one class, known by a name.
template <class B>
class CBaseCreator {
public:
    CBaseCreator() : m_name("CBase") {}
    virtual B* Make() = 0;
    void SetName(const DaviString& p_name) { m_name = p_name; }

    DaviString m_name; // 0x04
};

// The functions that make the objects are in small_methods2.cpp, as functions without a class.
template <class B, class D>
class CCommonCreator : public CBaseCreator<B> {
public:
    virtual B* Make(); // declaration only
};

class CPhysicalObject;
class CMapObject;
class CRealObject;
class CPhysicalVehicle;

// VTABLE: KNIGHTRIDER 0x00613794
// class CCommonCreator<CPhysicalObject, class CMapObject>

// VTABLE: KNIGHTRIDER 0x0061378c
// class CCommonCreator<CPhysicalObject, class CRealObject>

// VTABLE: KNIGHTRIDER 0x00613784
// class CCommonCreator<CPhysicalObject, class CPhysicalVehicle>

typedef CBaseCreator<CPhysicalObject> CUnkObjectCreator;

// The row of creators.
class CUnkCreatorRow {
public:
    void Add(CUnkObjectCreator* const& p_creator)
    {
        reinterpret_cast<DaviArray<CDaviIniFile*>*>(this)->Add(reinterpret_cast<CDaviIniFile* const&>(p_creator));
    }
    void Append(CUnkObjectCreator* const& p_creator)
    {
        MakeRoom(1);
        new (m_row.m_items + m_row.m_count) CUnkObjectCreator*(p_creator);
        m_row.m_count++;
    }
    void MakeRoom(int p_count)
    {
        if (m_row.m_count + p_count > m_row.m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_row.m_count + p_count));
        }
    }

    DaviArray<IniUse*> m_row; // 0x00
};

// The rows of the objects and of their creators; physical_destructors.cpp has the destructor.
// Found by trying: with Has, AddInPlace and Add in the manager, 0x004d0560 keeps the address of the row of creators in a
// register.
struct CUnkWorldRows {
    bool Has(const DaviString& p_name) const
    {
        int count = m_creators.m_row.m_count;
        for (int i = 0; i < count; i++) {
            if (strcmpi(reinterpret_cast<CUnkObjectCreator*>(m_creators.m_row.m_items[i])->m_name.Text(),
                        p_name.Text()) == 0) {
                return true;
            }
        }
        return false;
    }
    // Quirk of the original: it looks for a creator with the same name, but adds the new one whether it finds one or not.
    // The first creator is added in place, the others with the function of row_appends.cpp.
    void AddInPlace(CUnkObjectCreator* p_creator)
    {
        Has(p_creator->m_name);
        m_creators.Append(p_creator);
    }
    void Add(CUnkObjectCreator* p_creator)
    {
        Has(p_creator->m_name);
        m_creators.Add(p_creator);
    }

    DaviArray<void*> m_items;  // 0x00
    CUnkCreatorRow m_creators; // 0x0c
};

struct CUnkNamedRow;
struct CUnkLaterNamedRow;
int Unk0x004d0410(const CUnkNamedRow* p_left, const CUnkNamedRow* p_right);      // frame_steps_and_comparisons.cpp
int Unk0x004d0430(const CUnkLaterNamedRow* p_left, const CUnkNamedRow* p_right); // frame_steps_and_comparisons.cpp

typedef DaviSortedArray<void*, DaviString> CUnkWorldNames;

// Four numbers of the engine, which sets them to 1, 1, 1000000 and 10. STRONGLY SUPPORTED that they are the first member
// of the manager and not part of IVP_Universe_Manager: 0x004d02d9 stores the table of IVP_Universe_Manager before the
// call that sets them (0x004d02e1).
class CUnkWorldSizes {
public:
    CUnkWorldSizes();

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0044ea50
// CUnkWorldSizes::CUnkWorldSizes

CUnkWorldSizes::CUnkWorldSizes()
{
}
#pragma auto_inline(on)

// A direction for the engine.
struct CUnkPoint3 {
    float x;
    float y;
    float z;
    float w;
};

// The world of the engine, by the name of leaf_methods_three.cpp.
class CUnkPointSink {
public:
    void Unk0x00458810(CUnkPoint3* p_point); // the engine's: sets the pull of the earth
};

class CPhysicalWorldManager;

class IVP_Collision_Filter {
public:
    virtual ~IVP_Collision_Filter();
};

class CPhysicalCollisionFilter : public IVP_Collision_Filter {
public:
    CPhysicalCollisionFilter(void* p_owner); // deleting_destructors3.cpp
    virtual ~CPhysicalCollisionFilter();

    void* m_owner; // 0x04
};

// What the engine needs to make a world.
class CUnkWorldTemplate {
public:
    CUnkWorldTemplate();

    int m_unk0x00[4];
    CPhysicalCollisionFilter* m_filter; // 0x10
    CPhysicalWorldManager* m_manager;   // 0x14
    int m_unk0x18[6];
};

// The one object of the engine that makes the worlds.
class CUnkWorldMaker {
public:
    static CUnkWorldMaker* Unk0x00458c70();
    CUnkPointSink* Unk0x00458ba0(CUnkWorldTemplate* p_template, const char* p_name, unsigned int p_number);
};

void Unk0x00459200(float p_value); // the engine's

// Functions of the engine, without their code: only their names are needed, so that the calls pair.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00458810
// CUnkPointSink::Unk0x00458810

void CUnkPointSink::Unk0x00458810(CUnkPoint3* p_point)
{
}

// LIBRARY: KNIGHTRIDER 0x00458ba0
// CUnkWorldMaker::Unk0x00458ba0

CUnkPointSink* CUnkWorldMaker::Unk0x00458ba0(CUnkWorldTemplate* p_template, const char* p_name, unsigned int p_number)
{
    return 0;
}

// LIBRARY: KNIGHTRIDER 0x00458c70
// CUnkWorldMaker::Unk0x00458c70

CUnkWorldMaker* CUnkWorldMaker::Unk0x00458c70()
{
    return 0;
}

// LIBRARY: KNIGHTRIDER 0x00459200
// Unk0x00459200

void Unk0x00459200(float p_value)
{
}

// LIBRARY: KNIGHTRIDER 0x00466680
// CUnkWorldTemplate::CUnkWorldTemplate

CUnkWorldTemplate::CUnkWorldTemplate()
{
}
#pragma auto_inline(on)

// The manager itself, by the names that two of its functions have in other files. CONFIRMED that both are the manager:
// 0x004d0560 calls them with its own object.
class CUnk0x004d0970 {
public:
    void Unk0x004d0970(int p_unk); // small_methods.cpp
};

class CPhysicalMaterial;

class CUnkMaterialShelf {
public:
    // batched_deleting_destructors.cpp
    CPhysicalMaterial* Unk0x004d1010(const DaviString& p_name, float p_friction, float p_elasticity);
};

// Two rows; timed_states_and_lists.cpp and named_prototypes.cpp have functions of it. LIKELY the kinds of forces.
class CUnkTwoRows {
public:
    CUnkTwoRows(); // tiny_forwards.cpp

    int m_first[3];  // 0x00
    int m_second[3]; // 0x0c
};

extern float g_unk0x0063d6f4; // the scale of the engine

// The functions of the first three slots are empty and shared with other classes: 0x0056b6b0 and 0x004b9a60, twice.
// VTABLE: KNIGHTRIDER 0x0061379c
class IVP_Universe_Manager {
public:
    virtual void V00() {}
    virtual void V04(int p_unused) {}
    virtual void V08(int p_unused) {}
    virtual void* V0c() { return 0; } // 0x004b9ac0
};

// physical_destructors.cpp has the destructor and the table.
class CPhysicalWorldManager : public IVP_Universe_Manager {
public:
    CPhysicalWorldManager();
    virtual void* V0c(); // 0x004d09d0, trivial_methods.cpp
    virtual ~CPhysicalWorldManager();

    void Unk0x004d0560(float p_scale);

    CUnkWorldSizes m_sizes;                                        // 0x04
    CUnkPointSink* m_sink;                                         // 0x14
    CUnkWorldRows m_rows;                                          // 0x18
    CCommonCreator<CPhysicalObject, CMapObject> m_first;           // 0x30
    CCommonCreator<CPhysicalObject, CRealObject> m_middle;         // 0x38
    CCommonCreator<CPhysicalObject, CPhysicalVehicle> m_last;      // 0x40
    CUnkWorldNames m_shapes;                                       // 0x48
    CUnkWorldNames m_materials;                                    // 0x60
    DaviArray<int> m_unk0x78;                                      // 0x78
    float m_time;                                                  // 0x84
    float m_step;                                                  // 0x88
    bool m_busy;                                                   // 0x8c
    bool m_unk0x8d;                                                // 0x8d
    float m_unk0x90;                                               // 0x90
    CUnkTwoRows* m_unk0x94;                                        // 0x94
    int m_steps;                                                   // 0x98
};

// Quirk of the original: only the first of the three creators gets its name here; 0x004d0560 names all three.
// FUNCTION: KNIGHTRIDER 0x004d02d0
CPhysicalWorldManager::CPhysicalWorldManager()
    : m_shapes(reinterpret_cast<CUnkWorldNames::Compare>(Unk0x004d0410)),
      m_materials(reinterpret_cast<CUnkWorldNames::Compare>(Unk0x004d0430))
{
    m_steps = 1;
    m_busy = false;
    m_unk0x8d = false;
    m_time = 0.0f;
    m_step = 0.0f;
    g_unk0x0063d6f4 = 0.1f;
    m_unk0x90 = 0.02f;
    m_first.SetName("MapObject");
    m_sizes.m_unk0x00 = 1;
    m_sizes.m_unk0x04 = 100;
    m_sink = 0;
    m_unk0x94 = new CUnkTwoRows;
}

// Names the three creators and keeps them, lets the engine make the world and adds the six materials that the game always
// has. The pull of the earth is 9.81 along the y axis here; game_level_constructor.cpp sets another one right after.
// FUNCTION: KNIGHTRIDER 0x004d0560
void CPhysicalWorldManager::Unk0x004d0560(float p_scale)
{
    m_first.SetName("MapObject");
    m_middle.SetName("RealObject");
    m_last.SetName("VehicleObject");
    m_rows.AddInPlace(&m_first);
    m_rows.Add(&m_middle);
    m_rows.Add(&m_last);

    CUnkWorldMaker* maker = CUnkWorldMaker::Unk0x00458c70();
    CUnkWorldTemplate settings;
    // The 1 is no owner. What it means is not known; deleting_destructors3.cpp declares the parameter as a pointer.
    settings.m_filter = new CPhysicalCollisionFilter(reinterpret_cast<void*>(1));
    settings.m_manager = this;
    m_sink = maker->Unk0x00458ba0(&settings, "davilex", 0xc33f8727);
    CUnkPoint3 pull;
    pull.x = 0.0f;
    pull.y = 9.81f;
    pull.z = 0.0f;
    m_sink->Unk0x00458810(&pull);
    Unk0x00459200(m_unk0x90);
    // It takes a float (CONFIRMED: 0x004583d0, to which it hands it on, divides 1.0 by it), but small_methods.cpp declares
    // an int. The cast keeps the bits.
    reinterpret_cast<CUnk0x004d0970*>(this)->Unk0x004d0970(reinterpret_cast<int&>(p_scale));

    CUnkMaterialShelf* shelf = reinterpret_cast<CUnkMaterialShelf*>(this);
    shelf->Unk0x004d1010("Rubber", 0.95f, 0.9f);
    shelf->Unk0x004d1010("Steel", 0.7f, 0.75f);
    shelf->Unk0x004d1010("Stone", 0.5f, 0.6f);
    shelf->Unk0x004d1010("Wood", 0.4f, 0.4f);
    shelf->Unk0x004d1010("Glas", 0.2f, 0.95f);
    shelf->Unk0x004d1010("Plastic", 0.1f, 0.4f);
}
