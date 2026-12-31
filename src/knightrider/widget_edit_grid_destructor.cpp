// The destructor of a menu control. It has its own file: the base is put in place here, which widget_destructors.cpp
// does not do.

#pragma inline_depth(2)

// The header declares the base with its destructor apart; here the same class has it put in place.
#define CUnkBase0x00499ed0 CUnkBaseApart0x00499ed0
#include "menu_properties.h"
#undef CUnkBase0x00499ed0

// Its destructor is a call here.
class CUnkWindowSix {
public:
    virtual ~CUnkWindowSix(); // menu_property_six.cpp

    char m_unk0x04[0x5c];
};

template <class T>
class CDaviRCPtr;
void Unk0x004a8db0(CDaviRCPtr<CDaviRC>* p_first, CDaviRCPtr<CDaviRC>* p_last); // race_chunk_destructor.cpp

// A row of counted pointers, which are destroyed by a function of their own.
struct CUnkHeldValueRow {
    ~CUnkHeldValueRow()
    {
        Unk0x004a8db0(reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items),
                      reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items + m_count));
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkMenuValue* m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
};

// The base of the menu controls (CUnkBase0x00499ed0 of menu_properties.h) as this destructor has it: put in place.
class CUnkBase0x00499ed0 : public CUnkBase0x00491e40 {
public:
    virtual ~CUnkBase0x00499ed0() {}

    char m_unk0x004[0x218];
    CUnkWindowSix m_unk0x21c;
    CUnkMenuProperty m_unk0x27c;
    char m_unk0x2ac[0x8];
    CUnkMenuProperty m_unk0x2b4;
    char m_unk0x2e4[0x8];
    CUnkMenuProperty m_unk0x2ec;
    char m_unk0x31c[0x8];
    CUnkMenuProperty m_unk0x324;
    char m_unk0x354[0x8];
    CUnkMenuProperty m_unk0x35c;
    char m_unk0x38c[0x8];
    CUnkMenuProperty m_unk0x394;
    char m_unk0x3c4[0x8];
};

struct CUnkThreeTexts {
    DaviString m_texts[3];
};

// a pair with two arrays and three texts
class CUnkMenuPairTexts : public CUnkMenuPair {
public:
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    CUnkThreeTexts m_unk0x2c;
};

// The class name CDaviMenuControlEditGrid is the game's (from its RTTI).
// VTABLE: KNIGHTRIDER 0x00611a30
class CDaviMenuControlEditGrid : public CUnkBase0x00499ed0 {
public:
    virtual ~CDaviMenuControlEditGrid();

    CUnkMenuText m_unk0x3cc;
    char m_unk0x3f8[0x4];
    CUnkMenuPairTexts m_unk0x3fc;
    CUnkMenuPairTwo m_unk0x434;
    char m_unk0x460[0xc];
    CUnkMenuPairTwo m_unk0x46c;
    char m_unk0x498[0x14];
    CUnkHeldValueRow m_unk0x4ac;
    CUnkMenuPairTwo m_unk0x4b8;
    char m_unk0x4e4[0xc];
    DaviString m_unk0x4f0;
    char m_unk0x4f4[0x4];
    CUnkHeldValueRow m_unk0x4f8;
    CUnkHeldValueRow m_unk0x504;
    char m_unk0x510[0x4];
    CUnkHeldValueRow m_unk0x514;
    DaviArray<CUnkMenuValue> m_unk0x520;
};

// FUNCTION: KNIGHTRIDER 0x004981f0
CDaviMenuControlEditGrid::~CDaviMenuControlEditGrid()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004981d0
// CDaviMenuControlEditGrid::`scalar deleting destructor'
