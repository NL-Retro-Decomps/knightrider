// The keys of a menu level: which key does what, and what the mouse parts of a page do with a press. The class name
// CDaviMenuMouse and the texts are the game's; the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// A control (the game's CDaviMenuControl, menu_level_picking.cpp).
class CUnkPageItem {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c();
    virtual void V30(), V34(), V38(), V3c(), V40(), V44(), V48(), V4c(), V50(), V54(), V58(), V5c();
    virtual bool Unk0x60(int p_unk0, int p_unk1, int p_value);
    virtual void V64(), V68(), V6c(), V70();
    virtual void Unk0x74(void* p_keys, int p_value);
    virtual void Unk0x78(void* p_keys, int p_value);
};

class CUnkAddItemB : public CDaviRC {};

// A set of keys that do the same.
class CUnkListGroups {
public:
    int Unk0x004c5ed0(CDaviRCPtr<CUnkAddItemB> p_item); // held_list_group_add.cpp
};

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp

    void* m_object;
};

// The level as it handles its page.
struct CUnkPageView {
    CUnkPageItem* Unk0x0049f140(); // menu_level_picking.cpp: the object at 0xa0 or the control that the mouse points at
    bool Unk0x0049f530(int p_unk0, int p_unk1);
    void Unk0x0049fbc0();

    char m_unk0x00[0x90];
    int m_value; // 0x90
    char m_unk0x94[0x9c - 0x94];
    DaviString m_name; // 0x9c
    char m_unk0xa0[0xa8 - 0xa0];
    CUnk0x004a6b10 m_left;   // 0xa8
    CUnk0x004a6b10 m_right;  // 0xac
    CUnk0x004a6b10 m_up;     // 0xb0
    CUnk0x004a6b10 m_down;   // 0xb4
    CUnk0x004a6b10 m_select; // 0xb8
};

// FUNCTION: KNIGHTRIDER 0x0049f530
bool CUnkPageView::Unk0x0049f530(int p_unk0, int p_unk1)
{
    bool handled = false;
    CUnkPageItem* item = Unk0x0049f140();
    if (item) {
        handled = item->Unk0x60(p_unk0, p_unk1, m_value);
        if (m_name.FindNoCase("dmmLeft", 0) != -1) {
            item->Unk0x74(&m_left, m_value);
            item->Unk0x78(&m_left, m_value);
        }
        if (m_name.FindNoCase("dmmRight", 0) != -1) {
            item->Unk0x74(&m_right, m_value);
            item->Unk0x78(&m_right, m_value);
        }
        if (m_name.FindNoCase("dmmUp", 0) != -1) {
            item->Unk0x74(&m_up, m_value);
            item->Unk0x78(&m_up, m_value);
        }
        if (m_name.FindNoCase("dmmDown", 0) != -1) {
            item->Unk0x74(&m_down, m_value);
            item->Unk0x78(&m_down, m_value);
        }
        if (m_name.FindNoCase("dmmSelect", 0) != -1) {
            item->Unk0x74(&m_select, m_value);
            item->Unk0x78(&m_select, m_value);
        }
    }
    return handled;
}

class CUnkNumberedA : public CDaviRC {};

// An input device; its keys and buttons have numbers.
class CUnkRoundRobinOwner {
public:
    CDaviRCPtr<CUnkNumberedA> Unk0x004c68b0(int p_number); // round_robin_rows.cpp
};

// The adding with the key as the device gives it.
typedef int (CUnkListGroups::*CUnkAddKey)(CDaviRCPtr<CUnkNumberedA> p_key);

class CDaviInputManager {
public:
    bool Unk0x004c71a0(unsigned short p_unk1, unsigned short p_unk2);
    class CDaviInputDevice* Unk0x004c71f0(unsigned short p_unk1, int p_unk2);
};

struct CUnkApplicationInput {
    char m_unk0x00[0x7c];
    CDaviInputManager m_input; // 0x7c
};

int Unk0x00484500(); // trivial_methods.cpp: the application

extern const unsigned short g_unk0x006133fc; // table_lookups.cpp: the keyboard
extern unsigned short g_unk0x006133fe;       // menu_level_key_devices.cpp
extern const unsigned short g_unk0x00613400; // the same: the game pad

#define ADD_KEY(set, number)                                                                                           \
    (reinterpret_cast<CUnkListGroups*>(set.Unk0x004a6b10())                                                            \
         ->*reinterpret_cast<CUnkAddKey>(&CUnkListGroups::Unk0x004c5ed0))(device->Unk0x004c68b0(number))

// FUNCTION: KNIGHTRIDER 0x0049fbc0
void CUnkPageView::Unk0x0049fbc0()
{
    CDaviInputManager* input = &reinterpret_cast<CUnkApplicationInput*>(Unk0x00484500())->m_input;
    if (input->Unk0x004c71a0(g_unk0x006133fc, 0)) {
        CUnkRoundRobinOwner* device = reinterpret_cast<CUnkRoundRobinOwner*>(input->Unk0x004c71f0(g_unk0x006133fc, 0));
        ADD_KEY(m_left, 0x60);
        ADD_KEY(m_right, 0x61);
        ADD_KEY(m_up, 0x5e);
        ADD_KEY(m_down, 0x63);
        ADD_KEY(m_select, 0x1b);
        ADD_KEY(m_select, 0x38);
        ADD_KEY(m_select, 0x58);
    }
    input->Unk0x004c71a0(g_unk0x006133fe, 0);
    if (input->Unk0x004c71a0(g_unk0x00613400, 0)) {
        CUnkRoundRobinOwner* device = reinterpret_cast<CUnkRoundRobinOwner*>(input->Unk0x004c71f0(g_unk0x00613400, 0));
        ADD_KEY(m_left, 3);
        ADD_KEY(m_right, 4);
        ADD_KEY(m_up, 5);
        ADD_KEY(m_down, 6);
        ADD_KEY(m_select, 7);
        ADD_KEY(m_select, 8);
        ADD_KEY(m_select, 9);
    }
}
#undef ADD_KEY
