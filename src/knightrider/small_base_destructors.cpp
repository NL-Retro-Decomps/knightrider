// The destructor of CPhysicalRayController. The class name is the game's (from its RTTI); the other names are
// ours.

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
