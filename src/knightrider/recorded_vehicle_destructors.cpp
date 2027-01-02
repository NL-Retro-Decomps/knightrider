// The destructors of the recorded and played back vehicles, of the object that waits for a simulation and of two
// camera properties that let go of what they hold. The class names are the game's (from its RTTI); the other
// files declare these classes without their members. The member and method names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CKittVehicleType;
class CRecordedVehicleType;

class CKittVehicle {
public:
    CKittVehicle(void* p_unk, CKittVehicleType* p_type);
    virtual ~CKittVehicle();
    void Unk0x0042d7f0(int p_unk);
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

struct CUnkStepTime;
struct CUnkRecordedVehicle;

class CVehicleMotionRecorder {
public:
    void Unk0x00439830(const DaviString& p_name); // motion_recorder_and_casts.cpp
    CVehicleMotionRecorder(); // leaf_constructors_engine.cpp
    virtual ~CVehicleMotionRecorder();
    virtual void Unk0x00439470(const CUnkStepTime* p_time, CUnkRecordedVehicle* p_vehicle); // leaf_methods_three.cpp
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

// A pointer that deletes the object behind it when only this pointer and the object's own reference are left, and then
// releases. LIKELY the game's CDaviObjectPtr (batched_deleting_destructors_two.cpp has the same).
class CUnkHeldPtr {
public:
    ~CUnkHeldPtr()
    {
        if (m_held.Get()) {
            m_held->LetGo();
        }
    }

    CDaviRCPtr<CUnkHeld> m_held;
};

// VTABLE: KNIGHTRIDER 0x0060fca4
class CRecordedVehicle : public CKittVehicle {
public:
    CRecordedVehicle(void* p_unk, CRecordedVehicleType* p_type);
    virtual ~CRecordedVehicle();
    void Unk0x0043a2d0();
    void Unk0x0043a300(const CUnkStepTime* p_time);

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
    CUnkHeldPtr m_unk0x0c;
};

// VTABLE: KNIGHTRIDER 0x0060ee40
class CDaviCameraPropertyDynamicFollow : public CDaviCameraPropertyDynamic {
public:
    virtual ~CDaviCameraPropertyDynamicFollow();

    char m_unk0x04[8];
    CUnkHeldPtr m_unk0x0c;
};

#pragma auto_inline(off) // keep this STUB out of line so the caller still calls it
// STUB: KNIGHTRIDER 0x0042d7f0
void CKittVehicle::Unk0x0042d7f0(int p_unk)
{
}

// FUNCTION: KNIGHTRIDER 0x00438d90
CAppCameraPropertyStaticDisableKitt::CAppCameraPropertyStaticDisableKitt() : CDaviCameraPropertyStatic("")
{
}

class CUnk0x004397f0 {
public:
    void Unk0x004397f0(); // matched in small_methods.cpp
};

struct CUnkPlaybackModel {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60(int p_first, int p_second);

    char m_unk0x04[0x10];
    unsigned short m_flags; // 0x14
};

struct CUnkPlayback {
    CUnkPlaybackModel* Model() const { return m_hasModel ? m_model : 0; }

    char m_unk0x00[0x94];
    bool m_hasModel; // 0x94
    char m_unk0x95[3];
    CUnkPlaybackModel* m_model; // 0x98
    char m_unk0x9c[0x3cc - 0x9c];
    int m_recording; // 0x3cc
    char m_unk0x3d0;
    bool m_playing; // 0x3d1
};

#pragma auto_inline(off)

class CUnk0x00439800 {
public:
    void Unk0x00439800(); // motion_recorder_and_casts.cpp
};

// FUNCTION: KNIGHTRIDER 0x0043a2d0
void CRecordedVehicle::Unk0x0043a2d0()
{
    if (*reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x59c)) {
        reinterpret_cast<CUnk0x00439800*>(&m_unk0x598)->Unk0x00439800();
        m_unk0x598.Unk0x00439830(*reinterpret_cast<const DaviString*>(&m_unk0x594));
    }
}

// FUNCTION: KNIGHTRIDER 0x0043a300
void CRecordedVehicle::Unk0x0043a300(const CUnkStepTime* p_time)
{
    Unk0x0042d7f0(reinterpret_cast<int>(p_time));
    m_unk0x598.Unk0x00439470(p_time, reinterpret_cast<CUnkRecordedVehicle*>(this));
}

// FUNCTION: KNIGHTRIDER 0x0043a670
void CPlayedBackVehicle::Unk0x0043a670()
{
    CUnkPlayback* playback = reinterpret_cast<CUnkPlayback*>(this);
    if (playback->m_playing) {
        reinterpret_cast<CUnk0x004397f0*>(&playback->m_recording)->Unk0x004397f0();
        playback->Model()->m_flags |= 1;
        playback->Model()->Unk0x60(0, 1);
    }
}

// FUNCTION: KNIGHTRIDER 0x0043a230
CRecordedVehicle::CRecordedVehicle(void* p_unk, CRecordedVehicleType* p_type)
    : CKittVehicle(p_unk, reinterpret_cast<CKittVehicleType*>(p_type))
{
}

// STUB: KNIGHTRIDER 0x0042d250
CKittVehicle::CKittVehicle(void* p_unk, CKittVehicleType* p_type)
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
}

// FUNCTION: KNIGHTRIDER 0x0041e510
CDaviCameraPropertyDynamicFollow::~CDaviCameraPropertyDynamicFollow()
{
}
