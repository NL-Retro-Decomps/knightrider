// Reading one upgrade of a kind of vehicle from its settings into a template. The names of the settings are the
// program's, CPhysicalVehicleTemplate too, the other names are ours.

#include "davi_string.h"
#include "physics_data_sets.h"

#include <stdio.h>

extern DaviString g_unk0x0065ab2c; // "FwheelParA"
extern DaviString g_unk0x0065ab30; // "FwheelParB"
extern DaviString g_unk0x0065ab34; // "BodyExtraG"
extern DaviString g_unk0x0065ab3c; // "MinSteerAngleLo"
extern DaviString g_unk0x0065ab48; // "AxleRatio"
extern DaviString g_unk0x0065ab4c; // "HighSpeedRatio"
extern DaviString g_unk0x0065ab50; // "ENGINEDATA"
extern DaviString g_unk0x0065ab54; // "FwheelFactor"
extern DaviString g_unk0x0065ab58; // "DfOffset"
extern DaviString g_unk0x0065ab5c; // "MaxSteerHi"
extern DaviString g_unk0x0065ab60; // "FwheelParC"
extern DaviString g_unk0x0065ab68; // "FwheelParD"
extern DaviString g_unk0x0065ab74; // "StartChangeRatio"
extern DaviString g_unk0x0065ab78; // "RWheelFricFactor"
extern DaviString g_unk0x0065ab7c; // "MaxSteerAngleHi"
extern DaviString g_unk0x0065ab80; // "RotClipAccelZ"
extern DaviString g_unk0x0065ab84; // "RotClipAccelX"
extern DaviString g_unk0x0065ab88; // "RotClipAccelY"
extern DaviString g_unk0x0065ab8c; // "RotClipSpeedX"
extern DaviString g_unk0x0065ab90; // "RotClipSpeedY"
extern DaviString g_unk0x0065ab94; // "RotClipSpeedZ"
extern DaviString g_unk0x0065ab98; // "RearBrake"
extern DaviString g_unk0x0065ab9c; // "FWheelFricOffset"
extern DaviString g_unk0x0065aba0; // "MaxSteerAngleLo"
extern DaviString g_unk0x0065aba4; // "Gear"
extern DaviString g_unk0x0065aba8; // "TorquePitchFactor"
extern DaviString g_unk0x0065abac; // "MaxSpeed"
extern DaviString g_unk0x0065abb0; // "GearCount"
extern DaviString g_unk0x0065abb8; // "SteeringParamB"
extern DaviString g_unk0x0065abbc; // "SteeringParamA"
extern DaviString g_unk0x0065abc0; // "FrontBrake"
extern DaviString g_unk0x0065abc4; // "AxleTorqueRatio"
extern DaviString g_unk0x0065abc8; // "RwheelParD"
extern DaviString g_unk0x0065abcc; // "SteeringParamD"
extern DaviString g_unk0x0065abd0; // "RwheelParC"
extern DaviString g_unk0x0065abd4; // "SteeringParamC"
extern DaviString g_unk0x0065abd8; // "RwheelParB"
extern DaviString g_unk0x0065abdc; // "MaxRPM"
extern DaviString g_unk0x0065abe0; // "RwheelParA"
extern DaviString g_unk0x0065abe4; // "RwheelFactor"
extern DaviString g_unk0x0065abe8; // "SUSPENSION"
extern DaviString g_unk0x0065abec; // "TransClipSpeedZ"
extern DaviString g_unk0x0065abf0; // "TransClipSpeedY"
extern DaviString g_unk0x0065abf4; // "TransClipSpeedX"
extern DaviString g_unk0x0065abf8; // "MaxRevSpeed"
extern DaviString g_unk0x0065abfc; // "GEARBOXDATA"
extern DaviString g_unk0x0065ac04; // "MinRPM"
extern DaviString g_unk0x0065ac08; // "TransClipAccelY"
extern DaviString g_unk0x0065ac0c; // "FWheelFricFactor"
extern DaviString g_unk0x0065ac10; // "TransClipAccelX"
extern DaviString g_unk0x0065ac14; // "RwheelSpringConst"
extern DaviString g_unk0x0065ac18; // "FwheelDampening"
extern DaviString g_unk0x0065ac1c; // "GENERAL"
extern DaviString g_unk0x0065ac24; // "TransClipAccelZ"
extern DaviString g_unk0x0065ac2c; // "DownforceB"
extern DaviString g_unk0x0065ac30; // "WHEELDATA"
extern DaviString g_unk0x0065ac34; // "TorqueRollFactor"
extern DaviString g_unk0x0065ac38; // "DownforceA"
extern DaviString g_unk0x0065ac40; // "FwheelSpringConst"
extern DaviString g_unk0x0065ac44; // "StopChangeRatio"
extern DaviString g_unk0x0065ac48; // "CLIPPING"
extern DaviString g_unk0x0065ac50; // "MaxSteerLo"
extern DaviString g_unk0x0065ac58; // "RWheelFricOffset"
extern DaviString g_unk0x0065ac5c; // "InertiaZ"
extern DaviString g_unk0x0065ac60; // "CenterMassZ"
extern DaviString g_unk0x0065ac68; // "CenterMassX"
extern DaviString g_unk0x0065ac6c; // "CenterMassY"
extern DaviString g_unk0x0065ac74; // "LowSpeedRatio"
extern DaviString g_unk0x0065ac78; // "HandBrake"
extern DaviString g_unk0x0065ac7c; // "TorqueYawFactor"
extern DaviString g_unk0x0065ac80; // "RwheelDampening"
extern DaviString g_unk0x0065ac8c; // "InertiaX"
extern DaviString g_unk0x0065ac90; // "MinSteerAngleHi"
extern DaviString g_unk0x0065ac98; // "InertiaY"
extern DaviString g_unk0x0065ac9c; // "RwheelStabilizer"
extern DaviString g_unk0x0065aca0; // "Mass"
extern DaviString g_unk0x0065aca4; // "FwheelStabilizer"
extern DaviString g_unk0x0065acac; // "EngineHP"

int Unk0x00484500(); // trivial_methods.cpp: the application

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: a path
};

class CUnkUpgradedVehicle {
public:
    DaviString Unk0x004c4620(int p_upgrade); // vehicle_upgrade_name.cpp: the name of the file of the upgrade
};

class CUnkWheelSplines {
public:
    bool Unk0x004c32a0(const DaviString& p_file); // ini_file_openers.cpp: reads the curves into 0x10 to 0x100
};

struct CUnkEight {
    int m_a;
    int m_b;
};

void Unk0x004c45f0(const CUnkEight* p_from, CUnkEight* p_to); // tiny_methods.cpp: copies ten

struct CUnkFoundValue {
    char m_unk0x00[0x14];
    float Value() const { return m_value; }

    float m_value; // 0x14
};

class CUnkValueTable {
public:
    CUnkFoundValue* Unk0x004c4fd0(int p_section, int p_key); // named_pair_lookup.cpp

    // level_node_and_log_methods.cpp has it in place: the original calls it from some way down here.
    float Unk0x004c4fa0(const DaviString& p_section, const DaviString& p_key);
};

// FUNCTION: KNIGHTRIDER 0x004c4fa0
inline float CUnkValueTable::Unk0x004c4fa0(const DaviString& p_section, const DaviString& p_key)
{
    CUnkFoundValue* found = Unk0x004c4fd0(reinterpret_cast<int>(&p_section), reinterpret_cast<int>(&p_key));
    if (found != 0) {
        return found->Value();
    }
    return 0.0f;
}

struct CUnkTemplatePoint {
    CUnkTemplatePoint() {}
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkTemplateInertia {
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

// Only what is filled here. physical_vehicle_template.cpp has the class.
class CPhysicalVehicleTemplate {
public:
    char m_unk0x00[0x10];
    int m_unk0x10;
    char m_unk0x14[0x1c - 0x14];
    float m_unk0x1c;
    int m_unk0x20;
    CUnkTemplateInertia m_unk0x24;
    char m_unk0x30[0x38 - 0x30];
    float m_unk0x38;
    float m_unk0x3c;
    float m_unk0x40;
    float m_unk0x44;
    char m_unk0x48[0x9c - 0x48];
    CUnkTemplatePoint m_unk0x9c;
    bool m_unk0xa8;
    char m_unk0xa9[0x3e8 - 0xa9];
    float m_unk0x3e8;
    float m_unk0x3ec;
    char m_unk0x3f0[0x414 - 0x3f0];
    float m_unk0x414[4];
    float m_unk0x424[4];
    float m_unk0x434[4];
    float m_unk0x444[4];
    float m_unk0x454;
    float m_unk0x458;
    float m_unk0x45c;
    float m_unk0x460;
    float m_unk0x464;
    float m_unk0x468;
    float m_unk0x46c;
    float m_unk0x470;
    float m_unk0x474;
    float m_unk0x478;
    float m_unk0x47c;
    float m_unk0x480;
    float m_unk0x484;
    float m_unk0x488;
    float m_unk0x48c;
    float m_unk0x490;
    float m_unk0x494;
    float m_unk0x498;
    float m_unk0x49c;
    float m_unk0x4a0;
    float m_unk0x4a4;
    float m_unk0x4a8;
    int m_unk0x4ac;
    float m_unk0x4b0[8];
    float m_unk0x4d0;
    float m_unk0x4d4;
    float m_unk0x4d8;
    float m_unk0x4dc;
    char m_unk0x4e0[0x4e4 - 0x4e0];
    float m_unk0x4e4;
    float m_unk0x4e8;
    float m_unk0x4ec;
    float m_unk0x4f0;
    CUnkEight m_unk0x4f4[10];
    CUnkEight m_unk0x544[10];
    CUnkEight m_unk0x594[10];
    float m_unk0x5e4;
    float m_unk0x5e8;
    CUnkTemplatePoint m_unk0x5ec;
    CUnkTemplatePoint m_unk0x5f8;
    CUnkTemplatePoint m_unk0x604;
    CUnkTemplatePoint m_unk0x610;
    float m_unk0x61c;
    float m_unk0x620;
    float m_unk0x624;
    float m_unk0x628;
    float m_unk0x62c;
    float m_unk0x630;
    float m_unk0x634;
    float m_unk0x638;
    float m_unk0x63c;
    float m_unk0x640;
    float m_unk0x644;
    float m_unk0x648;
    float m_unk0x64c;
};

// FUNCTION: KNIGHTRIDER 0x004c38e0
bool CUnkPhysicsSet::Unk0x004c38e0(int p_upgrade, CPhysicalVehicleTemplate* p_template)
{
    if (!IsValid(p_upgrade)) {
        return false;
    }
    CUnkValueTable* table = m_tables.m_items[p_upgrade];
    p_template->m_unk0x1c = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065aca0);
    if (table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ac8c) != 0.0f && table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ac98) != 0.0f && table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ac5c) != 0.0f) {
        p_template->m_unk0x20 = 0;
        p_template->m_unk0x24.Set(table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ac8c), table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ac98),
                                  table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ac5c));
    } else {
        p_template->m_unk0x20 = 1;
        p_template->m_unk0x24.Set(1.0f, 1.8f, 1.7f);
    }
    p_template->m_unk0x38 = 0.05f;
    p_template->m_unk0x3c = 1.2f;
    p_template->m_unk0x40 = 1.0f;
    p_template->m_unk0x44 = 1.05f;
    p_template->m_unk0x10 = 0;
    p_template->m_unk0xa8 = true;
    CUnkTemplatePoint centre;
    centre.m_x = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ac68);
    centre.m_y = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ac6c);
    centre.m_z = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ac60);
    p_template->m_unk0x9c = centre;
    p_template->m_unk0x45c = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ac50);
    p_template->m_unk0x460 = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ab5c);
    p_template->m_unk0x464 = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065aba0);
    p_template->m_unk0x468 = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ab7c);
    p_template->m_unk0x46c = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ab3c);
    p_template->m_unk0x470 = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ac90);
    p_template->m_unk0x3ec = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ab34);
    p_template->m_unk0x494 = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065abc0);
    p_template->m_unk0x498 = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ab98);
    p_template->m_unk0x49c = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ac78);
    p_template->m_unk0x3e8 = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ab58);
    p_template->m_unk0x474 = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065abbc);
    p_template->m_unk0x478 = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065abb8);
    p_template->m_unk0x47c = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065abd4);
    p_template->m_unk0x480 = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065abcc);
    p_template->m_unk0x4a0 = table->Unk0x004c4fa0(g_unk0x0065ab50, g_unk0x0065abac);
    p_template->m_unk0x4a4 = table->Unk0x004c4fa0(g_unk0x0065ab50, g_unk0x0065abf8);
    p_template->m_unk0x484 = table->Unk0x004c4fa0(g_unk0x0065ab50, g_unk0x0065acac);
    p_template->m_unk0x488 = table->Unk0x004c4fa0(g_unk0x0065ab50, g_unk0x0065abdc);
    p_template->m_unk0x48c = table->Unk0x004c4fa0(g_unk0x0065ab50, g_unk0x0065ac04);
    p_template->m_unk0x490 = table->Unk0x004c4fa0(g_unk0x0065ab50, g_unk0x0065abc4);
    p_template->m_unk0x4a8 = table->Unk0x004c4fa0(g_unk0x0065ab50, g_unk0x0065ab48);
    p_template->m_unk0x4ac = static_cast<int>(table->Unk0x004c4fa0(g_unk0x0065abfc, g_unk0x0065abb0));
    DaviString gear;
    for (int i = 0; i < p_template->m_unk0x4ac; i++) {
        gear = DaviString::Format("%s%d", g_unk0x0065aba4.Text(), i);
        p_template->m_unk0x4b0[i] = table->Unk0x004c4fa0(g_unk0x0065abfc, gear);
    }
    p_template->m_unk0x414[0] = table->Unk0x004c4fa0(g_unk0x0065abe8, g_unk0x0065ac40);
    p_template->m_unk0x414[1] = table->Unk0x004c4fa0(g_unk0x0065abe8, g_unk0x0065ac40);
    p_template->m_unk0x424[0] = table->Unk0x004c4fa0(g_unk0x0065abe8, g_unk0x0065ac18);
    p_template->m_unk0x424[1] = table->Unk0x004c4fa0(g_unk0x0065abe8, g_unk0x0065ac18);
    p_template->m_unk0x434[0] = p_template->m_unk0x424[0] * 0.8f;
    p_template->m_unk0x434[1] = p_template->m_unk0x424[1] * 0.8f;
    p_template->m_unk0x414[2] = table->Unk0x004c4fa0(g_unk0x0065abe8, g_unk0x0065ac14);
    p_template->m_unk0x414[3] = table->Unk0x004c4fa0(g_unk0x0065abe8, g_unk0x0065ac14);
    p_template->m_unk0x424[2] = table->Unk0x004c4fa0(g_unk0x0065abe8, g_unk0x0065ac80);
    p_template->m_unk0x424[3] = table->Unk0x004c4fa0(g_unk0x0065abe8, g_unk0x0065ac80);
    p_template->m_unk0x434[2] = p_template->m_unk0x424[2] * 0.8f;
    p_template->m_unk0x434[3] = p_template->m_unk0x424[3] * 0.8f;
    p_template->m_unk0x454 = table->Unk0x004c4fa0(g_unk0x0065abe8, g_unk0x0065aca4);
    p_template->m_unk0x458 = table->Unk0x004c4fa0(g_unk0x0065abe8, g_unk0x0065ac9c);
    p_template->m_unk0x628 = table->Unk0x004c4fa0(g_unk0x0065ac30, g_unk0x0065ab2c);
    p_template->m_unk0x62c = table->Unk0x004c4fa0(g_unk0x0065ac30, g_unk0x0065ab30);
    p_template->m_unk0x630 = table->Unk0x004c4fa0(g_unk0x0065ac30, g_unk0x0065ab60);
    p_template->m_unk0x634 = table->Unk0x004c4fa0(g_unk0x0065ac30, g_unk0x0065ab68);
    p_template->m_unk0x638 = table->Unk0x004c4fa0(g_unk0x0065ac30, g_unk0x0065ab54);
    p_template->m_unk0x63c = table->Unk0x004c4fa0(g_unk0x0065ac30, g_unk0x0065abe0);
    p_template->m_unk0x640 = table->Unk0x004c4fa0(g_unk0x0065ac30, g_unk0x0065abd8);
    p_template->m_unk0x644 = table->Unk0x004c4fa0(g_unk0x0065ac30, g_unk0x0065abd0);
    p_template->m_unk0x648 = table->Unk0x004c4fa0(g_unk0x0065ac30, g_unk0x0065abc8);
    p_template->m_unk0x64c = table->Unk0x004c4fa0(g_unk0x0065ac30, g_unk0x0065abe4);
    p_template->m_unk0x4e4 = table->Unk0x004c4fa0(g_unk0x0065ac30, g_unk0x0065ac0c);
    p_template->m_unk0x4e8 = table->Unk0x004c4fa0(g_unk0x0065ac30, g_unk0x0065ab78);
    p_template->m_unk0x4ec = table->Unk0x004c4fa0(g_unk0x0065ac30, g_unk0x0065ab9c);
    p_template->m_unk0x4f0 = table->Unk0x004c4fa0(g_unk0x0065ac30, g_unk0x0065ac58);
    p_template->m_unk0x444[3] = p_template->m_unk0x444[2] = p_template->m_unk0x444[1] = p_template->m_unk0x444[0] =
        80000.0f;
    p_template->m_unk0x4d0 = table->Unk0x004c4fa0(g_unk0x0065ab50, g_unk0x0065ac74);
    p_template->m_unk0x4d4 = table->Unk0x004c4fa0(g_unk0x0065ab50, g_unk0x0065ab4c);
    p_template->m_unk0x4d8 = table->Unk0x004c4fa0(g_unk0x0065ab50, g_unk0x0065ab74);
    p_template->m_unk0x4dc = table->Unk0x004c4fa0(g_unk0x0065ab50, g_unk0x0065ac44);
    p_template->m_unk0x5e4 = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ac38);
    p_template->m_unk0x5e8 = table->Unk0x004c4fa0(g_unk0x0065ac1c, g_unk0x0065ac2c);
    CUnkTemplatePoint rotationSpeed;
    rotationSpeed.m_x = table->Unk0x004c4fa0(g_unk0x0065ac48, g_unk0x0065ab8c);
    rotationSpeed.m_y = table->Unk0x004c4fa0(g_unk0x0065ac48, g_unk0x0065ab90);
    rotationSpeed.m_z = table->Unk0x004c4fa0(g_unk0x0065ac48, g_unk0x0065ab94);
    p_template->m_unk0x604 = rotationSpeed;
    CUnkTemplatePoint rotationAccel;
    rotationAccel.m_x = table->Unk0x004c4fa0(g_unk0x0065ac48, g_unk0x0065ab84);
    rotationAccel.m_y = table->Unk0x004c4fa0(g_unk0x0065ac48, g_unk0x0065ab88);
    rotationAccel.m_z = table->Unk0x004c4fa0(g_unk0x0065ac48, g_unk0x0065ab80);
    p_template->m_unk0x610 = rotationAccel;
    CUnkTemplatePoint speed;
    speed.m_x = table->Unk0x004c4fa0(g_unk0x0065ac48, g_unk0x0065abf4);
    speed.m_y = table->Unk0x004c4fa0(g_unk0x0065ac48, g_unk0x0065abf0);
    speed.m_z = table->Unk0x004c4fa0(g_unk0x0065ac48, g_unk0x0065abec);
    p_template->m_unk0x5ec = speed;
    CUnkTemplatePoint accel;
    accel.m_x = table->Unk0x004c4fa0(g_unk0x0065ac48, g_unk0x0065ac10);
    accel.m_y = table->Unk0x004c4fa0(g_unk0x0065ac48, g_unk0x0065ac08);
    accel.m_z = table->Unk0x004c4fa0(g_unk0x0065ac48, g_unk0x0065ac24);
    p_template->m_unk0x5f8 = accel;
    p_template->m_unk0x61c = table->Unk0x004c4fa0(g_unk0x0065ac48, g_unk0x0065aba8);
    p_template->m_unk0x620 = table->Unk0x004c4fa0(g_unk0x0065ac48, g_unk0x0065ac34);
    p_template->m_unk0x624 = table->Unk0x004c4fa0(g_unk0x0065ac48, g_unk0x0065ac7c);
    DaviString name = reinterpret_cast<CUnkUpgradedVehicle*>(this)->Unk0x004c4620(p_upgrade);
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(name, "vehicle");
    reinterpret_cast<CUnkWheelSplines*>(this)->Unk0x004c32a0(path);
    Unk0x004c45f0(reinterpret_cast<CUnkEight*>(reinterpret_cast<char*>(this) + 0x10), p_template->m_unk0x4f4);
    Unk0x004c45f0(reinterpret_cast<CUnkEight*>(reinterpret_cast<char*>(this) + 0x60), p_template->m_unk0x544);
    Unk0x004c45f0(reinterpret_cast<CUnkEight*>(reinterpret_cast<char*>(this) + 0xb0), p_template->m_unk0x594);
    return true;
}
