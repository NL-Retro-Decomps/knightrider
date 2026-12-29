// The destructors of two more properties that menu controls hold, as in menu_property_destructors.cpp; these two
// need their element destructors put in place one level deeper. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CFixedProperty : public CDaviRC {
};

// one value of the arrays: a pointer that counts for the object it points to
typedef CDaviRCPtr<CDaviRC> CUnkMenuValue;

// one level deeper than the pointer itself, so that the compiler calls its destructor as the original does
struct CUnkFixedValue : CDaviRCPtr<CFixedProperty> {};

// The table pointer of the object is a member here, so that the destructors stay as callers know them.
class CUnkMenuProperty {
public:
    ~CUnkMenuProperty();

    CDaviObjectVirtual m_object;
    char m_unk0x04[8];
    DaviString m_unk0x0c;
    int m_unk0x10;
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    int m_unk0x2c;
};

class CUnkProperty0x0049ade0 {
public:
    ~CUnkProperty0x0049ade0();

    CDaviObjectVirtual m_object;
    char m_unk0x04[8];
    DaviString m_unk0x0c;
    int m_unk0x10;
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkFixedValue> m_unk0x20;
    DaviString m_unk0x2c[3];
};

#pragma inline_depth(5)

// FUNCTION: KNIGHTRIDER 0x00491d90
CUnkMenuProperty::~CUnkMenuProperty()
{
}

// FUNCTION: KNIGHTRIDER 0x0049ade0
CUnkProperty0x0049ade0::~CUnkProperty0x0049ade0()
{
}
