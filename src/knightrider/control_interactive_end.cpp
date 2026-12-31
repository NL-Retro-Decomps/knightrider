#pragma inline_depth(4)

// The end of CDaviMenuControlInteractive. The class name is the game's (from its RTTI); the other names are ours.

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

struct CUnkPairTwo : public CUnkMenuPair {
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    char m_unk0x2c[0xc];
};

class CUnkBase0x00491e40 {
public:
    virtual ~CUnkBase0x00491e40();

    char m_unk0x004[0x218];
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

struct CUnkSixRows : public CUnkMenuPair {
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    int m_unk0x2c;
    DaviArray<CUnkMenuValue> m_unk0x30;
    DaviArray<CUnkMenuValue> m_unk0x3c;
    DaviArray<CUnkMenuValue> m_unk0x48;
    DaviArray<CUnkMenuValue> m_unk0x54;
};

// The class of the table at 0x00611318.
class CUnkBase0x00499ed0 : public CUnkBase0x00491e40 {
public:
    CUnkBase0x00499ed0();
    virtual ~CUnkBase0x00499ed0() {}

    CUnkSixRows m_unk0x21c;
    CUnkTextRows m_unk0x27c;
    CUnkTextRows m_unk0x2b4;
    CUnkTextRows m_unk0x2ec;
    CUnkPairTwo m_unk0x324;
    CUnkPairTwo m_unk0x35c;
    CUnkPairTwo m_unk0x394;
};

// Only here so that the compiler writes the table and the deleting destructor.
CUnkBase0x00499ed0::CUnkBase0x00499ed0()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00499d80
// CUnkBase0x00499ed0::`scalar deleting destructor'
