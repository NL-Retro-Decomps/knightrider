#ifndef DEBUG_MENU_H
#define DEBUG_MENU_H

// The debug menu, for its constructor (debug_menu_making.cpp) and its keys (debug_menu_stepping.cpp). CDebugMenuState,
// CDaviGameState, CDebugMenuItem, CApplication, CDaviNiFontMgr and CDaviNiScreenPolyBitmap are the game's names (from
// its RTTI), the others are ours. debug_menu_destructor.cpp has a description of its own: its deleting destructor needs
// other types for the same members.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "screen_bitmap.h"

class CApplication;
class CDaviNiFontMgr;
class CUnkHeld;
class CUnkMenuFont;
class CUnkNumberedOwner;

struct CUnkStepInfo {
    // The getters are ours and only serve the match of the constructor: through Time the float is copied as a float.
    float Time() const { return m_time; }
    CApplication* Application() const { return m_application; }

    float m_time; // 0x00
    float m_unk0x04;
    CApplication* m_application; // 0x08
};

class CDaviGameState : public CDaviRC {
public:
    CDaviGameState(int p_state, CDaviRCPtr<CUnkHeld> p_held); // game_state_constructors.cpp
    virtual ~CDaviGameState();

    char m_unk0x08[0x24 - 0x08];
    int m_flags; // 0x24
};

// A page of the menu. The functions of its row of lines (0x08) and of the chosen one (0x90) are in other files under
// other names: CUnkRing, CUnkCursor and CUnkTitledPanel are all this class.
class CDebugMenuItem : public CDaviRC {
public:
    CDebugMenuItem(const DaviString& p_text); // held_row_destructors.cpp
    virtual ~CDebugMenuItem();

    char m_unk0x08[0x98 - 0x08];
};

// The window of texts. The game calls it CDaviNiTextWindow: 0x0048bad0, the constructor in counted_constructors_two.cpp,
// stores the vtable of that class (0x00610f3c).
class CUnkLazyPage : public CDaviRC {
public:
    CUnkLazyPage(int p_unk);
    virtual ~CUnkLazyPage();

    char m_unk0x08[0xc0 - 0x08];
};

// VTABLE: KNIGHTRIDER 0x0060f00c
class CDebugMenuState : public CDaviGameState {
public:
    CDebugMenuState(const DaviString& p_title, CUnkStepInfo* p_info); // debug_menu_making.cpp
    virtual ~CDebugMenuState();

    void Unk0x00421840(CUnkStepInfo* p_info); // debug_menu_stepping.cpp
    bool Pressed(CUnkNumberedOwner* p_device, int p_key, unsigned char* p_down);

    CDaviRCPtr<CDebugMenuItem> m_root; // 0x28
    CDaviRCPtr<CDebugMenuItem> m_list; // 0x2c: the page that is shown
    int m_unk0x30;                     // 0x00421b20 counts its calls here, and does nothing in the first five
    CDaviRCPtr<CDaviNiFontMgr> m_fonts; // 0x34
    CDaviRCPtr<CUnkMenuFont> m_font;    // 0x38
    int m_unk0x3c;
    int m_unk0x40;
    // Whether each key was down in the last step. Six members and no array: the constructor sets them in its
    // initializer list, before it makes the window.
    unsigned char m_backDown;             // 0x44
    unsigned char m_onDown;               // 0x45
    unsigned char m_secondDown;           // 0x46
    unsigned char m_thirdDown;            // 0x47
    unsigned char m_firstDown;            // 0x48
    unsigned char m_zeroDown;             // 0x49
    bool m_first;                         // 0x4a: that no step was done yet
    CUnkLazyPage m_window;                // 0x4c
    CDaviRCPtr<CUnkMenuFont> m_smallFont; // 0x10c
    CDaviRCPtr<CDaviRC> m_unk0x110;
    float m_time;                                 // 0x114
    CDaviRCPtr<CDaviNiScreenPolyBitmap> m_bitmap; // 0x118
};

#endif
