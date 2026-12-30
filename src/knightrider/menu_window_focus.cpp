#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkStatics0x00491270 {
    static DaviString s_unk0x0065a940;
    static DaviString s_unk0x0065a920;
    static DaviString s_unk0x0065aa14;
};

struct CUnkStatics0x00499950 {
    static DaviString s_unk0x0065aa98;
};

// Moving the focus between the controls of a menu window. CDaviMenuWindow, CDaviMenuControl and
// CDaviMenuControlInteractive are the game's names (from its RTTI); members, functions and the rest are ours.

class CDaviObjectWithRefProp;

// What the pointers to a game object count: the object keeps one reference to it itself.
class CDaviRefProxy : public CDaviRC {
public:
    CDaviObjectWithRefProp* m_object; // 0x08
    CDaviObjectWithRefProp* GetObject() const { return m_object; }
};

class CDaviObjectWithRefProp {
public:
    virtual void* Delete(unsigned int p_flags); // the deleting destructor

    void DeleteIfUnused()
    {
        if (m_proxy && m_proxy->Refs() - 1 == 1) {
            Delete(1);
        }
    }

    CDaviRefProxy* m_proxy; // 0x04
};

// A pointer to a game object that empties when the object goes.
template <class T>
class CDaviObjectPtr {
public:
    ~CDaviObjectPtr()
    {
        if (m_proxy.Get() && m_proxy->GetObject()) {
            CDaviObjectWithRefProp* object = m_proxy->GetObject();
            if (object->m_proxy && object->m_proxy->Refs() - 1 == 1) {
                object->Delete(1);
            }
        }
    }

    bool operator==(const T* p_other) const { return (!m_proxy.Get() ? 0 : static_cast<T*>(m_proxy->GetObject())) == p_other; }
    T* operator->() const { return static_cast<T*>(m_proxy->m_object); }
    T* Get() const { return m_proxy.Get() ? static_cast<T*>(m_proxy->GetObject()) : 0; }
    T* Held() const { return !m_proxy.Get() ? 0 : static_cast<T*>(m_proxy->GetObject()); }

    CDaviRCPtr<CDaviRefProxy> m_proxy; // 0x00
};

class CUnk0x0051e0a0 {
public:
    const char* m_unk0x00;
    const CUnk0x0051e0a0* m_parent; // 0x04
};

extern CUnk0x0051e0a0 g_unk0x0065aaa0; // the type of CDaviMenuControlInteractive

class CDaviGameObject : public CDaviObjectWithRefProp {
public:
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual const CUnk0x0051e0a0* GetType() const; // vtable+0x3c

    // 0x0041bda0; its annotation is in form_controls_texts.cpp.
    bool IsKindOf(const CUnk0x0051e0a0* p_type) const
    {
        for (const CUnk0x0051e0a0* type = GetType(); type; type = type->m_parent) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    CDaviObjectPtr<CDaviGameObject> GetParent() const { return m_parent; }

    // True when the object and all above it are shown and enabled.
    bool IsAvailable() const;

    char m_unk0x08[0xd4 - 0x08];
    CDaviObjectPtr<CDaviGameObject> m_parent; // 0xd4
    char m_unk0xd8[0x114 - 0xd8];
    bool m_unk0x114[0x60]; // 0x114 // name guessed
    bool m_unk0x174[0x60]; // 0x174 // name guessed
    char m_unk0x1d4[0x218 - 0x1d4];
};

class CDaviMenuControl : public CDaviGameObject {
public:
    virtual void Unk0x40();
    virtual DaviString Unk0x44(int p_index) const; // name guessed
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94(bool p_unk0); // gives the control the focus
};

// One link to the control that gets the focus on a key.
class CUnkFocusLink {
public:
    CDaviMenuControl* Target() const
    {
        return m_control.m_proxy.Get() ? static_cast<CDaviMenuControl*>(m_control.m_proxy->GetObject()) : 0;
    }
    CDaviObjectPtr<CDaviMenuControl> m_control; // 0x00
    char m_unk0x04[0x38 - 0x04];
};

class CDaviMenuControlInteractive : public CDaviMenuControl {
public:
    virtual DaviString Unk0x44(int p_index) const;

    char m_unk0x218[0x248 - 0x218];
    bool m_unk0x248[0x60]; // 0x248 // name guessed
    char m_unk0x2a8[0x2b0 - 0x2a8];
    CUnkFocusLink m_unk0x2b0[6]; // 0x2b0
    CDaviMenuControl* Link0() const
    {
        return m_unk0x2b0[0].m_control.m_proxy.Get() ? static_cast<CDaviMenuControl*>(m_unk0x2b0[0].m_control.m_proxy->GetObject()) : 0;
    }
    CDaviMenuControl* Link1() const
    {
        return m_unk0x2b0[1].m_control.m_proxy.Get() ? static_cast<CDaviMenuControl*>(m_unk0x2b0[1].m_control.m_proxy->GetObject()) : 0;
    }
    CDaviMenuControl* Link2() const
    {
        return m_unk0x2b0[2].m_control.m_proxy.Get() ? static_cast<CDaviMenuControl*>(m_unk0x2b0[2].m_control.m_proxy->GetObject()) : 0;
    }
    CDaviMenuControl* Link3() const
    {
        return m_unk0x2b0[3].m_control.m_proxy.Get() ? static_cast<CDaviMenuControl*>(m_unk0x2b0[3].m_control.m_proxy->GetObject()) : 0;
    }
    CDaviMenuControl* Link4() const
    {
        return m_unk0x2b0[4].m_control.m_proxy.Get() ? static_cast<CDaviMenuControl*>(m_unk0x2b0[4].m_control.m_proxy->GetObject()) : 0;
    }
    CDaviMenuControl* Link5() const
    {
        return m_unk0x2b0[5].m_control.m_proxy.Get() ? static_cast<CDaviMenuControl*>(m_unk0x2b0[5].m_control.m_proxy->GetObject()) : 0;
    }
};

// FUNCTION: KNIGHTRIDER 0x0049a110
DaviString CDaviMenuControlInteractive::Unk0x44(int p_index) const
{
    if (m_unk0x248[p_index]) {
        return CUnkStatics0x00499950::s_unk0x0065aa98;
    }
    if (m_unk0x174[p_index]) {
        if (m_unk0x114[p_index]) {
            return CUnkStatics0x00491270::s_unk0x0065aa14;
        }
        return CUnkStatics0x00491270::s_unk0x0065a920;
    }
    return CUnkStatics0x00491270::s_unk0x0065a940;
}

// FUNCTION: KNIGHTRIDER 0x0049a190
bool CDaviGameObject::IsAvailable() const
{
    const CDaviGameObject* object = this;
    while (object) {
        if (!object->m_unk0x174[2] || !object->m_unk0x114[2]) {
            return false;
        }
        object = object->GetParent().Held();
    }
    return true;
}

class CUnk0x004a1f80 {
public:
    CDaviMenuControlInteractive* Unk0x004a1f80(int p_index) const;

    char m_unk0x00[0x2c];
    CDaviObjectPtr<CDaviMenuControl> m_unk0x2c[3]; // 0x2c
};

class CDaviMenuWindow : public CDaviMenuControl {
public:
    void Unk0x004a5ed0();
    void Unk0x004a6070();
    void Unk0x004a6210();
    void Unk0x004a63b0();
    void Unk0x004a6550();
    void Unk0x004a66f0();
    void First(); // gives the first control that can take it the focus
    void Walk(int p_link);

    char m_unk0x218[0x21c - 0x218];
    CDaviObjectPtr<CDaviMenuControl>* m_unk0x21c; // 0x21c: the controls
    int m_unk0x220;                               // 0x220: their number
    int m_unk0x224;                               // 0x224
    CUnk0x004a1f80 m_unk0x228;                    // 0x228
    CDaviObjectPtr<CDaviMenuControl> m_focus;     // 0x260
};

// The type information and the cast that the compiler writes itself.
// LIBRARY: KNIGHTRIDER 0x005576cf
// ___RTDynamicCast

// GLOBAL: KNIGHTRIDER 0x00633b28
// ??_R0?AVCDaviMenuControl@@@8

// GLOBAL: KNIGHTRIDER 0x00638e48
// ??_R0?AVCDaviMenuControlInteractive@@@8

// TEMPLATE: KNIGHTRIDER 0x0043b680
// CDaviObjectPtr<CDaviGameObject>::~CDaviObjectPtr<CDaviGameObject>

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004a1f80
CDaviMenuControlInteractive* CUnk0x004a1f80::Unk0x004a1f80(int p_index) const
{
    return dynamic_cast<CDaviMenuControlInteractive*>(m_unk0x2c[p_index].Get());
}
#pragma auto_inline(on)

inline void CDaviMenuWindow::First()
{
    CDaviMenuControlInteractive* control = m_unk0x228.Unk0x004a1f80(2);
    if (control) {
        control->Unk0x94(true);
        return;
    }
    for (int i = 0; i < m_unk0x220; i++) {
        CDaviGameObject* object = static_cast<CDaviGameObject*>(m_unk0x21c[i].m_proxy->m_object);
        if (object && object->IsKindOf(&g_unk0x0065aaa0)) {
            control = static_cast<CDaviMenuControlInteractive*>(object->IsKindOf(&g_unk0x0065aaa0) ? object : 0);
            if (control->IsAvailable()) {
                control->Unk0x94(true);
                return;
            }
        }
    }
    return;
}

// The same walk for each of the six links. All six do not match yet: two registers are swapped (an effective
// match). That the game had six of these is what the program shows; the names are ours.
// FUNCTION: KNIGHTRIDER 0x004a5ed0
void CDaviMenuWindow::Unk0x004a5ed0()
{
    if (!m_focus.Get()) {
        First();
        return;
    }
    CDaviMenuControlInteractive* next = dynamic_cast<CDaviMenuControlInteractive*>(
        static_cast<CDaviMenuControlInteractive*>(m_focus.operator->())->Link0());
    int count = 0;
    while (next) {
        if (m_focus == next) {
            return;
        }
        if (next->IsAvailable()) {
            break;
        }
        next = dynamic_cast<CDaviMenuControlInteractive*>(next->m_unk0x2b0[0].Target());
        if (++count > 100) {
            return;
        }
    }
    if (next) {
        next->Unk0x94(true);
    }
}

// FUNCTION: KNIGHTRIDER 0x004a6070
void CDaviMenuWindow::Unk0x004a6070()
{
    if (!m_focus.Get()) {
        First();
        return;
    }
    CDaviMenuControlInteractive* next = dynamic_cast<CDaviMenuControlInteractive*>(
        static_cast<CDaviMenuControlInteractive*>(m_focus.operator->())->Link1());
    int count = 0;
    while (next) {
        if (m_focus == next) {
            return;
        }
        if (next->IsAvailable()) {
            break;
        }
        next = dynamic_cast<CDaviMenuControlInteractive*>(next->m_unk0x2b0[1].Target());
        if (++count > 100) {
            return;
        }
    }
    if (next) {
        next->Unk0x94(true);
    }
}

// FUNCTION: KNIGHTRIDER 0x004a6210
void CDaviMenuWindow::Unk0x004a6210()
{
    if (!m_focus.Get()) {
        First();
        return;
    }
    CDaviMenuControlInteractive* next = dynamic_cast<CDaviMenuControlInteractive*>(
        static_cast<CDaviMenuControlInteractive*>(m_focus.operator->())->Link2());
    int count = 0;
    while (next) {
        if (m_focus == next) {
            return;
        }
        if (next->IsAvailable()) {
            break;
        }
        next = dynamic_cast<CDaviMenuControlInteractive*>(next->m_unk0x2b0[2].Target());
        if (++count > 100) {
            return;
        }
    }
    if (next) {
        next->Unk0x94(true);
    }
}

// FUNCTION: KNIGHTRIDER 0x004a63b0
void CDaviMenuWindow::Unk0x004a63b0()
{
    if (!m_focus.Get()) {
        First();
        return;
    }
    CDaviMenuControlInteractive* next = dynamic_cast<CDaviMenuControlInteractive*>(
        static_cast<CDaviMenuControlInteractive*>(m_focus.operator->())->Link3());
    int count = 0;
    while (next) {
        if (m_focus == next) {
            return;
        }
        if (next->IsAvailable()) {
            break;
        }
        next = dynamic_cast<CDaviMenuControlInteractive*>(next->m_unk0x2b0[3].Target());
        if (++count > 100) {
            return;
        }
    }
    if (next) {
        next->Unk0x94(true);
    }
}

// FUNCTION: KNIGHTRIDER 0x004a6550
void CDaviMenuWindow::Unk0x004a6550()
{
    if (!m_focus.Get()) {
        First();
        return;
    }
    CDaviMenuControlInteractive* next = dynamic_cast<CDaviMenuControlInteractive*>(
        static_cast<CDaviMenuControlInteractive*>(m_focus.operator->())->Link4());
    int count = 0;
    while (next) {
        if (m_focus == next) {
            return;
        }
        if (next->IsAvailable()) {
            break;
        }
        next = dynamic_cast<CDaviMenuControlInteractive*>(next->m_unk0x2b0[4].Target());
        if (++count > 100) {
            return;
        }
    }
    if (next) {
        next->Unk0x94(true);
    }
}

// FUNCTION: KNIGHTRIDER 0x004a66f0
void CDaviMenuWindow::Unk0x004a66f0()
{
    if (!m_focus.Get()) {
        First();
        return;
    }
    CDaviMenuControlInteractive* next = dynamic_cast<CDaviMenuControlInteractive*>(
        static_cast<CDaviMenuControlInteractive*>(m_focus.operator->())->Link5());
    int count = 0;
    while (next) {
        if (m_focus == next) {
            return;
        }
        if (next->IsAvailable()) {
            break;
        }
        next = dynamic_cast<CDaviMenuControlInteractive*>(next->m_unk0x2b0[5].Target());
        if (++count > 100) {
            return;
        }
    }
    if (next) {
        next->Unk0x94(true);
    }
}

struct CUnkMenuEventData {
    char m_unk0x00[0x08];
    int m_type; // 0x08
};

// The window as far as its handling of an event shows it.
class CUnkEventWindow {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c();
    virtual void V30(), V34(), V38(), V3c(), V40(), V44(), V48(), V4c(), V50(), V54();
    virtual bool V58(void* p_sender, CUnkMenuEventData** p_event, int p_back);
    virtual void V5c(), V60(), V64(), V68(), V6c(), V70(), V74(), V78();
    virtual CUnkEventWindow* V7c();

    bool Unk0x004a5dc0(void* p_sender, CUnkMenuEventData** p_event, int p_back);
    bool Unk0x00493300(void* p_sender, CUnkMenuEventData** p_event, int p_back);
};

// FUNCTION: KNIGHTRIDER 0x004a5dc0
bool CUnkEventWindow::Unk0x004a5dc0(void* p_sender, CUnkMenuEventData** p_event, int p_back)
{
    if ((*p_event)->m_type != 0xe) {
        if (V7c() && V7c() != this) {
            return V7c()->V58(p_sender, p_event, p_back);
        }
        return false;
    }
    if (p_back) {
        reinterpret_cast<CDaviMenuWindow*>(this)->Unk0x004a6070();
    }
    else {
        reinterpret_cast<CDaviMenuWindow*>(this)->Unk0x004a5ed0();
    }
    return true;
}

// As above, but the focus moves in the window that holds this one.
// FUNCTION: KNIGHTRIDER 0x00493300
bool CUnkEventWindow::Unk0x00493300(void* p_sender, CUnkMenuEventData** p_event, int p_back)
{
    if ((*p_event)->m_type != 0xe) {
        if (V7c() && V7c() != this) {
            return V7c()->V58(p_sender, p_event, p_back);
        }
        return false;
    }
    if (p_back) {
        reinterpret_cast<CDaviMenuWindow*>(V7c())->Unk0x004a6070();
    }
    else {
        reinterpret_cast<CDaviMenuWindow*>(V7c())->Unk0x004a5ed0();
    }
    return true;
}
