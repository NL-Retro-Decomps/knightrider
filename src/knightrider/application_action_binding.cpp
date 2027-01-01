// Binds the keys and buttons of the player to the actions of the game. CDaviInputManager, CDaviInputDevice and
// CDaviBindedAction are the game's names (from its RTTI), the texts of the actions come from the program; the other
// names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

extern const unsigned short g_unk0x006133fc; // table_lookups.cpp: the keyboard
extern const unsigned short g_unk0x00613400; // menu_level_key_devices.cpp: the game pad

int Unk0x00484500(); // trivial_methods.cpp: the application

class CDaviInputDevice;

class CDaviInputManager {
public:
    bool Unk0x004c71a0(unsigned short p_unk1, unsigned short p_unk2);   // tiny_calls2.cpp: is there such a device
    bool Unk0x004c71c0(unsigned short p_unk1, unsigned short p_unk2);   // tiny_calls2.cpp
    CDaviInputDevice* Unk0x004c71f0(unsigned short p_unk1, int p_unk2); // application.cpp
};

class CUnkNumberedA : public CDaviRC {};
class CUnkNumberedB : public CDaviRC {};
class CDaviBindedAction : public CDaviRC {};

// An input device, seen as the row of its keys.
class CUnkRoundRobinOwner {
public:
    CDaviRCPtr<CUnkNumberedA> Unk0x004c68b0(int p_number); // round_robin_rows.cpp
};

// The input manager, seen as the row of its actions.
class CUnkRoundRobinOwnerB {
public:
    CDaviRCPtr<CUnkNumberedB> Unk0x004c6f40(int p_number); // round_robin_rows.cpp
};

class CUnkActionList {
public:
    CDaviRCPtr<CDaviBindedAction> Unk0x004c72d0(int p_key, const DaviString& p_name); // list_makers_and_dispatch.cpp
};

class CUnkAddItemB : public CDaviRC {};
typedef CDaviRCPtr<CUnkAddItemB> CUnkAddPointer;

class CUnkListGroups {
public:
    int Unk0x004c5ed0(CUnkAddPointer p_item); // held_list_group_add.cpp
};

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp: the object of a counted pointer
};

class CUnkDeadZoneDevice {
public:
    bool Unk0x004c7ec0(float p_zone); // input_dead_zone.cpp

    char m_unk0x00[0x10c];
    float m_unk0x10c; // 0x10c
};

class CUnkKeyedActions;
void Unk0x00418fe0(CUnkKeyedActions* p_actions, int p_key); // keyed_action_dropping.cpp

// Binds one key or button of a device to an action, which is made when it is not there yet.
// FUNCTION: KNIGHTRIDER 0x00418e20
void Unk0x00418e20(
    CDaviInputManager* p_manager,
    int p_action,
    const char* p_name,
    unsigned short p_device,
    int p_button,
    int p_index)
{
    CDaviRCPtr<CDaviRC> action;
    action = reinterpret_cast<const CDaviRCPtr<CDaviRC>&>(
        reinterpret_cast<CUnkRoundRobinOwnerB*>(p_manager)->Unk0x004c6f40(p_action));
    if (!action.Get()) {
        action = reinterpret_cast<const CDaviRCPtr<CDaviRC>&>(
            reinterpret_cast<CUnkActionList*>(p_manager)->Unk0x004c72d0(p_action, p_name));
    }
    if (p_manager->Unk0x004c71a0(p_device, p_index)) {
        CDaviInputDevice* device = p_manager->Unk0x004c71f0(p_device, p_index);
        CDaviRCPtr<CUnkNumberedA> button = reinterpret_cast<CUnkRoundRobinOwner*>(device)->Unk0x004c68b0(p_button);
        reinterpret_cast<CUnkListGroups*>(reinterpret_cast<CUnk0x004a6b10*>(&action)->Unk0x004a6b10())
            ->Unk0x004c5ed0(reinterpret_cast<const CUnkAddPointer&>(button));
    }
}

struct CUnkButtonChoice {
    unsigned short m_device; // 0x00
    int m_button;            // 0x04
};

struct CUnkButtonChoices {
    int m_unk0x00[2];
    CUnkButtonChoice m_throttle;     // 0x08
    CUnkButtonChoice m_reverse;      // 0x10
    CUnkButtonChoice m_brake;        // 0x18
    CUnkButtonChoice m_left;         // 0x20
    CUnkButtonChoice m_right;        // 0x28
    CUnkButtonChoice m_boost;        // 0x30
    CUnkButtonChoice m_superPursuit; // 0x38
    CUnkButtonChoice m_nightVision;  // 0x40
    CUnkButtonChoice m_nextCamera;   // 0x48
    CUnkButtonChoice m_nextTarget;   // 0x50
    CUnkButtonChoice m_prevTarget;   // 0x58
    CUnkButtonChoice m_scanning;     // 0x60
    CUnkButtonChoice m_leftSki;      // 0x68
    CUnkButtonChoice m_rightSki;     // 0x70
    CUnkButtonChoice m_reset;        // 0x78
    CUnkButtonChoice m_quit;         // 0x80
};

struct CUnkStateSetup {
    char m_unk0x00[0xe0];
    CUnkButtonChoices m_buttons; // 0xe0
    char m_unk0x168[0x194 - 0x168];
    int m_unk0x194; // 0x194: a percentage
};

struct CUnkStateApp {
    char m_unk0x00[0x3ac];
    CUnkStateSetup* m_setup; // 0x3ac
};

inline void BindButton(CDaviInputManager* p_manager, int p_action, const char* p_name, const CUnkButtonChoice& p_choice)
{
    Unk0x00418e20(p_manager, p_action, p_name, p_choice.m_device, p_choice.m_button, 0);
}

// Drops the actions of the player and binds them again as the settings of the application say. Then the first two game
// pads get their dead zone and the value at 0x194 of the settings, as a fraction.
// As in the original, two actions stand apart: 1 is neither dropped nor bound here, and 0x16 (START) is bound twice, to
// two keys of the keyboard, without being dropped first.
// FUNCTION: KNIGHTRIDER 0x004190a0
void Unk0x004190a0(CUnkStateApp* p_app, void* p_unk)
{
    CDaviInputManager* manager = static_cast<CDaviInputManager*>(p_unk);
    CUnkKeyedActions* actions = static_cast<CUnkKeyedActions*>(p_unk);
    CUnkButtonChoices* buttons = &p_app->m_setup->m_buttons;
    Unk0x00418fe0(actions, 0);
    Unk0x00418fe0(actions, 2);
    Unk0x00418fe0(actions, 3);
    Unk0x00418fe0(actions, 4);
    Unk0x00418fe0(actions, 5);
    Unk0x00418fe0(actions, 6);
    Unk0x00418fe0(actions, 7);
    Unk0x00418fe0(actions, 8);
    Unk0x00418fe0(actions, 9);
    Unk0x00418fe0(actions, 0xa);
    Unk0x00418fe0(actions, 0xb);
    Unk0x00418fe0(actions, 0xc);
    Unk0x00418fe0(actions, 0xd);
    Unk0x00418fe0(actions, 0xe);
    Unk0x00418fe0(actions, 0xf);
    Unk0x00418fe0(actions, 0x10);
    Unk0x00418fe0(actions, 0x11);
    Unk0x00418fe0(actions, 0x12);
    Unk0x00418fe0(actions, 0x13);

    BindButton(manager, 3, "LEFT", buttons->m_left);
    BindButton(manager, 4, "RIGHT", buttons->m_right);
    BindButton(manager, 5, "THROTTLE", buttons->m_throttle);
    BindButton(manager, 6, "BRAKE", buttons->m_brake);
    BindButton(manager, 0x11, "SCANNING", buttons->m_scanning);
    BindButton(manager, 0xe, "REVERSE", buttons->m_reverse);
    BindButton(manager, 0xf, "SUPER_PURSUIT", buttons->m_superPursuit);
    BindButton(manager, 0xd, "BOOST", buttons->m_boost);
    BindButton(manager, 0xb, "LSKI", buttons->m_leftSki);
    BindButton(manager, 0xc, "RSKI", buttons->m_rightSki);
    BindButton(manager, 2, "NEXT_CAMERA", buttons->m_nextCamera);
    BindButton(manager, 0x10, "NIGHT_VISION", buttons->m_nightVision);
    BindButton(manager, 0x13, "LOCK_PREV_TARGET", buttons->m_prevTarget);
    BindButton(manager, 0x12, "LOCK_NEXT_TARGET", buttons->m_nextTarget);
    BindButton(manager, 0, "QUIT", buttons->m_quit);
    BindButton(manager, 7, "RESET", buttons->m_reset);
    Unk0x00418e20(manager, 0x16, "START", g_unk0x006133fc, 0x1b, 0);
    Unk0x00418e20(manager, 0x16, "START", g_unk0x006133fc, 0x58, 0);

    float fraction = reinterpret_cast<CUnkStateApp*>(Unk0x00484500())->m_setup->m_unk0x194 * 0.01f;
    if (manager->Unk0x004c71c0(g_unk0x00613400, 0)) {
        CUnkDeadZoneDevice* pad =
            reinterpret_cast<CUnkDeadZoneDevice*>(manager->Unk0x004c71f0(g_unk0x00613400, 0));
        pad->Unk0x004c7ec0(0.01f);
        pad->m_unk0x10c = fraction;
    }
    if (manager->Unk0x004c71c0(g_unk0x00613400, 1)) {
        CUnkDeadZoneDevice* pad =
            reinterpret_cast<CUnkDeadZoneDevice*>(manager->Unk0x004c71f0(g_unk0x00613400, 1));
        pad->Unk0x004c7ec0(0.01f);
        pad->m_unk0x10c = fraction;
    }
}
