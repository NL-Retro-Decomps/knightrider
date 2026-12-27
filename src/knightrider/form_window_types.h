// The window types of the menu forms. The class names are the game's (from its RTTI); the names of the
// functions, members and parameters are ours. The classes between a type and the base are left out.

#ifndef FORM_WINDOW_TYPES_H
#define FORM_WINDOW_TYPES_H

#include "davi_string.h"

class CFormDebriefMission;
class CFormDifficulty;
class CFormHighScore;
class CFormMainMenu;
class CFormMissionCompleted;
class CFormMissionInfo;
class CFormOptions;
class CFormOptionsControls;
class CFormOptionsGraphics;
class CFormOptionsSound;
class CFormSelectMission;
class CFormSelectPlayer;

// Declared only as far as needed here: its constructor is not matched yet.
class CAppDbMenuWindowBaseType {
public:
    CAppDbMenuWindowBaseType(const DaviString& p_name, int p_unk0x04, int p_unk0x08);
    virtual ~CAppDbMenuWindowBaseType();

    char m_unk0x04[0x48]; // 0x04
    int m_unk0x4c;        // 0x4c
    int m_unk0x50;        // 0x50
};

// VTABLE: KNIGHTRIDER 0x00617470
class CFormDebriefMissionType : public CAppDbMenuWindowBaseType {
public:
    CFormDebriefMissionType(int p_unk0x04, int p_unk0x08);
    CFormDebriefMission* Unk0x00540b10(int p_unk);
};

// VTABLE: KNIGHTRIDER 0x006175b0
class CFormDifficultyType : public CAppDbMenuWindowBaseType {
public:
    CFormDifficultyType(int p_unk0x04, int p_unk0x08);
    CFormDifficulty* Unk0x00542040(int p_unk);
};

// VTABLE: KNIGHTRIDER 0x006176ec
class CFormEnterNameType : public CAppDbMenuWindowBaseType {
public:
    CFormEnterNameType(int p_unk0x04, int p_unk0x08);
};

// VTABLE: KNIGHTRIDER 0x0061783c
class CFormHighScoreType : public CAppDbMenuWindowBaseType {
public:
    CFormHighScoreType(int p_unk0x04, int p_unk0x08);
    CFormHighScore* Unk0x005433f0(int p_unk);
};

// VTABLE: KNIGHTRIDER 0x0061797c
class CFormMainMenuType : public CAppDbMenuWindowBaseType {
public:
    CFormMainMenuType(int p_unk0x04, int p_unk0x08);
    CFormMainMenu* Unk0x005440f0(int p_unk);
};

// VTABLE: KNIGHTRIDER 0x00617ab8
class CFormMissionCompletedType : public CAppDbMenuWindowBaseType {
public:
    CFormMissionCompletedType(int p_unk0x04, int p_unk0x08);
    CFormMissionCompleted* Unk0x00544a70(int p_unk);
};

// VTABLE: KNIGHTRIDER 0x00617bfc
class CFormMissionInfoType : public CAppDbMenuWindowBaseType {
public:
    CFormMissionInfoType(int p_unk0x04, int p_unk0x08);
    CFormMissionInfo* Unk0x00545240(int p_unk);
};

// VTABLE: KNIGHTRIDER 0x00617d54
class CFormOptionsType : public CAppDbMenuWindowBaseType {
public:
    CFormOptionsType(int p_unk0x04, int p_unk0x08);
    CFormOptions* Unk0x00546b10(int p_unk);
};

// VTABLE: KNIGHTRIDER 0x00617e90
class CFormSelectMissionType : public CAppDbMenuWindowBaseType {
public:
    CFormSelectMissionType(int p_unk0x04, int p_unk0x08);
    CFormSelectMission* Unk0x00547280(int p_unk);
};

// VTABLE: KNIGHTRIDER 0x00617fd0
class CFormSelectPlayerType : public CAppDbMenuWindowBaseType {
public:
    CFormSelectPlayerType(int p_unk0x04, int p_unk0x08);
    CFormSelectPlayer* Unk0x00548760(int p_unk);
};

// VTABLE: KNIGHTRIDER 0x006181fc
class CFormSplashType : public CAppDbMenuWindowBaseType {
public:
    CFormSplashType(int p_unk0x04, int p_unk0x08);
};

// VTABLE: KNIGHTRIDER 0x0061833c
class CFormOptionsSoundType : public CAppDbMenuWindowBaseType {
public:
    CFormOptionsSoundType(int p_unk0x04, int p_unk0x08);
    CFormOptionsSound* Unk0x0054a8c0(int p_unk);
};

// VTABLE: KNIGHTRIDER 0x006184a0
class CFormOptionsGraphicsType : public CAppDbMenuWindowBaseType {
public:
    CFormOptionsGraphicsType(int p_unk0x04, int p_unk0x08);
    CFormOptionsGraphics* Unk0x0054c060(int p_unk);
};

// VTABLE: KNIGHTRIDER 0x00618620
class CFormOptionsControlsType : public CAppDbMenuWindowBaseType {
public:
    CFormOptionsControlsType(int p_unk0x04, int p_unk0x08);
    CFormOptionsControls* Unk0x0054dc80(int p_unk);
};

#endif
