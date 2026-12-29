// The settings of the computer's drivers: each is written with what it is now as its default, and read back.
// The classes, members and functions have names of ours; the settings have the game's.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"
#include <stdlib.h>

extern const float g_unk0x00613b5c;

float Unk0x004de9a0(float p_from, float p_to);

class CUnkDriverLimits {
public:
    void Unk0x0051eb30(CDaviSettingCategory* p_category);

    int m_unk0x00;   // 0x00: the chunks ahead
    int m_unk0x04;   // 0x04: the chunks behind
    float m_unk0x08; // 0x08
    float m_unk0x0c; // 0x0c
    float m_unk0x10; // 0x10
    float m_unk0x14; // 0x14
    float m_unk0x18; // 0x18
    float m_unk0x1c; // 0x1c
    bool m_unk0x20;  // 0x20
};

// FUNCTION: KNIGHTRIDER 0x0051eb30
void CUnkDriverLimits::Unk0x0051eb30(CDaviSettingCategory* p_category)
{
    m_unk0x00 = (int) p_category->Unk0x004dca10("MaxChunksAhead", DaviString::Format("%d", m_unk0x00).Text())
                    ->Unk0x004dd850()
                    .ToFloat();
    m_unk0x04 = (int) p_category->Unk0x004dca10("MaxChunksBehind", DaviString::Format("%d", m_unk0x04).Text())
                    ->Unk0x004dd850()
                    .ToFloat();
    m_unk0x08 = p_category->Unk0x004dca10("BoldnessMaxChunksAhead", DaviString::Format("%f", m_unk0x08).Text())
                    ->Unk0x004dd850()
                    .ToFloat();
    m_unk0x0c = p_category->Unk0x004dca10("SpeedFactorMaxChunksAhead", DaviString::Format("%f", m_unk0x0c).Text())
                    ->Unk0x004dd850()
                    .ToFloat();
    m_unk0x10 = p_category->Unk0x004dca10("BoldnessNearPlayer", DaviString::Format("%f", m_unk0x10).Text())
                    ->Unk0x004dd850()
                    .ToFloat();
    m_unk0x14 = p_category->Unk0x004dca10("SpeedFactorNearPlayer", DaviString::Format("%f", m_unk0x14).Text())
                    ->Unk0x004dd850()
                    .ToFloat();
    m_unk0x18 = p_category->Unk0x004dca10("BoldnessMaxChunksBehind", DaviString::Format("%f", m_unk0x18).Text())
                    ->Unk0x004dd850()
                    .ToFloat();
    m_unk0x1c = p_category->Unk0x004dca10("SpeedFactorMaxChunksBehind", DaviString::Format("%f", m_unk0x1c).Text())
                    ->Unk0x004dd850()
                    .ToFloat();
    m_unk0x20 = p_category->Unk0x004dca10("DebugFlag", "0")->Unk0x004dd850().ToBool();
}

class CUnkDriverGame {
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

class CUnkDriverSetup {
public:
    DaviString SectionName() const
    {
        DaviString name = DaviString::Format("GoalCruiseDifficulty%d", m_unk0x40);
        return name;
    }

    void Unk0x00523a60();

    char m_unk0x00[9];
    bool m_unk0x09; // 0x09
    char m_unk0x0a[0x0c - 0x0a];
    CUnkDriverGame* m_unk0x0c; // 0x0c
    float m_unk0x10;           // 0x10
    float m_unk0x14;           // 0x14
    float m_unk0x18;           // 0x18
    float m_unk0x1c;           // 0x1c
    float m_unk0x20;           // 0x20
    float m_unk0x24;           // 0x24
    bool m_unk0x28;            // 0x28
    bool m_unk0x29;            // 0x29
    bool m_unk0x2a;            // 0x2a
    float m_unk0x2c;           // 0x2c
    float m_unk0x30;           // 0x30
    float m_unk0x34;           // 0x34
    float m_unk0x38;           // 0x38
    float m_unk0x3c;           // 0x3c
    int m_unk0x40;             // 0x40: the difficulty
    char m_unk0x44[0x54 - 0x44];
    float m_unk0x54; // 0x54
    float m_unk0x58; // 0x58
    float m_unk0x5c; // 0x5c
    bool m_unk0x60;  // 0x60
};

// FUNCTION: KNIGHTRIDER 0x00523a60
void CUnkDriverSetup::Unk0x00523a60()
{
    CDaviIniDiskFile* file = m_unk0x0c->Unk0x5c();
    CDaviSettingCategory* category =
        reinterpret_cast<CDaviSettingList*>(file)->Unk0x004dc210(SectionName().Text());

    CDaviSettingInfo* minWeight =
        category->Unk0x004dca10("MinWeight", DaviString::Format("%f", m_unk0x10).Text());
    CDaviSettingInfo* maxWeight =
        category->Unk0x004dca10("MaxWeight", DaviString::Format("%f", m_unk0x14).Text());
    CDaviSettingInfo* maxDistance =
        category->Unk0x004dca10("MaxDistanceToWaypoint", DaviString::Format("%f", m_unk0x18).Text());
    CDaviSettingInfo* minCornerSpeed =
        category->Unk0x004dca10("MinCornerSpeed", DaviString::Format("%f", m_unk0x1c).Text());
    CDaviSettingInfo* maxCornerSpeed =
        category->Unk0x004dca10("MaxCornerSpeed", DaviString::Format("%f", m_unk0x20).Text());
    CDaviSettingInfo* timeBeforeBackup =
        category->Unk0x004dca10("TimeBeforeBackup", DaviString::Format("%f", m_unk0x24).Text());
    CDaviSettingInfo* useOldCode = category->Unk0x004dca10("UseOldCode", "0");
    CDaviSettingInfo* debugFlag = category->Unk0x004dca10("DebugFlag", "0");
    CDaviSettingInfo* useCatchup = category->Unk0x004dca10("UseCatchup", "1");
    CDaviSettingInfo* checkAllowRacer = category->Unk0x004dca10("CheckAllowRacerFlag", "1");
    CDaviSettingInfo* minTimeBeforeConfused = category->Unk0x004dca10("MinTimeBeforeConfused", "30");
    CDaviSettingInfo* maxTimeBeforeConfused = category->Unk0x004dca10("MaxTimeBeforeConfused", "30");
    CDaviSettingInfo* minConfusedTime = category->Unk0x004dca10("MinConfusedTime", "0");
    CDaviSettingInfo* maxConfusedTime = category->Unk0x004dca10("MaxConfusedTime", "0");
    CDaviSettingInfo* sharperCorner = category->Unk0x004dca10("SharperCornerFactor", "1");

    m_unk0x10 = minWeight->Unk0x004dd850().ToFloat();
    m_unk0x14 = maxWeight->Unk0x004dd850().ToFloat();
    m_unk0x18 = maxDistance->Unk0x004dd850().ToFloat();
    m_unk0x1c = minCornerSpeed->Unk0x004dd850().ToFloat();
    m_unk0x20 = maxCornerSpeed->Unk0x004dd850().ToFloat();
    m_unk0x24 = timeBeforeBackup->Unk0x004dd850().ToFloat();
    m_unk0x28 = useOldCode->Unk0x004dd850().ToBool();
    m_unk0x2a = useCatchup->Unk0x004dd850().ToBool();
    m_unk0x29 = checkAllowRacer->Unk0x004dd850().ToBool();
    m_unk0x2c = minTimeBeforeConfused->Unk0x004dd850().ToFloat();
    m_unk0x30 = maxTimeBeforeConfused->Unk0x004dd850().ToFloat();
    m_unk0x34 = minConfusedTime->Unk0x004dd850().ToFloat();
    m_unk0x38 = maxConfusedTime->Unk0x004dd850().ToFloat();
    m_unk0x3c = sharperCorner->Unk0x004dd850().ToFloat();
    m_unk0x09 = debugFlag->Unk0x004dd850().ToBool();
    file->Save();
    m_unk0x54 = Unk0x004de9a0(m_unk0x2c, m_unk0x30);
    m_unk0x58 = g_unk0x00613b5c;
    m_unk0x5c = 1.0f;
    m_unk0x60 = true;
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004de9a0
float Unk0x004de9a0(float p_from, float p_to)
{
    return static_cast<float>(rand() % 10000) * (p_to - p_from) * 0.0001f + p_from;
}
#pragma auto_inline(on)
