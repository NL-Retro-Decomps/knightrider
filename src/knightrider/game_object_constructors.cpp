// Constructors of game objects. The class names are the game's (from its RTTI); the member names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#pragma inline_depth(3)
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type); // game_object_constructor.cpp
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

// An object with a count of its own, as far as CGOMine needs it.
class CUnkMineCounted {
public:
    virtual ~CUnkMineCounted();
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The names of the rows of texts (davi_string.h), with the destructor put in place.
struct CUnkMineText {
    ~CUnkMineText() { Release(); }
    void Release();

    void* m_data;
};

// It has no destructor of its own, so that the compiler calls the one it makes.
class DaviString {
public:
    CUnkMineText m_text;
};

class CDaviGameObject;

template <class T>
class CDaviObjectPtr {
public:
    ~CDaviObjectPtr();

    void* m_object;
};

// The members of CGOMine that its destructor ends. The names are ours.
struct CUnkMineHeld {
    CUnkMineHeld() : m_object(0) {}
    ~CUnkMineHeld()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkMineCounted* m_object;
};

template <class T>
struct CUnkMineRow {
    CUnkMineRow() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkMineRow()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    T* m_items;
    int m_count;
    int m_capacity;
};

// The row of object pointers ends its items by a call to their destructor.
struct CUnkMineObjects {
    CUnkMineObjects() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkMineObjects()
    {
        CDaviObjectPtr<CDaviGameObject>* end = m_items + m_count;
        for (CDaviObjectPtr<CDaviGameObject>* p = m_items; p != end; ++p) {
            p->~CDaviObjectPtr<CDaviGameObject>();
        }
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CDaviObjectPtr<CDaviGameObject>* m_items;
    int m_count;
    int m_capacity;
};

// VTABLE: KNIGHTRIDER 0x0060f190
class CGOMine : public CDaviGameObject {
public:
    CGOMine(void* p_name, void* p_type);

    bool m_unk0xc4;
    CUnkMineObjects m_unk0xc8;
    CUnkMineHeld m_unk0xd4;
    int m_unk0xd8;
    int m_unk0xdc;
    int m_unk0xe0;
    int m_unk0xe4;
    int m_unk0xe8;
    int m_unk0xec;
    int m_unk0xf0;
    int m_unk0xf4;
    int m_unk0xf8;
    float m_unk0xfc;
    bool m_unk0x100;
    CUnkMineRow<DaviString> m_unk0x104;
    CUnkMineRow<DaviString> m_unk0x110;
    CUnkMineRow<int> m_unk0x11c;
    CUnkMineRow<int> m_unk0x128;
};

// FUNCTION: KNIGHTRIDER 0x00423b00
CGOMine::CGOMine(void* p_name, void* p_type)
    : CDaviGameObject(p_name, p_type), m_unk0xc4(true), m_unk0xd8(0), m_unk0xdc(0), m_unk0xe0(0), m_unk0xe4(0),
      m_unk0xe8(0), m_unk0xf0(-1), m_unk0xf4(0), m_unk0xf8(0), m_unk0xfc(0.1f), m_unk0x100(true)
{
}

// SYNTHETIC: KNIGHTRIDER 0x00423bd0
// CGOMine::`scalar deleting destructor'

// Lets go through a call of Release (0x00401c40). The pointer to the member LIKELY only serves the match: it keeps the
// compiler from putting the function in place.
static inline void ClearByCall(CDaviRCPtr<CDaviRC>& p_pointer)
{
    if (p_pointer.Get()) {
        (p_pointer.Get()->*(&CDaviRC::Release))();
    }
    p_pointer.Clear();
}

class CGOCustomTrafficController : public CDaviGameObject {
public:
    CGOCustomTrafficController(void* p_name, void* p_type);

    float m_unk0xc4;
    bool m_unk0xc8;
    bool m_unk0xc9;
    char m_unk0xca[0xd8 - 0xca];
    int m_unk0xd8;
    int m_unk0xdc;
    CDaviRCPtr<CDaviRC> m_unk0xe0;
    CDaviRCPtr<CDaviRC> m_unk0xe4;
    int m_unk0xe8;
    int m_unk0xec;
    int m_unk0xf0;
};

// FUNCTION: KNIGHTRIDER 0x00422cd0
CGOCustomTrafficController::CGOCustomTrafficController(void* p_name, void* p_type)
    : CDaviGameObject(p_name, p_type), m_unk0xc4(5.0f), m_unk0xc8(true), m_unk0xc9(false), m_unk0xd8(0),
      m_unk0xdc(10), m_unk0xe8(-1), m_unk0xf0(1)
{
    m_unk0xe0 = 0;
    ClearByCall(m_unk0xe4);
}
