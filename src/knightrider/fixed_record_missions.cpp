// Records of the fixed database: one function per table that makes an empty record and names its
// properties. The class names are the game's (from its RTTI), as are the names of the properties (from the
// program's texts). The names of the functions and members are ours.

#include "fixed_record.h"

// As in fixed_record_types.cpp; that the original was built with it is SPECULATIVE.
#pragma inline_depth(5)

// VTABLE: KNIGHTRIDER 0x00616950
class CTrackMission : public CFixedRecord {
public:
    CTrackMission();

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
    CDaviRCPtr<CFixedProperty> m_unk0x20; // 0x20
    CDaviRCPtr<CFixedProperty> m_unk0x24; // 0x24
    CDaviRCPtr<CFixedProperty> m_unk0x28; // 0x28
    CDaviRCPtr<CFixedProperty> m_unk0x2c; // 0x2c
    CDaviRCPtr<CFixedProperty> m_unk0x30; // 0x30
    CDaviRCPtr<CFixedProperty> m_unk0x34; // 0x34
    CDaviRCPtr<CFixedProperty> m_unk0x38; // 0x38
    CDaviRCPtr<CFixedProperty> m_unk0x3c; // 0x3c
    CDaviRCPtr<CFixedProperty> m_unk0x40; // 0x40
    CDaviRCPtr<CFixedProperty> m_unk0x44; // 0x44
    CDaviRCPtr<CFixedProperty> m_unk0x48; // 0x48
    CDaviRCPtr<CFixedProperty> m_unk0x4c; // 0x4c
    CDaviRCPtr<CFixedProperty> m_unk0x50; // 0x50
    CDaviRCPtr<CFixedProperty> m_unk0x54; // 0x54
    CDaviRCPtr<CFixedProperty> m_unk0x58; // 0x58
};

// FUNCTION: KNIGHTRIDER 0x00535d80
CTrackMission::CTrackMission()
{
    CFixedPropFKListType type18;
    m_unk0x18 = Add("SubMissionIds", type18);
    static_cast<CFixedPropFKList*>(m_unk0x18.Get())->SetTarget("SubMission");
    CFixedPropFKType type1c;
    m_unk0x1c = Add("TrackId", type1c);
    static_cast<CFixedPropFK*>(m_unk0x1c.Get())->SetTarget("Track");
    CFixedPropFKType type20;
    m_unk0x20 = Add("PlayerCarId", type20);
    static_cast<CFixedPropFK*>(m_unk0x20.Get())->SetTarget("Car");
    CFixedPropIntType type24;
    m_unk0x24 = Add("InitialLocked", type24);
    CFixedPropFKListType type28;
    m_unk0x28 = Add("IntroSlideShowIds", type28);
    static_cast<CFixedPropFKList*>(m_unk0x28.Get())->SetTarget("SlideShow");
    CFixedPropFKListType type2c;
    m_unk0x2c = Add("OutroSlideShowIds", type2c);
    static_cast<CFixedPropFKList*>(m_unk0x2c.Get())->SetTarget("SlideShow");
    CFixedPropFKType type30;
    m_unk0x30 = Add("IntroAnimationId", type30);
    static_cast<CFixedPropFK*>(m_unk0x30.Get())->SetTarget("Animation");
    CFixedPropFKType type34;
    m_unk0x34 = Add("OutroAnimationId", type34);
    static_cast<CFixedPropFK*>(m_unk0x34.Get())->SetTarget("Animation");
    CFixedPropIntType type38;
    m_unk0x38 = Add("InfoTextId", type38);
    CFixedPropStringType type3c;
    m_unk0x3c = Add("Name", type3c);
    CFixedPropIntListType type40;
    m_unk0x40 = Add("IntroSlideShowTextId", type40);
    CFixedPropIntListType type44;
    m_unk0x44 = Add("OutroSlideShowTextId", type44);
    CFixedPropIntType type48;
    m_unk0x48 = Add("NameTextId", type48);
    CFixedPropIntType type4c;
    m_unk0x4c = Add("GoalTextId", type4c);
    CFixedPropIntType type50;
    m_unk0x50 = Add("CompletedTextId", type50);
    CFixedPropIntType type54;
    m_unk0x54 = Add("LoadingTextId", type54);
    CFixedPropIntType type58;
    m_unk0x58 = Add("FadeoutDuration", type58);
}

// The function list counts this factory and the constructor it jumps to as one, so it cannot be compared.
// STUB: KNIGHTRIDER 0x00535d60
CFixedRecord* NewCTrackMission()
{
    return new CTrackMission;
}

// SYNTHETIC: KNIGHTRIDER 0x00536760
// CTrackMission::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00616960
class CSubMission : public CFixedRecord {
public:
    CSubMission();

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
    CDaviRCPtr<CFixedProperty> m_unk0x20; // 0x20
    CDaviRCPtr<CFixedProperty> m_unk0x24; // 0x24
    CDaviRCPtr<CFixedProperty> m_unk0x28; // 0x28
    CDaviRCPtr<CFixedProperty> m_unk0x2c; // 0x2c
    CDaviRCPtr<CFixedProperty> m_unk0x30; // 0x30
    CDaviRCPtr<CFixedProperty> m_unk0x34; // 0x34
    CDaviRCPtr<CFixedProperty> m_unk0x38; // 0x38
    CDaviRCPtr<CFixedProperty> m_unk0x3c; // 0x3c
    CDaviRCPtr<CFixedProperty> m_unk0x40; // 0x40
    CDaviRCPtr<CFixedProperty> m_unk0x44; // 0x44
    CDaviRCPtr<CFixedProperty> m_unk0x48; // 0x48
    CDaviRCPtr<CFixedProperty> m_unk0x4c; // 0x4c
    CDaviRCPtr<CFixedProperty> m_unk0x50; // 0x50
    CDaviRCPtr<CFixedProperty> m_unk0x54; // 0x54
};

// FUNCTION: KNIGHTRIDER 0x005368e0
CSubMission::CSubMission()
{
    CFixedPropStringType type18;
    m_unk0x18 = Add("ScriptFilename", type18);
    CFixedPropStringType type1c;
    m_unk0x1c = Add("SwitchCameraName", type1c);
    CFixedPropFKListType type20;
    m_unk0x20 = Add("TargetIds", type20);
    static_cast<CFixedPropFKList*>(m_unk0x20.Get())->SetTarget("Target");
    CFixedPropFKListType type24;
    m_unk0x24 = Add("BriefingSpeechIds", type24);
    static_cast<CFixedPropFKList*>(m_unk0x24.Get())->SetTarget("Speech");
    CFixedPropFloatListType type28;
    m_unk0x28 = Add("DelayBeforeSpeech", type28);
    CFixedPropFKListType type2c;
    m_unk0x2c = Add("BriefingSuccessSpeechIds", type2c);
    static_cast<CFixedPropFKList*>(m_unk0x2c.Get())->SetTarget("Speech");
    CFixedPropFloatListType type30;
    m_unk0x30 = Add("DelaySuccessBeforeSpeech", type30);
    CFixedPropIntType type34;
    m_unk0x34 = Add("DelayAfterAllSpeech", type34);
    CFixedPropIntType type38;
    m_unk0x38 = Add("KindOfDisplay", type38);
    CFixedPropFKListType type3c;
    m_unk0x3c = Add("EnemyCarIds", type3c);
    static_cast<CFixedPropFKList*>(m_unk0x3c.Get())->SetTarget("Car");
    CFixedPropIntType type40;
    m_unk0x40 = Add("CompletionPoints", type40);
    CFixedPropFKType type44;
    m_unk0x44 = Add("SubMissionKindId", type44);
    static_cast<CFixedPropFK*>(m_unk0x44.Get())->SetTarget("SubMissionKind");
    CFixedPropFKListType type48;
    m_unk0x48 = Add("DifficultyValuesIds", type48);
    static_cast<CFixedPropFKList*>(m_unk0x48.Get())->SetTarget("DifficultyValues");
    CFixedPropIntType type4c;
    m_unk0x4c = Add("DurationPar", type4c);
    CFixedPropIntType type50;
    m_unk0x50 = Add("ObjectiveTextId", type50);
    CFixedPropIntType type54;
    m_unk0x54 = Add("EnableKittDuringBriefing", type54);
}

// The function list counts this factory and the constructor it jumps to as one, so it cannot be compared.
// STUB: KNIGHTRIDER 0x005368c0
CFixedRecord* NewCSubMission()
{
    return new CSubMission;
}

// SYNTHETIC: KNIGHTRIDER 0x00537210
// CSubMission::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006169d8
class CCommonSettings : public CFixedRecord {
public:
    CCommonSettings();

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
    CDaviRCPtr<CFixedProperty> m_unk0x20; // 0x20
    CDaviRCPtr<CFixedProperty> m_unk0x24; // 0x24
    CDaviRCPtr<CFixedProperty> m_unk0x28; // 0x28
    CDaviRCPtr<CFixedProperty> m_unk0x2c; // 0x2c
    CDaviRCPtr<CFixedProperty> m_unk0x30; // 0x30
    CDaviRCPtr<CFixedProperty> m_unk0x34; // 0x34
    CDaviRCPtr<CFixedProperty> m_unk0x38; // 0x38
    CDaviRCPtr<CFixedProperty> m_unk0x3c; // 0x3c
    CDaviRCPtr<CFixedProperty> m_unk0x40; // 0x40
    CDaviRCPtr<CFixedProperty> m_unk0x44; // 0x44
    CDaviRCPtr<CFixedProperty> m_unk0x48; // 0x48
    CDaviRCPtr<CFixedProperty> m_unk0x4c; // 0x4c
    CDaviRCPtr<CFixedProperty> m_unk0x50; // 0x50
    CDaviRCPtr<CFixedProperty> m_unk0x54; // 0x54
    CDaviRCPtr<CFixedProperty> m_unk0x58; // 0x58
    CDaviRCPtr<CFixedProperty> m_unk0x5c; // 0x5c
    CDaviRCPtr<CFixedProperty> m_unk0x60; // 0x60
};

// FUNCTION: KNIGHTRIDER 0x00538e30
CCommonSettings::CCommonSettings()
{
    CFixedPropIntType type18;
    m_unk0x18 = Add("InitialMusicVolume", type18);
    CFixedPropIntType type1c;
    m_unk0x1c = Add("InitialEffectVolume", type1c);
    CFixedPropIntType type20;
    m_unk0x20 = Add("InitialDualShockMode", type20);
    CFixedPropIntType type24;
    m_unk0x24 = Add("DefaultForwardKey", type24);
    CFixedPropIntType type28;
    m_unk0x28 = Add("DefaultReverseKey", type28);
    CFixedPropIntType type2c;
    m_unk0x2c = Add("DefaultBrakeKey", type2c);
    CFixedPropIntType type30;
    m_unk0x30 = Add("DefaultSteerLeftKey", type30);
    CFixedPropIntType type34;
    m_unk0x34 = Add("DefaultSteerRightKey", type34);
    CFixedPropIntType type38;
    m_unk0x38 = Add("DefaultTurboBoostKey", type38);
    CFixedPropIntType type3c;
    m_unk0x3c = Add("DefaultSuperPursuitKey", type3c);
    CFixedPropIntType type40;
    m_unk0x40 = Add("DefaultNightVisionKey", type40);
    CFixedPropIntType type44;
    m_unk0x44 = Add("DefaultSwitchCameraKey", type44);
    CFixedPropIntType type48;
    m_unk0x48 = Add("DefaultNextTargetKey", type48);
    CFixedPropIntType type4c;
    m_unk0x4c = Add("DefaultPreviousTargetKey", type4c);
    CFixedPropIntType type50;
    m_unk0x50 = Add("DefaultScanKey", type50);
    CFixedPropIntType type54;
    m_unk0x54 = Add("DefaultSkiLeftKey", type54);
    CFixedPropIntType type58;
    m_unk0x58 = Add("DefaultSkiRightKey", type58);
    CFixedPropIntType type5c;
    m_unk0x5c = Add("DefaultRespawnKey", type5c);
    CFixedPropIntType type60;
    m_unk0x60 = Add("DefaultQuitKey", type60);
}

// The function list counts this factory and the constructor it jumps to as one, so it cannot be compared.
// STUB: KNIGHTRIDER 0x00538e10
CFixedRecord* NewCCommonSettings()
{
    return new CCommonSettings;
}

// SYNTHETIC: KNIGHTRIDER 0x00539770
// CCommonSettings::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x00536850
// CFixedRecord::~CFixedRecord
