// The destructor of CPhysicalRayController. The class name is the game's (from its RTTI); the other names are
// ours.

// The first base, named after the destructor that this one ends in.
class CUnkBase0x005f7280 {
public:
    virtual ~CUnkBase0x005f7280(); // at 0x005f7280
    virtual void V00(int p_unk);
};

class CUnkRayListener {
public:
    virtual void V00(int p_unk);
};

// VTABLE: KNIGHTRIDER 0x006136c8 CUnkBase0x005f7280
// VTABLE: KNIGHTRIDER 0x006136a8 CUnkRayListener
class CPhysicalRayController : public CUnkBase0x005f7280, public CUnkRayListener {
public:
    virtual ~CPhysicalRayController();
    virtual void V00(int p_unk);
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

// name guessed. Slot 0 of the CUnkRayListener vtable: called through the second base, so
// this points at that subobject, 4 bytes into the object; deletes through the first base.
// FUNCTION: KNIGHTRIDER 0x004cd5e0
void CPhysicalRayController::V00(int p_unk)
{
    delete reinterpret_cast<CUnkBase0x005f7280*>(reinterpret_cast<char*>(this) - 4);
}

// SYNTHETIC: KNIGHTRIDER 0x004cd620
// CPhysicalRayController::`scalar deleting destructor'

// Unclaimed stubs for the V00 declarations above.
void CUnkBase0x005f7280::V00(int p_unk)
{
}

void CUnkRayListener::V00(int p_unk)
{
}

#pragma auto_inline(on)
