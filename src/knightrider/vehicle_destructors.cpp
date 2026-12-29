// The destructors of the base of vehicles and of the cheap traffic vehicle. The class names are the game's (from
// its RTTI); the other files declare these classes without their members. The member names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// What a counting pointer of its own kind points to: it deletes itself where it is released.
struct CUnkDrivenObject {
    virtual ~CUnkDrivenObject();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// A link of two words, destroyed by a function that is not written yet.
class CUnkVehicleLink {
public:
    ~CUnkVehicleLink();

    char m_unk0x00[8];
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CDaviGameObjectPhysics {
public:
    virtual ~CDaviGameObjectPhysics();
};

// VTABLE: KNIGHTRIDER 0x00615060
class CVehicleBase : public CDaviGameObject {
public:
    virtual ~CVehicleBase();

    char m_unk0x004[0xc4 - 4];
    CDaviGameObjectPhysics* m_physics; // 0xc4
    CDaviRCPtr<CDaviRC> m_unk0x0c8;
    char m_unk0x0cc[0x250 - 0xcc];
    CUnkVehicleLink m_unk0x250;
    DaviArray<CUnkVehicleLink> m_unk0x258;
    DaviArray<CUnkVehicleLink> m_unk0x264;
    char m_unk0x270[0x288 - 0x270];
};

// VTABLE: KNIGHTRIDER 0x00615b60
class CAICheapTrafficVehicle : public CVehicleBase {
public:
    virtual ~CAICheapTrafficVehicle();

    CUnkVehicleLink m_unk0x288;
    char m_unk0x290[0x29c - 0x290];
    CDaviRCPtr<CUnkDrivenObject> m_unk0x29c;
    char m_unk0x2a0[0x2e0 - 0x2a0];
    DaviString m_unk0x2e0;
    char m_unk0x2e4[0x2ec - 0x2e4];
    CDaviRCPtr<CDaviRC> m_unk0x2ec;
};

#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00516730
CUnkVehicleLink::~CUnkVehicleLink()
{
}

// FUNCTION: KNIGHTRIDER 0x0050ae40
CVehicleBase::~CVehicleBase()
{
}

// FUNCTION: KNIGHTRIDER 0x00520330
CAICheapTrafficVehicle::~CAICheapTrafficVehicle()
{
    // the physics of the vehicle are its own: taken apart here without going through the table
    CDaviGameObjectPhysics* physics = m_physics;
    if (physics) {
        physics->CDaviGameObjectPhysics::~CDaviGameObjectPhysics();
        operator delete(physics);
    }
    m_physics = 0;
}
