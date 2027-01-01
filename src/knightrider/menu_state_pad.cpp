// The controls of a game pad. Each has an action of its own, the same for every pad. CDaviInputManager and
// CDaviBindedAction are the game's names (from its RTTI), the texts of the actions come from the program; the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

extern const unsigned short g_unk0x00613400; // menu_level_key_devices.cpp: the game pad

int Unk0x00484500(); // trivial_methods.cpp: the application

// An action, as menu_state_keys.cpp describes it.
class CDaviBindedAction : public CDaviRC {
public:
    // The release in place, also the deleting.
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
};

class CUnkNumberedA : public CDaviRC {};
class CUnkAddItemB : public CDaviRC {};

// The same action, seen as the sets of keys that do it.
class CUnkListGroups {
public:
    int Unk0x004c5ed0(CDaviRCPtr<CUnkAddItemB> p_item); // held_list_group_add.cpp
};

// The adding with the key as the device gives it.
typedef int (CUnkListGroups::*CUnkAddKey)(CDaviRCPtr<CUnkNumberedA> p_key);

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp: the object of a counted pointer
};

// An input device; its keys and buttons have numbers.
class CUnkRoundRobinOwner {
public:
    CDaviRCPtr<CUnkNumberedA> Unk0x004c68b0(int p_number); // round_robin_rows.cpp
};

class CDaviInputManager {
public:
    bool Unk0x004c71a0(unsigned short p_unk1, unsigned short p_unk2);         // tiny_calls2.cpp: is there such a device
    class CDaviInputDevice* Unk0x004c71f0(unsigned short p_unk1, int p_unk2); // application.cpp
};

// The input manager, seen as the row of its actions.
class CUnkActionList {
public:
    CDaviRCPtr<CDaviBindedAction> Unk0x004c74b0(int p_key, const DaviString& p_name); // found_or_made.cpp
};

struct CUnkMenuApplication {
    char m_unk0x00[0x7c];
    CDaviInputManager m_input; // 0x7c
};

// LIKELY the game's CMenuStateBase; menu_state_keys.cpp says why.
class CUnkSoundState {
public:
    void Unk0x0053c6a0(int p_pad);
};

// Makes the text, fetches the key, finds or makes the action and adds the key to it. It uses `input` and `device` of the
// function below.
#define BIND(number, action, text)                                                                                     \
    (reinterpret_cast<CUnkListGroups*>(                                                                                \
         reinterpret_cast<CUnk0x004a6b10*>(&reinterpret_cast<CUnkActionList*>(input)->Unk0x004c74b0(action, text))     \
             ->Unk0x004a6b10())                                                                                        \
         ->*reinterpret_cast<CUnkAddKey>(&CUnkListGroups::Unk0x004c5ed0))(device->Unk0x004c68b0(number))

// Binds the axes, directions and buttons 0 to 0x26 of a game pad to the actions 0x7d0 to 0x7f6 of the input manager,
// which makes an action that is not there yet. Those are all controls that a game pad has here: 0x004c7960 makes seven
// and then 32. The two pads share the actions. Nothing happens when there is no such pad.
// As in the original, the keys are added without a look at those that an action has already: 0x0053d790 clears only its
// own eight actions before it calls this.
// FUNCTION: KNIGHTRIDER 0x0053c6a0
void CUnkSoundState::Unk0x0053c6a0(int p_pad)
{
    CDaviInputManager* input = &reinterpret_cast<CUnkMenuApplication*>(Unk0x00484500())->m_input;
    if (input->Unk0x004c71a0(g_unk0x00613400, p_pad)) {
        CUnkRoundRobinOwner* device =
            reinterpret_cast<CUnkRoundRobinOwner*>(input->Unk0x004c71f0(g_unk0x00613400, p_pad));
        BIND(0x0, 0x7d0, "MyMenuXAxis");
        BIND(0x1, 0x7d1, "MyMenuYAxis");
        BIND(0x2, 0x7d2, "MyMenuZAxis");
        BIND(0x3, 0x7d3, "MyMenuLeft");
        BIND(0x4, 0x7d4, "MyMenuRight");
        BIND(0x5, 0x7d5, "MyMenuUp");
        BIND(0x6, 0x7d6, "MyMenuDown");
        BIND(0x7, 0x7d7, "MyMenuButton1");
        BIND(0x8, 0x7d8, "MyMenuButton2");
        BIND(0x9, 0x7d9, "MyMenuButton3");
        BIND(0xa, 0x7da, "MyMenuButton4");
        BIND(0xb, 0x7db, "MyMenuButton5");
        BIND(0xc, 0x7dc, "MyMenuButton6");
        BIND(0xd, 0x7dd, "MyMenuButton7");
        BIND(0xe, 0x7de, "MyMenuButton8");
        BIND(0xf, 0x7df, "MyMenuButton9");
        BIND(0x10, 0x7e0, "MyMenuButton10");
        BIND(0x11, 0x7e1, "MyMenuButton11");
        BIND(0x12, 0x7e2, "MyMenuButton12");
        BIND(0x13, 0x7e3, "MyMenuButton13");
        BIND(0x14, 0x7e4, "MyMenuButton14");
        BIND(0x15, 0x7e5, "MyMenuButton15");
        BIND(0x16, 0x7e6, "MyMenuButton16");
        BIND(0x17, 0x7e7, "MyMenuButton17");
        BIND(0x18, 0x7e8, "MyMenuButton18");
        BIND(0x19, 0x7e9, "MyMenuButton19");
        BIND(0x1a, 0x7ea, "MyMenuButton20");
        BIND(0x1b, 0x7eb, "MyMenuButton21");
        BIND(0x1c, 0x7ec, "MyMenuButton22");
        BIND(0x1d, 0x7ed, "MyMenuButton23");
        BIND(0x1e, 0x7ee, "MyMenuButton24");
        BIND(0x1f, 0x7ef, "MyMenuButton25");
        BIND(0x20, 0x7f0, "MyMenuButton26");
        BIND(0x21, 0x7f1, "MyMenuButton27");
        BIND(0x22, 0x7f2, "MyMenuButton28");
        BIND(0x23, 0x7f3, "MyMenuButton29");
        BIND(0x24, 0x7f4, "MyMenuButton30");
        BIND(0x25, 0x7f5, "MyMenuButton31");
        BIND(0x26, 0x7f6, "MyMenuButton32");
    }
}
#undef BIND
