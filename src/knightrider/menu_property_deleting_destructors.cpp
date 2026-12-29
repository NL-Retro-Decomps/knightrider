// The deleting destructors of the menu's properties. The linker kept one copy of equal ones, so each also serves
// other properties. The members and their order are as in menu_property_destructors.cpp; the class names are two
// of the program's own that use these functions.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CFixedProperty : public CDaviRC {
};

// What the last pointers count for: it deletes itself where it is released.
struct CUnkPlainObject {
    virtual ~CUnkPlainObject();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The elements of the arrays are destroyed by a call in the original.
#pragma inline_depth(4)

class CDaviMenuPropertySliderPosition : public CDaviRC {
public:
    CDaviMenuPropertySliderPosition();

    int m_unk0x08;
    DaviString m_name; // 0x0c
    int m_unk0x10;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x14;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x20;
};

// Only so that the compiler writes the table.
CDaviMenuPropertySliderPosition::CDaviMenuPropertySliderPosition()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004941c0
// CDaviMenuPropertySliderPosition::`scalar deleting destructor'

class CDaviMenuPropertySliderThumb : public CDaviRC {
public:
    CDaviMenuPropertySliderThumb();

    int m_unk0x08;
    DaviString m_name; // 0x0c
    int m_unk0x10;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x14;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x20;
    CDaviRCPtr<CUnkPlainObject> m_unk0x2c[3];
};

// Only so that the compiler writes the table.
CDaviMenuPropertySliderThumb::CDaviMenuPropertySliderThumb()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0049d260
// CDaviMenuPropertySliderThumb::`scalar deleting destructor'
