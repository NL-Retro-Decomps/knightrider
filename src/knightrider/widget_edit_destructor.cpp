// The destructor of a menu control. The class name CDaviMenuControlEdit is the game's (from its RTTI); the other
// names are ours. DeleteThis stays a call here.

#define DAVI_RC_CALLS_DELETE_THIS
#pragma inline_depth(2)

#include "menu_properties.h"

class CUnkHullPartPtr {
public:
    ~CUnkHullPartPtr(); // target_settings.cpp

    void* m_object;
};

struct CUnkThreeHulls {
    CUnkHullPartPtr m_hulls[3];
};

struct CUnkThreeEditTexts {
    DaviString m_texts[3];
};

// a pair with two arrays and three of something
class CUnkMenuPairHulls : public CUnkMenuPair {
public:
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    CUnkThreeHulls m_unk0x2c;
};

class CUnkMenuPairEditTexts : public CUnkMenuPair {
public:
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    CUnkThreeEditTexts m_unk0x2c;
};

// The last two arrays: apart, so that Clear stays a call as in the original.
struct CUnkTwoEditRows {
    DaviArray<CUnkMenuValue> m_first;  // 0x00
    DaviArray<CUnkMenuValue> m_second; // 0x0c
};

// Counted like CDaviRC, with the count marked before the object goes.
class CUnkEditMarked {
public:
    virtual ~CUnkEditMarked();

    int m_refs; // 0x04
};

struct CUnkEditPointer {
    ~CUnkEditPointer()
    {
        if (m_object && --m_object->m_refs == 0) {
            m_object->m_refs = -1;
            delete m_object;
        }
    }

    CUnkEditMarked* m_object;
};

// VTABLE: KNIGHTRIDER 0x006118c8
class CDaviMenuControlEdit : public CUnkBase0x00499ed0 {
public:
    virtual ~CDaviMenuControlEdit();

    CUnkEditPointer m_unk0x3cc;
    CUnkMenuPairTwo m_unk0x3d0;
    char m_unk0x3fc[0x4];
    CUnkMenuPairHulls m_unk0x400;
    CUnkMenuPairTwo m_unk0x438;
    char m_unk0x464[0x4];
    CUnkMenuPairEditTexts m_unk0x468;
    CUnkMenuPairTwo m_unk0x4a0;
    char m_unk0x4cc[0xc];
    CUnkMenuPropertySix m_unk0x4d8;
    CUnkMenuPairTwo m_unk0x538;
    char m_unk0x564[0x10];
    CUnkTwoEditRows m_unk0x574;
};

// FUNCTION: KNIGHTRIDER 0x00496de0
CDaviMenuControlEdit::~CDaviMenuControlEdit()
{
    CDaviRC* held = reinterpret_cast<CDaviRC*>(m_unk0x3cc.m_object);
    if (held) {
        held->Release();
    }
    m_unk0x3cc.m_object = 0;
}

// SYNTHETIC: KNIGHTRIDER 0x00496dc0
// CDaviMenuControlEdit::`scalar deleting destructor'
