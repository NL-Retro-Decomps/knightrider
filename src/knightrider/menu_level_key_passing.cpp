// How a menu level passes a key on. The names are ours. LIKELY CUnkMenuPage is the game's CDaviMenuLevel
// (menu_level_end.cpp), the same object as StateTarget of menu_level_command_passing.cpp.

#define DAVI_RC_CALLS_RELEASE
#include "menu_object_pointers.h"

// A key and what happened to it.
class CUnkWindowState {
public:
    int Unk0x004c7630() const; // tiny_methods.cpp
    int Unk0x004c7660() const;

    char m_unk0x00[0x08];
    int m_state; // 0x08: the number of the key
};

// A control or a window (the game's CDaviMenuControl and CDaviMenuWindow). Their functions have the same numbers; +0x98
// and +0x9c are those of the window.
class CUnkKeyTarget {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c();
    virtual void V30(), V34(), V38(), V3c(), V40(), V44(), V48(), V4c(), V50(), V54();
    virtual bool OnKey(int p_unk0, int p_unk1, int p_value);    // vtable+0x58
    virtual bool OnKeyEnd(int p_unk0, int p_unk1, int p_value); // vtable+0x5c
    virtual void V60(), V64(), V68(), V6c(), V70(), V74(), V78(), V7c(), V80(), V84(), V88(), V8c(), V90(), V94();
    virtual bool BeforeKey(CUnkKeyTarget* p_control, int p_unk0, int p_unk1, int p_value);    // vtable+0x98
    virtual bool BeforeKeyEnd(CUnkKeyTarget* p_control, int p_unk0, int p_unk1, int p_value); // vtable+0x9c

    const CUnkMenuPtr<CUnkKeyTarget>& Focus() const { return m_focus; }

    char m_unk0x04[0x260 - 0x04];
    CUnkMenuPtr<CUnkKeyTarget> m_focus; // 0x260: of a window
};

typedef CUnkMenuPtr<CUnkKeyTarget> CUnkKeyTargetPtr;

// The pointer to a window, whose release is the call of CDaviRC::Release.
struct CUnkKeyWindowPtr {
    CUnkKeyWindowPtr(const CUnkKeyTargetPtr& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_other));
    }
    ~CUnkKeyWindowPtr()
    {
        if (m_proxy) {
            CUnkPointedAt* object = m_proxy->m_object;
            if (object) {
                int uses = reinterpret_cast<CLeaf0x00401c60*>(object)->Unk0x00401c60();
                if (uses == 1) {
                    object->Delete(1);
                }
            }
        }
        if (m_proxy) {
            reinterpret_cast<CDaviRC*>(m_proxy)->Release();
        }
    }
    CUnkKeyTarget* Object() const { return reinterpret_cast<CUnkKeyTarget*>(m_proxy->m_object); }
    CUnkKeyTarget* Get() const { return !m_proxy ? 0 : Object(); }
    CUnkKeyTarget* operator->() const { return Object(); }

    CUnkPointedProxy* m_proxy; // 0x00
};

class CUnkMenuPage : public CDaviRC {
public:
    bool Unk0x0049f770(int p_unk0, int p_unk1);

    CUnkKeyTargetPtr& Top() { return m_windows[m_count - 1]; }

    char m_unk0x08[0x80 - 0x08];
    CUnkKeyTargetPtr* m_windows; // 0x80: the open windows, the last one on top
    int m_count;                 // 0x84
    char m_unk0x88[0x90 - 0x88];
    int m_value; // 0x90: LIKELY the state of shift
};

// What the second argument points to begins with a pointer to the key.
static inline CUnkWindowState* KeyOf(int p_unk1)
{
    return *reinterpret_cast<CUnkWindowState**>(p_unk1);
}

// Offers the key to the top window first, and then to its control with the focus, or to the window itself when no control
// has it. That the first test is for a press and the second for a release is LIKELY, as in 0x0049fdf0. After that it keeps
// for some keys whether they are down. Every key has its own copy of that code here: with one copy for several keys the
// compiler keeps no register for zero and places the blocks differently.
// FUNCTION: KNIGHTRIDER 0x0049f770
bool CUnkMenuPage::Unk0x0049f770(int p_unk0, int p_unk1)
{
    bool handled = false;
    if (m_count > 0) {
        CUnkKeyTarget* target =
            CUnkMenuPtrCounting<CUnkKeyTarget>(CUnkMenuPtrCounting<CUnkKeyTarget>(Top()).Object()->Focus()).Get();
        if (!target) {
            target = CUnkKeyWindowPtr(Top()).Get();
        }
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7630())) {
            handled = CUnkKeyWindowPtr(Top())->BeforeKey(target, p_unk0, p_unk1, m_value);
            if (!handled) {
                handled = target->OnKey(p_unk0, p_unk1, m_value);
            }
        }
        else if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7660())) {
            handled = CUnkKeyWindowPtr(Top())->BeforeKeyEnd(target, p_unk0, p_unk1, m_value);
            if (!handled) {
                handled = target->OnKeyEnd(p_unk0, p_unk1, m_value);
            }
        }
    }
    switch (KeyOf(p_unk1)->m_state) {
    case 0x1c:
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7630())) {
            m_value = 1;
        }
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7660())) {
            m_value = 0;
        }
        break;
    case 0x29:
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7630())) {
            m_value = 1;
        }
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7660())) {
            m_value = 0;
        }
        break;
    case 0x35:
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7630())) {
            m_value = 1;
        }
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7660())) {
            m_value = 0;
        }
        break;
    case 0x37:
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7630())) {
            m_value = 1;
        }
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7660())) {
            m_value = 0;
        }
        break;
    case 0x59:
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7630())) {
            m_value = 1;
        }
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7660())) {
            m_value = 0;
        }
        break;
    case 0x5c:
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7630())) {
            m_value = 1;
        }
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7660())) {
            m_value = 0;
        }
        break;
    case 0x67:
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7630())) {
            m_value = 1;
        }
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7660())) {
            m_value = 0;
        }
        break;
    case 0x68:
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7630())) {
            m_value = 1;
        }
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7660())) {
            m_value = 0;
        }
        break;
    case 0x69:
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7630())) {
            m_value = 1;
        }
        if (static_cast<char>(KeyOf(p_unk1)->Unk0x004c7660())) {
            m_value = 0;
        }
        break;
    }
    return handled;
}
