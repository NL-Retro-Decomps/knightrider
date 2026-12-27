// The records of the fixed database: one function per table that makes an empty record and names its
// properties. The class names are the game's (from its RTTI), as are the names of the properties (from the
// program's texts). The names of the functions and members are ours.

#include "fixed_record.h"

// VTABLE: KNIGHTRIDER 0x00616928
class CAdventure : public CFixedRecord {
public:
    CAdventure()
    {
        {
            CFixedPropFKListType type;
            m_unk0x18 = Add("MissionIds", type);
        }
        static_cast<CFixedPropFKList*>(m_unk0x18.Get())->SetTarget("Mission");
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x00535910
CFixedRecord* NewCAdventure()
{
    return new CAdventure;
}

// SYNTHETIC: KNIGHTRIDER 0x00535a00
// CAdventure::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00616938
class CMission : public CFixedRecord {
public:
    CMission()
    {
        {
            CFixedPropFKListType type;
            m_unk0x18 = Add("TrackMissionIds", type);
        }
        static_cast<CFixedPropFKList*>(m_unk0x18.Get())->SetTarget("TrackMission");
        {
            CFixedPropStringType type;
            m_unk0x1c = Add("Name", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x20 = Add("TextId", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
    CDaviRCPtr<CFixedProperty> m_unk0x20; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x00535ab0
CFixedRecord* NewCMission()
{
    return new CMission;
}

// SYNTHETIC: KNIGHTRIDER 0x00535c70
// CMission::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00616968
class CTarget : public CFixedRecord {
public:
    CTarget()
    {
        {
            CFixedPropStringType type;
            m_unk0x18 = Add("Name", type);
        }
        {
            CFixedPropFKType type;
            m_unk0x1c = Add("TargetKindId", type);
        }
        static_cast<CFixedPropFK*>(m_unk0x1c.Get())->SetTarget("TargetKind");
        {
            CFixedPropStringType type;
            m_unk0x20 = Add("InspectObjectFilename", type);
        }
        {
            CFixedPropStringType type;
            m_unk0x24 = Add("Description", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x28 = Add("DescriptionTextId", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
    CDaviRCPtr<CFixedProperty> m_unk0x20; // 0x20
    CDaviRCPtr<CFixedProperty> m_unk0x24; // 0x24
    CDaviRCPtr<CFixedProperty> m_unk0x28; // 0x28
};

// FUNCTION: KNIGHTRIDER 0x005372f0
CFixedRecord* NewCTarget()
{
    return new CTarget;
}

// VTABLE: KNIGHTRIDER 0x00616970
class CTargetKind : public CFixedRecord {
public:
    CTargetKind()
    {
        {
            CFixedPropStringType type;
            m_unk0x18 = Add("Name", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x1c = Add("TextId", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x20 = Add("ScanDistance", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x24 = Add("ScanTime", type);
        }
        {
            CFixedPropStringType type;
            m_unk0x28 = Add("SoundNameScanStart", type);
        }
        {
            CFixedPropStringType type;
            m_unk0x2c = Add("SoundNameScanProgress", type);
        }
        {
            CFixedPropStringType type;
            m_unk0x30 = Add("SoundNameScanSuccess", type);
        }
        {
            CFixedPropStringType type;
            m_unk0x34 = Add("SoundNameScanFail", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
    CDaviRCPtr<CFixedProperty> m_unk0x20; // 0x20
    CDaviRCPtr<CFixedProperty> m_unk0x24; // 0x24
    CDaviRCPtr<CFixedProperty> m_unk0x28; // 0x28
    CDaviRCPtr<CFixedProperty> m_unk0x2c; // 0x2c
    CDaviRCPtr<CFixedProperty> m_unk0x30; // 0x30
    CDaviRCPtr<CFixedProperty> m_unk0x34; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x005375f0
CFixedRecord* NewCTargetKind()
{
    return new CTargetKind;
}

// SYNTHETIC: KNIGHTRIDER 0x00537890
// CTargetKind::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00616978
class CTrack : public CFixedRecord {
public:
    CTrack()
    {
        {
            CFixedPropStringType type;
            m_unk0x18 = Add("Filename", type);
        }
        {
            CFixedPropStringType type;
            m_unk0x1c = Add("IniFilename", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x20 = Add("HasTraffic", type);
        }
        {
            CFixedPropStringType type;
            m_unk0x24 = Add("MiniMapFilename", type);
        }
        {
            CFixedPropStringType type;
            m_unk0x28 = Add("SoundIniFilename", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x2c = Add("OpponentsReceiveDamageFromTraffic", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
    CDaviRCPtr<CFixedProperty> m_unk0x20; // 0x20
    CDaviRCPtr<CFixedProperty> m_unk0x24; // 0x24
    CDaviRCPtr<CFixedProperty> m_unk0x28; // 0x28
    CDaviRCPtr<CFixedProperty> m_unk0x2c; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x00537980
CFixedRecord* NewCTrack()
{
    return new CTrack;
}

// SYNTHETIC: KNIGHTRIDER 0x00538340
// CTrack::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00616980
class CExteriorCamera : public CFixedRecord {
public:
    CExteriorCamera()
    {
        {
            CFixedPropStringType type;
            m_unk0x18 = Add("Name", type);
        }
        {
            CFixedPropStringType type;
            m_unk0x1c = Add("IniFilename", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x00537bb0
CFixedRecord* NewCExteriorCamera()
{
    return new CExteriorCamera;
}

// SYNTHETIC: KNIGHTRIDER 0x005385b0
// CExteriorCamera::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00616988
class CSpeech : public CFixedRecord {
public:
    CSpeech()
    {
        {
            CFixedPropStringType type;
            m_unk0x18 = Add("SoundHandle", type);
        }
        {
            CFixedPropFKType type;
            m_unk0x1c = Add("CharacterId", type);
        }
        static_cast<CFixedPropFK*>(m_unk0x1c.Get())->SetTarget("Character");
        {
            CFixedPropIntListType type;
            m_unk0x20 = Add("TextId", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x24 = Add("EnglishSampleLength", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x28 = Add("FrenchSampleLength", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x2c = Add("GermanSampleLength", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
    CDaviRCPtr<CFixedProperty> m_unk0x20; // 0x20
    CDaviRCPtr<CFixedProperty> m_unk0x24; // 0x24
    CDaviRCPtr<CFixedProperty> m_unk0x28; // 0x28
    CDaviRCPtr<CFixedProperty> m_unk0x2c; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x00537d10
CFixedRecord* NewCSpeech()
{
    return new CSpeech;
}

// VTABLE: KNIGHTRIDER 0x00616990
class CSingleTrackList : public CFixedRecord {
public:
    CSingleTrackList()
    {
        {
            CFixedPropFKListType type;
            m_unk0x18 = Add("TrackMissionIds", type);
        }
        static_cast<CFixedPropFKList*>(m_unk0x18.Get())->SetTarget("TrackMission");
        {
            CFixedPropStringType type;
            m_unk0x1c = Add("Name", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x00537f60
CFixedRecord* NewCSingleTrackList()
{
    return new CSingleTrackList;
}

// VTABLE: KNIGHTRIDER 0x00616998
class CCar : public CFixedRecord {
public:
    CCar()
    {
        {
            CFixedPropStringType type;
            m_unk0x18 = Add("CarName", type);
        }
        {
            CFixedPropStringType type;
            m_unk0x1c = Add("Filename", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x20 = Add("AiCharacterID", type);
        }
        {
            CFixedPropStringType type;
            m_unk0x24 = Add("CarTypeName", type);
        }
        {
            CFixedPropFKType type;
            m_unk0x28 = Add("TargetId", type);
        }
        static_cast<CFixedPropFK*>(m_unk0x28.Get())->SetTarget("Target");
        {
            CFixedPropStringType type;
            m_unk0x2c = Add("MotionFilename", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
    CDaviRCPtr<CFixedProperty> m_unk0x20; // 0x20
    CDaviRCPtr<CFixedProperty> m_unk0x24; // 0x24
    CDaviRCPtr<CFixedProperty> m_unk0x28; // 0x28
    CDaviRCPtr<CFixedProperty> m_unk0x2c; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x005380f0
CFixedRecord* NewCCar()
{
    return new CCar;
}

// VTABLE: KNIGHTRIDER 0x006169a0
class CInitialHighscore : public CFixedRecord {
public:
    CInitialHighscore()
    {
        {
            CFixedPropFKType type;
            m_unk0x18 = Add("InitialGameScoreId", type);
        }
        static_cast<CFixedPropFK*>(m_unk0x18.Get())->SetTarget("InitialGameScore");
        {
            CFixedPropFKListType type;
            m_unk0x1c = Add("InitialTrackScoreIds", type);
        }
        static_cast<CFixedPropFKList*>(m_unk0x1c.Get())->SetTarget("InitialTrackScore");
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x00538420
CFixedRecord* NewCInitialHighscore()
{
    return new CInitialHighscore;
}

// VTABLE: KNIGHTRIDER 0x006169a8
class CInitialGameScore : public CFixedRecord {
public:
    CInitialGameScore()
    {
        {
            CFixedPropFKListType type;
            m_unk0x18 = Add("ScoreListIds", type);
        }
        static_cast<CFixedPropFKList*>(m_unk0x18.Get())->SetTarget("InitialScore");
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x00538680
CFixedRecord* NewCInitialGameScore()
{
    return new CInitialGameScore;
}

// VTABLE: KNIGHTRIDER 0x006169b0
class CInitialTrackScore : public CFixedRecord {
public:
    CInitialTrackScore()
    {
        {
            CFixedPropFKType type;
            m_unk0x18 = Add("TrackMissionId", type);
        }
        static_cast<CFixedPropFK*>(m_unk0x18.Get())->SetTarget("TrackMission");
        {
            CFixedPropFKListType type;
            m_unk0x1c = Add("ScoreListIds", type);
        }
        static_cast<CFixedPropFKList*>(m_unk0x1c.Get())->SetTarget("InitialScore");
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x00538770
CFixedRecord* NewCInitialTrackScore()
{
    return new CInitialTrackScore;
}

// VTABLE: KNIGHTRIDER 0x006169b8
class CInitialScore : public CFixedRecord {
public:
    CInitialScore()
    {
        {
            CFixedPropStringType type;
            m_unk0x18 = Add("Name", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x1c = Add("Points", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x00538900
CFixedRecord* NewCInitialScore()
{
    return new CInitialScore;
}

// VTABLE: KNIGHTRIDER 0x006169c0
class CTrafficCollisionWarningList : public CFixedRecord {
public:
    CTrafficCollisionWarningList()
    {
        {
            CFixedPropStringType type;
            m_unk0x18 = Add("Name", type);
        }
        {
            CFixedPropFKListType type;
            m_unk0x1c = Add("TrafficCollisionWarningIds", type);
        }
        static_cast<CFixedPropFKList*>(m_unk0x1c.Get())->SetTarget("TrafficCollisionWarning");
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x00538a60
CFixedRecord* NewCTrafficCollisionWarningList()
{
    return new CTrafficCollisionWarningList;
}

// VTABLE: KNIGHTRIDER 0x006169c8
class CTrafficCollisionWarning : public CFixedRecord {
public:
    CTrafficCollisionWarning()
    {
        {
            CFixedPropIntType type;
            m_unk0x18 = Add("TextId", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x1c = Add("MaxValue", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x00538be0
CFixedRecord* NewCTrafficCollisionWarning()
{
    return new CTrafficCollisionWarning;
}

// VTABLE: KNIGHTRIDER 0x006169d0
class CSlideShow : public CFixedRecord {
public:
    CSlideShow()
    {
        {
            CFixedPropStringType type;
            m_unk0x18 = Add("NifFilename", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x00538d40
CFixedRecord* NewCSlideShow()
{
    return new CSlideShow;
}

// VTABLE: KNIGHTRIDER 0x006169e0
class CCommonDifficultySettings : public CFixedRecord {
public:
    CCommonDifficultySettings()
    {
        {
            CFixedPropStringType type;
            m_unk0x18 = Add("Name", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x1c = Add("PointsMultiplier", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x20 = Add("RetryCountBeforeSkip", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x24 = Add("Order", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
    CDaviRCPtr<CFixedProperty> m_unk0x20; // 0x20
    CDaviRCPtr<CFixedProperty> m_unk0x24; // 0x24
};

// FUNCTION: KNIGHTRIDER 0x00539870
CFixedRecord* NewCCommonDifficultySettings()
{
    return new CCommonDifficultySettings;
}

// SYNTHETIC: KNIGHTRIDER 0x00539e80
// CCommonDifficultySettings::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006169f0
class CSubMissionKind : public CFixedRecord {
public:
    CSubMissionKind()
    {
        {
            CFixedPropStringType type;
            m_unk0x18 = Add("Name", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x1c = Add("TimeBonusPoints", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x20 = Add("DamageBonusPoints", type);
        }
        {
            CFixedPropFloatType type;
            m_unk0x24 = Add("RotationSpeedFactor", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
    CDaviRCPtr<CFixedProperty> m_unk0x20; // 0x20
    CDaviRCPtr<CFixedProperty> m_unk0x24; // 0x24
};

// FUNCTION: KNIGHTRIDER 0x00539a30
CFixedRecord* NewCSubMissionKind()
{
    return new CSubMissionKind;
}

// VTABLE: KNIGHTRIDER 0x006169f8
class CDifficultySettings : public CFixedRecord {
public:
    CDifficultySettings()
    {
        {
            CFixedPropIntType type;
            m_unk0x18 = Add("Time", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x00539bf0
CFixedRecord* NewCDifficultySettings()
{
    return new CDifficultySettings;
}

// VTABLE: KNIGHTRIDER 0x00616a00
class CDifficultyValues : public CFixedRecord {
public:
    CDifficultyValues()
    {
        {
            CFixedPropFloatType type;
            m_unk0x18 = Add("Easy", type);
        }
        {
            CFixedPropFloatType type;
            m_unk0x1c = Add("Medium", type);
        }
        {
            CFixedPropFloatType type;
            m_unk0x20 = Add("Hard", type);
        }
        {
            CFixedPropStringType type;
            m_unk0x24 = Add("Name", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
    CDaviRCPtr<CFixedProperty> m_unk0x20; // 0x20
    CDaviRCPtr<CFixedProperty> m_unk0x24; // 0x24
};

// FUNCTION: KNIGHTRIDER 0x00539cc0
CFixedRecord* NewCDifficultyValues()
{
    return new CDifficultyValues;
}

// VTABLE: KNIGHTRIDER 0x00616a08
class CAnimation : public CFixedRecord {
public:
    CAnimation()
    {
        {
            CFixedPropStringType type;
            m_unk0x18 = Add("Filename", type);
        }
        {
            CFixedPropIntType type;
            m_unk0x1c = Add("LanguageDependent", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x00539f40
CFixedRecord* NewCAnimation()
{
    return new CAnimation;
}

// VTABLE: KNIGHTRIDER 0x00616a10
class CCharacter : public CFixedRecord {
public:
    CCharacter()
    {
        {
            CFixedPropStringType type;
            m_unk0x18 = Add("Name", type);
        }
        {
            CFixedPropStringType type;
            m_unk0x1c = Add("SpeechAnimationFilename", type);
        }
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
    CDaviRCPtr<CFixedProperty> m_unk0x1c; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x0053a0a0
CFixedRecord* NewCCharacter()
{
    return new CCharacter;
}
