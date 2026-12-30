// Two destructors that do little. The class names are the game's (from its RTTI); the other names are ours.

// As in davi_rc.h, which is not used here: it would bring more destructors into this file.
class CDaviObjectVirtual {
public:
    virtual ~CDaviObjectVirtual() {}
};

class CDaviIOProperty : public CDaviObjectVirtual {
public:
    virtual ~CDaviIOProperty();
};

// The first base, named after the destructor that this one ends in.
class CUnkBase0x005f7280 {
public:
    virtual ~CUnkBase0x005f7280(); // at 0x005f7280
};

class CUnkRayListener {
public:
    virtual void V0() {}
};

// VTABLE: KNIGHTRIDER 0x006136c8 CUnkBase0x005f7280
// VTABLE: KNIGHTRIDER 0x006136a8 CUnkRayListener
class CPhysicalRayController : public CUnkBase0x005f7280, public CUnkRayListener {
public:
    virtual ~CPhysicalRayController();
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x0050a050
CDaviIOProperty::~CDaviIOProperty()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004c7880
// CDaviIOProperty::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x005f7280
CUnkBase0x005f7280::~CUnkBase0x005f7280()
{
}

// FUNCTION: KNIGHTRIDER 0x004cd5c0
CPhysicalRayController::~CPhysicalRayController()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004cd620
// CPhysicalRayController::`scalar deleting destructor'

#pragma auto_inline(on)
