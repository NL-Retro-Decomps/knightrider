// The destructor of an object that holds a row and many counted pointers. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "menu_properties.h"

class CFixedProperty : public CDaviRC {};

class CUnkPropertyRef1 : public CDaviRCPtr<CFixedProperty> {};

class CUnkManyPointers {
public:
    ~CUnkManyPointers();

    char m_unk0x00[4];
    DaviArray<CUnkMenuValue> m_values;    // 0x04
    CUnkPropertyRef1 m_first;              // 0x10
    CUnkPropertyRef1 m_second;             // 0x14
    CDaviRCPtr<CDaviRC> m_item0; // 0x18
    CDaviRCPtr<CDaviRC> m_item1; // 0x1c
    CDaviRCPtr<CDaviRC> m_item2; // 0x20
    CDaviRCPtr<CDaviRC> m_item3; // 0x24
    CDaviRCPtr<CDaviRC> m_item4; // 0x28
    CDaviRCPtr<CDaviRC> m_item5; // 0x2c
    CDaviRCPtr<CDaviRC> m_item6; // 0x30
    CDaviRCPtr<CDaviRC> m_item7; // 0x34
    CDaviRCPtr<CDaviRC> m_item8; // 0x38
    CDaviRCPtr<CDaviRC> m_item9; // 0x3c
    CDaviRCPtr<CDaviRC> m_item10; // 0x40
    CDaviRCPtr<CDaviRC> m_item11; // 0x44
    CDaviRCPtr<CDaviRC> m_item12; // 0x48
    CDaviRCPtr<CDaviRC> m_item13; // 0x4c
    CDaviRCPtr<CDaviRC> m_item14; // 0x50
    CDaviRCPtr<CDaviRC> m_item15; // 0x54
    CDaviRCPtr<CDaviRC> m_item16; // 0x58
    CDaviRCPtr<CDaviRC> m_item17; // 0x5c
    CDaviRCPtr<CDaviRC> m_item18; // 0x60
    CDaviRCPtr<CDaviRC> m_item19; // 0x64
    CDaviRCPtr<CDaviRC> m_item20; // 0x68
    CDaviRCPtr<CDaviRC> m_item21; // 0x6c
    CDaviRCPtr<CDaviRC> m_item22; // 0x70
};

// FUNCTION: KNIGHTRIDER 0x00419d60
CUnkManyPointers::~CUnkManyPointers() {}
