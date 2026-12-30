// The end of a menu property with six rows. The names are ours; CDaviMenuObject is LIKELY the base.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// CDaviObjectVirtual's end is called, three classes down.
#pragma inline_depth(2)

// LIKELY CDaviMenuObject, the first class the RTTI lists above the menu controls (menu_control_field.h).
// The class between it and CDaviObjectVirtual is ours, so that the last end stays a call.
class __declspec(novtable) CUnkMenuObjectBase : public CDaviObjectVirtualNoCopy {
public:
    ~CUnkMenuObjectBase() {}
};

class CDaviMenuObject : public CUnkMenuObjectBase {
public:
    ~CDaviMenuObject() {}
};

// What the rows of the property hold: a counted pointer. It has no destructor of its own, so that the compiler
// calls the one it makes.
struct CUnkCountedRef {
    ~CUnkCountedRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviRC* m_object;
};

class CFixedProperty;

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CUnkCountedRef m_held;
};

typedef CDaviRCPtr<CDaviRC> CUnkChunkHeld;
void Unk0x004a8db0(CUnkChunkHeld* p_first, CUnkChunkHeld* p_last); // race_chunk_destructor.cpp

struct CUnkHeldRow {
    CUnkHeldRow() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkHeldRow()
    {
        Unk0x004a8db0(m_items, reinterpret_cast<CUnkChunkHeld*>(reinterpret_cast<int*>(m_items) + m_count));
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkChunkHeld* m_items;
    int m_count;
    int m_capacity;
};

struct CUnkPointerRow {
    CUnkPointerRow() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkPointerRow()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CDaviRCPtr<CFixedProperty>* m_items;
    int m_count;
    int m_capacity;
};

struct CUnkFirstRow {
    CUnkFirstRow() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkFirstRow()
    {
        CDaviRCPtr<CFixedProperty>* end = m_items + m_count;
        for (CDaviRCPtr<CFixedProperty>* p = m_items; p != end; ++p) {
            p->~CDaviRCPtr<CFixedProperty>();
        }
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CDaviRCPtr<CFixedProperty>* m_items;
    int m_count;
    int m_capacity;
};

class __declspec(novtable) CUnkWindowSix : public CDaviMenuObject {
public:
    ~CUnkWindowSix();

    int m_unk0x04[2];
    DaviString m_name; // 0x0c
    bool m_unk0x10;
    bool m_unk0x11;
    CUnkHeldRow m_unk0x14;
    CUnkHeldRow m_unk0x20;
    bool m_values[4]; // 0x2c
    CUnkFirstRow m_unk0x30;
    CUnkPointerRow m_unk0x3c;
    CUnkPointerRow m_unk0x48;
    CUnkPointerRow m_unk0x54;
};

// FUNCTION: KNIGHTRIDER 0x00493110
CUnkWindowSix::~CUnkWindowSix()
{
}
