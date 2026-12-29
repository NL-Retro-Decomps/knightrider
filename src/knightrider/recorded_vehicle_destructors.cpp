// The destructors of the recorded and played back vehicles, of the object that waits for a simulation and of two
// camera properties that let go of what they hold. The class names are the game's (from its RTTI); the other
// files declare these classes without their members. The member and method names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CKittVehicle {
public:
    virtual ~CKittVehicle();
};

class CGeneralVehicle {
public:
    virtual ~CGeneralVehicle();
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CDaviGameObjectPhysics {
public:
    virtual ~CDaviGameObjectPhysics();

    char m_unk0x04[0x14];
};

class CVehicleMotionRecorder {
public:
    virtual ~CVehicleMotionRecorder();
};

class CDaviCameraPropertyStatic {
public:
    CDaviCameraPropertyStatic(const DaviString& p_name);
    virtual ~CDaviCameraPropertyStatic();
};

class CDaviCameraPropertyDynamic {
public:
    virtual ~CDaviCameraPropertyDynamic();
};

struct CUnkShared {
    virtual void Unk0x00();

    int m_refs; // 0x04
};

// What a camera property holds: told to clean up when only one other keeps it.
struct CUnkHeldTarget {
    virtual void Unk0x00(int p_others);

    CUnkShared* m_shared; // 0x04
};

class CUnkHeld : public CDaviRC {
public:
    CUnkHeldTarget* m_target; // 0x08

    void LetGo()
    {
        if (m_target && m_target->m_shared) {
            if (m_target->m_shared->m_refs - 1 == 1) {
                m_target->Unk0x00(1);
            }
        }
    }
};

// VTABLE: KNIGHTRIDER 0x0060fca4
class CRecordedVehicle : public CKittVehicle {
public:
    virtual ~CRecordedVehicle();
    void Unk0x0043a2d0();

    char m_unk0x04[0x594 - 4];
    DaviString m_unk0x594;
    CVehicleMotionRecorder m_unk0x598;
};

// VTABLE: KNIGHTRIDER 0x0060fd64
class CPlayedBackVehicle : public CGeneralVehicle {
public:
    virtual ~CPlayedBackVehicle();
    void Unk0x0043a670();

    char m_unk0x004[0x3c8 - 4];
    DaviString m_unk0x3c8;
    CVehicleMotionRecorder m_unk0x3cc;
    char m_unk0x3d0[0x414 - 0x3d0];
    CDaviRCPtr<CDaviRC> m_unk0x414;
};

// VTABLE: KNIGHTRIDER 0x00616070
class CDaviGameObjectSPOSimWait : public CDaviGameObject {
public:
    virtual ~CDaviGameObjectSPOSimWait();

    char m_unk0x04[0xc4 - 4];
    CDaviGameObjectPhysics m_unk0xc4;
    DaviString m_unk0xdc;
};

// VTABLE: KNIGHTRIDER 0x0060fb5c
class CAppCameraPropertyStaticDisableKitt : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticDisableKitt();
    virtual ~CAppCameraPropertyStaticDisableKitt();

    char m_unk0x04[8];
    CDaviRCPtr<CUnkHeld> m_unk0x0c;
};

// VTABLE: KNIGHTRIDER 0x0060ee40
class CDaviCameraPropertyDynamicFollow : public CDaviCameraPropertyDynamic {
public:
    virtual ~CDaviCameraPropertyDynamicFollow();

    char m_unk0x04[8];
    CDaviRCPtr<CUnkHeld> m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x00438d90
CAppCameraPropertyStaticDisableKitt::CAppCameraPropertyStaticDisableKitt() : CDaviCameraPropertyStatic("")
{
}

#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x0043a2d0
void CRecordedVehicle::Unk0x0043a2d0()
{
}

// STUB: KNIGHTRIDER 0x0043a670
void CPlayedBackVehicle::Unk0x0043a670()
{
}

// FUNCTION: KNIGHTRIDER 0x0043a290
CRecordedVehicle::~CRecordedVehicle()
{
    Unk0x0043a2d0();
}

// FUNCTION: KNIGHTRIDER 0x0043a5b0
CPlayedBackVehicle::~CPlayedBackVehicle()
{
    Unk0x0043a670();
}

// FUNCTION: KNIGHTRIDER 0x0052aa70
CDaviGameObjectSPOSimWait::~CDaviGameObjectSPOSimWait()
{
}

// FUNCTION: KNIGHTRIDER 0x00438df0
CAppCameraPropertyStaticDisableKitt::~CAppCameraPropertyStaticDisableKitt()
{
    if (m_unk0x0c.Get()) {
        m_unk0x0c->LetGo();
    }
}

// FUNCTION: KNIGHTRIDER 0x0041e510
CDaviCameraPropertyDynamicFollow::~CDaviCameraPropertyDynamicFollow()
{
    if (m_unk0x0c.Get()) {
        m_unk0x0c->LetGo();
    }
}
