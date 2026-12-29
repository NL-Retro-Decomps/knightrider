// Deleting destructors of classes that are inside another class, or whose destructor the compiler writes
// itself. The class names are the game's (from its RTTI). Whether an outer name is a class or a namespace is
// not known. A destructor marked STUB is not matched yet. The constructors without an address are only here so
// that the compiler writes the virtual table.

#include "camera_property_static_base.h"
#include "davi_rc.h"
#include "davi_string.h"

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x0041e440
CDaviCameraProperty::~CDaviCameraProperty()
{
}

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

// VTABLE: KNIGHTRIDER 0x00613c3c
class CDaviCodec {
public:
    CDaviCodec();
    virtual ~CDaviCodec();
};

// FUNCTION: KNIGHTRIDER 0x004e2000
CDaviCodec::CDaviCodec()
{
}

// FUNCTION: KNIGHTRIDER 0x004e2030
CDaviCodec::~CDaviCodec()
{
}

// VTABLE: KNIGHTRIDER 0x00613c2c
class CDaviLzssCodec : public CDaviCodec {
public:
    CDaviLzssCodec();
    virtual ~CDaviLzssCodec() { }

    int m_unk0x04;
    bool m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x004e18c0
CDaviLzssCodec::CDaviLzssCodec() : m_unk0x04(0x400), m_unk0x08(false)
{
}

// SYNTHETIC: KNIGHTRIDER 0x004e18e0
// CDaviLzssCodec::`scalar deleting destructor'
