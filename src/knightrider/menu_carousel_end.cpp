// The end of CDaviMenuControlCarousel. The class name is the game's (from its RTTI); the other names are ours.

// Clear is not put in place: the original calls it
#pragma auto_inline(off)
#include "davi_array.h"
#pragma auto_inline(on)
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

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

class CUnkMenuProperty {
public:
    ~CUnkMenuProperty();

    char m_unk0x00[0x38];
};

class CUnkMenuPair {
public:
    ~CUnkMenuPair();

    char m_unk0x00[0x14];
};

class CUnkBase0x00491e40 {
public:
    virtual ~CUnkBase0x00491e40();

    char m_unk0x004[0x218];
};

class CUnkWindowSix {
public:
    virtual ~CUnkWindowSix();

    char m_unk0x04[0x5c];
};

class CUnkBase0x00499ed0 : public CUnkBase0x00491e40 {
public:
    virtual ~CUnkBase0x00499ed0() {}

    CUnkWindowSix m_unk0x21c;
    CUnkMenuProperty m_unk0x27c;
    CUnkMenuProperty m_unk0x2b4;
    CUnkMenuProperty m_unk0x2ec;
    CUnkMenuProperty m_unk0x324;
    CUnkMenuProperty m_unk0x35c;
    CUnkMenuProperty m_unk0x394;
};

struct CUnkInlineText : public CDaviObjectVirtual {
    char m_unk0x04[8];
    DaviString m_unk0x0c;
    int m_unk0x10;
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    char m_unk0x2c[0xc];
};

struct CUnkPairRows : public CUnkMenuPair {
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    int m_unk0x2c;
    CUnkHeldRow m_unk0x30;
    DaviArray<CUnkMenuValue> m_unk0x3c;
    DaviArray<CUnkMenuValue> m_unk0x48;
    DaviArray<CUnkMenuValue> m_unk0x54;
};

// VTABLE: KNIGHTRIDER 0x006113f0
class CDaviMenuControlCarousel : public CUnkBase0x00499ed0 {
public:
    CDaviMenuControlCarousel();
    virtual ~CDaviMenuControlCarousel() {}

    CUnkInlineText m_unk0x3cc;
    CUnkInlineText m_unk0x404;
    CUnkPairRows m_unk0x43c;
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviMenuControlCarousel::CDaviMenuControlCarousel()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00492fd0
// CDaviMenuControlCarousel::`scalar deleting destructor'
