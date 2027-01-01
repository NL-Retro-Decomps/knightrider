// A step of the state of a menu, which changes windows when the old one is done. CMenuStateBase and CAppMenuWindowBase are
// the game's names (from its RTTI); the others are ours.

class CAppMenuWindowBase;

class CDaviObjectNoCopy {
public:
    virtual ~CDaviObjectNoCopy(); // deleting_destructors.cpp
};

// A pointer to a window that is passed as a value of a class (cast_handlers.cpp).
class CUnkWindowRef {
public:
    CUnkWindowRef(CAppMenuWindowBase* p_window) : m_window(p_window) {}

    CAppMenuWindowBase* m_window; // 0x00
};

class CFormBaseRequester {
public:
    void Unk0x004b77c0(CUnkWindowRef p_window); // cast_handlers.cpp
};

class CUnk0x0053e650 {
public:
    void Unk0x0053e650(int p_unk); // trivial_methods.cpp
};

class CAppMenuWindowBase {
public:
    void Unk0x0053e700(int p_unk); // small_passers.cpp
    void Unk0x0053e720();          // small_passers.cpp

    // A function that does nothing (0x004cbac0). The linker folded all such functions, so which one it was is not known;
    // the destructor is only the name that the address has here.
    void Nothing() { reinterpret_cast<CDaviObjectNoCopy*>(this)->CDaviObjectNoCopy::~CDaviObjectNoCopy(); }
    void SetBefore(CAppMenuWindowBase* p_window)
    {
        reinterpret_cast<CUnk0x0053e650*>(this)->Unk0x0053e650(reinterpret_cast<int>(p_window));
    }
    void Place(CAppMenuWindowBase* p_window)
    {
        reinterpret_cast<CFormBaseRequester*>(this)->Unk0x004b77c0(p_window);
    }
};

class CUnkStatePicker {
public:
    void Unk0x0051cd90(int p_unk); // race_menu_steps.cpp
};

class CMenuStateBase {
public:
    void Unk0x0053c5f0(int p_unk);

    char m_unk0x00[0x10];
    int m_unk0x10;
    char m_unk0x14[0x2c - 0x14];
    CAppMenuWindowBase* m_window; // 0x2c
    char m_unk0x30[0x4c - 0x30];
    CAppMenuWindowBase* m_unk0x4c;
    int m_unk0x50;
    CAppMenuWindowBase* m_unk0x54;
};

// FUNCTION: KNIGHTRIDER 0x0053c5f0
void CMenuStateBase::Unk0x0053c5f0(int p_unk)
{
    CAppMenuWindowBase* before = m_window;
    if (before) {
        before->Nothing();
        before->Nothing();
    }
    reinterpret_cast<CUnkStatePicker*>(this)->Unk0x0051cd90(p_unk);
    CAppMenuWindowBase* window = m_window;
    if (m_unk0x10 == 3 && window) {
        if (m_unk0x4c) {
            window->SetBefore(m_unk0x4c);
            window->Nothing();
        }
        if (m_unk0x54) {
            window->Place(m_unk0x54);
            if (m_unk0x4c) {
                reinterpret_cast<CFormBaseRequester*>(m_unk0x54)->Unk0x004b77c0(m_unk0x4c);
            }
            window->Unk0x0053e700(reinterpret_cast<int>(m_unk0x54));
            window->Unk0x0053e720();
        }
        else if (m_unk0x4c) {
            window->Place(m_unk0x4c);
        }
    }
}
