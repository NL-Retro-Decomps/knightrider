#pragma inline_depth(4)

// The end of CDaviMenuControlCarouselSimple. The class name is the game's (from its RTTI); the other names are ours.

// Clear is not put in place: the original calls it
#pragma auto_inline(off)
#include "davi_array.h"
#pragma auto_inline(on)
#include "davi_string.h"

// As far as this destructor needs it (davi_rc.h).
class CDaviRC {
public:
    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    void DeleteThis();

    void* m_table;
    int m_refs; // 0x04
};

// A counted pointer.
struct CUnkHeld {
    ~CUnkHeld() { Drop(); }
    void Drop()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    void Reset()
    {
        Drop();
        m_object = 0;
    }

    CDaviRC* m_object;
};

struct CUnkMenuValue {
    CUnkHeld m_held;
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

class CUnkMenuPair {
public:
    ~CUnkMenuPair();

    char m_unk0x00[0x14];
};

class CUnkHullPartPtr {
public:
    ~CUnkHullPartPtr(); // at 0x00490a00

    void* m_object;
};

struct CUnkPairTwo : public CUnkMenuPair {
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    char m_unk0x2c[0xc];
};

struct CUnkThreeParts {
    CUnkHullPartPtr m_parts[3];
};

struct CUnkPairParts : public CUnkMenuPair {
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    CUnkThreeParts m_unk0x2c;
};

class CUnkBase0x00499ed0 {
public:
    virtual ~CUnkBase0x00499ed0();

    char m_unk0x004[0x3c8];
};

struct CUnkSixRows : public CUnkMenuPair {
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    int m_unk0x2c;
    DaviArray<CUnkMenuValue> m_unk0x30;
    DaviArray<CUnkMenuValue> m_unk0x3c;
    DaviArray<CUnkMenuValue> m_unk0x48;
    DaviArray<CUnkMenuValue> m_unk0x54;
};

// VTABLE: KNIGHTRIDER 0x006114e0
class CDaviMenuControlCarouselSimple : public CUnkBase0x00499ed0 {
public:
    CDaviMenuControlCarouselSimple();
    virtual ~CDaviMenuControlCarouselSimple() { m_unk0x3cc.Reset(); }

    CUnkHeld m_unk0x3cc;
    CUnkPairParts m_unk0x3d0;
    CUnkPairTwo m_unk0x408;
    CUnkPairTwo m_unk0x440;
    CUnkPairTwo m_unk0x478;
    CUnkSixRows m_unk0x4b0;
    CUnkPairTwo m_unk0x510;
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviMenuControlCarouselSimple::CDaviMenuControlCarouselSimple()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00494270
// CDaviMenuControlCarouselSimple::`scalar deleting destructor'
