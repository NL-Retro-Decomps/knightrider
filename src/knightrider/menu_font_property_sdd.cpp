#pragma inline_depth(5)
// The deleting destructor of the property of the menu that holds fonts. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CFixedProperty : public CDaviRC {};

// The call lies further in than the compiler puts code in place; these steps stand for that.
inline void DestroyListener0(CDaviRCPtr<CFixedProperty>* p_row)
{
    p_row->~CDaviRCPtr<CFixedProperty>();
}

// A row that destroys its items itself: here the original calls the destructor, not the deleting destructor.
struct CUnkListenerRow {
    ~CUnkListenerRow()
    {
        CDaviRCPtr<CFixedProperty>* row = m_items;
        CDaviRCPtr<CFixedProperty>* end = row + m_count;
        for (; row != end; row++) {
            DestroyListener0(row);
        }
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CDaviRCPtr<CFixedProperty>* m_items; // 0x00
    int m_count;                         // 0x04
    int m_capacity;                      // 0x08
};

class CUnkFontPropertyBase : public CDaviObjectVirtual {
public:
    int m_unk0x04;
    int m_unk0x08;
    DaviString m_name;                               // 0x0c
    int m_unk0x10;                                   // 0x10
    CUnkListenerRow m_listeners;                     // 0x14
    DaviArray<CDaviRCPtr<CFixedProperty> > m_values; // 0x20
};

class CUnkFontProperty : public CUnkFontPropertyBase {
public:
    CUnkFontProperty();

    CDaviRCPtr<CDaviRC> m_fonts[3]; // 0x2c
};

// SYNTHETIC: KNIGHTRIDER 0x004a8710
// CUnkFontProperty::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkFontProperty::CUnkFontProperty()
{
}
