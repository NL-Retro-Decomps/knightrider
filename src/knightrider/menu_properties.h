// The parts that menu controls are built from, as far as their destructors show them. CDaviMenuTextGenerator
// is the game's name (from its RTTI), all others are ours.

#ifndef MENU_PROPERTIES_H
#define MENU_PROPERTIES_H

// Clear is not put in place: the original calls it
#pragma auto_inline(off)
#include "davi_array.h"
#pragma auto_inline(on)
#include "davi_rc.h"
#include "davi_string.h"

struct IniEntry;

// one value of the arrays: a pointer that counts for the object it points to
struct CUnkMenuValue {
    ~CUnkMenuValue()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviRC* m_object;
};

class CUnkMenuProperty {
public:
    ~CUnkMenuProperty();

    char m_unk0x00[0x30];
};

class CUnkMenuPair {
public:
    ~CUnkMenuPair();

    char m_unk0x00[0x14];
};

class CUnkProperty0x00495380 {
public:
    ~CUnkProperty0x00495380();

    char m_unk0x00[0x30];
};

class CUnkProperty0x00495440 {
public:
    ~CUnkProperty0x00495440();

    char m_unk0x00[0x30];
};

class CUnkProperty0x0049ade0 {
public:
    ~CUnkProperty0x0049ade0();

    char m_unk0x00[0x30];
};

class CUnkBase0x00491e40 {
public:
    virtual ~CUnkBase0x00491e40();
};

// four arrays on top of a property
class CUnkMenuPropertyFour : public CUnkMenuProperty {
public:
    DaviArray<CUnkMenuValue> m_unk0x30;
    DaviArray<CUnkMenuValue> m_unk0x3c;
    DaviArray<CUnkMenuValue> m_unk0x48;
    DaviArray<CUnkMenuValue> m_unk0x54;
};

// two arrays on top of a smaller one
class CUnkMenuPairTwo : public CUnkMenuPair {
public:
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
};


// a text with two arrays
class CDaviIOProperty {
public:
    virtual ~CDaviIOProperty();
};

class CUnkMenuText : public CDaviIOProperty {
public:
    char m_unk0x04[0x8];
    DaviString m_unk0x0c;
    int m_unk0x10;
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
};

// six arrays
class CUnkMenuPropertySix : public CUnkMenuPairTwo {
public:
    int m_unk0x2c;
    DaviArray<CUnkMenuValue> m_unk0x30;
    DaviArray<CUnkMenuValue> m_unk0x3c;
    DaviArray<CUnkMenuValue> m_unk0x48;
    DaviArray<CUnkMenuValue> m_unk0x54;
};

// The destructor at 0x00499ed0, of the class with the virtual table 0x00611318: CDaviMenuControlInteractive in
// the RTTI, where only the methods of that name are declared so far.
class CUnkBase0x00499ed0 : public CUnkBase0x00491e40 {
public:
    virtual ~CUnkBase0x00499ed0();

    char m_unk0x004[0x218];
    CUnkMenuPropertySix m_unk0x21c;
    CUnkMenuText m_unk0x27c;
    char m_unk0x2a8[0xc];
    CUnkMenuText m_unk0x2b4;
    char m_unk0x2e0[0xc];
    CUnkMenuText m_unk0x2ec;
    char m_unk0x318[0xc];
    CUnkMenuText m_unk0x324;
    char m_unk0x350[0xc];
    CUnkMenuText m_unk0x35c;
    char m_unk0x388[0xc];
    CUnkMenuText m_unk0x394;
    char m_unk0x3c0[0xc];
};

class CDaviMenuTextGenerator {
public:
    virtual ~CDaviMenuTextGenerator();

public:
    void* Unk0x004a36c0();
};

#endif
