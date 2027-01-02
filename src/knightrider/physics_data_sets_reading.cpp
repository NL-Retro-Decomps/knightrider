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

// The groups of values, each followed by its keys.
extern DaviString g_unk0x0065ac1c; // "GENERAL"
extern DaviString g_unk0x0065aca0; // "Mass"
extern DaviString g_unk0x0065ac68; // "CenterMassX"
extern DaviString g_unk0x0065ac6c; // "CenterMassY"
extern DaviString g_unk0x0065ac60; // "CenterMassZ"
extern DaviString g_unk0x0065ac50; // "MaxSteerLo"
extern DaviString g_unk0x0065ab5c; // "MaxSteerHi"
extern DaviString g_unk0x0065aba0; // "MaxSteerAngleLo"
extern DaviString g_unk0x0065ab7c; // "MaxSteerAngleHi"
extern DaviString g_unk0x0065ab3c; // "MinSteerAngleLo"
extern DaviString g_unk0x0065ac90; // "MinSteerAngleHi"
extern DaviString g_unk0x0065ab34; // "BodyExtraG"
extern DaviString g_unk0x0065abc0; // "FrontBrake"
extern DaviString g_unk0x0065ab98; // "RearBrake"
extern DaviString g_unk0x0065ac78; // "HandBrake"
extern DaviString g_unk0x0065ac38; // "DownforceA"
extern DaviString g_unk0x0065ac2c; // "DownforceB"
extern DaviString g_unk0x0065ab58; // "DfOffset"
extern DaviString g_unk0x0065aca8; // "MinWheelD"
extern DaviString g_unk0x0065ab64; // "MaxWheelD"
extern DaviString g_unk0x0065ac00; // "GraphWheelOff"
extern DaviString g_unk0x0065ab38; // "StableWheelPos"
extern DaviString g_unk0x0065ac8c; // "InertiaX"
extern DaviString g_unk0x0065ac98; // "InertiaY"
extern DaviString g_unk0x0065ac5c; // "InertiaZ"
extern DaviString g_unk0x0065abbc; // "SteeringParamA"
extern DaviString g_unk0x0065abb8; // "SteeringParamB"
extern DaviString g_unk0x0065abd4; // "SteeringParamC"
extern DaviString g_unk0x0065abcc; // "SteeringParamD"
extern DaviString g_unk0x0065ab50; // "ENGINEDATA"
extern DaviString g_unk0x0065acac; // "EngineHP"
extern DaviString g_unk0x0065abdc; // "MaxRPM"
extern DaviString g_unk0x0065ac04; // "MinRPM"
extern DaviString g_unk0x0065abac; // "MaxSpeed"
extern DaviString g_unk0x0065abf8; // "MaxRevSpeed"
extern DaviString g_unk0x0065abc4; // "AxleTorqueRatio"
extern DaviString g_unk0x0065ab48; // "AxleRatio"
extern DaviString g_unk0x0065ac74; // "LowSpeedRatio"
extern DaviString g_unk0x0065ab4c; // "HighSpeedRatio"
extern DaviString g_unk0x0065ab74; // "StartChangeRatio"
extern DaviString g_unk0x0065ac44; // "StopChangeRatio"
extern DaviString g_unk0x0065ac30; // "WHEELDATA"
extern DaviString g_unk0x0065ab2c; // "FwheelParA"
extern DaviString g_unk0x0065ab30; // "FwheelParB"
extern DaviString g_unk0x0065ab60; // "FwheelParC"
extern DaviString g_unk0x0065ab68; // "FwheelParD"
extern DaviString g_unk0x0065ab54; // "FwheelFactor"
extern DaviString g_unk0x0065abe0; // "RwheelParA"
extern DaviString g_unk0x0065abd8; // "RwheelParB"
extern DaviString g_unk0x0065abd0; // "RwheelParC"
extern DaviString g_unk0x0065abc8; // "RwheelParD"
extern DaviString g_unk0x0065abe4; // "RwheelFactor"
extern DaviString g_unk0x0065ac88; // "WheelRadius"
extern DaviString g_unk0x0065ac0c; // "FWheelFricFactor"
extern DaviString g_unk0x0065ab78; // "RWheelFricFactor"
extern DaviString g_unk0x0065ab9c; // "FWheelFricOffset"
extern DaviString g_unk0x0065ac58; // "RWheelFricOffset"
extern DaviString g_unk0x0065abe8; // "SUSPENSION"
extern DaviString g_unk0x0065ac40; // "FwheelSpringConst"
extern DaviString g_unk0x0065ac18; // "FwheelDampening"
extern DaviString g_unk0x0065aca4; // "FwheelStabilizer"
extern DaviString g_unk0x0065ac14; // "RwheelSpringConst"
extern DaviString g_unk0x0065ac80; // "RwheelDampening"
extern DaviString g_unk0x0065ac9c; // "RwheelStabilizer"
extern DaviString g_unk0x0065ac48; // "CLIPPING"
extern DaviString g_unk0x0065ab8c; // "RotClipSpeedX"
extern DaviString g_unk0x0065ab90; // "RotClipSpeedY"
extern DaviString g_unk0x0065ab94; // "RotClipSpeedZ"
extern DaviString g_unk0x0065ab84; // "RotClipAccelX"
extern DaviString g_unk0x0065ab88; // "RotClipAccelY"
extern DaviString g_unk0x0065ab80; // "RotClipAccelZ"
extern DaviString g_unk0x0065abf4; // "TransClipSpeedX"
extern DaviString g_unk0x0065abf0; // "TransClipSpeedY"
extern DaviString g_unk0x0065abec; // "TransClipSpeedZ"
extern DaviString g_unk0x0065ac10; // "TransClipAccelX"
extern DaviString g_unk0x0065ac08; // "TransClipAccelY"
extern DaviString g_unk0x0065ac24; // "TransClipAccelZ"
extern DaviString g_unk0x0065aba8; // "TorquePitchFactor"
extern DaviString g_unk0x0065ac34; // "TorqueRollFactor"
extern DaviString g_unk0x0065ac7c; // "TorqueYawFactor"
extern DaviString g_unk0x0065abfc; // "GEARBOXDATA"
extern DaviString g_unk0x0065abb0; // "GearCount"
extern DaviString g_unk0x0065aba4; // "Gear"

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

// Writes a line in the log of a set. What 0x004c5160 and 0x004c5140 do is in place here.
static inline void Log(CUnkPhysicsSet* p_set, const DaviString& p_line)
{
    p_set->m_log.SetPath(DaviString::Format("PhysicsDebug\\%s_out.txt", p_set->m_name.Text()));
    CUnkLogFile& log = p_set->m_log;
    if (g_unk0x0065ad65) {
        if (!log.m_file && log.m_enabled) {
            log.m_unk0x08 = 0;
            log.m_file = fopen(log.m_path.Text(), "a+");
            if (!log.m_file) {
                log.m_enabled = false;
            }
        }
        if (log.m_file) {
            fprintf(log.m_file, "%s\n", p_line.Text());
            if (log.m_unk0x08 > 10) {
                if (log.m_file) {
                    fclose(log.m_file);
                    log.m_file = 0;
                }
                log.m_unk0x08 = 0;
            }
        }
    }
}

// The table, as in physics_element_loading.cpp.
class CUnkValueTable {
public:
    CUnkValueTable(const DaviString& p_name) : m_unk0x00(false), m_name(p_name), m_added(0) {}

    bool m_unk0x00;
    CUnkSetRow<CUnkValueTable*> m_elements; // 0x04
    DaviString m_name;                      // 0x10
    int m_added;                            // 0x14
    DaviString m_unk0x18;
};

#pragma auto_inline(off)
// Reads one table of values from a file. The gears are numbered: "Gear0", "Gear1" and so on.
// FUNCTION: KNIGHTRIDER 0x004c29c0
CUnkValueTable* CUnkPhysicsSet::Unk0x004c29c0(const DaviString& p_path)
{
    CUnkValueTable* table = new CUnkValueTable(m_name);
    DaviString path = p_path;
    Log(this, DaviString::Format("==================================================================="));
    Log(this, DaviString::Format("===> %s", path.Text()));
    CDaviSettingList* settings = reinterpret_cast<CDaviSettingList*>(CDaviIniFileSystem::Default()->Open(path));
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065aca0);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ac68);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ac6c);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ac60);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ac50);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ab5c);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065aba0);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ab7c);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ab3c);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ac90);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ab34);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065abc0);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ab98);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ac78);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ac38);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ac2c);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ab58);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065aca8);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ab64);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ac00);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ab38);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ac8c);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ac98);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065ac5c);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065abbc);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065abb8);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065abd4);
    Unk0x004c3480(table, settings, g_unk0x0065ac1c, g_unk0x0065abcc);
    Unk0x004c3480(table, settings, g_unk0x0065ab50, g_unk0x0065acac);
    Unk0x004c3480(table, settings, g_unk0x0065ab50, g_unk0x0065abdc);
    Unk0x004c3480(table, settings, g_unk0x0065ab50, g_unk0x0065ac04);
    Unk0x004c3480(table, settings, g_unk0x0065ab50, g_unk0x0065abac);
    Unk0x004c3480(table, settings, g_unk0x0065ab50, g_unk0x0065abf8);
    Unk0x004c3480(table, settings, g_unk0x0065ab50, g_unk0x0065abc4);
    Unk0x004c3480(table, settings, g_unk0x0065ab50, g_unk0x0065ab48);
    Unk0x004c3480(table, settings, g_unk0x0065ab50, g_unk0x0065ac74);
    Unk0x004c3480(table, settings, g_unk0x0065ab50, g_unk0x0065ab4c);
    Unk0x004c3480(table, settings, g_unk0x0065ab50, g_unk0x0065ab74);
    Unk0x004c3480(table, settings, g_unk0x0065ab50, g_unk0x0065ac44);
    Unk0x004c3480(table, settings, g_unk0x0065ac30, g_unk0x0065ab2c);
    Unk0x004c3480(table, settings, g_unk0x0065ac30, g_unk0x0065ab30);
    Unk0x004c3480(table, settings, g_unk0x0065ac30, g_unk0x0065ab60);
    Unk0x004c3480(table, settings, g_unk0x0065ac30, g_unk0x0065ab68);
    Unk0x004c3480(table, settings, g_unk0x0065ac30, g_unk0x0065ab54);
    Unk0x004c3480(table, settings, g_unk0x0065ac30, g_unk0x0065abe0);
    Unk0x004c3480(table, settings, g_unk0x0065ac30, g_unk0x0065abd8);
    Unk0x004c3480(table, settings, g_unk0x0065ac30, g_unk0x0065abd0);
    Unk0x004c3480(table, settings, g_unk0x0065ac30, g_unk0x0065abc8);
    Unk0x004c3480(table, settings, g_unk0x0065ac30, g_unk0x0065abe4);
    Unk0x004c3480(table, settings, g_unk0x0065ac30, g_unk0x0065ac88);
    Unk0x004c3480(table, settings, g_unk0x0065ac30, g_unk0x0065ac0c);
    Unk0x004c3480(table, settings, g_unk0x0065ac30, g_unk0x0065ab78);
    Unk0x004c3480(table, settings, g_unk0x0065ac30, g_unk0x0065ab9c);
    Unk0x004c3480(table, settings, g_unk0x0065ac30, g_unk0x0065ac58);
    Unk0x004c3480(table, settings, g_unk0x0065abe8, g_unk0x0065ac40);
    Unk0x004c3480(table, settings, g_unk0x0065abe8, g_unk0x0065ac18);
    Unk0x004c3480(table, settings, g_unk0x0065abe8, g_unk0x0065aca4);
    Unk0x004c3480(table, settings, g_unk0x0065abe8, g_unk0x0065ac14);
    Unk0x004c3480(table, settings, g_unk0x0065abe8, g_unk0x0065ac80);
    Unk0x004c3480(table, settings, g_unk0x0065abe8, g_unk0x0065ac9c);
    Unk0x004c3480(table, settings, g_unk0x0065ac48, g_unk0x0065ab8c);
    Unk0x004c3480(table, settings, g_unk0x0065ac48, g_unk0x0065ab90);
    Unk0x004c3480(table, settings, g_unk0x0065ac48, g_unk0x0065ab94);
    Unk0x004c3480(table, settings, g_unk0x0065ac48, g_unk0x0065ab84);
    Unk0x004c3480(table, settings, g_unk0x0065ac48, g_unk0x0065ab88);
    Unk0x004c3480(table, settings, g_unk0x0065ac48, g_unk0x0065ab80);
    Unk0x004c3480(table, settings, g_unk0x0065ac48, g_unk0x0065abf4);
    Unk0x004c3480(table, settings, g_unk0x0065ac48, g_unk0x0065abf0);
    Unk0x004c3480(table, settings, g_unk0x0065ac48, g_unk0x0065abec);
    Unk0x004c3480(table, settings, g_unk0x0065ac48, g_unk0x0065ac10);
    Unk0x004c3480(table, settings, g_unk0x0065ac48, g_unk0x0065ac08);
    Unk0x004c3480(table, settings, g_unk0x0065ac48, g_unk0x0065ac24);
    Unk0x004c3480(table, settings, g_unk0x0065ac48, g_unk0x0065aba8);
    Unk0x004c3480(table, settings, g_unk0x0065ac48, g_unk0x0065ac34);
    Unk0x004c3480(table, settings, g_unk0x0065ac48, g_unk0x0065ac7c);
    Unk0x004c3480(table, settings, g_unk0x0065abfc, g_unk0x0065abb0);
    CDaviSettingCategory* section = settings->Unk0x004dc210(g_unk0x0065abfc.Text());
    CDaviSettingInfo* entry = section->Unk0x004dca10(g_unk0x0065abb0.Text(), "0");
    int number = static_cast<int>(entry->Unk0x004dd850().ToFloat());
    int gears = static_cast<int>(static_cast<float>(number));
    for (int i = 0; i < gears; i++) {
        DaviString key = DaviString::Format("%s%d", g_unk0x0065aba4.Text(), i);
        Unk0x004c3480(table, settings, g_unk0x0065abfc, key);
    }
    return table;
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
