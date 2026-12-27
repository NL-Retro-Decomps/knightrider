// The windows that menu forms build on. The class names are the game's (from its RTTI); the classes in between
// are left out and the argument names are ours.

#ifndef FORM_BASES_H
#define FORM_BASES_H

#include "menu_control_field.h"
#include "race_menu_window_base.h"

class CAppMenuWindowBase : public CRaceMenuWindowBase {
public:
    CAppMenuWindowBase(void* p_unk, void* p_type);
};

struct RaceMenuResult;

class CRaceMenuWindow : public CRaceMenuWindowBase {
public:
    CRaceMenuWindow(void* p_unk, void* p_type);
    void Unk0x0051dd80(RaceMenuResult* p_result);

    char m_unk0x004[0x280];
    int m_unk0x284;
};

// -1.0, kept in memory; defined in form_constants.cpp
extern const float g_unk0x00613b5c;

#endif
