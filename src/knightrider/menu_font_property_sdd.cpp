// The deleting destructor of the property of the menu that holds fonts. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CFixedProperty : public CDaviRC {};

class CUnkFontPropertyBase : public CDaviObjectVirtual {
public:
    int m_unk0x04;
    int m_unk0x08;
    DaviString m_name;                               // 0x0c
    int m_unk0x10;                                   // 0x10
    DaviArray<CDaviRCPtr<CDaviRC> > m_listeners;     // 0x14
    DaviArray<CDaviRCPtr<CFixedProperty> > m_values; // 0x20
};

class CUnkFontProperty : public CUnkFontPropertyBase {
public:
    CUnkFontProperty();

    CDaviRCPtr<CDaviRC> m_fonts[3]; // 0x2c
};

// Does not match yet: the rows call their items differently.
// SYNTHETIC: KNIGHTRIDER 0x004a8710
// CUnkFontProperty::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkFontProperty::CUnkFontProperty()
{
}
