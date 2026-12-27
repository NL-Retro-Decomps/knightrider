// Deleting destructors of classes that are inside another class, or whose destructor the compiler writes
// itself. The class names are the game's (from its RTTI). Whether an outer name is a class or a namespace is
// not known. A destructor marked STUB is not matched yet. The constructors without an address are only here so
// that the compiler writes the virtual table.

#pragma auto_inline(off)

class CAppCameraPropertyStaticDummy {
public:
    virtual ~CAppCameraPropertyStaticDummy();
};

// STUB: KNIGHTRIDER 0x0041f940
CAppCameraPropertyStaticDummy::~CAppCameraPropertyStaticDummy()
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
