// The object types create their objects. The class names are the game's (from its RTTI), except those
// that start with CUnk; the function and parameter names are ours. Classes are declared only as far as
// needed here: the constructors are not matched yet. The sizes are what the program passes to operator new.

#include <string.h>
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "unk_bases.h"
#include "app_game_object_dedicated.h"
#include "effect_animation_controller.h"
#include "object_types.h"
#include "zeroed.h"

class CLeaf0x004bdf30 {
public:
    void Unk0x004bdf30(unsigned char p_unk); // leaf_getters_50.cpp
};

// FUNCTION: KNIGHTRIDER 0x004e9b30
CEffectAnimationController* CEffectAnimationControllerType::Unk0x004e9b30(void* p_unk)
{
    return new CEffectAnimationController(p_unk, this);
}

class CEffectAnimatedCorona {
public:
    CEffectAnimatedCorona(void* p_unk, CEffectAnimatedCoronaType* p_type);

private:
    char m_unk0x00[0xdc];
};

// FUNCTION: KNIGHTRIDER 0x004eab30
CEffectAnimatedCorona* CEffectAnimatedCoronaType::Unk0x004eab30(void* p_unk)
{
    return new CEffectAnimatedCorona(p_unk, this);
}

class CEffectAnimatedLight {
public:
    CEffectAnimatedLight(void* p_unk, CEffectAnimatedLightType* p_type);

private:
    char m_unk0x00[0xf4];
};

// FUNCTION: KNIGHTRIDER 0x004eaff0
CEffectAnimatedLight* CEffectAnimatedLightType::Unk0x004eaff0(void* p_unk)
{
    return new CEffectAnimatedLight(p_unk, this);
}

class CEffectAnimatedSound {
public:
    CEffectAnimatedSound(void* p_unk, CEffectAnimatedSoundType* p_type);

private:
    char m_unk0x00[0xe4];
};

// FUNCTION: KNIGHTRIDER 0x004eb9a0
CEffectAnimatedSound* CEffectAnimatedSoundType::Unk0x004eb9a0(void* p_unk)
{
    return new CEffectAnimatedSound(p_unk, this);
}

class CEffectBolt {
public:
    CEffectBolt(void* p_unk, CEffectBoltType* p_type);

private:
    char m_unk0x00[0x144];
};

// FUNCTION: KNIGHTRIDER 0x004ebe70
CEffectBolt* CEffectBoltType::Unk0x004ebe70(void* p_unk)
{
    return new CEffectBolt(p_unk, this);
}

class CEffectDeformer {
public:
    virtual ~CEffectDeformer();
};

// VTABLE: KNIGHTRIDER 0x00614358
class CEffectDeformerBend : public CEffectDeformer {
public:
    CEffectDeformerBend(void* p_unk, CEffectDeformerBendType* p_type);

private:
    char m_unk0x04[0x114];

public:
    virtual ~CEffectDeformerBend();
};

// FUNCTION: KNIGHTRIDER 0x004eef10
CEffectDeformerBend* CEffectDeformerBendType::Unk0x004eef10(void* p_unk)
{
    return new CEffectDeformerBend(p_unk, this);
}

class CEffectDummy {
public:
    CEffectDummy(void* p_unk, CEffectDummyType* p_type);

private:
    char m_unk0x00[0xd4];
};

// FUNCTION: KNIGHTRIDER 0x004ef9d0
CEffectDummy* CEffectDummyType::Unk0x004ef9d0(void* p_unk)
{
    return new CEffectDummy(p_unk, this);
}

class CEffectGlowableTexture {
public:
    CEffectGlowableTexture(void* p_unk, CEffectGlowableTextureType* p_type);

private:
    char m_unk0x00[0xe4];
};

// FUNCTION: KNIGHTRIDER 0x004f0950
CEffectGlowableTexture* CEffectGlowableTextureType::Unk0x004f0950(void* p_unk)
{
    return new CEffectGlowableTexture(p_unk, this);
}

class CEffectParticleSystemType;

class CEffectParticleSystem {
public:
    CEffectParticleSystem(void* p_unk, CEffectParticleSystemType* p_type);

private:
    char m_unk0x00[0x100];
};

// The textures the particles are drawn with; its constructor is inline in the game.
class CDaviNiTextureCache : public CDaviRC {
public:
    CDaviNiTextureCache() : m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0) {}
    virtual ~CDaviNiTextureCache();

    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
};

// The slots, cleared as a whole.
struct CUnkCacheSlots {
    CUnkCacheSlots()
    {
        for (int i = 0; i < 16; i++) {
            m_slots[i] = 0;
        }
    }

    void* m_slots[16];
};

// A hash table of 37 chains.
class CUnkOwnedTable {
public:
    virtual void Unk0x00();

    CUnkOwnedTable()
    {
        m_size = 0x25;
        m_count = 0;
        m_chains = operator new(m_size * sizeof(void*));
        memset(m_chains, 0, m_size * sizeof(void*));
    }

    ~CUnkOwnedTable(); // deleting_destructors.cpp

    int m_count;
    int m_size;
    void* m_chains; // 0x0c
};

// Its destructor is in deleting_destructors.cpp.
class CEffectParticleNiCache : public CDaviRC {
public:
    CEffectParticleNiCache(CDaviNiTextureCache* p_textures);
    virtual ~CEffectParticleNiCache();

    CDaviRCPtr<CDaviNiTextureCache> m_textures; // 0x08
    CUnkZeroed<void*> m_unk0x0c; // 0x0c
    void* m_unk0x10;                            // 0x10
    CUnkCacheSlots m_slots;                     // 0x14
    void* m_unk0x54;                            // 0x54
    CUnkOwnedTable m_table;                     // 0x58
};

// FUNCTION: KNIGHTRIDER 0x004f1fd0
CEffectParticleNiCache::CEffectParticleNiCache(CDaviNiTextureCache* p_textures)
    : m_textures(p_textures), m_unk0x10(0), m_unk0x54(0)
{
    if (!m_textures.Get()) {
        m_textures = new CDaviNiTextureCache;
    }
}

// VTABLE: KNIGHTRIDER 0x00614638
class CEffectParticleSystemStats : public CDaviRC {
public:
    int m_unk0x08;
    int m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x004f2cb0
CEffectParticleSystemType::CEffectParticleSystemType()
    : CDaviGameObjectType("EffectParticleSystem"), m_unk0x34(new CEffectParticleNiCache(0)),
      m_unk0x38(new CEffectParticleSystemStats)
{
    reinterpret_cast<CLeaf0x004bdf30*>(this)->Unk0x004bdf30(1);
}

// FUNCTION: KNIGHTRIDER 0x004f2db0
CEffectParticleSystem* CEffectParticleSystemType::Unk0x004f2db0(void* p_unk)
{
    return new CEffectParticleSystem(p_unk, this);
}

class CEffectPhysics {
public:
    CEffectPhysics(void* p_unk, CEffectPhysicsType* p_type);

private:
    char m_unk0x00[0x11c];
};

// FUNCTION: KNIGHTRIDER 0x004f8c60
CEffectPhysics* CEffectPhysicsType::Unk0x004f8c60(void* p_unk)
{
    return new CEffectPhysics(p_unk, this);
}

class CEffectPlanetoid {
public:
    CEffectPlanetoid(void* p_unk, CEffectPlanetoidType* p_type);

private:
    char m_unk0x00[0xe4];
};

// FUNCTION: KNIGHTRIDER 0x004f90a0
CEffectPlanetoid* CEffectPlanetoidType::Unk0x004f90a0(void* p_unk)
{
    return new CEffectPlanetoid(p_unk, this);
}

class CEffectRealTimeEnvMapType;

class CEffectRealTimeEnvMap {
public:
    CEffectRealTimeEnvMap(void* p_unk, CEffectRealTimeEnvMapType* p_type);

private:
    char m_unk0x00[0xd8];
};

class CEffectRealTimeEnvMapType {
public:
    CEffectRealTimeEnvMap* Unk0x004f95b0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004f95b0
CEffectRealTimeEnvMap* CEffectRealTimeEnvMapType::Unk0x004f95b0(void* p_unk)
{
    return new CEffectRealTimeEnvMap(p_unk, this);
}

class CEffectTrail {
public:
    CEffectTrail(void* p_unk, CEffectTrailType* p_type);

private:
    char m_unk0x04[0x118];

public:
    virtual ~CEffectTrail();
};

// FUNCTION: KNIGHTRIDER 0x004f9f10
CEffectTrail* CEffectTrailType::Unk0x004f9f10(void* p_unk)
{
    return new CEffectTrail(p_unk, this);
}

class CDaviGameObjectGraphicalVehicleType;

class CDaviGameObjectGraphicalVehicle {
public:
    CDaviGameObjectGraphicalVehicle(void* p_unk, CDaviGameObjectGraphicalVehicleType* p_type);

private:
    char m_unk0x04[0x270];

public:
    virtual ~CDaviGameObjectGraphicalVehicle();

public:
    void Unk0x004b74a0(void* p_unk);
    void Unk0x004ffba0(void* p_unk);
};

class CDaviGameObjectGraphicalVehicleType {
public:
    CDaviGameObjectGraphicalVehicle* Unk0x00503990(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00503990
CDaviGameObjectGraphicalVehicle* CDaviGameObjectGraphicalVehicleType::Unk0x00503990(void* p_unk)
{
    return new CDaviGameObjectGraphicalVehicle(p_unk, this);
}

class CPlayerVehicleType;

class CPlayerVehicle {
public:
    CPlayerVehicle(void* p_unk, CPlayerVehicleType* p_type);

private:
    char m_unk0x04[0x3ac];

public:
    virtual ~CPlayerVehicle();
};

// FUNCTION: KNIGHTRIDER 0x00509700
CPlayerVehicle* CPlayerVehicleType::Unk0x00509700(void* p_unk)
{
    return new CPlayerVehicle(p_unk, this);
}

class CVehicleType;

class CDaviGameObjectPhysics {
public:
    virtual ~CDaviGameObjectPhysics(); // deleting_destructors3.cpp
};

// Only as far as the destructor of CVehicle reaches; of vehicle_destructors.cpp.
class CVehicleBase {
public:
    CVehicleBase(void* p_unk, void* p_type); // constructors_with_steps.cpp
    virtual ~CVehicleBase();

    char m_unk0x04[0xc4 - 4];
    CDaviGameObjectPhysics* m_physics; // 0xc4
    char m_unk0xc8[0x270 - 0xc8];
};

// Something the vehicle owns and takes apart.
class CUnkVehicleExtra {
public:
    virtual ~CUnkVehicleExtra();
};

// Something the vehicle owns, ended through the eighth place in its table.
class CUnkVehicleEffect {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void Destroy(int p_free);
};

// Made by leaf_methods_five.cpp.
struct CUnkImpact {
    CUnkImpact();

    char m_unk0x00[0x3c];
};

// Three values of a vehicle that belong together. LIKELY one member: 0x005105c0 writes the three, 0x0050a400 uses them
// together, and the next flag comes only after the padding of this. Found by trying: as loose members, the constructor of
// CVehicle sets the flag at 0x310 and the one at 0x316 earlier than the original.
struct CUnkVehicleTriple {
    CUnkVehicleTriple() : m_unk0x00(false), m_unk0x04(-1), m_unk0x08(true) {}

    bool m_unk0x00;
    int m_unk0x04;
    bool m_unk0x08;
};

// VTABLE: KNIGHTRIDER 0x00615270
class CVehicle : public CVehicleBase {
public:
    CVehicle(void* p_unk, CVehicleType* p_type);
    virtual ~CVehicle();

    int m_unk0x270;
    CUnkVehicleExtra* m_extra;   // 0x274
    CUnkVehicleEffect* m_effect; // 0x278
    CDaviRCPtr<CDaviRC> m_first; // 0x27c
    CDaviRCPtr<CDaviRC> m_second; // 0x280
    CDaviRCPtr<CDaviRC> m_third; // 0x284
    DaviArray<void*> m_rows;     // 0x288
    int m_unk0x294;
    bool m_unk0x298;
    int m_unk0x29c;
    bool m_unk0x2a0;
    DaviString m_name; // 0x2a4
    CUnkImpact m_impact;   // 0x2a8
    float m_unk0x2e4;
    char m_unk0x2e8[0x2f8 - 0x2e8];
    int m_unk0x2f8;
    int m_unk0x2fc;
    int m_unk0x300;
    int m_unk0x304;
    CUnkVehicleTriple m_unk0x308;
    bool m_unk0x314;
    bool m_unk0x315;
    bool m_unk0x316;
};

// FUNCTION: KNIGHTRIDER 0x0050f590
CVehicle::CVehicle(void* p_unk, CVehicleType* p_type)
    : CVehicleBase(p_unk, p_type), m_extra(0), m_effect(0), m_unk0x294(0), m_unk0x298(false), m_unk0x29c(0),
      m_unk0x2a0(false), m_name(""), m_unk0x2e4(-1.0f), m_unk0x2f8(0), m_unk0x2fc(0), m_unk0x300(0), m_unk0x304(0),
      m_unk0x314(false), m_unk0x315(false), m_unk0x316(true)
{
}


// FUNCTION: KNIGHTRIDER 0x0050ed60
CVehicle* CVehicleType::Unk0x0050ed60(void* p_unk)
{
    return new CVehicle(p_unk, this);
}

class CAICheapTrafficVehicleType;

class CAICheapTrafficVehicleUpdateState { // name guessed: the object at offset 0x2ec of CAICheapTrafficVehicle
public:
    bool Unk0x00516140(int p_unk0, int p_unk1); // medium_passers.cpp
};

class CAICheapTrafficVehicle {
public:
    CAICheapTrafficVehicle(void* p_unk, CAICheapTrafficVehicleType* p_type);

private:
    char m_unk0x04[0x2e8];
    CAICheapTrafficVehicleUpdateState* m_unk0x2ec; // name guessed

public:
    void VUnk0x18(int p_unk0, int p_unk1); // name guessed: vtable 0x00615b60 slot 6

    virtual ~CAICheapTrafficVehicle();
};

// Keeps the call to the empty STUB at 0x00516140 out of line; /Ob2 would delete it.
#pragma auto_inline(off)

bool Unk0x0048ea80(void* p_object, void* p_unk); // kind_and_state_steps.cpp

class CUnkCounted : public CDaviRC { // name guessed: counted object in the array below
public:
    void Drop()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
};

class CUnkCountedPtr { // name guessed: counted pointer that deletes without marking the count
public:
    CUnkCountedPtr() : m_object(0) {}
    ~CUnkCountedPtr()
    {
        if (m_object) {
            m_object->Drop();
        }
    }
    CUnkCounted* Get() const { return m_object; }

private:
    CUnkCounted* m_object; // 0x00
};

class CAICheapTrafficVehicleType {
public:
    CAICheapTrafficVehicle* Unk0x0051fac0(void* p_unk);
    void Unk0x0051faf0(void* p_unk); // name guessed: vtable 0x00615b28 slot 2

public:
    virtual ~CAICheapTrafficVehicleType();

    char m_unk0x04[0x38 - 4];
    DaviArray<CUnkCountedPtr> m_unk0x38;
    char m_unk0x44[0x50 - 0x44];
    bool m_unk0x50;
};

// FUNCTION: KNIGHTRIDER 0x0051fac0
CAICheapTrafficVehicle* CAICheapTrafficVehicleType::Unk0x0051fac0(void* p_unk)
{
    return new CAICheapTrafficVehicle(p_unk, this);
}

// FUNCTION: KNIGHTRIDER 0x0051faf0
void CAICheapTrafficVehicleType::Unk0x0051faf0(void* p_unk)
{
    for (int i = 0; i < m_unk0x38.Count(); i++) {
        void* p_target = *reinterpret_cast<void**>(static_cast<char*>(*reinterpret_cast<void**>(static_cast<char*>(p_unk) + 8)) + 0xc);
        Unk0x0048ea80(m_unk0x38[i].Get(), p_target);
    }
    m_unk0x38.Clear(true);
    m_unk0x50 = true;
}

// FUNCTION: KNIGHTRIDER 0x00521480
void CAICheapTrafficVehicle::VUnk0x18(int p_unk0, int p_unk1)
{
    m_unk0x2ec->Unk0x00516140(p_unk0, p_unk1);
}

class CDGOTriggerVehicleRespawnType;

class CDGOTriggerVehicleRespawn {
public:
    CDGOTriggerVehicleRespawn(void* p_unk, CDGOTriggerVehicleRespawnType* p_type);

private:
    char m_unk0x00[0xf4];
};

// VTABLE: KNIGHTRIDER 0x00615ec4
class CDGOTriggerVehicleRespawnType : public CDGOTriggerVehicleType {
public:
    CDGOTriggerVehicleRespawnType(const DaviString& p_name);
public:
    CDGOTriggerVehicleRespawn* Unk0x00527e80(void* p_unk);

public:
    virtual ~CDGOTriggerVehicleRespawnType();
};

// FUNCTION: KNIGHTRIDER 0x00527e80
CDGOTriggerVehicleRespawn* CDGOTriggerVehicleRespawnType::Unk0x00527e80(void* p_unk)
{
    return new CDGOTriggerVehicleRespawn(p_unk, this);
}

class CAppGameObjectDedicatedType {
public:
    CAppGameObjectDedicated* Unk0x00528270(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00528270
CAppGameObjectDedicated* CAppGameObjectDedicatedType::Unk0x00528270(void* p_unk)
{
    return new CAppGameObjectDedicated(p_unk, this);
}

class CDaviGameObjectSPOSimWait {
public:
    CDaviGameObjectSPOSimWait(void* p_unk, CDaviGameObjectSPOSimWaitType* p_type);

private:
    char m_unk0x04[0xfc];

public:
    virtual ~CDaviGameObjectSPOSimWait();

public:
    void Unk0x004be470(void* p_unk);
    void Unk0x0052aaa0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0052a9d0
CDaviGameObjectSPOSimWait* CDaviGameObjectSPOSimWaitType::Unk0x0052a9d0(void* p_unk)
{
    return new CDaviGameObjectSPOSimWait(p_unk, this);
}

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004ef010
CEffectDeformerBend::~CEffectDeformerBend()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004eeff0
// CEffectDeformerBend::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x004fa100
// CEffectTrail::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x005096f0
CPlayerVehicleType::~CPlayerVehicleType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x005096d0
// CPlayerVehicleType::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x00509790
// CPlayerVehicle::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0050f690
CVehicle::~CVehicle()
{
    if (m_effect) {
        m_effect->Destroy(1);
        m_effect = 0;
    }
    if (m_extra) {
        delete m_extra;
        m_extra = 0;
    }
    CDaviGameObjectPhysics* physics = m_physics;
    if (physics) {
        physics->CDaviGameObjectPhysics::~CDaviGameObjectPhysics();
        operator delete(physics);
        m_physics = 0;
    }
}

// SYNTHETIC: KNIGHTRIDER 0x0050f670
// CVehicle::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x0051f970
// CAICheapTrafficVehicleType::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x00520310
// CAICheapTrafficVehicle::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x00527eb0
CDGOTriggerVehicleRespawnType::~CDGOTriggerVehicleRespawnType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00527d70
// CDGOTriggerVehicleRespawnType::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x0052aa50
// CDaviGameObjectSPOSimWait::`scalar deleting destructor'

#pragma auto_inline(on)

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x005096b0
CPlayerVehicleType::CPlayerVehicleType(void* p_unk) : CVehicleType(p_unk)
{
}
#pragma auto_inline(on)

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00527d50
CDGOTriggerVehicleRespawnType::CDGOTriggerVehicleRespawnType(const DaviString& p_name)
    : CDGOTriggerVehicleType(p_name)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004ffba0
void CDaviGameObjectGraphicalVehicle::Unk0x004ffba0(void* p_unk)
{
    Unk0x004b74a0(p_unk);
}

// FUNCTION: KNIGHTRIDER 0x0052aaa0
void CDaviGameObjectSPOSimWait::Unk0x0052aaa0(void* p_unk)
{
    Unk0x004be470(p_unk);
}
