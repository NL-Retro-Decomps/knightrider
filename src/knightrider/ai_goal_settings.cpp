// The AI goals read their settings from an ini file: for each one, the present value is given as the default,
// and then every value is read back and the file saved. The section and setting names are the program's
// texts; the names of the classes, functions and members are ours.

#include "davi_setting.h"
#include "ini_file.h"

// What a goal gets its settings file from.
class CUnkGoalOwner {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual CDaviIniDiskFile* Unk0x5c();
};

// Settings section "GoalDrive".
class CAIGoalSettings519550 {
public:
    void Unk0x00519550();

private:
    char m_unk0x00[0x9];
    bool m_unk0x09; // 0x09
    char m_unk0x0a[0x2];
    CUnkGoalOwner* m_owner; // 0x0c
    float m_unk0x10; // 0x10
    float m_unk0x14; // 0x14
    float m_unk0x18; // 0x18
    float m_unk0x1c; // 0x1c
    float m_unk0x20; // 0x20
    bool m_unk0x24; // 0x24
    bool m_unk0x25; // 0x25
};

// Settings section "GoalBackup".
class CAIGoalSettings522050 {
public:
    void Unk0x00522050();

private:
    char m_unk0x00[0xc];
    CUnkGoalOwner* m_owner; // 0x0c
    float m_unk0x10; // 0x10
    float m_unk0x14; // 0x14
    float m_unk0x18; // 0x18
    float m_unk0x1c; // 0x1c
    bool m_unk0x20; // 0x20
    char m_unk0x21[0x3];
    int m_unk0x24; // 0x24
    int m_unk0x28; // 0x28
    float m_unk0x2c; // 0x2c
    float m_unk0x30; // 0x30
    float m_unk0x34; // 0x34
};

// Settings section "GoalBash".
class CAIGoalSettings522810 {
public:
    void Unk0x00522810();

private:
    char m_unk0x00[0xc];
    CUnkGoalOwner* m_owner; // 0x0c
    char m_unk0x10[0x4];
    float m_unk0x14; // 0x14
    float m_unk0x18; // 0x18
    float m_unk0x1c; // 0x1c
    float m_unk0x20; // 0x20
    float m_unk0x24; // 0x24
    float m_unk0x28; // 0x28
};

// Settings section "GoalBashByOpponent".
class CAIGoalSettings522d90 {
public:
    void Unk0x00522d90();

private:
    char m_unk0x00[0xc];
    CUnkGoalOwner* m_owner; // 0x0c
    char m_unk0x10[0x28];
    int m_unk0x38; // 0x38
    int m_unk0x3c; // 0x3c
    float m_unk0x40; // 0x40
    float m_unk0x44; // 0x44
    int m_unk0x48; // 0x48
};

// Settings section "GoalBreakFree".
class CAIGoalSettings523220 {
public:
    void Unk0x00523220();

private:
    char m_unk0x00[0xc];
    CUnkGoalOwner* m_owner; // 0x0c
    float m_unk0x10; // 0x10
    float m_unk0x14; // 0x14
    float m_unk0x18; // 0x18
    float m_unk0x1c; // 0x1c
    bool m_unk0x20; // 0x20
    char m_unk0x21[0x3];
    int m_unk0x24; // 0x24
    int m_unk0x28; // 0x28
    float m_unk0x2c; // 0x2c
    float m_unk0x30; // 0x30
    float m_unk0x34; // 0x34
};

// Settings section "GoalCutoff".
class CAIGoalSettings524b90 {
public:
    void Unk0x00524b90();

private:
    char m_unk0x00[0x9];
    bool m_unk0x09; // 0x09
    char m_unk0x0a[0x2];
    CUnkGoalOwner* m_owner; // 0x0c
    float m_unk0x10; // 0x10
    float m_unk0x14; // 0x14
    float m_unk0x18; // 0x18
    float m_unk0x1c; // 0x1c
    float m_unk0x20; // 0x20
    float m_unk0x24; // 0x24
};

// Settings section "GoalDrive".
class CAIGoalSettings5254a0 {
public:
    void Unk0x005254a0();

private:
    char m_unk0x00[0x9];
    bool m_unk0x09; // 0x09
    char m_unk0x0a[0x2];
    CUnkGoalOwner* m_owner; // 0x0c
    float m_unk0x10; // 0x10
    float m_unk0x14; // 0x14
    float m_unk0x18; // 0x18
    float m_unk0x1c; // 0x1c
    float m_unk0x20; // 0x20
    bool m_unk0x24; // 0x24
    bool m_unk0x25; // 0x25
    bool m_unk0x26; // 0x26
};

// Settings section "GoalHinder".
class CAIGoalSettings525ae0 {
public:
    void Unk0x00525ae0();

private:
    char m_unk0x00[0x9];
    bool m_unk0x09; // 0x09
    char m_unk0x0a[0x2];
    CUnkGoalOwner* m_owner; // 0x0c
    float m_unk0x10; // 0x10
    float m_unk0x14; // 0x14
    float m_unk0x18; // 0x18
    float m_unk0x1c; // 0x1c
    float m_unk0x20; // 0x20
    char m_unk0x24[0x4];
    float m_unk0x28; // 0x28
    float m_unk0x2c; // 0x2c
    float m_unk0x30; // 0x30
};

inline const DaviString& Section519550()
{
    static DaviString section("GoalDrive");
    return section;
}

// GLOBAL: KNIGHTRIDER 0x006757a0
// ?section@?1??Section519550@@YAABVDaviString@@XZ@4V2@A

// GLOBAL: KNIGHTRIDER 0x0067579c
// ??_B?1??Section519550@@YAABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00519830
// ?section@?1??Section519550@@YAABVDaviString@@XZ@$AV1@A

// FUNCTION: KNIGHTRIDER 0x00519550
void CAIGoalSettings519550::Unk0x00519550()
{
    CDaviIniDiskFile* file = m_owner->Unk0x5c();
    CDaviSettingCategory* category = reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210(Section519550().Text());
    CDaviSettingInfo* info0 = category->Unk0x004dca10("MinWeight", DaviString::Format("%f", m_unk0x10).Text());
    CDaviSettingInfo* info1 = category->Unk0x004dca10("MaxWeight", DaviString::Format("%f", m_unk0x14).Text());
    CDaviSettingInfo* info2 = category->Unk0x004dca10("MaxDistanceToWaypoint", DaviString::Format("%f", m_unk0x18).Text());
    CDaviSettingInfo* info3 = category->Unk0x004dca10("MinCornerSpeed", DaviString::Format("%f", m_unk0x1c).Text());
    CDaviSettingInfo* info4 = category->Unk0x004dca10("MaxCornerSpeed", DaviString::Format("%f", m_unk0x20).Text());
    CDaviSettingInfo* info5 = category->Unk0x004dca10("UseOldCode", "0");
    CDaviSettingInfo* info6 = category->Unk0x004dca10("DebugFlag", "0");
    category->Unk0x004dca10("UseCatchup", "1");
    CDaviSettingInfo* info8 = category->Unk0x004dca10("CheckAllowRacerFlag", "1");
    m_unk0x10 = info0->Unk0x004dd850().ToFloat();
    m_unk0x14 = info1->Unk0x004dd850().ToFloat();
    m_unk0x18 = info2->Unk0x004dd850().ToFloat();
    m_unk0x1c = info3->Unk0x004dd850().ToFloat();
    m_unk0x20 = info4->Unk0x004dd850().ToFloat();
    m_unk0x24 = info5->Unk0x004dd850().ToBool();
    m_unk0x25 = info8->Unk0x004dd850().ToBool();
    m_unk0x09 = info6->Unk0x004dd850().ToBool();
    file->Save();
}

inline const DaviString& Section522050()
{
    static DaviString section("GoalBackup");
    return section;
}

// GLOBAL: KNIGHTRIDER 0x006757d8
// ?section@?1??Section522050@@YAABVDaviString@@XZ@4V2@A

// GLOBAL: KNIGHTRIDER 0x006757d4
// ??_B?1??Section522050@@YAABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00522440
// ?section@?1??Section522050@@YAABVDaviString@@XZ@$AV1@A

// FUNCTION: KNIGHTRIDER 0x00522050
void CAIGoalSettings522050::Unk0x00522050()
{
    CDaviIniDiskFile* file = m_owner->Unk0x5c();
    CDaviSettingCategory* category = reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210(Section522050().Text());
    CDaviSettingInfo* info0 = category->Unk0x004dca10("MinTimeInRange", DaviString::Format("%f", m_unk0x10).Text());
    CDaviSettingInfo* info1 = category->Unk0x004dca10("MaxTimeInRange", DaviString::Format("%f", m_unk0x14).Text());
    CDaviSettingInfo* info2 = category->Unk0x004dca10("AttemptTime", DaviString::Format("%f", m_unk0x18).Text());
    CDaviSettingInfo* info3 = category->Unk0x004dca10("BackupSpeed", DaviString::Format("%f", m_unk0x1c).Text());
    CDaviSettingInfo* info4 = category->Unk0x004dca10("UseRespawn", DaviString::Format("%d", m_unk0x20).Text());
    CDaviSettingInfo* info5 = category->Unk0x004dca10("RespawnChunksAhead", DaviString::Format("%d", m_unk0x24).Text());
    CDaviSettingInfo* info6 = category->Unk0x004dca10("RespawnChunksBehind", DaviString::Format("%d", m_unk0x28).Text());
    CDaviSettingInfo* info7 = category->Unk0x004dca10("RespawnTimeAhead", DaviString::Format("%f", m_unk0x2c).Text());
    CDaviSettingInfo* info8 = category->Unk0x004dca10("RespawnTimeInRange", DaviString::Format("%f", m_unk0x30).Text());
    CDaviSettingInfo* info9 = category->Unk0x004dca10("RespawnTimeBehind", DaviString::Format("%f", m_unk0x34).Text());
    m_unk0x10 = info0->Unk0x004dd850().ToFloat();
    m_unk0x14 = info1->Unk0x004dd850().ToFloat();
    m_unk0x18 = info2->Unk0x004dd850().ToFloat();
    m_unk0x1c = info3->Unk0x004dd850().ToFloat();
    m_unk0x20 = info4->Unk0x004dd850().ToBool();
    m_unk0x24 = info5->Unk0x004dd850().ToInt();
    m_unk0x28 = info6->Unk0x004dd850().ToInt();
    m_unk0x2c = info7->Unk0x004dd850().ToFloat();
    m_unk0x30 = info8->Unk0x004dd850().ToFloat();
    m_unk0x34 = info9->Unk0x004dd850().ToFloat();
    file->Save();
}

inline const DaviString& Section522810()
{
    static DaviString section("GoalBash");
    return section;
}

// GLOBAL: KNIGHTRIDER 0x006757d0
// ?section@?1??Section522810@@YAABVDaviString@@XZ@4V2@A

// GLOBAL: KNIGHTRIDER 0x006757cc
// ??_B?1??Section522810@@YAABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00522aa0
// ?section@?1??Section522810@@YAABVDaviString@@XZ@$AV1@A

// FUNCTION: KNIGHTRIDER 0x00522810
void CAIGoalSettings522810::Unk0x00522810()
{
    CDaviIniDiskFile* file = m_owner->Unk0x5c();
    CDaviSettingCategory* category = reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210(Section522810().Text());
    CDaviSettingInfo* info0 = category->Unk0x004dca10("BashSpeed", DaviString::Format("%f", m_unk0x14).Text());
    CDaviSettingInfo* info1 = category->Unk0x004dca10("DecrementInterval", DaviString::Format("%f", m_unk0x18).Text());
    CDaviSettingInfo* info2 = category->Unk0x004dca10("AdvancedBashThreshold", DaviString::Format("%f", m_unk0x1c).Text());
    CDaviSettingInfo* info3 = category->Unk0x004dca10("AdvancedBashInterval", DaviString::Format("%f", m_unk0x20).Text());
    CDaviSettingInfo* info4 = category->Unk0x004dca10("AdvancedBashRange", DaviString::Format("%f", m_unk0x24).Text());
    CDaviSettingInfo* info5 = category->Unk0x004dca10("AdvancedDecrementInterval", DaviString::Format("%f", m_unk0x28).Text());
    m_unk0x14 = info0->Unk0x004dd850().ToFloat();
    m_unk0x18 = info1->Unk0x004dd850().ToFloat();
    m_unk0x1c = info2->Unk0x004dd850().ToFloat();
    m_unk0x20 = info3->Unk0x004dd850().ToFloat();
    m_unk0x24 = info4->Unk0x004dd850().ToFloat();
    m_unk0x28 = info5->Unk0x004dd850().ToFloat();
    file->Save();
}

inline const DaviString& Section522d90()
{
    static DaviString section("GoalBashByOpponent");
    return section;
}

// GLOBAL: KNIGHTRIDER 0x006757c8
// ?section@?1??Section522d90@@YAABVDaviString@@XZ@4V2@A

// GLOBAL: KNIGHTRIDER 0x006757c4
// ??_B?1??Section522d90@@YAABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00522f70
// ?section@?1??Section522d90@@YAABVDaviString@@XZ@$AV1@A

// FUNCTION: KNIGHTRIDER 0x00522d90
void CAIGoalSettings522d90::Unk0x00522d90()
{
    CDaviIniDiskFile* file = m_owner->Unk0x5c();
    CDaviSettingCategory* category = reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210(Section522d90().Text());
    CDaviSettingInfo* info0 = category->Unk0x004dca10("MinIrritationThreshold", DaviString::Format("%f", static_cast<float>(m_unk0x38)).Text());
    CDaviSettingInfo* info1 = category->Unk0x004dca10("MaxIrritationThreshold", DaviString::Format("%f", static_cast<float>(m_unk0x3c)).Text());
    CDaviSettingInfo* info2 = category->Unk0x004dca10("BashRange", DaviString::Format("%f", m_unk0x40).Text());
    CDaviSettingInfo* info3 = category->Unk0x004dca10("SideRange", DaviString::Format("%f", m_unk0x44).Text());
    m_unk0x38 = static_cast<int>(info0->Unk0x004dd850().ToFloat());
    m_unk0x3c = static_cast<int>(info1->Unk0x004dd850().ToFloat());
    m_unk0x40 = info2->Unk0x004dd850().ToFloat();
    m_unk0x44 = info3->Unk0x004dd850().ToFloat();
    m_unk0x48 = m_unk0x3c - m_unk0x38;
    file->Save();
}

inline const DaviString& Section523220()
{
    static DaviString section("GoalBreakFree");
    return section;
}

// GLOBAL: KNIGHTRIDER 0x006757c0
// ?section@?1??Section523220@@YAABVDaviString@@XZ@4V2@A

// GLOBAL: KNIGHTRIDER 0x006757bc
// ??_B?1??Section523220@@YAABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00523610
// ?section@?1??Section523220@@YAABVDaviString@@XZ@$AV1@A

// FUNCTION: KNIGHTRIDER 0x00523220
void CAIGoalSettings523220::Unk0x00523220()
{
    CDaviIniDiskFile* file = m_owner->Unk0x5c();
    CDaviSettingCategory* category = reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210(Section523220().Text());
    CDaviSettingInfo* info0 = category->Unk0x004dca10("MinTimeInRange", DaviString::Format("%f", m_unk0x10).Text());
    CDaviSettingInfo* info1 = category->Unk0x004dca10("MaxTimeInRange", DaviString::Format("%f", m_unk0x14).Text());
    CDaviSettingInfo* info2 = category->Unk0x004dca10("AttemptTime", DaviString::Format("%f", m_unk0x18).Text());
    CDaviSettingInfo* info3 = category->Unk0x004dca10("BreakFreeSpeed", DaviString::Format("%f", m_unk0x1c).Text());
    CDaviSettingInfo* info4 = category->Unk0x004dca10("UseRespawn", DaviString::Format("%d", m_unk0x20).Text());
    CDaviSettingInfo* info5 = category->Unk0x004dca10("RespawnChunksAhead", DaviString::Format("%d", m_unk0x24).Text());
    CDaviSettingInfo* info6 = category->Unk0x004dca10("RespawnChunksBehind", DaviString::Format("%d", m_unk0x28).Text());
    CDaviSettingInfo* info7 = category->Unk0x004dca10("RespawnTimeAhead", DaviString::Format("%f", m_unk0x2c).Text());
    CDaviSettingInfo* info8 = category->Unk0x004dca10("RespawnTimeInRange", DaviString::Format("%f", m_unk0x30).Text());
    CDaviSettingInfo* info9 = category->Unk0x004dca10("RespawnTimeBehind", DaviString::Format("%f", m_unk0x34).Text());
    m_unk0x10 = info0->Unk0x004dd850().ToFloat();
    m_unk0x14 = info1->Unk0x004dd850().ToFloat();
    m_unk0x18 = info2->Unk0x004dd850().ToFloat();
    m_unk0x1c = info3->Unk0x004dd850().ToFloat();
    m_unk0x20 = info4->Unk0x004dd850().ToBool();
    m_unk0x24 = info5->Unk0x004dd850().ToInt();
    m_unk0x28 = info6->Unk0x004dd850().ToInt();
    m_unk0x2c = info7->Unk0x004dd850().ToFloat();
    m_unk0x30 = info8->Unk0x004dd850().ToFloat();
    m_unk0x34 = info9->Unk0x004dd850().ToFloat();
    file->Save();
}

inline const DaviString& Section524b90()
{
    static DaviString section("GoalCutoff");
    return section;
}

// GLOBAL: KNIGHTRIDER 0x006757b8
// ?section@?1??Section524b90@@YAABVDaviString@@XZ@4V2@A

// GLOBAL: KNIGHTRIDER 0x006757b4
// ??_B?1??Section524b90@@YAABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00524e50
// ?section@?1??Section524b90@@YAABVDaviString@@XZ@$AV1@A

// FUNCTION: KNIGHTRIDER 0x00524b90
void CAIGoalSettings524b90::Unk0x00524b90()
{
    CDaviIniDiskFile* file = m_owner->Unk0x5c();
    CDaviSettingCategory* category = reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210(Section524b90().Text());
    CDaviSettingInfo* info0 = category->Unk0x004dca10("VerticalRange", DaviString::Format("%f", m_unk0x10).Text());
    CDaviSettingInfo* info1 = category->Unk0x004dca10("HorizontalRange", DaviString::Format("%f", m_unk0x14).Text());
    CDaviSettingInfo* info2 = category->Unk0x004dca10("SideOffset", DaviString::Format("%f", m_unk0x18).Text());
    CDaviSettingInfo* info3 = category->Unk0x004dca10("SideFrontOffset", DaviString::Format("%f", m_unk0x1c).Text());
    CDaviSettingInfo* info4 = category->Unk0x004dca10("FrontOffset", DaviString::Format("%f", m_unk0x20).Text());
    CDaviSettingInfo* info5 = category->Unk0x004dca10("FrontSideOffset", DaviString::Format("%f", m_unk0x24).Text());
    CDaviSettingInfo* info6 = category->Unk0x004dca10("DebugFlag", "0");
    m_unk0x10 = info0->Unk0x004dd850().ToFloat();
    m_unk0x14 = info1->Unk0x004dd850().ToFloat();
    m_unk0x18 = info2->Unk0x004dd850().ToFloat();
    m_unk0x1c = info3->Unk0x004dd850().ToFloat();
    m_unk0x20 = info4->Unk0x004dd850().ToFloat();
    m_unk0x24 = info5->Unk0x004dd850().ToFloat();
    m_unk0x09 = info6->Unk0x004dd850().ToBool();
    file->Save();
}

inline const DaviString& Section5254a0()
{
    static DaviString section("GoalDrive");
    return section;
}

// GLOBAL: KNIGHTRIDER 0x006757b0
// ?section@?1??Section5254a0@@YAABVDaviString@@XZ@4V2@A

// GLOBAL: KNIGHTRIDER 0x006757ac
// ??_B?1??Section5254a0@@YAABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x005257b0
// ?section@?1??Section5254a0@@YAABVDaviString@@XZ@$AV1@A

// FUNCTION: KNIGHTRIDER 0x005254a0
void CAIGoalSettings5254a0::Unk0x005254a0()
{
    CDaviIniDiskFile* file = m_owner->Unk0x5c();
    CDaviSettingCategory* category = reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210(Section5254a0().Text());
    CDaviSettingInfo* info0 = category->Unk0x004dca10("MinWeight", DaviString::Format("%f", m_unk0x10).Text());
    CDaviSettingInfo* info1 = category->Unk0x004dca10("MaxWeight", DaviString::Format("%f", m_unk0x14).Text());
    CDaviSettingInfo* info2 = category->Unk0x004dca10("MaxDistanceToWaypoint", DaviString::Format("%f", m_unk0x18).Text());
    CDaviSettingInfo* info3 = category->Unk0x004dca10("MinCornerSpeed", DaviString::Format("%f", m_unk0x1c).Text());
    CDaviSettingInfo* info4 = category->Unk0x004dca10("MaxCornerSpeed", DaviString::Format("%f", m_unk0x20).Text());
    CDaviSettingInfo* info5 = category->Unk0x004dca10("UseOldCode", "0");
    CDaviSettingInfo* info6 = category->Unk0x004dca10("DebugFlag", "0");
    CDaviSettingInfo* info7 = category->Unk0x004dca10("UseCatchup", "1");
    CDaviSettingInfo* info8 = category->Unk0x004dca10("CheckAllowRacerFlag", "1");
    m_unk0x10 = info0->Unk0x004dd850().ToFloat();
    m_unk0x14 = info1->Unk0x004dd850().ToFloat();
    m_unk0x18 = info2->Unk0x004dd850().ToFloat();
    m_unk0x1c = info3->Unk0x004dd850().ToFloat();
    m_unk0x20 = info4->Unk0x004dd850().ToFloat();
    m_unk0x24 = info5->Unk0x004dd850().ToBool();
    m_unk0x26 = info7->Unk0x004dd850().ToBool();
    m_unk0x25 = info8->Unk0x004dd850().ToBool();
    m_unk0x09 = info6->Unk0x004dd850().ToBool();
    file->Save();
}

inline const DaviString& Section525ae0()
{
    static DaviString section("GoalHinder");
    return section;
}

// GLOBAL: KNIGHTRIDER 0x006757a8
// ?section@?1??Section525ae0@@YAABVDaviString@@XZ@4V2@A

// GLOBAL: KNIGHTRIDER 0x006757a4
// ??_B?1??Section525ae0@@YAABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00525e60
// ?section@?1??Section525ae0@@YAABVDaviString@@XZ@$AV1@A

// FUNCTION: KNIGHTRIDER 0x00525ae0
void CAIGoalSettings525ae0::Unk0x00525ae0()
{
    CDaviIniDiskFile* file = m_owner->Unk0x5c();
    CDaviSettingCategory* category = reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210(Section525ae0().Text());
    CDaviSettingInfo* info0 = category->Unk0x004dca10("RearRange", DaviString::Format("%f", m_unk0x10).Text());
    CDaviSettingInfo* info1 = category->Unk0x004dca10("FrontRange", DaviString::Format("%f", m_unk0x14).Text());
    CDaviSettingInfo* info2 = category->Unk0x004dca10("SideRange", DaviString::Format("%f", m_unk0x18).Text());
    CDaviSettingInfo* info3 = category->Unk0x004dca10("SpeedRange", DaviString::Format("%f", m_unk0x1c).Text());
    CDaviSettingInfo* info4 = category->Unk0x004dca10("MaxRelativeSpeed", DaviString::Format("%f", m_unk0x20).Text());
    CDaviSettingInfo* info5 = category->Unk0x004dca10("MinRelativeSpeed", DaviString::Format("%f", m_unk0x28).Text());
    CDaviSettingInfo* info6 = category->Unk0x004dca10("PositionOffset", DaviString::Format("%f", m_unk0x2c).Text());
    CDaviSettingInfo* info7 = category->Unk0x004dca10("SpeedOffset", DaviString::Format("%f", m_unk0x30).Text());
    CDaviSettingInfo* info8 = category->Unk0x004dca10("DebugFlag", "0");
    m_unk0x10 = info0->Unk0x004dd850().ToFloat();
    m_unk0x14 = info1->Unk0x004dd850().ToFloat();
    m_unk0x18 = info2->Unk0x004dd850().ToFloat();
    m_unk0x1c = info3->Unk0x004dd850().ToFloat();
    m_unk0x20 = info4->Unk0x004dd850().ToFloat();
    m_unk0x28 = info5->Unk0x004dd850().ToFloat();
    m_unk0x2c = info6->Unk0x004dd850().ToFloat();
    m_unk0x30 = info7->Unk0x004dd850().ToFloat();
    m_unk0x09 = info8->Unk0x004dd850().ToBool();
    file->Save();
}
