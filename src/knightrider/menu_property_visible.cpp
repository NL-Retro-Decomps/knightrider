// The end of the three menu properties of a yes or no. CDaviMenuPropertyVisible is the game's name (from its
// RTTI), and CDaviMenuPropertyBool and CDaviMenuPropertyPressed share its code; members are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma inline_depth(3)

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

struct CUnkMenuValue {
    ~CUnkMenuValue()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviRC* m_object;
};

// The row is emptied by the copy in menu_properties.cpp. The whole class is specialized, so that the call stays.
template <>
class DaviArray<CUnkMenuValue> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    CUnkMenuValue* m_items;
    int m_count;
    int m_capacity;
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
        CDaviRCPtr<CFixedProperty>* p = m_items;
        CDaviRCPtr<CFixedProperty>* end = p + m_count;
        for (; p != end; p++) {
            DestroyItem(p);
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

// VTABLE: KNIGHTRIDER 0x00611118
class CDaviMenuPropertyVisible : public CDaviObjectVirtual {
public:
    CDaviMenuPropertyVisible();

    int m_unk0x04[2];
    DaviString m_name; // 0x0c
    bool m_unk0x10;
    bool m_unk0x11;
    CUnkHeldRow m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    bool m_values[4]; // 0x2c
    CUnkPointerRow m_unk0x30;
    CUnkPointerRow m_unk0x3c;
    CUnkPointerRow m_unk0x48;
    CUnkPointerRow m_unk0x54;
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviMenuPropertyVisible::CDaviMenuPropertyVisible()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004919d0
// CDaviMenuPropertyVisible::`scalar deleting destructor'
