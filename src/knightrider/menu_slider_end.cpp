#pragma inline_depth(4)

// The end of CDaviMenuControlSlider. The class name is the game's (from its RTTI); the other names are ours.

// Clear is not put in place: the original calls it
#pragma auto_inline(off)
#include "davi_array.h"
#pragma auto_inline(on)
#include "davi_string.h"

// As far as this destructor needs it (davi_rc.h).
class CDaviRC {
public:
    virtual ~CDaviRC();
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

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

class CDaviIOProperty {
public:
    virtual ~CDaviIOProperty();
};

struct CUnkTextRows : public CDaviIOProperty {
    char m_unk0x04[8];
    DaviString m_unk0x0c;
    int m_unk0x10;
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    char m_unk0x2c[0xc];
};

// VTABLE: KNIGHTRIDER 0x006120a8
class CDaviMenuControlSlider : public CUnkBase0x00499ed0 {
public:
    CDaviMenuControlSlider();
    virtual ~CDaviMenuControlSlider() { m_unk0x3cc.Reset(); }

    CUnkHeld m_unk0x3cc;
    CUnkTextRows m_unk0x3d0;
    CUnkPairTwo m_unk0x408;
    CUnkPairTwo m_unk0x440;
    CUnkPairParts m_unk0x478;
    CUnkPairParts m_unk0x4b0;
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviMenuControlSlider::CDaviMenuControlSlider()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0049d330
// CDaviMenuControlSlider::`scalar deleting destructor'
