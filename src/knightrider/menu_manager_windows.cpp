// The windows that the menu manager knows: each gets a number and the file of its scene. CAppMenuManager and the names of
// the window types are the game's (from its RTTI), the others are ours.

#include "form_window_types.h"

class CFormBackgroundType {
public:
    CFormBackgroundType(int p_unk); // adapted_effect_destructors.cpp

    char m_unk0x00[0x50];
};

class CFormNavigationType {
public:
    CFormNavigationType(); // named_type_constructors2.cpp

    char m_unk0x00[0x4c];
};

class CUnkRegistered;

class CUnkRegistry {
public:
    // named_registry.cpp
    void Unk0x0051c130(int p_value, CUnkRegistered* p_item, const DaviString& p_name, bool p_flag);
};

class CAppMenuManager {
public:
    void Unk0x0053aed0();

    void Register(int p_number, void* p_type, const DaviString& p_file, bool p_flag)
    {
        reinterpret_cast<CUnkRegistry*>(this)->Unk0x0051c130(
            p_number, reinterpret_cast<CUnkRegistered*>(p_type), p_file, p_flag);
    }

    char m_unk0x00[0x3c];
    int m_volumes; // 0x3c: a pointer (menu_state_steps.cpp)
    int m_sounds;  // 0x40: a pointer
};

// The flag is only on for the two windows that are not a menu of their own, the background and the navigation.
// FUNCTION: KNIGHTRIDER 0x0053aed0
void CAppMenuManager::Unk0x0053aed0()
{
    int volumes = m_volumes;
    int sounds = m_sounds;
    Register(0, new CFormBackgroundType(volumes), "BackGround.nif", true);
    Register(16, new CFormOptionsControlsType(volumes, sounds), "M_OptionsControls.nif", false);
    Register(17, new CFormOptionsGraphicsType(volumes, sounds), "M_OptionsGraphics.nif", false);
    Register(18, new CFormOptionsSoundType(volumes, sounds), "M_OptionsSound.nif", false);
    Register(1, new CFormNavigationType, "M_Navigation.nif", true);
    Register(2, new CFormSplashType(volumes, sounds), "M_Splash.nif", false);
    Register(3, new CFormMainMenuType(volumes, sounds), "M_MainMenu.nif", false);
    Register(6, new CFormOptionsType(volumes, sounds), "M_Options.nif", false);
    Register(5, new CFormHighScoreType(volumes, sounds), "M_Highscores.nif", false);
    Register(9, new CFormSelectMissionType(volumes, sounds), "M_SelectMission.nif", false);
    Register(8, new CFormDifficultyType(volumes, sounds), "M_Difficulty.nif", false);
    Register(11, new CFormMissionInfoType(volumes, sounds), "M_Information.nif", false);
    Register(13, new CFormDebriefMissionType(volumes, sounds), "M_Debriefing.nif", false);
    Register(14, new CFormMissionCompletedType(volumes, sounds), "M_Completed.nif", false);
    Register(7, new CFormEnterNameType(volumes, sounds), "M_EnterName.nif", false);
    Register(10, new CFormSelectPlayerType(volumes, sounds), "M_SelectPlayer.nif", false);
}
