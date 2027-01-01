// What happens when the property that says whether a button is pressed changes. The class names are the game's (from its
// RTTI), except those with Unk; the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviMenuControl;
class CDaviMenuControlButton;
class CDaviObjectWithRefProp;

// What the pointers to a game object count: the object keeps one reference to it itself.
class CDaviRefProxy : public CDaviRC {
public:
    CDaviObjectWithRefProp* GetObject() const { return m_object; }

    CDaviObjectWithRefProp* m_object; // 0x08
};

class CDaviObjectWithRefProp {
public:
    virtual void* Delete(unsigned int p_flags); // the deleting destructor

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

    T* Held() const { return !m_proxy.Get() ? 0 : static_cast<T*>(m_proxy->GetObject()); }

    CDaviRCPtr<CDaviRefProxy> m_proxy; // 0x00
};

class CUnkFirstBase {
    int m_unk0x00;
};

class CUnkSecondBase {
    int m_unk0x00;
};

class CUnkTarget : public CUnkFirstBase, public CUnkSecondBase {};

// A listener called through a pointer to a member function.
class CUnkDelegate : public CDaviRC {
public:
    // The original has the whole of this in place, where it calls DeleteThis for the others.
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
    void Call(CDaviMenuControlButton* p_button)
    {
        if (m_target && m_method) {
            (m_target->*m_method)(p_button);
        }
    }

    void (CUnkTarget::*m_method)(CDaviMenuControlButton*); // 0x08
    CUnkTarget* m_target;                                  // 0x10
};

class CDaviGameObject : public CDaviObjectWithRefProp {
public:
    CDaviObjectPtr<CDaviGameObject> GetParent() const { return m_parent; }

    // True when the object and all above it are shown and enabled. At 0x0049a190 (menu_window_focus.cpp).
    bool IsAvailable() const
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

    char m_unk0x08[0xd4 - 0x08];
    CDaviObjectPtr<CDaviGameObject> m_parent; // 0xd4
    char m_unk0xd8[0x114 - 0xd8];
    bool m_unk0x114[0x60]; // 0x114
    bool m_unk0x174[0x60]; // 0x174
};

class CDaviMenuControl : public CDaviGameObject {
};

class CDaviMenuControlButton : public CDaviMenuControl {
public:
    char m_unk0x1d4[0x42c - 0x1d4];
    bool m_down;                         // 0x42c
    CDaviRCPtr<CUnkDelegate>* m_released; // 0x430
    int m_count;                         // 0x434
};

// GLOBAL: KNIGHTRIDER 0x00638e08
// ??_R0?AVCDaviMenuControlButton@@@8

class CDaviMenuPropertyPressed {
public:
    bool Unk0x00492590(bool p_pressed);

    CDaviMenuControl* Control() const { return m_control; }

    int m_unk0x00[2];
    CDaviMenuControl* m_control; // 0x08
};

// Whether the new value is allowed. A button that is let go tells it to those who asked for it.
// FUNCTION: KNIGHTRIDER 0x00492590
bool CDaviMenuPropertyPressed::Unk0x00492590(bool p_pressed)
{
    CDaviMenuControlButton* button = dynamic_cast<CDaviMenuControlButton*>(Control());
    if (button) {
        if (!p_pressed && button->m_down) {
            for (int i = 0; i < button->m_count; i++) {
                CDaviRCPtr<CUnkDelegate> delegate = button->m_released[i];
                if (delegate.Get()) {
                    delegate->Call(button);
                }
            }
            button->m_down = false;
        }
        return button->IsAvailable() || !p_pressed;
    }
    return true;
}
