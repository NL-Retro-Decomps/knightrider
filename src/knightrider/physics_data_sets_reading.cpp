// Reading the physics values of all kinds of vehicles and of their upgrades. CPhysicalVehicleTemplate is the game's name
// (from its RTTI), the others are ours.

#include "physics_data_sets.h"

#include "davi_setting.h"
#include "ini_file.h"

extern DaviString g_unk0x0065ac54; // "metaphysics.ini"; all of these are in static_names_merged.cpp
extern DaviString g_unk0x0065ac84; // "VEHICLES"
extern DaviString g_unk0x0065ab44; // "count"
extern DaviString g_unk0x0065ac4c; // "upgrade"
extern DaviString g_unk0x0065acb0; // "numupgrades"

int Unk0x00484500(); // trivial_methods.cpp: the application

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // the path of a file
};

// The set, by the name that its constructor has in leaf_methods_three.cpp.
class CUnkPhysicsLog {
public:
    CUnkPhysicsLog(const DaviString& p_name); // 0x004c25d0

    char m_unk0x00[0x128];
};

class CDaviMenuAnimationRef;
CDaviMenuAnimationRef** CopyPointers(CDaviMenuAnimationRef** p_from, CDaviMenuAnimationRef** p_end,
                                     CDaviMenuAnimationRef** p_to); // 0x0060a2f0, davi_menu_animation.cpp

// Written out, so that it calls the copying that the linker kept.
inline void CUnkPhysicsSets::Add(CUnkPhysicsSet* const& p_set)
{
    int extra = 1;
    if (m_sets.m_count + 1 > m_sets.m_capacity) {
        int capacity = m_sets.m_count + (m_sets.m_count > extra ? m_sets.m_count : extra);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        CUnkPhysicsSet** items = static_cast<CUnkPhysicsSet**>(operator new(capacity * sizeof(CUnkPhysicsSet*)));
        CopyPointers(reinterpret_cast<CDaviMenuAnimationRef**>(m_sets.m_items),
                     reinterpret_cast<CDaviMenuAnimationRef**>(m_sets.m_items + m_sets.m_count),
                     reinterpret_cast<CDaviMenuAnimationRef**>(items));
        operator delete(m_sets.m_items);
        m_sets.m_items = items;
        m_sets.m_capacity = capacity;
    }
    new (m_sets.m_items + m_sets.m_count) CUnkPhysicsSet*(p_set);
    m_sets.m_count++;
}

// The same object, by the name of vehicle_templates_making.cpp.
class CUnkVehicleTemplates {
public:
    bool Unk0x004c4730();
};

#pragma auto_inline(off)
// Reads one table of values from a file.
// STUB: KNIGHTRIDER 0x004c29c0
CUnkValueTable* CUnkPhysicsSet::Unk0x004c29c0(const DaviString& p_path)
{
    return 0;
}
#pragma auto_inline(on)

// Reads the upgrades of one kind of vehicle: its section says how many there are and which file each one has.
// Quirk of the original: it makes the name of the log a last time for each file, and does nothing with it.
// FUNCTION: KNIGHTRIDER 0x004c26a0
bool CUnkPhysicsSet::Unk0x004c26a0(const DaviString& p_name, CDaviIniFile* p_file)
{
    CDaviSettingCategory* section = reinterpret_cast<CDaviSettingCategory*>(p_file->FindSection(p_name.Text()));
    m_upgrades = section->Unk0x004dca10(g_unk0x0065acb0.Text(), "0")->Unk0x004dd850().ToInt();
    DaviString key;
    DaviString file;
    DaviString path;
    for (int i = 0; i < m_upgrades; i++) {
        key = DaviString::Format("%s%d", g_unk0x0065ac4c.Text(), i);
        file = section->Unk0x004dca10(key.Text(), "")->Unk0x004dd850();
        path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(file, "Vehicle");
        DaviString line = DaviString::Format(">>CPhysicsDataSet::ReadUpgradeDataFromFile: %s", path.Text());
        m_log.SetPath(DaviString::Format("PhysicsDebug\\%s_out.txt", m_name.Text()));
        m_log.Write(line);
        DaviString unused = DaviString::Format("PhysicsDebug\\%s_out.txt", m_name.Text());
        CUnkValueTable* table = Unk0x004c29c0(path);
        m_tables.Append(table);
    }
    reinterpret_cast<CUnkVehicleTemplates*>(this)->Unk0x004c4730();
    return true;
}

// Reads the sets of all vehicles that metaphysics.ini names; a name that is there already is left out.
// Quirk of the original: the copy of the name of the file is not used.
// FUNCTION: KNIGHTRIDER 0x004c48b0
bool CUnkPhysicsSets::Unk0x004c48b0()
{
    DaviString unused = g_unk0x0065ac54;
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(g_unk0x0065ac54, "vehicle");
    CDaviIniFile* file = CDaviIniFileSystem::Default()->Open(path);
    CDaviSettingCategory* section =
        reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210(g_unk0x0065ac84.Text());
    int count = section->Unk0x004dca10(g_unk0x0065ab44.Text(), "0")->Unk0x004dd850().ToInt();
    DaviString name;
    for (int i = 0; i < count; i++) {
        name = section->Unk0x004dca10(DaviString::Format("%d", i).Text(), "0")->Unk0x004dd850();
        if (Find(name) == -1) {
            CUnkPhysicsSet* set = reinterpret_cast<CUnkPhysicsSet*>(new CUnkPhysicsLog(name));
            set->Unk0x004c26a0(name, file);
            Add(set);
        }
    }
    return true;
}
