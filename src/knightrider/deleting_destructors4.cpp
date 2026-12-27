// Deleting destructors of classes that are inside another class, or whose destructor the compiler writes
// itself. The class names are the game's (from its RTTI). Whether an outer name is a class or a namespace is
// not known. A destructor marked STUB is not matched yet. The constructors without an address are only here so
// that the compiler writes the virtual table.

#include "davi_rc.h"
#include "davi_string.h"

#pragma auto_inline(off)

// VTABLE: KNIGHTRIDER 0x0060ee0c
class CDaviCameraProperty : public CDaviRC {
public:
    virtual ~CDaviCameraProperty();

    DaviString m_unk0x08; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x0041e440
CDaviCameraProperty::~CDaviCameraProperty()
{
}

class CDaviCameraPropertyStatic : public CDaviCameraProperty {
public:
    virtual ~CDaviCameraPropertyStatic();
};

// FUNCTION: KNIGHTRIDER 0x0041f940
CDaviCameraPropertyStatic::~CDaviCameraPropertyStatic()
{
}

// VTABLE: KNIGHTRIDER 0x0060e848
class CAppCameraPropertyStaticDummy : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticDummy();
};

CAppCameraPropertyStaticDummy::CAppCameraPropertyStaticDummy()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004127e0
// CAppCameraPropertyStaticDummy::`scalar deleting destructor'

class CDaviCodec {
public:
    virtual ~CDaviCodec();
};

// STUB: KNIGHTRIDER 0x004e2030
CDaviCodec::~CDaviCodec()
{
}

// VTABLE: KNIGHTRIDER 0x00613c2c
class CDaviLzssCodec : public CDaviCodec {
public:
    CDaviLzssCodec();
    virtual ~CDaviLzssCodec() { }
};

CDaviLzssCodec::CDaviLzssCodec()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004e18e0
// CDaviLzssCodec::`scalar deleting destructor'
