// The steps in which a state of the menu fades in and out. The names are ours. A file of its own: the original calls
// CDaviRC::DeleteThis here.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct CUnkMenuTime {
    CUnkMenuTime(float p_now, float p_step, int p_frame) : m_now(p_now), m_step(p_step), m_frame(p_frame) {}
    float Now() const { return m_now; }
    float Step() const { return m_step; }
    float m_now;
    float m_step;
    int m_frame;
};

class CUnkMenuScreen : public CDaviRC {
public:
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c(const void* p_event);
};

struct CUnkMenuEvent {
    CUnkMenuEvent(const CUnkMenuTime& p_time, CUnkMenuScreen* p_screen, void* p_state)
        : m_time(p_time.Now(), p_time.Step(), p_time.m_frame), m_screen(p_screen), m_state(p_state)
    {
    }
    CUnkMenuTime m_time;
    CUnkMenuScreen* m_screen;
    void* m_state;
};

class CUnkCountedMinus {
public:
    virtual ~CUnkCountedMinus();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
    int m_refs;
};

class CUnkFade : public CUnkCountedMinus {
public:
    int m_unk0x08[3];
    bool m_done;
};

class CUnkStateTarget {
public:
    void Unk0x0041de70(void* p_unk);
};

struct CUnkTagged;
class CRaceMenuWindow;

class CUnkTaggedList {
public:
    CUnkTagged* Unk0x0051c6c0(int p_tag);
};

class CUnkWindowOpener {
public:
    CRaceMenuWindow* Unk0x0051dcc0(void* p_unk);
};

struct CUnkNumberedEntry {
    virtual void V00();
    virtual void V04(int* p_chosen);
};

class CUnkNumberedEntries {
public:
    CUnkNumberedEntry* Unk0x0051c740(int p_number);
};

struct CUnkMenus {
    CDaviRCPtr<CUnkMenuScreen> Screen() const { return m_screen; }
    int m_unk0x00;
    CDaviRCPtr<CUnkMenuScreen> m_screen;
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
    virtual void V8c();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9c();
    virtual void Va0();
    virtual void Va4(int* p_choice);
    char m_unk0x04[0x28c - 4];
    int m_number;
};

struct CUnkChoice {
    int m_choice;
    int m_kind;
    int m_number;
    int m_nextKind;
    int m_nextNumber;
    int m_a;
    int m_b;
};

class CUnkStatePicker {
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
    void Unk0x0051cd90(int p_unk);
    void Unk0x0051ce80(int p_unk);
    int m_unk0x04[2];
    CDaviRCPtr<CUnkFade> m_fade;
    int m_unk0x10[6];
    CUnkMenus* m_menus;
    CUnkMenuWindow* m_window;
    int m_choice;
    int m_kind;
    int m_number;
    int m_nextKind;
    int m_nextNumber;
    int m_a;
    int m_b;
};

// FUNCTION: KNIGHTRIDER 0x0051cd90
void CUnkStatePicker::Unk0x0051cd90(int p_unk)
{
    CDaviRCPtr<CUnkFade> fade = m_fade;
    CUnkMenuEvent event(*reinterpret_cast<CUnkMenuTime*>(p_unk), m_menus->Screen().Get(), this);
    m_menus->Screen()->Unk0x0c(&event);
    reinterpret_cast<CUnkStateTarget*>(fade.Get())->Unk0x0041de70(reinterpret_cast<void*>(p_unk));
    if (fade->m_done) {
        m_kind = m_nextKind;
        m_number = m_nextNumber;
        CUnkWindowOpener* opener =
            reinterpret_cast<CUnkWindowOpener*>(reinterpret_cast<CUnkTaggedList*>(m_menus)->Unk0x0051c6c0(m_kind));
        m_window = reinterpret_cast<CUnkMenuWindow*>(opener->Unk0x0051dcc0(&event));
        m_window->m_number = m_number;
        V48();
    }
}

// FUNCTION: KNIGHTRIDER 0x0051ce80
void CUnkStatePicker::Unk0x0051ce80(int p_unk)
{
    CDaviRCPtr<CUnkFade> fade = m_fade;
    CUnkMenuEvent event(*reinterpret_cast<CUnkMenuTime*>(p_unk), m_menus->Screen().Get(), this);
    m_menus->Screen()->Unk0x0c(&event);
    reinterpret_cast<CUnkStateTarget*>(fade.Get())->Unk0x0041de70(reinterpret_cast<void*>(p_unk));
    if (fade->m_done) {
        m_nextKind = -1;
        m_nextNumber = -1;
        m_choice = -1;
        m_a = -1;
        m_b = -1;
        m_number = m_window->m_number;
        m_window->Va4(&m_choice);
        reinterpret_cast<CUnkNumberedEntries*>(m_menus)->Unk0x0051c740(m_choice)->V04(&m_choice);
        if (m_nextKind != -1) {
            V4c();
        }
        else {
            V50();
        }
    }
}
