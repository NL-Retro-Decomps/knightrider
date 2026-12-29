// The destructors of game objects whose members are texts and counting pointers. The class names are the game's
// (from its RTTI); the factories declare these classes without their members. The member names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// What a counting pointer of its own kind points to: it deletes itself where it is released.
struct CUnkHullObject {
    virtual ~CUnkHullObject();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CGeneralVehicle {
public:
    virtual ~CGeneralVehicle();
};

class CGeneralVehiclePlayerBase {
public:
    virtual ~CGeneralVehiclePlayerBase();
};

// VTABLE: KNIGHTRIDER 0x0060f88c
class CStaticCameraTarget : public CDaviGameObject {
public:
    virtual ~CStaticCameraTarget();

    char m_unk0x04[0xc4 - 4];
    DaviString m_unk0xc4;
};

// VTABLE: KNIGHTRIDER 0x0060fe1c
class CDaviGameObjectIntroCameraAnimation : public CDaviGameObject {
public:
    virtual ~CDaviGameObjectIntroCameraAnimation();

    char m_unk0x04[0xd0 - 4];
    DaviString m_unk0xd0;
};

// VTABLE: KNIGHTRIDER 0x0060f948
class CGOTarget : public CDaviGameObject {
public:
    virtual ~CGOTarget();

    char m_unk0x04[0xc4 - 4];
    DaviString m_unk0xc4;
    DaviString m_unk0xc8;
};

// VTABLE: KNIGHTRIDER 0x0060fb0c
class CGOHull : public CDaviGameObject {
public:
    virtual ~CGOHull();

    char m_unk0x04[0xc4 - 4];
    DaviString m_unk0xc4;
    int m_unk0xc8;
    CDaviRCPtr<CUnkHullObject> m_unk0xcc;
};

// VTABLE: KNIGHTRIDER 0x0060f818
class CStaticCamera : public CDaviGameObject {
public:
    virtual ~CStaticCamera();

    char m_unk0x04[0xc4 - 4];
    CDaviRCPtr<CUnkHullObject> m_unk0xc4;
    DaviString m_unk0xc8;
    DaviString m_unk0xcc;
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004329d0
CStaticCameraTarget::~CStaticCameraTarget()
{
}

// FUNCTION: KNIGHTRIDER 0x0043ae20
CDaviGameObjectIntroCameraAnimation::~CDaviGameObjectIntroCameraAnimation()
{
}

// FUNCTION: KNIGHTRIDER 0x00433560
CGOTarget::~CGOTarget()
{
}

// FUNCTION: KNIGHTRIDER 0x00436bc0
CGOHull::~CGOHull()
{
}

// FUNCTION: KNIGHTRIDER 0x00432690
CStaticCamera::~CStaticCamera()
{
}

// Defined elsewhere; declared here as members and a base.
class CDaviGameObjectPhysics {
public:
    virtual ~CDaviGameObjectPhysics();
};

// The destructor of the base is the one the classes between leave in place (0x004bde50).
class CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectType();
};

class CRaceGameObjectEntityType : public CDaviGameObjectType {
};

class CUnkMember0x00488cf0 {
public:
    ~CUnkMember0x00488cf0();
};

class CDaviGameObjectCollisionFilter : public CDaviGameObject {
public:
    virtual ~CDaviGameObjectCollisionFilter();

    char m_unk0x04[0xc4 - 4];
    CDaviGameObjectPhysics m_unk0xc4;
};

// VTABLE: KNIGHTRIDER 0x0060f15c
class CGOMineType : public CRaceGameObjectEntityType {
public:
    virtual ~CGOMineType();

    char m_unk0x04[0x34 - 4];
    CUnkMember0x00488cf0 m_unk0x34;
};

#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00488cf0
CUnkMember0x00488cf0::~CUnkMember0x00488cf0()
{
}

// FUNCTION: KNIGHTRIDER 0x0052e650
CDaviGameObjectCollisionFilter::~CDaviGameObjectCollisionFilter()
{
}

// FUNCTION: KNIGHTRIDER 0x004231a0
CGOMineType::~CGOMineType()
{
}
