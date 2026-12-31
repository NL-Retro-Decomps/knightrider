#pragma inline_depth(5)
// Deleting destructors of classes that hold rows. The class names are the game's (from its RTTI); the member
// names are ours. The empty constructors are only there so that the compiler writes the table.

#include "davi_array.h"
#include "davi_menu_node.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "menu_control_field.h"
#include "race_menu_window_base.h"
#include "menu_properties.h"

class CDaviMenuFocusFollower : public CDaviMenuNode {
public:
    CDaviMenuFocusFollower();

    int m_unk0xc8;
    DaviArray<DaviString> m_unk0xcc; // 0xcc
    DaviString m_unk0xd8;
    DaviString m_unk0xdc;
};

// SYNTHETIC: KNIGHTRIDER 0x0049dfc0
// CDaviMenuFocusFollower::`scalar deleting destructor'

CDaviMenuFocusFollower::CDaviMenuFocusFollower() : CDaviMenuNode(0, 0)
{
}

class CDebugMenuItem {
public:
    CDebugMenuItem();
    virtual ~CDebugMenuItem();

    char m_unk0x04[0x94];
};

class CDebugMenuItemToggleList : public CDebugMenuItem {
public:
    CDebugMenuItemToggleList();

    DaviArray<DaviString> m_unk0x98; // 0x98
    int m_unk0xa4;
    DaviString m_unk0xa8;
};

// SYNTHETIC: KNIGHTRIDER 0x00420e50
// CDebugMenuItemToggleList::`scalar deleting destructor'

CDebugMenuItemToggleList::CDebugMenuItemToggleList()
{
}

// The destructor is in target_settings.cpp.
class CUnkHullPartPtr {
public:
    ~CUnkHullPartPtr();

    void* m_object;
};

// As in davi_array_adds.cpp: an object that counts its references itself.
class CUnkAddItemC {
public:
    virtual ~CUnkAddItemC();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp
};

int Unk0x0050a850(const DaviString& p_name); // effect_names.cpp

inline int EffectOf(CUnk0x004820c0* p_property)
{
    DaviString name(reinterpret_cast<const char*>(p_property->Unk0x004820c0()));
    return Unk0x0050a850(name);
}

// VTABLE: KNIGHTRIDER 0x00614d88
class CDaviPropertyChangeItem : public CDaviRC {
public:
    CDaviPropertyChangeItem(CUnk0x004820c0* p_property, void* p_unk, bool p_unk0x48);
    void Unk0x00501e10(CUnk0x004820c0* p_property, void* p_unk);

    int m_unk0x08;
    float m_time; // 0x0c
    DaviArray<CUnkHullPartPtr> m_unk0x10;           // 0x10
    DaviArray<CDaviRCPtr<CUnkAddItemC> > m_unk0x1c; // 0x1c
    DaviArray<CDaviRCPtr<CUnkAddItemC> > m_unk0x28; // 0x28
    CDaviRCPtr<CUnkAddItemC> m_unk0x34;             // 0x34
    bool m_unk0x38;
    bool m_unk0x39;
    char m_unk0x3a[0x48 - 0x3a];
    bool m_unk0x48;
    int m_effect; // 0x4c
};

// SYNTHETIC: KNIGHTRIDER 0x00501c40
// CDaviPropertyChangeItem::`scalar deleting destructor'

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00501e10
void CDaviPropertyChangeItem::Unk0x00501e10(CUnk0x004820c0* p_property, void* p_unk)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00501bb0
CDaviPropertyChangeItem::CDaviPropertyChangeItem(CUnk0x004820c0* p_property, void* p_unk, bool p_unk0x48)
    : m_unk0x08(0), m_time(0.2f), m_unk0x38(false), m_unk0x39(false), m_unk0x48(p_unk0x48),
      m_effect(EffectOf(p_property))
{
    Unk0x00501e10(p_property, p_unk);
}

class CFormSplash : public CRaceMenuWindowBase {
public:
    CFormSplash();

    char m_unk0x04[0x2a0 - 0x04];
    DaviString m_unk0x2a0;
    DaviString m_unk0x2a4;
    int m_unk0x2a8[3];
    DaviString m_unk0x2b4[3];       // 0x2b4
    int m_unk0x2c0[3];
    CDaviMenuControlField m_unk0x2cc; // 0x2cc
};

// SYNTHETIC: KNIGHTRIDER 0x00549ee0
// CFormSplash::`scalar deleting destructor'

CFormSplash::CFormSplash()
{
}

typedef CDaviRCPtr<CDaviRC> CUnkChunkHeld;
void Unk0x004a8db0(CUnkChunkHeld* p_first, CUnkChunkHeld* p_last); // race_chunk_destructor.cpp

struct CUnkHeldRow {
    ~CUnkHeldRow()
    {
        Unk0x004a8db0(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkChunkHeld* m_items;
    int m_count;
    int m_capacity;
};

class CFixedProperty : public CDaviRC {};

class CUnkPlayerNames : public CDaviIOProperty {
public:
    char m_unk0x04[0x08];
    DaviString m_unk0x0c;                                // 0x0c
    int m_unk0x10;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x14; // 0x14
    CUnkHeldRow m_unk0x20;                               // 0x20
};

class CFormEnterName : public CRaceMenuWindowBase {
public:
    CFormEnterName();

    char m_unk0x04[0x2a0 - 0x04];
    DaviString m_unk0x2a0;
    DaviString m_unk0x2a4;
    int m_unk0x2a8[3];
    DaviString m_unk0x2b4[3];         // 0x2b4
    int m_unk0x2c0[3];
    CDaviMenuControlField m_unk0x2cc; // 0x2cc
    CDaviMenuControlField m_unk0x2e0; // 0x2e0
    CUnkPlayerNames m_unk0x2f4;       // 0x2f4
};

// SYNTHETIC: KNIGHTRIDER 0x00542890
// CFormEnterName::`scalar deleting destructor'

CFormEnterName::CFormEnterName()
{
}
