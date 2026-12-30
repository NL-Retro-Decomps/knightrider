// The destructor of CRaceMenuManager. The class name is the game's (from its RTTI); the other names are ours.
// CDaviRC is declared here without bodies, so that DeleteThis stays a call.

#include "davi_array.h"

class CDaviRC {
public:
    void DeleteThis();

    virtual ~CDaviRC();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    int m_refs; // 0x04
};

// Counted like CDaviRC, with the count marked before the object goes.
class CUnkManagerMarked {
public:
    virtual ~CUnkManagerMarked();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkManagerPointer {
    ~CUnkManagerPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkManagerMarked* m_object;
};

class CUnkManagerObject {
public:
    virtual ~CUnkManagerObject();
};

// The list that is emptied through its own function, declared as a whole.
struct IniEntry;
template <>
class DaviArray<IniEntry*> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    void Free()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    IniEntry** m_items; // 0x00
    int m_count;        // 0x04
    int m_capacity;     // 0x08
};

// A list of pointers that are not destroyed with it.
struct CUnkManagerList : public DaviArray<void*> {
    void Forget()
    {
        for (int i = 0; i < m_count; i++) {
            m_items[i] = 0;
        }
    }
};

// VTABLE: KNIGHTRIDER 0x00615554
class CRaceMenuManager {
public:
    virtual ~CRaceMenuManager();

    CUnkManagerPointer m_held;    // 0x04
    CUnkManagerObject* m_owned;   // 0x08
    CUnkManagerList m_first;      // 0x0c
    CUnkManagerList m_second;     // 0x18
    CUnkManagerList m_third;      // 0x24
    DaviArray<IniEntry*> m_windows; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x0051be90
CRaceMenuManager::~CRaceMenuManager()
{
    if (m_owned) {
        delete m_owned;
        m_owned = 0;
    }
    m_second.Forget();
    m_second.Clear(true);
    m_third.Forget();
    m_third.Clear(true);
    for (int i = 0; i < m_windows.m_count; i++) {
        CUnkManagerObject* window = reinterpret_cast<CUnkManagerObject*>(m_windows.m_items[i]);
        if (window) {
            delete window;
        }
        m_windows.m_items[i] = 0;
    }
    m_windows.Free();
    m_first.Clear(true);
    CDaviRC* held = reinterpret_cast<CDaviRC*>(m_held.m_object);
    if (held) {
        held->Release();
    }
    m_held.m_object = 0;
}

// SYNTHETIC: KNIGHTRIDER 0x0051be70
// CRaceMenuManager::`scalar deleting destructor'
