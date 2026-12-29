// Constructors of types that pass their name to the base. The class names are the game's (from its RTTI); the order of the classes is ours.

#include "davi_rc_ptr.h"
#include "davi_rc.h"
#include "davi_array.h"
#include "shared_bases.h"
#include "unk_bases.h"
#include "object_types.h"

// FUNCTION: KNIGHTRIDER 0x004193c0
CAppLegalTextWindowType::CAppLegalTextWindowType() : CDaviMenuWindowType("M_MemoryMenu")
{
}

// FUNCTION: KNIGHTRIDER 0x0041afa0
CAppMenuWindowInGameType::CAppMenuWindowInGameType() : CDaviMenuWindowType("WinRequesterInGame")
{
}

// FUNCTION: KNIGHTRIDER 0x0041b5c0
CAppMenuWindowLoadingScreenType::CAppMenuWindowLoadingScreenType() : CDaviMenuWindowType("M_LoadScreen")
{
}

// The first matched method of CGOMine. All names are ours. It calls the matched
// method of CUnk0x004b9730; the class is declared as in trivial_methods.cpp.
class CUnk0x004b9730 {
public:
    bool Unk0x004b9730(int p_unk0, int p_unk1);
};

class CGOMine : public CUnk0x004b9730 {  // name guessed
public:
    bool Unk0x00424d90(int p_unk0, int p_unk1);  // name guessed

    char m_unk0x00[0x100];
    bool m_unk0x100;
};

// FUNCTION: KNIGHTRIDER 0x00424d90
bool CGOMine::Unk0x00424d90(int p_unk0, int p_unk1)
{
    bool result = Unk0x004b9730(p_unk0, p_unk1);
    return m_unk0x100 ? result : false;
}

// VTABLE: KNIGHTRIDER 0x0060f1e4
class CGOPopUpMarkerType : public CDaviGameObjectType {
public:
    CGOPopUpMarkerType();

public:
    virtual ~CGOPopUpMarkerType();
};

// FUNCTION: KNIGHTRIDER 0x00424dc0
CGOPopUpMarkerType::CGOPopUpMarkerType() : CDaviGameObjectType("PopUpMarker")
{
}

// VTABLE: KNIGHTRIDER 0x0060f260
class CGOSpawnerType : public CDaviGameObjectType {
public:
    CGOSpawnerType();

public:
    virtual ~CGOSpawnerType();
};

// FUNCTION: KNIGHTRIDER 0x00425ce0
CGOSpawnerType::CGOSpawnerType() : CDaviGameObjectType("Spawner")
{
}

// FUNCTION: KNIGHTRIDER 0x004264e0
CGOSafepointTriggerType::CGOSafepointTriggerType() : CDGOTriggerVehicleType("TriggerSafepoint")
{
}

// FUNCTION: KNIGHTRIDER 0x00426710
CGOSoundTriggerType::CGOSoundTriggerType() : CDaviGameObjectPlayerTriggerType("SoundTrigger")
{
}

// FUNCTION: KNIGHTRIDER 0x004269d0
CGOSpecialZoneTriggerType::CGOSpecialZoneTriggerType() : CDaviGameObjectPlayerTriggerType("SpecialZoneTrigger")
{
}

// FUNCTION: KNIGHTRIDER 0x004323f0
CStaticCameraType::CStaticCameraType() : CDaviGameObjectType("StaticCamera")
{
}

// FUNCTION: KNIGHTRIDER 0x004326e0
CStaticCameraTargetType::CStaticCameraTargetType() : CDaviGameObjectType("StaticCameraTarget")
{
}

// FUNCTION: KNIGHTRIDER 0x004332e0
CGOTargetType::CGOTargetType() : CDaviGameObjectType("Target")
{
}

class CDaviGameObjectSPOStartEndType;

// The base class of CDaviGameObjectSPOStartEnd. Declared only as far as needed here: its
// constructor (0x004be3b0) is not matched yet; the destructor only makes the class polymorphic.
class CDaviGameObjectWithPhysics {
public:
    CDaviGameObjectWithPhysics(void* p_unk, CDaviGameObjectSPOStartEndType* p_type);
    virtual ~CDaviGameObjectWithPhysics() { }

private:
    char m_unk0x04[0xd8];
};

// The member at 0x00dc of CDaviGameObjectSPOStartEnd: its constructor is 0x00441270, in the
// ipion region; it is not matched yet.
class CUnkIpionMember {
public:
    CUnkIpionMember();

private:
    char m_unk0x00[0x24];
};

// The CDaviGameObjectSPOStartEnd constructor (0x0052b0b0, below) calls these two constructors
// (0x004be3b0 and 0x00441270); neither callee is matched yet, so both stay stubs and the two
// calls pair with them. auto_inline is off for the stubs so they stay calls. The stubs sit here,
// in address order, before the 0x52xxxx functions of this file.
#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00441270
CUnkIpionMember::CUnkIpionMember()
{
}

// STUB: KNIGHTRIDER 0x004be3b0
CDaviGameObjectWithPhysics::CDaviGameObjectWithPhysics(void* p_unk, CDaviGameObjectSPOStartEndType* p_type)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0052daf0
CGOControllerType::CGOControllerType() : CDaviGameObjectType("GOController")
{
}

// FUNCTION: KNIGHTRIDER 0x00435a70
CGOControllerChopperType::CGOControllerChopperType() : CGOControllerType("Chopper")
{
}

// FUNCTION: KNIGHTRIDER 0x00436440
CGOHullType::CGOHullType() : CDaviGameObjectType("Hull")
{
}

// VTABLE: KNIGHTRIDER 0x00612a34
class CDaviRaceChunkDelimiterType : public CDaviGameObjectType {
public:
    CDaviRaceChunkDelimiterType();
};

// FUNCTION: KNIGHTRIDER 0x004ad650
CDaviRaceChunkDelimiterType::CDaviRaceChunkDelimiterType() : CDaviGameObjectType("DaviChunkDelimiter")
{
}

// The reference count at 0x04 drops by one; at zero the object deletes itself through its vtable.
// The three trailing arguments are never read; the name and arguments are guessed.
// FUNCTION: KNIGHTRIDER 0x004ad690
int CDaviGameObjectType::Unk0x004ad690(CUnkReleased0x004ad690* p_obj, int p_unk1, int p_unk2, int p_unk3)
{
    if (p_obj) {
        if (--p_obj->m_refs == 0) {
            delete p_obj;
        }
    }
    return 0;
}

// The functions of CDaviGameObjectType that do nothing. Those without an address have the same code as another
// function, and the original has one copy of the two: 0x004b9a60 (four times), 0x0052a690, 0x0040d690 and 0x004a9830.
void CDaviGameObjectType::VUnk0x04(void* p_unk)
{
}

void CDaviGameObjectType::VUnk0x08(void* p_unk)
{
}

void CDaviGameObjectType::VUnk0x0c(CDaviSettingList* p_settings)
{
}

void CDaviGameObjectType::VUnk0x10(void* p_unk)
{
}

// FUNCTION: KNIGHTRIDER 0x004bdec0
void* CDaviGameObjectType::Unk0x004bdec0(void* p_unk)
{
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x0052a680
bool CDaviGameObjectType::Unk0x0052a680(int p_unk0, int p_unk1, int p_unk2, int p_unk3, int p_unk4)
{
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0052a690
bool CDaviGameObjectType::Unk0x0052a690(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
{
    return true;
}

bool CDaviGameObjectType::VUnk0x24(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
{
    return true;
}

bool CDaviGameObjectType::VUnk0x28(int p_unk0, int p_unk1)
{
    return false;
}

bool CDaviGameObjectType::VUnk0x2c(int p_unk0)
{
    return false;
}

// FUNCTION: KNIGHTRIDER 0x0052a6a0
CDaviGameObjectSPOSimWaitType::CDaviGameObjectSPOSimWaitType() : CDaviGameObjectWithPhysicsType("SPOSimWait")
{
}

class CDaviGameObjectSPOStartEnd;

// VTABLE: KNIGHTRIDER 0x006160b0
class CDaviGameObjectSPOStartEndType : public CDaviGameObjectWithPhysicsType {
public:
    CDaviGameObjectSPOStartEndType();
    CDaviGameObjectSPOStartEnd* Unk0x0052b080(void* p_unk); // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0052ace0
CDaviGameObjectSPOStartEndType::CDaviGameObjectSPOStartEndType() : CDaviGameObjectWithPhysicsType("SPOStartEnd")
{
}

// The CDaviGameObjectSPOStartEnd constructor (0x0052b0b0) calls the base constructor
// (0x004be3b0) and the member constructor (0x00441270), the stubs above; auto_inline is off here
// so the constructor stays out of line, letting the new in the factory pair with it.
#pragma auto_inline(off)
// VTABLE: KNIGHTRIDER 0x006160e8
class CDaviGameObjectSPOStartEnd : public CDaviGameObjectWithPhysics {
public:
    CDaviGameObjectSPOStartEnd(void* p_unk, CDaviGameObjectSPOStartEndType* p_type);
    virtual ~CDaviGameObjectSPOStartEnd() { }

private:
    CUnkIpionMember m_unk0x00dc;
    void* m_unk0x100;
    int m_unk0x104;
    char m_unk0x108[0x10];
    char m_unk0x118;
    char m_unk0x119[0x43];
    int m_unk0x15c;
    int m_unk0x160;
    int m_unk0x164;
    char m_unk0x168;
    char m_unk0x169[0x3];
};

// FUNCTION: KNIGHTRIDER 0x0052b080
CDaviGameObjectSPOStartEnd* CDaviGameObjectSPOStartEndType::Unk0x0052b080(void* p_unk)
{
    return new CDaviGameObjectSPOStartEnd(p_unk, this);
}

// FUNCTION: KNIGHTRIDER 0x0052b0b0
CDaviGameObjectSPOStartEnd::CDaviGameObjectSPOStartEnd(void* p_unk, CDaviGameObjectSPOStartEndType* p_type)
    : CDaviGameObjectWithPhysics(p_unk, p_type),
      m_unk0x100(0), m_unk0x104(0), m_unk0x15c(0), m_unk0x164(0)
{
    m_unk0x160 = 1;
    m_unk0x168 = 1;
    // The original puts its vtable store between this store and the 1s (0x160/0x168);
    // no source shape tried so far moved it there.
    m_unk0x118 = 0;
}
#pragma auto_inline(on)

class CDaviGameObjectTrigger;
// The constructor of CDaviGameObjectTrigger (0x0052b830) is not matched yet, so it stays a stub
// and the new in the factory below pairs with it. auto_inline is off for the stub so the new
// keeps the constructor out of line. data/classes.tsv lists CDaviGameObjectPhantom as the first
// base; its constructor (0x004bb070) is not matched yet either, so the base part stays padding.
#pragma auto_inline(off)
// The base of triggers; its constructor is not written yet.
class CDaviGameObjectPhantom {
public:
    CDaviGameObjectPhantom(void* p_unk, void* p_type);
    virtual ~CDaviGameObjectPhantom();

    char m_unk0x04[0xe4];
};

// The object that a trigger keeps to tell about what enters it. The game's name (from its RTTI).
// VTABLE: KNIGHTRIDER 0x0060e834
class CTriggerInformant : public CDaviRC {
public:
    virtual ~CTriggerInformant();
};

// VTABLE: KNIGHTRIDER 0x00616160
class CDaviGameObjectTrigger : public CDaviGameObjectPhantom {
public:
    CDaviGameObjectTrigger(void* p_unk, CDaviGameObjectTriggerType* p_type);
    virtual ~CDaviGameObjectTrigger();

private:
    DaviArray<void*> m_unk0xe8;
    CDaviRCPtr<CTriggerInformant> m_informant; // 0xf4
    DaviString m_unk0xf8;
    DaviArray<void*> m_unk0xfc;
    DaviString m_unk0x108;
};

// FUNCTION: KNIGHTRIDER 0x0052b800
CDaviGameObjectTrigger* CDaviGameObjectTriggerType::Unk0x0052b800(void* p_unk)
{
    return new CDaviGameObjectTrigger(p_unk, this);
}

// STUB: KNIGHTRIDER 0x004bb070
CDaviGameObjectPhantom::CDaviGameObjectPhantom(void* p_unk, void* p_type)
{
}

// FUNCTION: KNIGHTRIDER 0x0052b830
CDaviGameObjectTrigger::CDaviGameObjectTrigger(void* p_unk, CDaviGameObjectTriggerType* p_type)
    : CDaviGameObjectPhantom(p_unk, p_type)
{
    m_informant = new CTriggerInformant;
}
#pragma auto_inline(on)

// VTABLE: KNIGHTRIDER 0x006161b4
class CDaviGameObjectWaterType : public CDaviGameObjectType {
public:
    CDaviGameObjectWaterType();
};

// FUNCTION: KNIGHTRIDER 0x0052bfb0
CDaviGameObjectWaterType::CDaviGameObjectWaterType() : CDaviGameObjectType("Water")
{
}

// VTABLE: KNIGHTRIDER 0x0061622c
class CDaviRaceGameObjectAnimationType : public CDaviGameObjectType {
public:
    CDaviRaceGameObjectAnimationType();
};

// FUNCTION: KNIGHTRIDER 0x0052c620
CDaviRaceGameObjectAnimationType::CDaviRaceGameObjectAnimationType() : CDaviGameObjectType("Animation")
{
}

class CGOTimeControllerAnimation;

// VTABLE: KNIGHTRIDER 0x006162dc
class CGOTimeControllerAnimationType : public CDaviGameObjectType {
public:
    CGOTimeControllerAnimationType();
    CGOTimeControllerAnimation* Unk0x0052d170(void* p_unk); // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0052d0a0
CGOTimeControllerAnimationType::CGOTimeControllerAnimationType() : CDaviGameObjectType("GOTimeControllerAnimation")
{
}

// auto_inline is off so that the new in the factory keeps the constructor out of line.
#pragma auto_inline(off)
// name guessed
class CDaviGameObject {
public:
    CDaviGameObject(void* p_a, void* p_b);
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

// -1.0, kept in memory; defined in form_constants.cpp
extern const float g_unk0x00613b5c;

// four members that are set together
struct CUnkSteering {
    CUnkSteering(float p_a) : m_unk0xd4(p_a), m_unk0xd8(g_unk0x00613b5c), m_unk0xdc(1.0f), m_unk0xe0(true)
    {
    }

    float m_unk0xd4;
    float m_unk0xd8;
    float m_unk0xdc;
    bool m_unk0xe0;
};

// VTABLE: KNIGHTRIDER 0x00616310
class CGOTimeControllerAnimation : public CDaviGameObject {
public:
    CGOTimeControllerAnimation(void* p_unk, CGOTimeControllerAnimationType* p_type);

private:
    int m_unk0xc4;
    int m_unk0xc8;
    int m_unk0xcc;
    bool m_unk0xd0;
    bool m_unk0xd1;
    CUnkSteering m_steering;
    int m_unk0xe4;
    int m_unk0xe8;
    int m_unk0xec;
    int m_unk0xf0;
    int m_unk0xf4;
};

// FUNCTION: KNIGHTRIDER 0x0052d170
CGOTimeControllerAnimation* CGOTimeControllerAnimationType::Unk0x0052d170(void* p_unk)
{
    return new CGOTimeControllerAnimation(p_unk, this);
}

// FUNCTION: KNIGHTRIDER 0x0052d1a0
CGOTimeControllerAnimation::CGOTimeControllerAnimation(void* p_unk, CGOTimeControllerAnimationType* p_type)
    : CDaviGameObject(p_unk, p_type),
      m_unk0xc4(0),
      m_unk0xc8(0),
      m_unk0xcc(0),
      m_unk0xd0(false),
      m_unk0xd1(false),
      m_steering(g_unk0x00613b5c),
      m_unk0xe4(0),
      m_unk0xe8(0),
      m_unk0xec(4),
      m_unk0xf0(0),
      m_unk0xf4(0)
{
}

// name guessed
// The constructor of CDGOTriggerVehicle (0x0052e2c0) is not matched yet, so it stays a stub
// and the new in the factory below pairs with it. auto_inline is off for the stub so the new
// keeps the constructor out of line. data/classes.tsv lists CDaviGameObjectPhantom as the first
// base; its constructor (0x004bb070) is not matched yet either, so the base part stays padding.
#pragma auto_inline(off)
class CDGOTriggerVehicle {
public:
    CDGOTriggerVehicle(void* p_unk, CDGOTriggerVehicleType* p_type);

private:
    char m_unk0x00[0xe8];
};

// FUNCTION: KNIGHTRIDER 0x0052e280
CDGOTriggerVehicle* CDGOTriggerVehicleType::Unk0x0052e280(void* p_unk)
{
    return new CDGOTriggerVehicle(p_unk, this);
}

// STUB: KNIGHTRIDER 0x0052e2c0
CDGOTriggerVehicle::CDGOTriggerVehicle(void* p_unk, CDGOTriggerVehicleType* p_type)
{
}
#pragma auto_inline(on)

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00424e20
CGOPopUpMarkerType::~CGOPopUpMarkerType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00424e00
// CGOPopUpMarkerType::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x00425d40
CGOSpawnerType::~CGOSpawnerType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00425d20
// CGOSpawnerType::`scalar deleting destructor'

#pragma auto_inline(on)

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0052b8f0
CDaviGameObjectTrigger::~CDaviGameObjectTrigger()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0052ea20
// CDaviGameObjectTrigger::`scalar deleting destructor'
#pragma auto_inline(on)

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0052b5a0
CDaviGameObjectTriggerType::CDaviGameObjectTriggerType(const DaviString& p_name) : CDaviGameObjectPhantomType(p_name)
{
}
#pragma auto_inline(on)
