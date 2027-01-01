// The two windows that stay while the menu changes: the background and the navigation. CMenuStateBase, CDaviGameState and
// NiDitherProperty are the game's names (from its RTTI); the other names are ours.

#include "davi_rc_ptr.h"

// Counted as a CDaviRC. Its release is written in one function here: with that of davi_rc.h the compiler calls
// DeleteThis, which the original has in place.
class CDaviGameState {
public:
    virtual ~CDaviGameState();

    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The copy of a counted pointer, which the program folded into one function (0x004b4340).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    CDaviGameState* Get() const { return m_object; }

    CDaviGameState* m_object; // 0x00
};

struct CUnkMenuTime {
    CUnkMenuTime(float p_now, float p_step, int p_frame) : m_now(p_now), m_step(p_step), m_frame(p_frame) {}
    float Now() const { return m_now; }
    float Step() const { return m_step; }

    float m_now;  // 0x00
    float m_step; // 0x04
    int m_frame;  // 0x08
};

// As in race_menu_steps.cpp.
struct CUnkMenuEvent {
    CUnkMenuEvent(const CUnkMenuTime& p_time, CDaviGameState* p_screen, void* p_state)
        : m_time(p_time.Now(), p_time.Step(), p_time.m_frame), m_screen(p_screen), m_state(p_state)
    {
    }

    CUnkMenuTime m_time;      // 0x00
    CDaviGameState* m_screen; // 0x0c
    void* m_state;            // 0x10
};

struct CUnkTagged;

class CUnkTaggedList {
public:
    CUnkTagged* Unk0x0051c6c0(int p_tag); // leaf_methods_four.cpp
};

class CRaceMenuWindow;

class CUnkWindowOpener {
public:
    CRaceMenuWindow* Unk0x0051dcc0(void* p_unk); // cast_getters.cpp
};

struct CUnkMenus {
    CDaviRCPtr<CDaviGameState> Screen() const { return m_screen; }
    CUnkWindowOpener* Opener(int p_number)
    {
        return reinterpret_cast<CUnkWindowOpener*>(reinterpret_cast<CUnkTaggedList*>(this)->Unk0x0051c6c0(p_number));
    }

    int m_unk0x00;
    CDaviRCPtr<CDaviGameState> m_screen; // 0x04
};

// The engine's base of a property, as in lazy_properties.cpp.
class CUnkNiBase {
public:
    CUnkNiBase(); // 0x0058c0f0
    virtual ~CUnkNiBase();

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
};

class CUnkFlagsAtEnd : public CUnkNiBase {
public:
    unsigned short m_flags; // 0x14
};

// VTABLE: KNIGHTRIDER 0x00616bac
class NiDitherProperty : public CUnkFlagsAtEnd {
public:
    NiDitherProperty() { m_flags = 0; }
    virtual ~NiDitherProperty();

    void SetOn(bool p_on)
    {
        if (p_on) {
            m_flags |= 1;
        }
        else {
            m_flags &= ~1;
        }
    }
};

class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp: puts one in

    void* m_item;
    void* m_next;
};

struct CUnkWalkControl;

class CUnkWalkThing {
public:
    CUnkWalkControl* Unk0x0056ae80(int p_kind); // the engine's: the property of a kind
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
};

struct CUnkWindowNode {
    NiDitherProperty* Property(int p_kind)
    {
        return reinterpret_cast<NiDitherProperty*>(reinterpret_cast<CUnkWalkThing*>(this)->Unk0x0056ae80(p_kind));
    }

    char m_unk0x00[0xbc];
    CUnkCarriedSet m_properties; // 0xbc
};

class CUnkMenuWindow {
public:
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
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c(int p_unk); // vtable+0x8c

    CUnkWindowNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x04[0x94 - 0x04];
    bool m_hasNode;         // 0x94
    CUnkWindowNode* m_node; // 0x98: not to be used without m_hasNode
};

class CRaceMenuState {
public:
    void Unk0x0051d0e0(int p_unk); // menu_pages_and_goal_steps.cpp
};

class CMenuStateBase {
public:
    void Unk0x0053c420(int p_unk);

    CUnkMenuWindow* Open(int p_number, CUnkMenuEvent* p_event)
    {
        CUnkWindowOpener* opener = m_menus->Opener(p_number);
        return reinterpret_cast<CUnkMenuWindow*>(opener->Unk0x0051dcc0(p_event));
    }

    char m_unk0x00[0x10];
    int m_step; // 0x10
    char m_unk0x14[0x28 - 0x14];
    CUnkMenus* m_menus;       // 0x28
    CUnkMenuWindow* m_window; // 0x2c
    char m_unk0x30[0x4c - 0x30];
    CUnkMenuWindow* m_background; // 0x4c: window 0 (menu_manager_windows.cpp)
    char m_unk0x50[0x54 - 0x50];
    CUnkMenuWindow* m_navigation; // 0x54: window 1
};

// Opens the two windows, and has the picture of the background dithered.
// FUNCTION: KNIGHTRIDER 0x0053c420
void CMenuStateBase::Unk0x0053c420(int p_unk)
{
    CUnkMenuEvent event(*reinterpret_cast<CUnkMenuTime*>(p_unk), m_menus->Screen().Get(), this);
    reinterpret_cast<CRaceMenuState*>(this)->Unk0x0051d0e0(p_unk);
    m_background = Open(0, &event);
    m_background->V8c(1);
    m_navigation = Open(1, &event);
    m_navigation->V8c(1);
    CUnkWindowNode* node = m_background->Node();
    NiDitherProperty* dither = node->Property(1);
    if (dither) {
        dither->SetOn(true);
    }
    else {
        dither = new NiDitherProperty;
        dither->SetOn(true);
        node->m_properties.Unk0x0043b270(reinterpret_cast<CUnkPlainCounted*>(dither));
        reinterpret_cast<CUnkSceneNodeTimer*>(node)->Unk0x0056b1f0();
    }
}
