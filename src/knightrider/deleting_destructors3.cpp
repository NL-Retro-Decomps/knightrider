// The deleting destructors that the compiler writes for classes with a virtual destructor. The class names
// are the game's (from its RTTI, data/classes.tsv). The classes are declared only as far as needed here:
// their members and most of their bases are left out. A destructor marked STUB is not matched yet, its empty
// body only carries the address.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "shared_bases.h"

#pragma auto_inline(off)

class IVP_SurfaceManager {
public:
    virtual ~IVP_SurfaceManager();
};

// LIBRARY: KNIGHTRIDER 0x0046a300
// IVP_SurfaceManager::~IVP_SurfaceManager

IVP_SurfaceManager::~IVP_SurfaceManager()
{
}

// VTABLE: KNIGHTRIDER 0x0061359c
class IVP_SurfaceManager_Polygon : public IVP_SurfaceManager {
public:
    virtual ~IVP_SurfaceManager_Polygon();
};

// FUNCTION: KNIGHTRIDER 0x005f6540
IVP_SurfaceManager_Polygon::~IVP_SurfaceManager_Polygon()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004cb1a0
// IVP_SurfaceManager_Polygon::`scalar deleting destructor'

class IVP_Actuator_Two_Point {
public:
    virtual ~IVP_Actuator_Two_Point();
};

// LIBRARY: KNIGHTRIDER 0x0045b550
// IVP_Actuator_Two_Point::~IVP_Actuator_Two_Point

IVP_Actuator_Two_Point::~IVP_Actuator_Two_Point()
{
}

// VTABLE: KNIGHTRIDER 0x006135fc
class CPhysicalActuatorForce : public IVP_Actuator_Two_Point {
public:
    virtual ~CPhysicalActuatorForce();
};

// FUNCTION: KNIGHTRIDER 0x004cbda0
CPhysicalActuatorForce::~CPhysicalActuatorForce()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004cbd80
// CPhysicalActuatorForce::`scalar deleting destructor'

class IVP_Collision_Filter {
public:
    virtual ~IVP_Collision_Filter();
};

// LIBRARY: KNIGHTRIDER 0x004654b0
// IVP_Collision_Filter::~IVP_Collision_Filter

IVP_Collision_Filter::~IVP_Collision_Filter()
{
}

// VTABLE: KNIGHTRIDER 0x00613620
class CPhysicalCollisionFilter : public IVP_Collision_Filter {
public:
    CPhysicalCollisionFilter(void* p_owner);
    virtual ~CPhysicalCollisionFilter();

    void* m_owner; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004cc120
CPhysicalCollisionFilter::CPhysicalCollisionFilter(void* p_owner) : m_owner(p_owner)
{
}

// FUNCTION: KNIGHTRIDER 0x004cc0f0
CPhysicalCollisionFilter::~CPhysicalCollisionFilter()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004cc100
// CPhysicalCollisionFilter::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0050ad90
CVehicleBaseType::~CVehicleBaseType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0050ad70
// CVehicleBaseType::`scalar deleting destructor'

class CUnkPhysicsShape {
public:
    virtual ~CUnkPhysicsShape();
};

class CUnkPhysicsBody {
public:
    virtual void Unk0x00();
    virtual ~CUnkPhysicsBody();

    char m_unk0x04[0x2c];
    int m_unk0x30;
};

class CDaviGameObjectPhysics {
public:
    CDaviGameObjectPhysics();
    virtual ~CDaviGameObjectPhysics();

    int m_unk0x04;
    bool m_unk0x08;
    CUnkPhysicsShape* m_shape; // 0x0c
    int m_unk0x10;
    CUnkPhysicsBody* m_body; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004bb490
CDaviGameObjectPhysics::CDaviGameObjectPhysics()
    : m_unk0x04(0), m_unk0x08(false), m_shape(0), m_unk0x10(0), m_body(0)
{
}

// FUNCTION: KNIGHTRIDER 0x004bb4b0
CDaviGameObjectPhysics::~CDaviGameObjectPhysics()
{
    if (m_shape) {
        delete m_shape;
        m_shape = 0;
    }
    m_body->m_unk0x30 = 0;
    delete m_body;
}

// VTABLE: KNIGHTRIDER 0x00615ea0
class CCheapPhysicalVehicle : public CDaviGameObjectPhysics {
public:
    CCheapPhysicalVehicle();
    virtual ~CCheapPhysicalVehicle();

    int m_unk0x18[6];
    int m_unk0x30;
    int m_unk0x34;
    int m_unk0x38;
};

// FUNCTION: KNIGHTRIDER 0x00527830
CCheapPhysicalVehicle::CCheapPhysicalVehicle() : m_unk0x30(0), m_unk0x34(0), m_unk0x38(0)
{
}

// FUNCTION: KNIGHTRIDER 0x00527870
CCheapPhysicalVehicle::~CCheapPhysicalVehicle()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00527850
// CCheapPhysicalVehicle::`scalar deleting destructor'

class CGOMineType {
public:
    virtual ~CGOMineType();
};

// SYNTHETIC: KNIGHTRIDER 0x00423180
// CGOMineType::`scalar deleting destructor'

class CPhysicalControllerMotion {
public:
    virtual ~CPhysicalControllerMotion();
};

// VTABLE: KNIGHTRIDER 0x0060f51c
class CSkiModeController : public CPhysicalControllerMotion {
public:
    virtual ~CSkiModeController();
};

// FUNCTION: KNIGHTRIDER 0x004288d0
CSkiModeController::~CSkiModeController()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004288b0
// CSkiModeController::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0060e42c
class IVP_Ray_Hit_Listener {
public:
    virtual ~IVP_Ray_Hit_Listener();
};

// FUNCTION: KNIGHTRIDER 0x00402970
IVP_Ray_Hit_Listener::~IVP_Ray_Hit_Listener()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043ff80
// IVP_Ray_Hit_Listener::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006135e4
class IVP_Listener_Object {
public:
    virtual ~IVP_Listener_Object();
};

// FUNCTION: KNIGHTRIDER 0x004cbb30
IVP_Listener_Object::~IVP_Listener_Object()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004cbb10
// IVP_Listener_Object::`scalar deleting destructor'

class CPhysicalObject {
public:
    virtual ~CPhysicalObject();
};

// STUB: KNIGHTRIDER 0x004cc650
CPhysicalObject::~CPhysicalObject()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004cc630
// CPhysicalObject::`scalar deleting destructor'

class CPhysicalVehicle {
public:
    virtual ~CPhysicalVehicle();
};

// STUB: KNIGHTRIDER 0x004cf310
CPhysicalVehicle::~CPhysicalVehicle()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004cf2f0
// CPhysicalVehicle::`scalar deleting destructor'

class CPhysicalWorldManager {
public:
    virtual ~CPhysicalWorldManager();
};

// STUB: KNIGHTRIDER 0x004d0470
CPhysicalWorldManager::~CPhysicalWorldManager()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004d0450
// CPhysicalWorldManager::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00613988
class CSndSource {
public:
    virtual ~CSndSource();
};

class CLeaf0x004d4460 {
public:
    void Unk0x004d4460();
};

// FUNCTION: KNIGHTRIDER 0x004d3500
CSndSource::~CSndSource()
{
    ((CLeaf0x004d4460*)((char*)this + 4))->Unk0x004d4460();
}

// SYNTHETIC: KNIGHTRIDER 0x004d34e0
// CSndSource::`scalar deleting destructor'

class CSndSourceMusic {
public:
    virtual ~CSndSourceMusic();
};

// SYNTHETIC: KNIGHTRIDER 0x004d38e0
// CSndSourceMusic::`scalar deleting destructor'

class CSndSource3d {
public:
    virtual ~CSndSource3d();
};

// SYNTHETIC: KNIGHTRIDER 0x004d3aa0
// CSndSource3d::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00613a74
class CVoice {
public:
    CVoice();
    virtual ~CVoice();

    CDaviRCPtr<CDaviRC> m_unk0x04;
    int m_unk0x08;
    bool m_unk0x0c;
    bool m_unk0x0d;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
};

// FUNCTION: KNIGHTRIDER 0x004d7dc0
CVoice::CVoice() : m_unk0x08(1), m_unk0x0c(false), m_unk0x0d(false), m_unk0x10(100), m_unk0x14(0), m_unk0x18(0)
{
}

// FUNCTION: KNIGHTRIDER 0x004d7e10
CVoice::~CVoice()
{
    m_unk0x04 = 0;
}

// SYNTHETIC: KNIGHTRIDER 0x004d7df0
// CVoice::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00613a94
class CVoice2d : public CVoice {
public:
    virtual ~CVoice2d();
};

// FUNCTION: KNIGHTRIDER 0x004d7f90
CVoice2d::~CVoice2d()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004d7f70
// CVoice2d::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00613ab8
class CVoice3d : public CVoice {
public:
    virtual ~CVoice3d();
};

// FUNCTION: KNIGHTRIDER 0x004d81e0
CVoice3d::~CVoice3d()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004d81c0
// CVoice3d::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00613ad8
class CVoiceMusic : public CVoice2d {
public:
    virtual ~CVoiceMusic();
};

// FUNCTION: KNIGHTRIDER 0x004d8750
CVoiceMusic::~CVoiceMusic()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004d8730
// CVoiceMusic::`scalar deleting destructor'

class CAudibleVehicle {
public:
    // VTABLE: KNIGHTRIDER 0x00614b10
    class CMaterialBasedDamageSndHandleGroup {
    public:
        struct Handle {
            Handle() : m_value(-1) {}

            int m_value;
        };

        CMaterialBasedDamageSndHandleGroup(int p_count);
        virtual ~CMaterialBasedDamageSndHandleGroup();

        Handle* m_handles; // 0x04
        int m_current;     // 0x08
        int m_count;       // 0x0c
    };

    virtual ~CAudibleVehicle();
};

// STUB: KNIGHTRIDER 0x004fbac0
CAudibleVehicle::~CAudibleVehicle()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004fbaa0
// CAudibleVehicle::`scalar deleting destructor'

class CVehicleDetectionPhantomObjectType {
public:
    virtual ~CVehicleDetectionPhantomObjectType();
};

class CRaceMenuManager {
public:
    virtual ~CRaceMenuManager();
};

// STUB: KNIGHTRIDER 0x0051be90
CRaceMenuManager::~CRaceMenuManager()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0051be70
// CRaceMenuManager::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00616a48
class CAppMenuManager : public CRaceMenuManager {
public:
    virtual ~CAppMenuManager();
};

// FUNCTION: KNIGHTRIDER 0x0053ad70
CAppMenuManager::~CAppMenuManager()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0053ad50
// CAppMenuManager::`scalar deleting destructor'

class CRaceMenuWindowBaseType {
public:
    virtual ~CRaceMenuWindowBaseType();
};

// STUB: KNIGHTRIDER 0x0051de00
CRaceMenuWindowBaseType::~CRaceMenuWindowBaseType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0051dde0
// CRaceMenuWindowBaseType::`scalar deleting destructor'

class CAICheapTrafficGenerator {
public:
    virtual ~CAICheapTrafficGenerator();
};

// STUB: KNIGHTRIDER 0x0051ef80
CAICheapTrafficGenerator::~CAICheapTrafficGenerator()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0051ef60
// CAICheapTrafficGenerator::`scalar deleting destructor'

struct CUnkTrafficName {
    DaviString m_unk0x00;
    DaviString m_unk0x04;
    char m_unk0x08[0xc];
};

class CAITrafficGeneratorBase {
public:
    virtual ~CAITrafficGeneratorBase();

    char m_unk0x04[0x1c];
    DaviArray<CUnkTrafficName> m_unk0x20;
};

// FUNCTION: KNIGHTRIDER 0x005266f0
CAITrafficGeneratorBase::~CAITrafficGeneratorBase()
{
}

// SYNTHETIC: KNIGHTRIDER 0x005266d0
// CAITrafficGeneratorBase::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004fcf30
CAudibleVehicle::CMaterialBasedDamageSndHandleGroup::~CMaterialBasedDamageSndHandleGroup()
{
    if (m_handles) {
        operator delete(m_handles);
    }
}

// SYNTHETIC: KNIGHTRIDER 0x004fcf10
// CAudibleVehicle::CMaterialBasedDamageSndHandleGroup::`scalar deleting destructor'


// FUNCTION: KNIGHTRIDER 0x004fceb0
CAudibleVehicle::CMaterialBasedDamageSndHandleGroup::CMaterialBasedDamageSndHandleGroup(int p_count)
    : m_handles(0), m_current(-1), m_count(p_count)
{
    m_handles = new Handle[p_count];
}
