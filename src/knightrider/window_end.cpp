// The destructor of CDaviMenuWindow. The class name is the game's (from its RTTI); the other names are ours.
// DeleteThis stays a call here.

#define DAVI_RC_CALLS_DELETE_THIS
#pragma inline_depth(2)

// The header declares this base with its destructor apart; here the same class has it put in place.
#define CUnkBase0x00491e40 CUnkBaseApart0x00491e40
#include "menu_properties.h"
#undef CUnkBase0x00491e40
#include "davi_rc_ptr.h"

class CDaviGameObject;
template <class T>
class CDaviObjectPtr {
public:
    ~CDaviObjectPtr();

    void* m_object;
};

struct CUnkAttachedPtr {
    ~CUnkAttachedPtr();

    void* m_object;
};

class CFixedProperty;
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    void* m_object;
};

// A list that destroys its rows itself.
struct CUnkFixedRows {
    ~CUnkFixedRows()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CDaviRCPtr<CFixedProperty>* m_items; // 0x00
    int m_count;                         // 0x04
    int m_capacity;                      // 0x08
};

// The object behind a proxy, and what stands between them.
class CUnkWindowTarget {
public:
    virtual void Delete(int p_flags);

    CDaviRC* m_proxy; // 0x04
};

class CUnkWindowProxy : public CDaviRC {
public:
    CUnkWindowTarget* m_object; // 0x08
};

// A pointer that has its object deleted when only one other still keeps it.
struct CUnkWindowTargetPointer {
    ~CUnkWindowTargetPointer()
    {
        if (m_proxy && m_proxy->m_object) {
            CUnkWindowTarget* object = m_proxy->m_object;
            if (object->m_proxy && object->m_proxy->Refs() - 1 == 1) {
                object->Delete(1);
            }
        }
        if (m_proxy) {
            m_proxy->Release();
        }
    }

    CUnkWindowProxy* m_proxy; // 0x00
};

// As far as this destructor needs it (game_object_forward.cpp).
class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc4 - 4];
};

class CDaviMenuNode : public CDaviGameObject {
public:
    virtual ~CDaviMenuNode();

    CDaviRCPtr<CDaviRC> m_unk0xc4; // 0xc4
};

// Six arrays on a pair (CUnkMenuPropertySix of menu_properties.h): here its destructor is a call.
class CUnkWindowSix {
public:
    virtual ~CUnkWindowSix(); // at 0x00493110

    char m_unk0x04[0x5c];
};

// A list of numbers.
struct CUnkWindowNumbers {
    ~CUnkWindowNumbers()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    int* m_items;   // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// Four arrays on a property (CUnkMenuPropertyFour of menu_properties.h). The arrays are emptied by the body, so that
// Clear stays a call as in the original.
struct CUnkWindowFour : public CUnkMenuProperty {
    ~CUnkWindowFour()
    {
        (reinterpret_cast<DaviArray<CUnkMenuValue>*>(m_rows) + 3)->Clear(true);
        (reinterpret_cast<DaviArray<CUnkMenuValue>*>(m_rows) + 2)->Clear(true);
        (reinterpret_cast<DaviArray<CUnkMenuValue>*>(m_rows) + 1)->Clear(true);
        (reinterpret_cast<DaviArray<CUnkMenuValue>*>(m_rows) + 0)->Clear(true);
    }

    char m_rows[4 * sizeof(DaviArray<CUnkMenuValue>)]; // 0x30
};

// The class between, whose destructor is put in place.
class CUnkBase0x00491e40 : public CDaviMenuNode {
public:
    virtual ~CUnkBase0x00491e40() {}

    DaviArray<CUnkAttachedPtr> m_attached;      // 0xc8
    CDaviObjectPtr<CDaviGameObject> m_focused;  // 0xd4
    int m_unk0xd8;
    DaviArray<IniEntry*> m_entries;             // 0xdc
    CUnkWindowFour m_four;                      // 0xe8
    CUnkWindowSix m_six;                        // 0x148
    CUnkProperty0x0049ade0 m_other;             // 0x1a8
    char m_unk0x1d8[0x8];
    CUnkMenuProperty m_property;                // 0x1e0
    char m_unk0x210[0x21c - 0x210];
};

// VTABLE: KNIGHTRIDER 0x00612564
class CDaviMenuWindow : public CUnkBase0x00491e40 {
public:
    virtual ~CDaviMenuWindow();

    CUnkWindowNumbers m_numbers;                    // 0x21c
    CUnkMenuText m_text;                            // 0x228
    char m_unk0x254[0x260 - 0x254];
    CUnkWindowTargetPointer m_target;               // 0x260
    char m_unk0x264[0x26c - 0x264];
    CUnkFixedRows m_first;  // 0x26c
    CUnkFixedRows m_second; // 0x278
};

// FUNCTION: KNIGHTRIDER 0x004a5760
CDaviMenuWindow::~CDaviMenuWindow()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004a5740
// CDaviMenuWindow::`scalar deleting destructor'
