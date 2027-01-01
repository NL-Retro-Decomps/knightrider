// What the window and the requester of a race menu state hand on. CRaceMenuStateWindow and CRaceMenuStateRequester
// are the game's names (from its RTTI); CUnkMenuPage and all members and functions are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

class CUnkHeld : public CDaviRC {};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // game_state_tree.cpp
};

class StateTarget {
public:
    bool Unk0x0049fdf0(int p_value); // menu_level_command_passing.cpp
};

class CUnkMenuPage : public CDaviRC {
public:
    bool Unk0x0049f770(int p_unk0, int p_unk1);
    bool Unk0x0049fac0(int p_unk0, int p_unk1);
};

// STUB: KNIGHTRIDER 0x0049f770
bool CUnkMenuPage::Unk0x0049f770(int p_unk0, int p_unk1)
{
    return false;
}

class CUnkWindowState {
public:
    int Unk0x004c7630() const; // tiny_methods.cpp
    int Unk0x004c7660() const;

    char m_unk0x00[0x08];
    int m_state; // 0x08
};

class CLeaf0x00528000 {
public:
    bool Unk0x00528000(); // leaf_getters_50e.cpp
};

class CDaviMenuMouse {
public:
    void Unk0x004a0bb0(bool p_next);
};

struct CDaviMenuMouseHolder {
    char m_unk0x00[0x08];
    CDaviMenuMouse* m_list; // 0x08
};

struct CUnkPageSlot {
    CDaviMenuMouseHolder* m_holder; // 0x00
};

struct CUnkPageWindow {
    char m_unk0x00[0x80];
    CUnkPageSlot m_slot; // 0x80
};

class CUnkPageItem {
public:
    virtual void v00(), v01(), v02(), v03(), v04(), v05(), v06(), v07(), v08(), v09(), v10(), v11(), v12();
    virtual void v13(), v14(), v15(), v16(), v17(), v18(), v19(), v20(), v21(), v22(), v23(), v24();
    virtual bool Unk0x64(int p_unk0, int p_unk1, int p_value);
};

struct CUnkPageView {
    CUnkPageItem* Unk0x0049f140();
    bool Unk0x0049f410(int p_unk0, int p_unk1);
    bool Unk0x0049f530(int p_unk0, int p_unk1);

    char m_unk0x00[0x90];
    int m_value;              // 0x90
    CUnkPageWindow* m_window; // 0x94
};

static inline bool TurnPage(CDaviMenuMouse* p_list, CUnkWindowState* p_input)
{
    if (p_input->m_state >= 2 && p_input->m_state <= 3) {
        return false;
    }
    if (static_cast<char>(p_input->Unk0x004c7630())) {
        p_list->Unk0x004a0bb0(true);
        return true;
    }
    if (static_cast<char>(p_input->Unk0x004c7660())) {
        p_list->Unk0x004a0bb0(false);
        return true;
    }
    return false;
}

// Keys that turn the page go to the list of pages, the others to the item that 0x0049f140 gives.
// Does not match yet: the original keeps the address of the input in a register.
// FUNCTION: KNIGHTRIDER 0x0049fac0
bool CUnkMenuPage::Unk0x0049fac0(int p_unk0, int p_unk1)
{
    bool handled = false;
#define view reinterpret_cast<CUnkPageView*>(this)
#define input reinterpret_cast<CUnkWindowState**>(p_unk1)
    if (view->m_window) {
        CUnkPageSlot* slot = &view->m_window->m_slot;
        handled = !reinterpret_cast<CLeaf0x00528000*>(slot)->Unk0x00528000()
                      ? TurnPage(slot->m_holder->m_list, *input)
                      : false;
    }
    if ((*input)->m_state >= 2 && (*input)->m_state <= 3) {
        if (static_cast<char>((*input)->Unk0x004c7630())) {
            return view->Unk0x0049f410(p_unk0, p_unk1);
        }
    }
    else {
        if (static_cast<char>((*input)->Unk0x004c7630())) {
            handled = view->Unk0x0049f530(p_unk0, p_unk1);
        }
        if (static_cast<char>((*input)->Unk0x004c7660())) {
            CUnkPageItem* item = view->Unk0x0049f140();
            if (item) {
                return item->Unk0x64(p_unk0, p_unk1, view->m_value);
            }
            return false;
        }
    }
    return handled;
}
#undef view
#undef input

struct CUnkPageHolder {
    int m_unk0x00;
    CDaviRCPtr<CUnkMenuPage> m_page; // 0x04
};

struct CUnkMenuData {
    char m_unk0x00[0x28];
    CUnkPageHolder* m_holder; // 0x28
    int m_unk0x2c;
};

// What both states point at.
class CUnkMenuOwner {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void Unk0x88();
    virtual void Unk0x8c(int p_unk);
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void Unk0xa8(CUnkMenuOwner* p_other);

    char m_unk0x04[0x175 - 4];
    bool m_busy;   // 0x175
    bool m_closed; // 0x176
};

class CRaceMenuStateWindow {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void Unk0x44(int p_unk);
    virtual void Unk0x48(int p_unk);
    virtual void Unk0x4c(int p_unk);
    virtual void Unk0x50(int p_unk);

    bool Unk0x0051d820(int p_unk0, int p_unk1, int p_unused);
    bool Unk0x0051d880(int p_unk0, int p_unk1, int p_unused);
    bool Unk0x0051d8e0(int p_value, int p_unused);
    void Unk0x0051d6b0(int p_unk);
    void Unk0x0051d760(int p_unk);
    void Unk0x0051d790(int p_unk);
    void Unk0x0051d610();

    char m_unk0x04[0x0c];
    int m_kind;    // 0x10
    bool m_unk0x14; // 0x14
    char m_unk0x15[0x28 - 0x15];
    CUnkMenuData* m_data;   // 0x28
    CUnkMenuOwner* m_owner; // 0x2c
    int m_chosen;           // 0x30
};

// FUNCTION: KNIGHTRIDER 0x0051d820
bool CRaceMenuStateWindow::Unk0x0051d820(int p_unk0, int p_unk1, int p_unused)
{
    if (m_kind == 2) {
        CDaviRCPtr<CUnkMenuPage> page = m_data->m_holder->m_page;
        return page->Unk0x0049f770(p_unk0, p_unk1);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x0051d880
bool CRaceMenuStateWindow::Unk0x0051d880(int p_unk0, int p_unk1, int p_unused)
{
    if (m_kind == 2) {
        CDaviRCPtr<CUnkMenuPage> page = m_data->m_holder->m_page;
        return page->Unk0x0049fac0(p_unk0, p_unk1);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x0051d8e0
bool CRaceMenuStateWindow::Unk0x0051d8e0(int p_value, int p_unused)
{
    if (m_kind == 2) {
        CDaviRCPtr<CUnkMenuPage> page = m_data->m_holder->m_page;
        return reinterpret_cast<StateTarget*>(page.Get())->Unk0x0049fdf0(p_value);
    }
    return false;
}

class CUnkWindowOwner0x0051d660 {
public:
    void Unk0x0051d660(int p_unused); // voice_and_window_forwards.cpp
};

class CUnk0x0051d690 {
public:
    void Unk0x0051d690(int p_unused); // small_methods2.cpp
};

// FUNCTION: KNIGHTRIDER 0x0051d6b0
void CRaceMenuStateWindow::Unk0x0051d6b0(int p_unk)
{
    switch (m_kind) {
    case 0:
        Unk0x0051d610();
        break;
    case 1:
        Unk0x44(p_unk);
        break;
    case 2:
        Unk0x48(p_unk);
        break;
    case 3:
        Unk0x50(p_unk);
        break;
    case 4:
        Unk0x4c(p_unk);
        break;
    }
}

// FUNCTION: KNIGHTRIDER 0x0051d760
void CRaceMenuStateWindow::Unk0x0051d760(int p_unk)
{
    if (m_chosen != -1) {
        reinterpret_cast<CUnkWindowOwner0x0051d660*>(this)->Unk0x0051d660(p_unk);
    }
    if (!m_owner->m_closed) {
        reinterpret_cast<CUnk0x0051d690*>(this)->Unk0x0051d690(p_unk);
    }
}

// FUNCTION: KNIGHTRIDER 0x0051d790
void CRaceMenuStateWindow::Unk0x0051d790(int p_unk)
{
    if (!m_owner->m_busy) {
        reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(5, 0);
        m_unk0x14 = true;
    }
}

class CRaceMenuStateRequester {
public:
    bool Unk0x0051d450(int p_unk0, int p_unk1, int p_unused);
    bool Unk0x0051d4b0(int p_unk0, int p_unk1, int p_unused);
    bool Unk0x0051d510(int p_value, int p_unused);
    void Unk0x0051d240(int p_unk);
    void Unk0x0051d410(int p_unk);

    char m_unk0x00[0x10];
    int m_kind;     // 0x10
    bool m_unk0x14; // 0x14
    char m_unk0x15[0x28 - 0x15];
    CRaceMenuStateWindow* m_window; // 0x28
    CUnkMenuOwner* m_owner;         // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x0051d450
bool CRaceMenuStateRequester::Unk0x0051d450(int p_unk0, int p_unk1, int p_unused)
{
    if (m_kind == 3) {
        CDaviRCPtr<CUnkMenuPage> page = m_window->m_data->m_holder->m_page;
        return page->Unk0x0049f770(p_unk0, p_unk1);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x0051d4b0
bool CRaceMenuStateRequester::Unk0x0051d4b0(int p_unk0, int p_unk1, int p_unused)
{
    if (m_kind == 3) {
        CDaviRCPtr<CUnkMenuPage> page = m_window->m_data->m_holder->m_page;
        return page->Unk0x0049fac0(p_unk0, p_unk1);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x0051d510
bool CRaceMenuStateRequester::Unk0x0051d510(int p_value, int p_unused)
{
    if (m_kind == 3) {
        CDaviRCPtr<CUnkMenuPage> page = m_window->m_data->m_holder->m_page;
        return reinterpret_cast<StateTarget*>(page.Get())->Unk0x0049fdf0(p_value);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x0051d240
void CRaceMenuStateRequester::Unk0x0051d240(int p_unk)
{
    m_owner->Unk0x8c(1);
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(2, 0);
}

// FUNCTION: KNIGHTRIDER 0x0051d410
void CRaceMenuStateRequester::Unk0x0051d410(int p_unk)
{
    if (!m_owner->m_busy) {
        m_owner->Unk0xa8(m_window->m_owner);
        reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(5, 0);
        m_unk0x14 = true;
    }
}

// The requester passes an event on according to its kind. The functions of its table are declared here only as
// far as this one needs them.
struct CUnkRequesterTable {
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c(), V30(), V34(),
        V38(), V3c();
    virtual void V40(int p_event);
    virtual void V44(int p_event);
    virtual void V48(int p_event);
    virtual void V4c(int p_event);
};

class CUnk0x0051da00 {
public:
    void Unk0x0051da00(); // small_methods2.cpp
};

class CUnkRequesterDispatch {
public:
    void Unk0x0051d290(int p_event);

    CUnkRequesterTable* Table() { return reinterpret_cast<CUnkRequesterTable*>(this); }

    char m_unk0x00[0x10];
    unsigned int m_kind; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x0051d290
void CUnkRequesterDispatch::Unk0x0051d290(int p_event)
{
    switch (m_kind) {
    case 0:
        reinterpret_cast<CUnk0x0051da00*>(this)->Unk0x0051da00();
        break;
    case 1:
        Table()->V40(p_event);
        reinterpret_cast<CRaceMenuStateRequester*>(this)->Unk0x0051d240(p_event);
        break;
    case 2:
        Table()->V44(p_event);
        break;
    case 3:
        Table()->V48(p_event);
        break;
    case 4:
        Table()->V4c(p_event);
        break;
    }
}
