// The window types of the menu forms. The class names are the game's (from its RTTI); the names of the
// base's parameters and the order of the classes are ours.

#include "davi_string.h"

// Declared only as far as needed here: its constructor is not matched yet.
class CAppDbMenuWindowBaseType {
public:
    CAppDbMenuWindowBaseType(const DaviString& p_name, int p_unk0x04, int p_unk0x08);
    virtual ~CAppDbMenuWindowBaseType();
};

// VTABLE: KNIGHTRIDER 0x00617470
class CFormDebriefMissionType : public CAppDbMenuWindowBaseType {
public:
    CFormDebriefMissionType(int p_unk0x04, int p_unk0x08);
};

// FUNCTION: KNIGHTRIDER 0x00540ad0
CFormDebriefMissionType::CFormDebriefMissionType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_Debriefing", p_unk0x04, p_unk0x08)
{
}

// VTABLE: KNIGHTRIDER 0x006175b0
class CFormDifficultyType : public CAppDbMenuWindowBaseType {
public:
    CFormDifficultyType(int p_unk0x04, int p_unk0x08);
};

// FUNCTION: KNIGHTRIDER 0x00542000
CFormDifficultyType::CFormDifficultyType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_Difficulty", p_unk0x04, p_unk0x08)
{
}

// VTABLE: KNIGHTRIDER 0x006176ec
class CFormEnterNameType : public CAppDbMenuWindowBaseType {
public:
    CFormEnterNameType(int p_unk0x04, int p_unk0x08);
};

// FUNCTION: KNIGHTRIDER 0x00542740
CFormEnterNameType::CFormEnterNameType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_EnterName", p_unk0x04, p_unk0x08)
{
}

// VTABLE: KNIGHTRIDER 0x0061783c
class CFormHighScoreType : public CAppDbMenuWindowBaseType {
public:
    CFormHighScoreType(int p_unk0x04, int p_unk0x08);
};

// FUNCTION: KNIGHTRIDER 0x00543390
CFormHighScoreType::CFormHighScoreType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_Highscores", p_unk0x04, p_unk0x08)
{
}

// VTABLE: KNIGHTRIDER 0x0061797c
class CFormMainMenuType : public CAppDbMenuWindowBaseType {
public:
    CFormMainMenuType(int p_unk0x04, int p_unk0x08);
};

// FUNCTION: KNIGHTRIDER 0x005440b0
CFormMainMenuType::CFormMainMenuType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_MainMenu", p_unk0x04, p_unk0x08)
{
}

// VTABLE: KNIGHTRIDER 0x00617ab8
class CFormMissionCompletedType : public CAppDbMenuWindowBaseType {
public:
    CFormMissionCompletedType(int p_unk0x04, int p_unk0x08);
};

// FUNCTION: KNIGHTRIDER 0x00544a30
CFormMissionCompletedType::CFormMissionCompletedType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_Completed", p_unk0x04, p_unk0x08)
{
}

// VTABLE: KNIGHTRIDER 0x00617bfc
class CFormMissionInfoType : public CAppDbMenuWindowBaseType {
public:
    CFormMissionInfoType(int p_unk0x04, int p_unk0x08);
};

// FUNCTION: KNIGHTRIDER 0x00545200
CFormMissionInfoType::CFormMissionInfoType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_Information", p_unk0x04, p_unk0x08)
{
}

// VTABLE: KNIGHTRIDER 0x00617d54
class CFormOptionsType : public CAppDbMenuWindowBaseType {
public:
    CFormOptionsType(int p_unk0x04, int p_unk0x08);
};

// FUNCTION: KNIGHTRIDER 0x00546ad0
CFormOptionsType::CFormOptionsType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_Options", p_unk0x04, p_unk0x08)
{
}

// VTABLE: KNIGHTRIDER 0x00617e90
class CFormSelectMissionType : public CAppDbMenuWindowBaseType {
public:
    CFormSelectMissionType(int p_unk0x04, int p_unk0x08);
};

// FUNCTION: KNIGHTRIDER 0x00547240
CFormSelectMissionType::CFormSelectMissionType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_SelectMission", p_unk0x04, p_unk0x08)
{
}

// VTABLE: KNIGHTRIDER 0x00617fd0
class CFormSelectPlayerType : public CAppDbMenuWindowBaseType {
public:
    CFormSelectPlayerType(int p_unk0x04, int p_unk0x08);
};

// FUNCTION: KNIGHTRIDER 0x00548720
CFormSelectPlayerType::CFormSelectPlayerType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_SelectPlayer", p_unk0x04, p_unk0x08)
{
}

// VTABLE: KNIGHTRIDER 0x006181fc
class CFormSplashType : public CAppDbMenuWindowBaseType {
public:
    CFormSplashType(int p_unk0x04, int p_unk0x08);
};

// FUNCTION: KNIGHTRIDER 0x00549da0
CFormSplashType::CFormSplashType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_Splash", p_unk0x04, p_unk0x08)
{
}

// VTABLE: KNIGHTRIDER 0x0061833c
class CFormOptionsSoundType : public CAppDbMenuWindowBaseType {
public:
    CFormOptionsSoundType(int p_unk0x04, int p_unk0x08);
};

// FUNCTION: KNIGHTRIDER 0x0054a880
CFormOptionsSoundType::CFormOptionsSoundType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_OptionsSound", p_unk0x04, p_unk0x08)
{
}

// VTABLE: KNIGHTRIDER 0x006184a0
class CFormOptionsGraphicsType : public CAppDbMenuWindowBaseType {
public:
    CFormOptionsGraphicsType(int p_unk0x04, int p_unk0x08);
};

// FUNCTION: KNIGHTRIDER 0x0054c020
CFormOptionsGraphicsType::CFormOptionsGraphicsType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_OptionsGraphics", p_unk0x04, p_unk0x08)
{
}

// VTABLE: KNIGHTRIDER 0x00618620
class CFormOptionsControlsType : public CAppDbMenuWindowBaseType {
public:
    CFormOptionsControlsType(int p_unk0x04, int p_unk0x08);
};

// FUNCTION: KNIGHTRIDER 0x0054dc40
CFormOptionsControlsType::CFormOptionsControlsType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_OptionsControls", p_unk0x04, p_unk0x08)
{
}
