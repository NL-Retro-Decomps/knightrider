// The window types of the menu forms. The class names are the game's (from its RTTI); the names of the
// base's parameters and the order of the classes are ours.

#include "form_window_types.h"

// FUNCTION: KNIGHTRIDER 0x00540ad0
CFormDebriefMissionType::CFormDebriefMissionType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_Debriefing", p_unk0x04, p_unk0x08)
{
}

// FUNCTION: KNIGHTRIDER 0x00542000
CFormDifficultyType::CFormDifficultyType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_Difficulty", p_unk0x04, p_unk0x08)
{
}

// FUNCTION: KNIGHTRIDER 0x00542740
CFormEnterNameType::CFormEnterNameType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_EnterName", p_unk0x04, p_unk0x08)
{
}

// FUNCTION: KNIGHTRIDER 0x00543390
CFormHighScoreType::CFormHighScoreType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_Highscores", p_unk0x04, p_unk0x08)
{
}

// FUNCTION: KNIGHTRIDER 0x005440b0
CFormMainMenuType::CFormMainMenuType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_MainMenu", p_unk0x04, p_unk0x08)
{
}

// FUNCTION: KNIGHTRIDER 0x00544a30
CFormMissionCompletedType::CFormMissionCompletedType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_Completed", p_unk0x04, p_unk0x08)
{
}

// FUNCTION: KNIGHTRIDER 0x00545200
CFormMissionInfoType::CFormMissionInfoType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_Information", p_unk0x04, p_unk0x08)
{
}

// FUNCTION: KNIGHTRIDER 0x00546ad0
CFormOptionsType::CFormOptionsType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_Options", p_unk0x04, p_unk0x08)
{
}

// FUNCTION: KNIGHTRIDER 0x00547240
CFormSelectMissionType::CFormSelectMissionType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_SelectMission", p_unk0x04, p_unk0x08)
{
}

// FUNCTION: KNIGHTRIDER 0x00548720
CFormSelectPlayerType::CFormSelectPlayerType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_SelectPlayer", p_unk0x04, p_unk0x08)
{
}

// FUNCTION: KNIGHTRIDER 0x00549da0
CFormSplashType::CFormSplashType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_Splash", p_unk0x04, p_unk0x08)
{
}

// FUNCTION: KNIGHTRIDER 0x0054a880
CFormOptionsSoundType::CFormOptionsSoundType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_OptionsSound", p_unk0x04, p_unk0x08)
{
}

// FUNCTION: KNIGHTRIDER 0x0054c020
CFormOptionsGraphicsType::CFormOptionsGraphicsType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_OptionsGraphics", p_unk0x04, p_unk0x08)
{
}

// FUNCTION: KNIGHTRIDER 0x0054dc40
CFormOptionsControlsType::CFormOptionsControlsType(int p_unk0x04, int p_unk0x08)
    : CAppDbMenuWindowBaseType("M_OptionsControls", p_unk0x04, p_unk0x08)
{
}
