// The destructors of two properties that menu controls hold, the two with counting pointers as last members.
// menu_properties.h only gives their sizes; they are apart from menu_properties.cpp because here the arrays are
// cleared in place. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CFixedProperty : public CDaviRC {
};

// one value of the arrays: a pointer that counts for the object it points to
typedef CDaviRCPtr<CDaviRC> CUnkMenuValue;

// What a counting pointer of its own kind points to: it deletes itself where it is released.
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

typedef CDaviRCPtr<CUnkPlainObject> CUnkPlainValue;

// The table pointer of the object is a member here, so that the destructors stay as callers know them.
class CUnkMenuPair {
public:
    ~CUnkMenuPair();

    CDaviObjectVirtual m_object;
    char m_unk0x04[8];
    DaviString m_unk0x0c;
    int m_unk0x10;
};

class CUnkProperty0x00495380 {
public:
    ~CUnkProperty0x00495380();

    CDaviObjectVirtual m_object;
    char m_unk0x04[8];
    DaviString m_unk0x0c;
    int m_unk0x10;
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x20;
    CDaviRCPtr<CDaviRC> m_unk0x2c[3];
};

class CUnkProperty0x00495440 {
public:
    ~CUnkProperty0x00495440();

    CDaviObjectVirtual m_object;
    char m_unk0x04[8];
    DaviString m_unk0x0c;
    int m_unk0x10;
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x20;
    CUnkPlainValue m_unk0x2c[3];
};

// How deep the compiler puts the element destructors in place differs per destructor in the original; it takes
// one depth for a whole file.
#pragma inline_depth(4)

// FUNCTION: KNIGHTRIDER 0x00495380
CUnkProperty0x00495380::~CUnkProperty0x00495380()
{
}

// FUNCTION: KNIGHTRIDER 0x00495440
CUnkProperty0x00495440::~CUnkProperty0x00495440()
{
}

// FUNCTION: KNIGHTRIDER 0x00491e20
CUnkMenuPair::~CUnkMenuPair()
{
}
