// Making the tables of the game: one for every kind of record, each with the type that makes its records and the name of
// the file that they are read from. The program calls this class CAppDatabase (from its RTTI, as are CFixedDatabase,
// CDaviObjectNoCopy, CFixedTable, CFixedRecordType and the 25 types, which are inside CAppDatabase there).
// CUnkManyPointers is the name that application_play_setup.cpp, application_end.cpp and many_pointers_destructor.cpp give
// it, and CUnkTableSet, here the base CFixedDatabase, that of list_adds_and_named_lines.cpp. The members are named after
// the texts of their tables; Create and the names of the members are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviIniFile;
class CFixedRecord;
class CUnk0x0043fd20;

// What makes the records of one table.
// VTABLE: KNIGHTRIDER 0x00616a18
class CFixedRecordType : public CDaviRC {
public:
    // FUNCTION: KNIGHTRIDER 0x0053a290
    CFixedRecordType() {}

    virtual CFixedRecord* Create() = 0; // vtable+0x04
};

// Each Create is a function of fixed_record_adventure.cpp, fixed_record_missions.cpp or fixed_record_types.cpp, which
// have them as functions without a class.
// VTABLE: KNIGHTRIDER 0x0061690c
class CAdventureType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x00616900
class CMissionType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x006168f4
class CTrackMissionType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x006168e8
class CSubMissionType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x006168dc
class CTargetType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x006168d0
class CTargetKindType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x006168c4
class CTrackType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x006168b8
class CExteriorCameraType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x006168ac
class CSpeechType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x006168a0
class CSingleTrackListType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x00616894
class CCarType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x00616888
class CInitialHighscoreType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x0061687c
class CInitialGameScoreType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x00616870
class CInitialTrackScoreType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x00616864
class CInitialScoreType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x00616858
class CTrafficCollisionWarningListType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x0061684c
class CTrafficCollisionWarningType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x00616840
class CSlideShowType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x00616834
class CCommonSettingsType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x00616828
class CCommonDifficultySettingsType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x0061681c
class CSubMissionKindType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x00616810
class CDifficultySettingsType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x00616804
class CDifficultyValuesType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x006167f8
class CAnimationType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

// VTABLE: KNIGHTRIDER 0x006167ec
class CCharacterType : public CFixedRecordType {
public:
    virtual CFixedRecord* Create();
};

class CFixedTable : public CDaviRC {
public:
    void Unk0x0043fcd0(const CDaviRCPtr<CFixedRecordType>& p_type); // sibling_shapes.cpp: sets its type
    void Unk0x0043fd30(const DaviString& p_file);                   // leaf_getters_50f.cpp: sets the name of its file
};

struct IniUse;

// The constructor that the linker kept for all rows of pointers (0x004a8570, ini_statistics.cpp).
template <>
class DaviArray<IniUse*> {
public:
    DaviArray();
    ~DaviArray();

    IniUse** m_items; // 0x00
    int m_count;      // 0x04
    int m_capacity;   // 0x08
};

// Stands for CDaviObject. That it has a constructor too, and a row with a destructor below, was found by trying: how many
// of the releases are put in place at the end of 0x00534290 depends on it.
class CUnkObject {
public:
    CUnkObject() {}
    ~CUnkObject() {}
};

class CDaviObjectNoCopy : public CUnkObject {};

class CUnkTableSet : public CDaviObjectNoCopy {
public:
    virtual CDaviIniFile* Unk0x0053a200(CUnk0x0043fd20* p_named) = 0; // vtable+0x00

    CDaviRCPtr<CFixedTable> Unk0x0043ead0(const DaviString& p_name); // makes a table with this name and keeps it

    DaviArray<IniUse*> m_tables; // 0x04: of counted pointers to the tables
};

// CAppDatabase in the program.
// VTABLE: KNIGHTRIDER 0x00616918
class CUnkManyPointers : public CUnkTableSet {
public:
    CUnkManyPointers();

    virtual CDaviIniFile* Unk0x0053a200(CUnk0x0043fd20* p_named); // ini_file_openers.cpp: CUnkDatabaseFile

    CDaviRCPtr<CFixedTable> m_adventure; // 0x10
    CDaviRCPtr<CFixedTable> m_mission; // 0x14
    CDaviRCPtr<CFixedTable> m_trackMission; // 0x18
    CDaviRCPtr<CFixedTable> m_subMission; // 0x1c
    CDaviRCPtr<CFixedTable> m_target; // 0x20
    CDaviRCPtr<CFixedTable> m_targetKind; // 0x24
    CDaviRCPtr<CFixedTable> m_track; // 0x28
    CDaviRCPtr<CFixedTable> m_exteriorCamera; // 0x2c
    CDaviRCPtr<CFixedTable> m_speech; // 0x30
    CDaviRCPtr<CFixedTable> m_singleTrackList; // 0x34
    CDaviRCPtr<CFixedTable> m_car; // 0x38
    CDaviRCPtr<CFixedTable> m_initialHighscore; // 0x3c
    CDaviRCPtr<CFixedTable> m_initialGameScore; // 0x40
    CDaviRCPtr<CFixedTable> m_initialTrackScore; // 0x44
    CDaviRCPtr<CFixedTable> m_initialScore; // 0x48
    CDaviRCPtr<CFixedTable> m_trafficCollisionWarningList; // 0x4c
    CDaviRCPtr<CFixedTable> m_trafficCollisionWarning; // 0x50
    CDaviRCPtr<CFixedTable> m_slideShow; // 0x54
    CDaviRCPtr<CFixedTable> m_commonSettings; // 0x58
    CDaviRCPtr<CFixedTable> m_commonDifficultySettings; // 0x5c
    CDaviRCPtr<CFixedTable> m_subMissionKind; // 0x60
    CDaviRCPtr<CFixedTable> m_difficultySettings; // 0x64
    CDaviRCPtr<CFixedTable> m_difficultyValues; // 0x68
    CDaviRCPtr<CFixedTable> m_animation; // 0x6c
    CDaviRCPtr<CFixedTable> m_character; // 0x70
};

// Does not match yet: in the block of the exterior cameras the original has the constructor of CFixedRecordType in place,
// with a call of that of CDaviRC (0x00422330, at 0x005349ba), and here the compiler calls the constructor of CFixedRecordType (0x0053a290),
// as both do in every block after it.
// FUNCTION: KNIGHTRIDER 0x00534290
CUnkManyPointers::CUnkManyPointers()
{
    m_adventure = Unk0x0043ead0("Adventure");
    m_adventure->Unk0x0043fcd0(new CAdventureType);
    m_adventure->Unk0x0043fd30("FD_Adventure.ini");

    m_mission = Unk0x0043ead0("Mission");
    m_mission->Unk0x0043fcd0(new CMissionType);
    m_mission->Unk0x0043fd30("FD_Mission.ini");

    m_trackMission = Unk0x0043ead0("TrackMission");
    m_trackMission->Unk0x0043fcd0(new CTrackMissionType);
    m_trackMission->Unk0x0043fd30("FD_TrackMission.ini");

    m_subMission = Unk0x0043ead0("SubMission");
    m_subMission->Unk0x0043fcd0(new CSubMissionType);
    m_subMission->Unk0x0043fd30("FD_SubMission.ini");

    m_target = Unk0x0043ead0("Target");
    m_target->Unk0x0043fcd0(new CTargetType);
    m_target->Unk0x0043fd30("FD_Target.ini");

    m_targetKind = Unk0x0043ead0("TargetKind");
    m_targetKind->Unk0x0043fcd0(new CTargetKindType);
    m_targetKind->Unk0x0043fd30("FD_TargetKind.ini");

    m_track = Unk0x0043ead0("Track");
    m_track->Unk0x0043fcd0(new CTrackType);
    m_track->Unk0x0043fd30("FD_Track.ini");

    m_exteriorCamera = Unk0x0043ead0("ExteriorCamera");
    m_exteriorCamera->Unk0x0043fcd0(new CExteriorCameraType);
    m_exteriorCamera->Unk0x0043fd30("FD_ExteriorCamera.ini");

    m_speech = Unk0x0043ead0("Speech");
    m_speech->Unk0x0043fcd0(new CSpeechType);
    m_speech->Unk0x0043fd30("FD_Speech.ini");

    m_singleTrackList = Unk0x0043ead0("SingleTrackList");
    m_singleTrackList->Unk0x0043fcd0(new CSingleTrackListType);
    m_singleTrackList->Unk0x0043fd30("FD_SingleTrackList.ini");

    m_car = Unk0x0043ead0("Car");
    m_car->Unk0x0043fcd0(new CCarType);
    m_car->Unk0x0043fd30("FD_Car.ini");

    m_initialHighscore = Unk0x0043ead0("InitialHighscore");
    m_initialHighscore->Unk0x0043fcd0(new CInitialHighscoreType);
    m_initialHighscore->Unk0x0043fd30("FD_InitialHighscore.ini");

    m_initialGameScore = Unk0x0043ead0("InitialGameScore");
    m_initialGameScore->Unk0x0043fcd0(new CInitialGameScoreType);
    m_initialGameScore->Unk0x0043fd30("FD_InitialGameScore.ini");

    m_initialTrackScore = Unk0x0043ead0("InitialTrackScore");
    m_initialTrackScore->Unk0x0043fcd0(new CInitialTrackScoreType);
    m_initialTrackScore->Unk0x0043fd30("FD_InitialTrackScore.ini");

    m_initialScore = Unk0x0043ead0("InitialScore");
    m_initialScore->Unk0x0043fcd0(new CInitialScoreType);
    m_initialScore->Unk0x0043fd30("FD_InitialScore.ini");

    m_trafficCollisionWarningList = Unk0x0043ead0("TrafficCollisionWarningList");
    m_trafficCollisionWarningList->Unk0x0043fcd0(new CTrafficCollisionWarningListType);
    m_trafficCollisionWarningList->Unk0x0043fd30("FD_TrafficCollisionWarningList.ini");

    m_trafficCollisionWarning = Unk0x0043ead0("TrafficCollisionWarning");
    m_trafficCollisionWarning->Unk0x0043fcd0(new CTrafficCollisionWarningType);
    m_trafficCollisionWarning->Unk0x0043fd30("FD_TrafficCollisionWarning.ini");

    m_slideShow = Unk0x0043ead0("SlideShow");
    m_slideShow->Unk0x0043fcd0(new CSlideShowType);
    m_slideShow->Unk0x0043fd30("FD_SlideShow.ini");

    m_commonSettings = Unk0x0043ead0("CommonSettings");
    m_commonSettings->Unk0x0043fcd0(new CCommonSettingsType);
    m_commonSettings->Unk0x0043fd30("FD_CommonSettings.ini");

    m_commonDifficultySettings = Unk0x0043ead0("CommonDifficultySettings");
    m_commonDifficultySettings->Unk0x0043fcd0(new CCommonDifficultySettingsType);
    m_commonDifficultySettings->Unk0x0043fd30("FD_CommonDifficultySettings.ini");

    m_subMissionKind = Unk0x0043ead0("SubMissionKind");
    m_subMissionKind->Unk0x0043fcd0(new CSubMissionKindType);
    m_subMissionKind->Unk0x0043fd30("FD_SubMissionKind.ini");

    m_difficultySettings = Unk0x0043ead0("DifficultySettings");
    m_difficultySettings->Unk0x0043fcd0(new CDifficultySettingsType);
    m_difficultySettings->Unk0x0043fd30("FD_DifficultySettings.ini");

    m_difficultyValues = Unk0x0043ead0("DifficultyValues");
    m_difficultyValues->Unk0x0043fcd0(new CDifficultyValuesType);
    m_difficultyValues->Unk0x0043fd30("FD_DifficultyValues.ini");

    m_animation = Unk0x0043ead0("Animation");
    m_animation->Unk0x0043fcd0(new CAnimationType);
    m_animation->Unk0x0043fd30("FD_Animation.ini");

    m_character = Unk0x0043ead0("Character");
    m_character->Unk0x0043fcd0(new CCharacterType);
    m_character->Unk0x0043fd30("FD_Character.ini");
}
