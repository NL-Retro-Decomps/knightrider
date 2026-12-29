// The class name CRaceMenuStateWindowLoader is the game's (from its RTTI). The other names are ours.
// The virtual slots are numbered by their offset in the table: V40 is slot 16, V44 is slot 17.
// Shared with race_menu_state.cpp, which creates one in its vtable slot 24.

#ifndef RACE_MENU_STATE_WINDOW_LOADER_H
#define RACE_MENU_STATE_WINDOW_LOADER_H

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CRaceMenuState;

// What a state holds on to, as in game_state_constructors.cpp.
class CUnkHeld : public CDaviRC {
public:
    CDaviRCPtr<CUnkHeld> m_next; // 0x08
};

// The base of the race menu's states, as far as the loader uses it. Its constructor is in
// race_menu_state_constructors.cpp.
class CRaceMenuStateBase {
public:
    CRaceMenuStateBase(int p_state, CDaviRCPtr<CUnkHeld> p_held);

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40(void* p_unk);
    virtual void V44(void* p_unk);

    char m_unk0x04[0x0c];
    int m_unk0x10;
    bool m_unk0x14;
    char m_unk0x15[0x13];
};

class CRaceMenuStateWindowLoader : public CRaceMenuStateBase {
public:
    // name guessed
    CRaceMenuStateWindowLoader(CRaceMenuState* p_state);

    void Unk0x0051da20(void* p_unk);

private:
    CRaceMenuState* m_unk0x28;
    int m_unk0x2c;
    void* m_unk0x30;

public:
    virtual ~CRaceMenuStateWindowLoader();
};

#endif