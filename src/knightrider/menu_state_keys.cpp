// The keys and buttons of a menu state. CDaviInputManager, CDaviBindedAction and CFixedProperty are the game's names
// (from its RTTI), the texts of the actions come from the program; the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

extern const unsigned short g_unk0x006133fc; // table_lookups.cpp: the keyboard
extern const unsigned short g_unk0x00613400; // menu_level_key_devices.cpp: the game pad

class CFixedProperty;

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940

    CFixedProperty* m_object;
};

typedef DaviArray<CDaviRCPtr<CFixedProperty> > CUnkKeyRow;

// The clearing of fixed_property_rows.cpp, which stays a call here.
template <>
class DaviArray<CUnkKeyRow> {
public:
    void Clear(bool p_free);

    CUnkKeyRow* m_items;
    int m_count;
    int m_capacity;
};

// An action; the rows at 0x10 are the keys that do it.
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

    char m_unk0x08[0x10 - 0x08];
    DaviArray<CUnkKeyRow> m_keys; // 0x10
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

class CUnkShownList {
public:
    void Unk0x004c6950(bool p_shown); // tiny_methods.cpp
};

class CUnkDeadZoneDevice {
public:
    bool Unk0x004c7ec0(float p_zone); // input_dead_zone.cpp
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

// The level of the menu with its five actions.
class CUnkMenuRoot : public CDaviRC {
public:
    // The release in place, also the deleting.
    void DropHere()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    char m_unk0x08[0xa8 - 0x08];
    CDaviBindedAction* m_left;   // 0xa8
    CDaviBindedAction* m_right;  // 0xac
    CDaviBindedAction* m_up;     // 0xb0
    CDaviBindedAction* m_down;   // 0xb4
    CDaviBindedAction* m_select; // 0xb8
};

class CUnk0x0053de10 {
public:
    int Unk0x0053de10(); // trivial_methods.cpp: m_left
};

class CUnk0x0053de20 {
public:
    int Unk0x0053de20(); // trivial_methods.cpp: m_right
};

class CUnk0x0053de30 {
public:
    int Unk0x0053de30(); // trivial_methods.cpp: m_up
};

class CUnk0x0053de40 {
public:
    int Unk0x0053de40(); // trivial_methods.cpp: m_down
};

class CUnk0x0053de50 {
public:
    int Unk0x0053de50(); // trivial_methods.cpp: m_select
};

class CLeaf0x0053de60 {
public:
    CDaviRCPtr<CDaviRC> Unk0x0053de60() const; // leaf_getters_100b.cpp: the level of the node
};

struct CUnkRefPtr {
    CUnkRefPtr(const CUnkRefPtr& p_other);
};

class CLeaf0x0053de80 {
public:
    CUnkRefPtr Unk0x0053de80(); // leaf_getters_100b.cpp: the level of the node of the state
};

// The level as 0x0053de80 gives it. The original deletes it by a call (0x00401c20) for the keyboard, and in place for the
// game pads; that is why there are two.
struct CUnkHeldRoot : public CUnk0x004a6b10 {
    ~CUnkHeldRoot()
    {
        if (m_root) {
            m_root->Release();
        }
    }

    CUnkMenuRoot* m_root;
};

struct CUnkKeptRoot : public CUnk0x004a6b10 {
    ~CUnkKeptRoot()
    {
        if (m_root) {
            m_root->DropHere();
        }
    }

    CUnkMenuRoot* m_root;
};

typedef CUnkHeldRoot (CLeaf0x0053de80::*CUnkGetHeldRoot)();
typedef CUnkKeptRoot (CLeaf0x0053de80::*CUnkGetKeptRoot)();

struct CUnkMenuApplication {
    char m_unk0x00[0x7c];
    CDaviInputManager m_input; // 0x7c
};

struct CUnkMenuMoment {
    float m_time;                       // 0x00
    float m_step;                       // 0x04
    CUnkMenuApplication* m_application; // 0x08
};

// LIKELY the game's CMenuStateBase: the only call of 0x0053d790 is in 0x0053c200, at 0x74 of the table of that class
// (0x00616b28).
class CUnkSoundState {
public:
    // menu_state_pad.cpp: binds the axes, directions and buttons of a game pad to the actions 0x7d0 to 0x7f6, whose names it
    // gives ("MyMenuXAxis" to "MyMenuButton32").
    void Unk0x0053c6a0(int p_pad);
    void Unk0x0053d790(int p_unk);

    char m_unk0x00[0x28];
    CLeaf0x0053de60* m_node; // 0x28
};

#define ADD_KEY(action, number)                                                                                        \
    (reinterpret_cast<CUnkListGroups*>(action)->*reinterpret_cast<CUnkAddKey>(&CUnkListGroups::Unk0x004c5ed0))(        \
        device->Unk0x004c68b0(number))

// The cast gives 0x0053de80 another return type: the same pointer, but with one of the two releases above.
#define LEVEL_ACTION(getRoot, type, getter)                                                                            \
    reinterpret_cast<type*>((reinterpret_cast<CLeaf0x0053de80*>(this)                                                  \
                                 ->*reinterpret_cast<getRoot>(&CLeaf0x0053de80::Unk0x0053de80))()                      \
                                .Unk0x004a6b10())                                                                      \
        ->getter()

#define ACTION(pointer) reinterpret_cast<CUnk0x004a6b10*>(&pointer)->Unk0x004a6b10()

// Binds the keys of the menu anew. First the level loses all keys of its five actions, and so do three actions of the
// input manager, which are made when they are not there yet. Then the keyboard and the first two game pads get theirs.
// "ResetMenu" gets no key here.
// As in the original, the level is used after the pointer that held it is gone; the node keeps holding it.
// FUNCTION: KNIGHTRIDER 0x0053d790
void CUnkSoundState::Unk0x0053d790(int p_unk)
{
    CUnkMenuRoot* root;
    {
        CDaviRCPtr<CDaviRC> held = m_node->Unk0x0053de60();
        root = reinterpret_cast<CUnkMenuRoot*>(held.Get());
    }
    CDaviInputManager* input = &reinterpret_cast<CUnkMenuMoment*>(p_unk)->m_application->m_input;
    CUnkActionList* actions = reinterpret_cast<CUnkActionList*>(input);
    CDaviRCPtr<CDaviBindedAction> escape = actions->Unk0x004c74b0(0xbb8, "MyMenuEscape");
    CDaviRCPtr<CDaviBindedAction> special = actions->Unk0x004c74b0(0xbba, "Special");
    CDaviRCPtr<CDaviBindedAction> reset = actions->Unk0x004c74b0(0xbbb, "ResetMenu");

    root->m_left->m_keys.Clear(true);
    root->m_right->m_keys.Clear(true);
    root->m_up->m_keys.Clear(true);
    root->m_down->m_keys.Clear(true);
    root->m_select->m_keys.Clear(true);
    escape->m_keys.Clear(true);
    special->m_keys.Clear(true);
    reset->m_keys.Clear(true);

    // The numbers of the keyboard are those of keyboard_keys.cpp: 0x60, 0x61, 0x5e and 0x63 are the arrows to the left, to
    // the right, up and down, 0x1b is Enter, 0x58 Enter of the number pad, 0 Escape and 0x62 End. Those of a game pad, by
    // the names in 0x0053c6a0: 3 to 6 are the directions, 7 is button 1, 9 button 3, 0xa button 4 and 0x10 button 10.
    if (input->Unk0x004c71a0(g_unk0x006133fc, 0)) {
        CUnkRoundRobinOwner* device = reinterpret_cast<CUnkRoundRobinOwner*>(input->Unk0x004c71f0(g_unk0x006133fc, 0));
        ADD_KEY(LEVEL_ACTION(CUnkGetHeldRoot, CUnk0x0053de10, Unk0x0053de10), 0x60);
        ADD_KEY(LEVEL_ACTION(CUnkGetHeldRoot, CUnk0x0053de20, Unk0x0053de20), 0x61);
        ADD_KEY(LEVEL_ACTION(CUnkGetHeldRoot, CUnk0x0053de30, Unk0x0053de30), 0x5e);
        ADD_KEY(LEVEL_ACTION(CUnkGetHeldRoot, CUnk0x0053de40, Unk0x0053de40), 0x63);
        ADD_KEY(LEVEL_ACTION(CUnkGetHeldRoot, CUnk0x0053de50, Unk0x0053de50), 0x1b);
        ADD_KEY(LEVEL_ACTION(CUnkGetHeldRoot, CUnk0x0053de50, Unk0x0053de50), 0x58);
        ADD_KEY(ACTION(escape), 0);
        ADD_KEY(ACTION(special), 0x62);
        reinterpret_cast<CUnkShownList*>(device)->Unk0x004c6950(true);
    }

    for (int i = 0; i < 2; i++) {
        if (input->Unk0x004c71a0(g_unk0x00613400, i)) {
            CUnkRoundRobinOwner* device =
                reinterpret_cast<CUnkRoundRobinOwner*>(input->Unk0x004c71f0(g_unk0x00613400, i));
            ADD_KEY(LEVEL_ACTION(CUnkGetKeptRoot, CUnk0x0053de10, Unk0x0053de10), 3);
            ADD_KEY(LEVEL_ACTION(CUnkGetKeptRoot, CUnk0x0053de20, Unk0x0053de20), 4);
            ADD_KEY(LEVEL_ACTION(CUnkGetKeptRoot, CUnk0x0053de30, Unk0x0053de30), 5);
            ADD_KEY(LEVEL_ACTION(CUnkGetKeptRoot, CUnk0x0053de40, Unk0x0053de40), 6);
            ADD_KEY(LEVEL_ACTION(CUnkGetKeptRoot, CUnk0x0053de50, Unk0x0053de50), 0x10);
            ADD_KEY(LEVEL_ACTION(CUnkGetKeptRoot, CUnk0x0053de50, Unk0x0053de50), 9);
            ADD_KEY(ACTION(escape), 7);
            ADD_KEY(ACTION(special), 0xa);
            reinterpret_cast<CUnkDeadZoneDevice*>(device)->Unk0x004c7ec0(0.5f);
            reinterpret_cast<CUnkShownList*>(device)->Unk0x004c6950(true);
            Unk0x0053c6a0(i);
        }
    }
}
#undef ACTION
#undef LEVEL_ACTION
#undef ADD_KEY
