// The deleting destructors that the compiler writes for classes with a virtual destructor. The class names
// are the game's (from its RTTI, data/classes.tsv). The classes are declared only as far as needed here:
// their members and most of their bases are left out. A destructor marked STUB is not matched yet, its empty
// body only carries the address.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

// VTABLE: KNIGHTRIDER 0x00614b5c
class CAudibleVehicleEngineOnFire : public CDaviObjectVirtual {
public:
    virtual ~CAudibleVehicleEngineOnFire();
    // name guessed
    virtual void Unk0x04();
    // name guessed
    virtual void Unk0x08();
    // name guessed
    virtual void Unk0x004febc0(int p_value);
    // name guessed
    virtual void Unk0x004fec00(int p_value);
    void Unk0x004fec40(int p_first, int p_second);

    char m_unk0x04[8];
    DaviString m_unk0x0c;
    char m_unk0x10[4];
    DaviArray<int> m_unk0x14; // name guessed
    int m_unk0x20; // name guessed
    char m_unk0x24[4];
    bool m_unk0x28; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004fe900
CAudibleVehicleEngineOnFire::~CAudibleVehicleEngineOnFire()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004fe8e0
// CAudibleVehicleEngineOnFire::`scalar deleting destructor'

struct CUnkHornSound { // name guessed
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
    virtual void Unk0x30(int p_value);
    virtual void Unk0x34();
    virtual void Unk0x38(int p_value, int p_value2);
    virtual void Unk0x3c(int p_value);
};

struct CUnkHornBank { // name guessed
    char m_unk0x00[0x1c];
    CUnkHornSound** m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

// name guessed
// FUNCTION: KNIGHTRIDER 0x004febc0
void CAudibleVehicleEngineOnFire::Unk0x004febc0(int p_value)
{
    if (m_unk0x28 && m_unk0x20 != -1) {
        int sound_index = m_unk0x14[m_unk0x20 * 3];
        reinterpret_cast<CUnkHornBank*>(g_unk0x0065b5f4)->m_sounds[sound_index]->Unk0x30(p_value);
    }
}

// name guessed
// FUNCTION: KNIGHTRIDER 0x004fec00
void CAudibleVehicleEngineOnFire::Unk0x004fec00(int p_value)
{
    if (m_unk0x28 && m_unk0x20 != -1) {
        int sound_index = m_unk0x14[m_unk0x20 * 3];
        reinterpret_cast<CUnkHornBank*>(g_unk0x0065b5f4)->m_sounds[sound_index]->Unk0x3c(p_value);
    }
}

// name guessed
// FUNCTION: KNIGHTRIDER 0x004fec40
void CAudibleVehicleEngineOnFire::Unk0x004fec40(int p_first, int p_second)
{
    if (m_unk0x28 && m_unk0x20 != -1) {
        int sound_index = m_unk0x14[m_unk0x20 * 3];
        reinterpret_cast<CUnkHornBank*>(g_unk0x0065b5f4)->m_sounds[sound_index]->Unk0x38(p_first, p_second);
    }
}

// VTABLE: KNIGHTRIDER 0x00614b88
class CAudibleVehicleHorn : public CDaviObjectVirtual {
public:
    virtual ~CAudibleVehicleHorn();
    // name guessed
    virtual void Unk0x04();
    // name guessed
    virtual void Unk0x08();
    // name guessed
    virtual void Unk0x004feef0(int p_value);
    // name guessed
    virtual void Unk0x004fef20(int p_value);
    // name guessed
    virtual void Unk0x004fef50(int p_value, int p_value2);

    char m_unk0x04[8];
    DaviString m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    bool m_unk0x18;
};

// FUNCTION: KNIGHTRIDER 0x004feda0
CAudibleVehicleHorn::~CAudibleVehicleHorn()
{
}

// FUNCTION: KNIGHTRIDER 0x004feef0
void CAudibleVehicleHorn::Unk0x004feef0(int p_value)
{
    if (m_unk0x18) {
        reinterpret_cast<CUnkHornBank*>(g_unk0x0065b5f4)->m_sounds[m_unk0x14]->Unk0x30(p_value);
    }
}

// FUNCTION: KNIGHTRIDER 0x004fef20
void CAudibleVehicleHorn::Unk0x004fef20(int p_value)
{
    if (m_unk0x18) {
        reinterpret_cast<CUnkHornBank*>(g_unk0x0065b5f4)->m_sounds[m_unk0x14]->Unk0x3c(p_value);
    }
}

// FUNCTION: KNIGHTRIDER 0x004fef50
void CAudibleVehicleHorn::Unk0x004fef50(int p_value, int p_value2)
{
    if (m_unk0x18) {
        reinterpret_cast<CUnkHornBank*>(g_unk0x0065b5f4)->m_sounds[m_unk0x14]->Unk0x38(p_value, p_value2);
    }
}

// SYNTHETIC: KNIGHTRIDER 0x004fed80
// CAudibleVehicleHorn::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00614bb4
class CAudibleVehicleSkid {
public:
    CAudibleVehicleSkid();
    virtual ~CAudibleVehicleSkid();

    int m_unk0x04;
    bool m_unk0x08;
    int m_unk0x0c; // the constructor does not set it
    int m_unk0x10;
    float m_unk0x14;
    int m_unk0x18;
    float m_unk0x1c;
    bool m_unk0x20;
    float m_unk0x24;
};

// FUNCTION: KNIGHTRIDER 0x004fef80
CAudibleVehicleSkid::CAudibleVehicleSkid()
    : m_unk0x04(-1), m_unk0x08(false), m_unk0x10(0), m_unk0x14(100.0f), m_unk0x18(0), m_unk0x1c(100.0f),
      m_unk0x20(false), m_unk0x24(0.2f)
{
}

// FUNCTION: KNIGHTRIDER 0x004fefd0
CAudibleVehicleSkid::~CAudibleVehicleSkid()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004fefb0
// CAudibleVehicleSkid::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00614bbc
class CAudibleVehicleTurbo : public CDaviObjectVirtual {
public:
    virtual ~CAudibleVehicleTurbo();

    char m_unk0x04[8];
    DaviString m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x004ff250
CAudibleVehicleTurbo::~CAudibleVehicleTurbo()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004ff230
// CAudibleVehicleTurbo::`scalar deleting destructor'

class CTriStrip {
public:
    virtual ~CTriStrip();
};

// LIBRARY: KNIGHTRIDER 0x005a37b0
// CTriStrip::~CTriStrip

CTriStrip::~CTriStrip()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004ff8b0
// CTriStrip::`scalar deleting destructor'

class CFixedProperty : public CDaviRC {};

// Counted in the engine's own way: it goes when the last pointer goes.
class CUnkLodPicture {
public:
    virtual ~CUnkLodPicture();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkLodPicturePointer {
    ~CUnkLodPicturePointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkLodPicture* m_object; // 0x00
};

class CUnkHullPartPtr {
public:
    ~CUnkHullPartPtr(); // target_settings.cpp

    void* m_object;
};

struct CUnkLodPart {
    CUnkHullPartPtr m_hull; // 0x00
    char m_unk0x04[0x60 - 4];
};

class CUnkLodSounds {
public:
    ~CUnkLodSounds(); // at 0x00511930

    char m_unk0x00[0x3c];
};

// The call of the item's destructor lies further in than the compiler puts code in place; these steps stand for
// that.
inline void DestroyProperties0(CDaviRCPtr<CFixedProperty>* p_from, CDaviRCPtr<CFixedProperty>* p_end)
{
    DestroyItems(p_from, p_end);
}
inline void DestroyProperties1(CDaviRCPtr<CFixedProperty>* p_from, CDaviRCPtr<CFixedProperty>* p_end)
{
    DestroyProperties0(p_from, p_end);
}
inline void DestroyProperties2(CDaviRCPtr<CFixedProperty>* p_from, CDaviRCPtr<CFixedProperty>* p_end)
{
    DestroyProperties1(p_from, p_end);
}
inline void DestroyProperties3(CDaviRCPtr<CFixedProperty>* p_from, CDaviRCPtr<CFixedProperty>* p_end)
{
    DestroyProperties2(p_from, p_end);
}
inline void DestroyProperties4(CDaviRCPtr<CFixedProperty>* p_from, CDaviRCPtr<CFixedProperty>* p_end)
{
    DestroyProperties3(p_from, p_end);
}
inline void DestroyProperties5(CDaviRCPtr<CFixedProperty>* p_from, CDaviRCPtr<CFixedProperty>* p_end)
{
    DestroyProperties4(p_from, p_end);
}

struct CUnkPropertyRow {
    ~CUnkPropertyRow()
    {
        DestroyProperties5(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CDaviRCPtr<CFixedProperty>* m_items; // 0x00
    int m_count;                         // 0x04
    int m_capacity;                      // 0x08
};

class CDaviVehicleLODInfo : public CDaviObjectVirtual {
public:
    virtual ~CDaviVehicleLODInfo();

    int m_unk0x04;
    CDaviRCPtr<CDaviRC> m_first;         // 0x08
    DaviArray<CUnkLodPart> m_parts;      // 0x0c
    char m_unk0x18[0x24 - 0x18];
    CUnkLodSounds m_sounds;              // 0x24
    CUnkLodPicturePointer m_picture;     // 0x60
    DaviString m_name;                   // 0x64
    DaviString m_path;                   // 0x68
    DaviString m_model;                  // 0x6c
    DaviString m_label;                  // 0x70
    CUnkPropertyRow m_properties;                          // 0x74
};

// FUNCTION: KNIGHTRIDER 0x00502780
CDaviVehicleLODInfo::~CDaviVehicleLODInfo()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00502760
// CDaviVehicleLODInfo::`scalar deleting destructor'

class CVehicleDamageRegistration {
public:
    virtual ~CVehicleDamageRegistration();
};

class CVehicleCollisionHandler {
public:
    virtual ~CVehicleCollisionHandler();

    char m_unk0x04[0x34];
    CVehicleDamageRegistration m_unk0x38;
};

// FUNCTION: KNIGHTRIDER 0x0050b460
CVehicleCollisionHandler::~CVehicleCollisionHandler()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0050b440
// CVehicleCollisionHandler::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006150d4
class CVehicleControllerStrategy : public CDaviObjectVirtual {
public:
    virtual ~CVehicleControllerStrategy();

    char m_unk0x04[0x64];
    CDaviRCPtr<CDaviRC> m_unk0x68;
    CDaviRCPtr<CDaviRC> m_unk0x6c;
    CDaviRCPtr<CDaviRC> m_unk0x70;
    int m_unk0x74;
    CDaviRCPtr<CDaviRC> m_unk0x78[2];
};

// FUNCTION: KNIGHTRIDER 0x0050bd50
CVehicleControllerStrategy::~CVehicleControllerStrategy()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0050ba90
// CVehicleControllerStrategy::`scalar deleting destructor'

struct CUnkDriverRecord {
    int m_unk0x00;
};

struct CUnkDriverCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkDriverUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkDriverCount* m_uses; // 0x04
};

class CUnkDriverUser : public CDaviRC {
public:
    CUnkDriverUsed* m_used; // 0x08
};

// A reference to a user of an object, which deletes that object when only it and one other still use it.
struct CUnkDriverRef {
    ~CUnkDriverRef()
    {
        if (m_user.Get() && m_user->m_used && m_user->m_used->m_uses && m_user->m_used->m_uses->m_count - 1 == 1) {
            m_user->m_used->Unk0x00(1);
        }
    }

    CDaviRCPtr<CUnkDriverUser> m_user;
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0xd4];
};

// VTABLE: KNIGHTRIDER 0x006151b8
class CVehicleDriver : public CDaviGameObject {
public:
    virtual ~CVehicleDriver();

    CUnkDriverRef m_unk0xd8;
    CDaviRCPtr<CDaviRC> m_unk0xdc;
    char m_unk0xe0[0x18];
    DaviArray<CUnkDriverRecord*> m_records; // 0xf8
};

// FUNCTION: KNIGHTRIDER 0x0050da20
CVehicleDriver::~CVehicleDriver()
{
    for (int i = 0; i < m_records.Count(); i++) {
        delete m_records[i];
        m_records[i] = 0;
    }
    m_records.Clear(false);
}

// SYNTHETIC: KNIGHTRIDER 0x0050da00
// CVehicleDriver::`scalar deleting destructor'

struct CUnk0x00509d40 {
    ~CUnk0x00509d40();

    char m_unk0x00[0x10];
};

class CVehicleEffect : public CDaviObjectVirtual {
public:
    virtual ~CVehicleEffect();

    int m_unk0x04[2];
    CUnk0x00509d40 m_targets[4]; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0050e1c0
CVehicleEffect::~CVehicleEffect()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0050e1a0
// CVehicleEffect::`scalar deleting destructor'

// Counted objects that are released without marking them.
class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// VTABLE: KNIGHTRIDER 0x006152f4
class CVehicleLighting : public CDaviObjectVirtual {
public:
    virtual ~CVehicleLighting();

    int m_unk0x04;
    CDaviRCPtr<CUnkPlainCounted> m_unk0x08;
    char m_unk0x0c[0x10];
    CDaviRCPtr<CUnkPlainCounted> m_unk0x1c;
};

// FUNCTION: KNIGHTRIDER 0x00510790
CVehicleLighting::~CVehicleLighting()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00510770
// CVehicleLighting::`scalar deleting destructor'

class CVehicleParticleSystemAdapter {
public:
    virtual ~CVehicleParticleSystemAdapter();
};

// VTABLE: KNIGHTRIDER 0x00615460
class CAIGoalComponent {
public:
    CAIGoalComponent();
    virtual ~CAIGoalComponent();
};

// FUNCTION: KNIGHTRIDER 0x00519330
CAIGoalComponent::CAIGoalComponent()
{
}

// FUNCTION: KNIGHTRIDER 0x00519340
CAIGoalComponent::~CAIGoalComponent()
{
}

// VTABLE: KNIGHTRIDER 0x00615438
class CAIGoal : public CAIGoalComponent {
public:
    CAIGoal(void* p_unk);

    void* m_unk0x04;
    bool m_unk0x08;
    bool m_unk0x09;
};

// FUNCTION: KNIGHTRIDER 0x00519250
CAIGoal::CAIGoal(void* p_unk) : m_unk0x04(p_unk), m_unk0x08(false), m_unk0x09(false)
{
}

// SYNTHETIC: KNIGHTRIDER 0x005192d0
// CAIGoalComponent::`scalar deleting destructor'

class CUnkSubGoal {
public:
    virtual ~CUnkSubGoal();
};

class CAIGoalComposite : public CAIGoalComponent {
public:
    virtual ~CAIGoalComposite();

    DaviArray<CUnkSubGoal*> m_goals;    // 0x04
    DaviArray<DaviString> m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x005193a0
CAIGoalComposite::~CAIGoalComposite()
{
    for (int i = 0; i < m_goals.Count(); i++) {
        delete m_goals[i];
        m_goals[i] = 0;
    }
    m_goals.Clear(false);
}

// SYNTHETIC: KNIGHTRIDER 0x00519380
// CAIGoalComposite::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006154b8
class CAIGoalManagerBase {
public:
    CAIGoalManagerBase();

    int m_unk0x04;

    virtual ~CAIGoalManagerBase();
};

// FUNCTION: KNIGHTRIDER 0x00519a90
CAIGoalManagerBase::CAIGoalManagerBase() : m_unk0x04(0)
{
}

// FUNCTION: KNIGHTRIDER 0x00519ac0
CAIGoalManagerBase::~CAIGoalManagerBase()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00519aa0
// CAIGoalManagerBase::`scalar deleting destructor'

class CUnkTreeItem {
public:
    virtual ~CUnkTreeItem();
};

// VTABLE: KNIGHTRIDER 0x0061554c
class CRaceMenuWindowTree {
public:
    virtual ~CRaceMenuWindowTree();

    char m_unk0x04[0xc];
    int m_unk0x10;
    DaviArray<CUnkTreeItem*> m_items; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x0051bcf0
CRaceMenuWindowTree::~CRaceMenuWindowTree()
{
    m_unk0x10 = 0;
    for (int i = 0; i < m_items.Count(); i++) {
        delete m_items[i];
        m_items[i] = 0;
    }
    m_items.Clear(true);
}

// SYNTHETIC: KNIGHTRIDER 0x0051bcd0
// CRaceMenuWindowTree::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00615594
class CRaceMenuNavigator {
public:
    CRaceMenuNavigator();
    virtual ~CRaceMenuNavigator();

    int m_unk0x04;
    int m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x0051c7a0
CRaceMenuNavigator::CRaceMenuNavigator() : m_unk0x04(0)
{
    m_unk0x08 = -1;
}

// FUNCTION: KNIGHTRIDER 0x0051c7e0
CRaceMenuNavigator::~CRaceMenuNavigator()
{
    m_unk0x04 = 0;
    m_unk0x08 = -1;
}

// SYNTHETIC: KNIGHTRIDER 0x0051c7c0
// CRaceMenuNavigator::`scalar deleting destructor'

// name guessed; the definition lives in small_methods2.cpp, declared here so the call below links to it.
// ponytail: layout helper. The real CUnk0x0051d270 (small_methods2.cpp) is an empty sibling of
// CUnk0x0051d690 with no vtable, but VC6 only places an empty base at offset 0 when it owns the
// vtable pointer. Giving this subobject the vtable keeps Unk0x0051d270's call unadjusted (0x51d3d0).
class CUnk0x0051d270 {
public:
    // name guessed
    virtual void V00();
    void Unk0x0051d270(int p_unused);
};

// name guessed; the definition lives in small_methods2.cpp, declared here so the call below links to it.
// Derived from CUnk0x0051d270 so both wrapper subobjects sit at offset 0 and both calls are unadjusted.
class CUnk0x0051d690 : public CUnk0x0051d270 {
public:
    void Unk0x0051d690(int p_unused);
};

// name guessed
class CRaceMenuStateRequesterTarget {
public:
    char m_unk0x00[0x175];
    char m_unk0x175;
    char m_unk0x176;
};

// name guessed
class CRaceMenuStateRequester : public CUnk0x0051d690 {
public:
    virtual ~CRaceMenuStateRequester();
    // name guessed
    virtual void Unk0x0051d3d0(int p_unk);
    // name guessed
    virtual void Unk0x0051d3f0(int p_unk);
    void Unk0x0051d740(int p_unk);

private:
    char m_unk0x04[0x28];
    CRaceMenuStateRequesterTarget* m_unk0x2c;
};

// FUNCTION: KNIGHTRIDER 0x0051d220
CRaceMenuStateRequester::~CRaceMenuStateRequester()
{
    *(int*)((char*)this + 0x28) = 0;
    *(int*)((char*)this + 0x30) = -1;
    *(int*)((char*)this + 0x2c) = 0;

}

// name guessed
// FUNCTION: KNIGHTRIDER 0x0051d3d0
void CRaceMenuStateRequester::Unk0x0051d3d0(int p_unk)
{
    if (m_unk0x2c->m_unk0x175) {
        Unk0x0051d270(p_unk);
    }
}

// name guessed
// FUNCTION: KNIGHTRIDER 0x0051d3f0
void CRaceMenuStateRequester::Unk0x0051d3f0(int p_unk)
{
    if (!m_unk0x2c->m_unk0x176) {
        Unk0x0051d690(p_unk);
    }
}

// SYNTHETIC: KNIGHTRIDER 0x0051d200
// CRaceMenuStateRequester::`scalar deleting destructor'

class CRaceMenuStateBase {
public:
    virtual ~CRaceMenuStateBase();

    char m_unk0x04[0x24];
};

struct CUnkWindowState {
    char m_unk0x00[0x288];
    void* m_window; // 0x288
};

// VTABLE: KNIGHTRIDER 0x006157a4
class CRaceMenuStateWindow : public CRaceMenuStateBase {
public:
    virtual ~CRaceMenuStateWindow();

    int m_unk0x28;
    CUnkWindowState* m_state; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x0051d5f0
CRaceMenuStateWindow::~CRaceMenuStateWindow()
{
    m_state->m_window = 0;
    m_unk0x28 = 0;
    m_state = 0;
}

// SYNTHETIC: KNIGHTRIDER 0x0051d5d0
// CRaceMenuStateWindow::`scalar deleting destructor'

class CAppAIVehicleCollisionHandler {
public:
    virtual ~CAppAIVehicleCollisionHandler();

    char m_unk0x04[0x10];
    DaviArray<int> m_unk0x14;
};

// FUNCTION: KNIGHTRIDER 0x0051e110
CAppAIVehicleCollisionHandler::~CAppAIVehicleCollisionHandler()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0051e0f0
// CAppAIVehicleCollisionHandler::`scalar deleting destructor'

class CUnkOwnedHandler {
public:
    virtual ~CUnkOwnedHandler();
};

class CAIVehicleDriver {
public:
    virtual ~CAIVehicleDriver();

    char m_unk0x04[0x1a0];
};

// VTABLE: KNIGHTRIDER 0x00615a90
class CAppAIVehicleDriver : public CAIVehicleDriver {
public:
    virtual ~CAppAIVehicleDriver();

    CUnkOwnedHandler* m_handler; // 0x1a4
};

// FUNCTION: KNIGHTRIDER 0x0051e480
CAppAIVehicleDriver::~CAppAIVehicleDriver()
{
    delete m_handler;
    m_handler = 0;
}

// SYNTHETIC: KNIGHTRIDER 0x0051e460
// CAppAIVehicleDriver::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00615c18
class CAIGoalBash : public CAIGoalComponent {
public:
    virtual ~CAIGoalBash();
};

// FUNCTION: KNIGHTRIDER 0x00522800
CAIGoalBash::~CAIGoalBash()
{
}

// SYNTHETIC: KNIGHTRIDER 0x005227e0
// CAIGoalBash::`scalar deleting destructor'

#include "environmental_sound_trigger.h"

CEnvironmentalSoundTrigger::CEnvironmentalSoundTrigger()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0052e5b0
// CEnvironmentalSoundTrigger::`scalar deleting destructor'

class CDaviGameObjectCollisionFilter {
public:
    virtual ~CDaviGameObjectCollisionFilter();
};

// SYNTHETIC: KNIGHTRIDER 0x0052e630
// CDaviGameObjectCollisionFilter::`scalar deleting destructor'

// The class of the object that CMemoryCardGameState keeps at m_0x34. name guessed
// As in small_methods2.cpp.
class CMemoryCardTarget {
public:
    void Unk0x004be9a0(int p_unk0, int p_unk1);
};

class CDaviGameState {
public:
    virtual ~CDaviGameState();

    char m_unk0x04[0x2c];
};

// VTABLE: KNIGHTRIDER 0x006167a8
class CMemoryCardGameState : public CDaviGameState {
public:
    virtual ~CMemoryCardGameState();
    void VUnk0x08(int p_unk0, int p_unk1); // name guessed

    CDaviRCPtr<CDaviRC> m_unk0x30;
    CDaviRCPtr<CDaviRC> m_unk0x34;
    CDaviRCPtr<CDaviRC> m_unk0x38;
    char m_unk0x3c[0xc];
    int m_unk0x48;
};

// FUNCTION: KNIGHTRIDER 0x00532c20
CMemoryCardGameState::~CMemoryCardGameState()
{
    m_unk0x48 = 0;
}

// SYNTHETIC: KNIGHTRIDER 0x00532c00
// CMemoryCardGameState::`scalar deleting destructor'

// Passes two integers on to the object at m_0x34.
// FUNCTION: KNIGHTRIDER 0x00532ca0
void CMemoryCardGameState::VUnk0x08(int p_unk0, int p_unk1)
{
    reinterpret_cast<CMemoryCardTarget*>(m_unk0x34.Get())->Unk0x004be9a0(p_unk0, p_unk1);
}

class CMenuSoundManager : public CDaviObjectVirtual {
public:
    virtual ~CMenuSoundManager();
    bool Unk0x0053b750(); // leaf_methods_three.cpp

    int m_unk0x04;
    DaviString m_unk0x08;
    DaviString m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x0053b630
CMenuSoundManager::~CMenuSoundManager()
{
    Unk0x0053b750();
}

// SYNTHETIC: KNIGHTRIDER 0x0053b610
// CMenuSoundManager::`scalar deleting destructor'

class CRaceMenuState {
public:
    CRaceMenuState();
    virtual ~CRaceMenuState();

    char m_unk0x04[0x48];
};

// VTABLE: KNIGHTRIDER 0x00616b28
class CMenuStateBase : public CRaceMenuState {
public:
    CMenuStateBase();
    virtual ~CMenuStateBase();

    int m_unk0x4c;
    CDaviRCPtr<CDaviRC> m_unk0x50;
    int m_unk0x54;
    int m_unk0x58;
    int m_unk0x5c;
};

// FUNCTION: KNIGHTRIDER 0x0053c150
CMenuStateBase::CMenuStateBase() : m_unk0x4c(0), m_unk0x54(0), m_unk0x5c(-1)
{
}

// FUNCTION: KNIGHTRIDER 0x0053c1a0
CMenuStateBase::~CMenuStateBase()
{
    m_unk0x50 = 0;
}

// SYNTHETIC: KNIGHTRIDER 0x0053c180
// CMenuStateBase::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00616a9c
class CMenuState : public CMenuStateBase {
public:
    CMenuState(int p_first, int p_second);
    virtual ~CMenuState();

    int m_unk0x60;
    int m_unk0x64;
};

// FUNCTION: KNIGHTRIDER 0x0053bc80
CMenuState::CMenuState(int p_first, int p_second) : m_unk0x60(p_first), m_unk0x64(p_second)
{
}

// FUNCTION: KNIGHTRIDER 0x0053bcd0
CMenuState::~CMenuState()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0053bcb0
// CMenuState::`scalar deleting destructor'

class NiProperty {
public:
    virtual ~NiProperty();
};

// LIBRARY: KNIGHTRIDER 0x0058c200
// NiProperty::~NiProperty

NiProperty::~NiProperty()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0053c570
// NiProperty::`scalar deleting destructor'

// A counted object without the -1 on its release.
class CUnkPlainShared {
public:
    virtual ~CUnkPlainShared();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkCoronaPart {
public:
    void Unk0x005ffe20();
};

class CUnkNiBase0x0056ad60 {
public:
    virtual ~CUnkNiBase0x0056ad60();
    CDaviRCPtr<CUnkPlainShared>* Unk0x0056b420(CDaviRCPtr<CUnkPlainShared>* p_out, CUnkPlainShared* p_value, int p_flag);

    char m_unk0x04[0xdc];
};

// VTABLE: KNIGHTRIDER 0x0061bad8
class CDaviNiCorona : public CUnkNiBase0x0056ad60 {
public:
    virtual ~CDaviNiCorona();
    void* Unk0x005ff140();
    // name guessed
    void Unk0x005ff1f0(CDaviRCPtr<CUnkPlainShared> p_unk);

    CUnkCoronaPart* m_parts[4]; // 0xe0
    char m_unk0xf0[0x8c];
    CDaviRCPtr<CUnkPlainShared> m_unk0x17c;
    CDaviRCPtr<CUnkPlainShared> m_unk0x180;
};

// STUB: KNIGHTRIDER 0x0056b420
CDaviRCPtr<CUnkPlainShared>* CUnkNiBase0x0056ad60::Unk0x0056b420(CDaviRCPtr<CUnkPlainShared>* p_out, CUnkPlainShared* p_value, int p_flag)
{
    return p_out;
}

// FUNCTION: KNIGHTRIDER 0x005ff170
CDaviNiCorona::~CDaviNiCorona()
{
    for (int i = 0; i < 4; i++) {
        if (m_parts[i]) {
            m_parts[i]->Unk0x005ffe20();
        }
    }
}

// SYNTHETIC: KNIGHTRIDER 0x005ff150
// CDaviNiCorona::`scalar deleting destructor'

#pragma auto_inline(on)

// name guessed
// FUNCTION: KNIGHTRIDER 0x005ff1f0
void CDaviNiCorona::Unk0x005ff1f0(CDaviRCPtr<CUnkPlainShared> p_unk)
{
    m_unk0x180 = *Unk0x0056b420(&p_unk, p_unk.Get(), 1);
}
#pragma auto_inline(off)

// The object a corona's pointer refers to, and what stands between them.
class CUnkShadowTarget {
public:
    virtual void Delete(int p_flags);

    CDaviRC* m_proxy; // 0x04
};

class CUnkShadowProxy : public CDaviRC {
public:
    CUnkShadowTarget* m_object; // 0x08
};

// A pointer that has its object deleted when only one other still keeps it.
struct CUnkShadowTargetPointer {
    ~CUnkShadowTargetPointer()
    {
        if (m_proxy.Get() && m_proxy->m_object) {
            CUnkShadowTarget* object = m_proxy->m_object;
            if (object->m_proxy && object->m_proxy->Refs() - 1 == 1) {
                object->Delete(1);
            }
        }
    }

    CDaviRCPtr<CUnkShadowProxy> m_proxy; // 0x00
};

// VTABLE: KNIGHTRIDER 0x0061bb8c
class CUnkProjectedShadowBase {
public:
    virtual ~CUnkProjectedShadowBase() {}

    char m_unk0x04[0x48 - 0x04];
    CUnkShadowTargetPointer m_target; // 0x48
};

// VTABLE: KNIGHTRIDER 0x0061bb78
class CDaviNiDynamicProjectedShadowQuad : public CUnkProjectedShadowBase {
public:
    virtual ~CDaviNiDynamicProjectedShadowQuad();

    char m_unk0x4c[0x90 - 0x4c];
    CDaviRCPtr<CUnkPlainCounted> m_unk0x90; // 0x90
    CDaviRCPtr<CUnkPlainCounted> m_unk0x94; // 0x94
};

// FUNCTION: KNIGHTRIDER 0x006007c0
CDaviNiDynamicProjectedShadowQuad::~CDaviNiDynamicProjectedShadowQuad()
{
}

// SYNTHETIC: KNIGHTRIDER 0x006007a0
// CDaviNiDynamicProjectedShadowQuad::`scalar deleting destructor'

struct CUnkShadowCounted { // name guessed
    char m_unk0x00[4];
    int m_refs; // 0x04
};

struct CUnkShadowInner { // name guessed
    virtual void Unk0x00(int p_count); // vtable+0x00
    CUnkShadowCounted* m_unk0x04;      // 0x04
};

class CUnkShadowOuter { // name guessed
public:
    virtual ~CUnkShadowOuter(); // vtable+0x00

    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    void DeleteThis()
    {
        m_refs = -1;
        delete this;
    }

    int m_refs;                  // 0x04
    CUnkShadowInner* m_unk0x08; // 0x08
};

class CDaviNiDynamicShadow {
public:
    CDaviNiDynamicShadow();
    virtual ~CDaviNiDynamicShadow()
    {
        CUnkShadowOuter* outer = m_unk0x48.Get();
        if (outer) {
            CUnkShadowInner* inner = outer->m_unk0x08;
            if (inner) {
                if (inner->m_unk0x04) {
                    if (inner->m_unk0x04->m_refs - 1 == 1) {
                        inner->Unk0x00(inner->m_unk0x04->m_refs - 1);
                    }
                }
            }
        }
    }

    char m_unk0x00[0x44];
    CDaviRCPtr<CUnkShadowOuter> m_unk0x48; // 0x48
};

// SYNTHETIC: KNIGHTRIDER 0x00600850
// CDaviNiDynamicShadow::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CDaviNiDynamicShadow::CDaviNiDynamicShadow()
{
}

// VTABLE: KNIGHTRIDER 0x0061bba4
class CDaviNiDynamicShadowMap : public CUnkProjectedShadowBase {
public:
    virtual ~CDaviNiDynamicShadowMap();

    CDaviRCPtr<CUnkPlainCounted> m_unk0x4c; // 0x4c
    CDaviRCPtr<CUnkPlainCounted> m_unk0x50;
    CDaviRCPtr<CUnkPlainCounted> m_unk0x54;
    CDaviRCPtr<CUnkPlainCounted> m_unk0x58;
    char m_unk0x5c[0xa0 - 0x5c];
};

// FUNCTION: KNIGHTRIDER 0x006028e0
CDaviNiDynamicShadowMap::~CDaviNiDynamicShadowMap()
{
    m_unk0x4c = 0;
}

// SYNTHETIC: KNIGHTRIDER 0x006027a0
// CDaviNiDynamicShadowMap::`scalar deleting destructor'

void Unk0x004cbac0(int p_value);

// VTABLE: KNIGHTRIDER 0x0061bbc0
class CDaviNiPolygon {
public:
    virtual ~CDaviNiPolygon();

    int m_unk0x04;
    int m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x00602fa0
CDaviNiPolygon::~CDaviNiPolygon()
{
    Unk0x004cbac0(m_unk0x08);
}

// SYNTHETIC: KNIGHTRIDER 0x00602da0
// CDaviNiPolygon::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0061bbec
class CDaviNiRealDynamicShadowMap : public CDaviNiDynamicShadowMap {
public:
    virtual ~CDaviNiRealDynamicShadowMap();

    CDaviRCPtr<CUnkPlainShared> m_unk0xa0;
    int m_unk0xa4[2];
    CDaviRCPtr<CUnkPlainShared> m_unk0xac;
};

// FUNCTION: KNIGHTRIDER 0x00603fb0
CDaviNiRealDynamicShadowMap::~CDaviNiRealDynamicShadowMap()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00603f90
// CDaviNiRealDynamicShadowMap::`scalar deleting destructor'

// The mesh of a shadow volume, as far as it is destroyed here.
class CUnk0x00605f70 {
public:
    void Unk0x00605f70(); // handlers_and_factories.cpp
};

// VTABLE: KNIGHTRIDER 0x0061bc18
class CDaviNiDynamicShadowVolume : public CUnkProjectedShadowBase {
public:
    virtual ~CDaviNiDynamicShadowVolume();

    char m_unk0x4c[0x6c - 0x4c];
    CDaviRCPtr<CUnkPlainCounted> m_unk0x6c; // 0x6c
    CDaviRCPtr<CUnkPlainCounted> m_unk0x70; // 0x70
    char m_unk0x74[0x80 - 0x74];
    CDaviRCPtr<CUnkPlainCounted> m_unk0x80; // 0x80
    char m_unk0x84[0xa0 - 0x84];
    CUnk0x00605f70* m_mesh; // 0xa0
};

// FUNCTION: KNIGHTRIDER 0x00608360
CDaviNiDynamicShadowVolume::~CDaviNiDynamicShadowVolume()
{
    CUnk0x00605f70* mesh = m_mesh;
    if (mesh) {
        mesh->Unk0x00605f70();
        operator delete(mesh);
    }
}

// SYNTHETIC: KNIGHTRIDER 0x00608340
// CDaviNiDynamicShadowVolume::`scalar deleting destructor'

class MasterPropertyAccumulator {
public:
    virtual ~MasterPropertyAccumulator();

public:
    void* Unk0x0060a0e0();
};

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x00660b18;

// FUNCTION: KNIGHTRIDER 0x005ff140
void* CDaviNiCorona::Unk0x005ff140()
{
    return &g_unk0x00660b18;
}

extern CUnk0x0051e0a0 g_unk0x00668b28;

// FUNCTION: KNIGHTRIDER 0x0060a0e0
void* MasterPropertyAccumulator::Unk0x0060a0e0()
{
    return &g_unk0x00668b28;
}

// The destructors of these navigators are empty and put in place. Their constructors have no address: they are
// only here so that the compiler writes the virtual tables.

// VTABLE: KNIGHTRIDER 0x00615588
class CRaceMenuNavigateTo : public CRaceMenuNavigator {
public:
    CRaceMenuNavigateTo() { }
    virtual ~CRaceMenuNavigateTo() { }
};

// SYNTHETIC: KNIGHTRIDER 0x0051c0a0
// CRaceMenuNavigateTo::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0061557c
class CRaceMenuNavigateNext : public CRaceMenuNavigator {
public:
    CRaceMenuNavigateNext() { }
    virtual ~CRaceMenuNavigateNext() { }
};

// SYNTHETIC: KNIGHTRIDER 0x0051c0d0
// CRaceMenuNavigateNext::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00615570
class CRaceMenuNavigateBack : public CRaceMenuNavigator {
public:
    CRaceMenuNavigateBack() { }
    virtual ~CRaceMenuNavigateBack() { }
};

// SYNTHETIC: KNIGHTRIDER 0x0051c100
// CRaceMenuNavigateBack::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00616a88
class CAppMenuNavigateGame : public CRaceMenuNavigator {
public:
    CAppMenuNavigateGame() { }
    virtual ~CAppMenuNavigateGame() { }
};

// SYNTHETIC: KNIGHTRIDER 0x0053b470
// CAppMenuNavigateGame::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00616a7c
class CAppMenuNavigateExit : public CRaceMenuNavigator {
public:
    CAppMenuNavigateExit() { }
    virtual ~CAppMenuNavigateExit() { }
};

// SYNTHETIC: KNIGHTRIDER 0x0053b4a0
// CAppMenuNavigateExit::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00616a70
class CAppMenuNavigateIntro : public CRaceMenuNavigator {
public:
    CAppMenuNavigateIntro() { }
    virtual ~CAppMenuNavigateIntro() { }
};

// SYNTHETIC: KNIGHTRIDER 0x0053b4d0
// CAppMenuNavigateIntro::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00616a64
class CAppMenuNavigateNone : public CRaceMenuNavigator {
public:
    CAppMenuNavigateNone() { }
    virtual ~CAppMenuNavigateNone() { }
};

// SYNTHETIC: KNIGHTRIDER 0x0053b500
// CAppMenuNavigateNone::`scalar deleting destructor'

class CUnk0x0051d640 { // name guessed
public:
    void Unk0x0051d640(int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x0051d740
void CRaceMenuStateRequester::Unk0x0051d740(int p_unk)
{
    if (m_unk0x2c->m_unk0x175) {
        reinterpret_cast<CUnk0x0051d640*>(this)->Unk0x0051d640(p_unk);
    }
}

struct CUnkMember;

class CUnkRegistry {
public:
    void Unk0x0051c2f0(int p_kind, CUnkMember* p_member);
};

class CRaceMenuManager {
public:
    void Unk0x0051c000();
};

class CAppMenuNavigation : public CRaceMenuManager {
public:
    void Unk0x0053b3a0();
};

// The application's menu adds four more ways to the three of the race menu.
// FUNCTION: KNIGHTRIDER 0x0053b3a0
void CAppMenuNavigation::Unk0x0053b3a0()
{
    Unk0x0051c000();
    ((CUnkRegistry*) this)->Unk0x0051c2f0(3, (CUnkMember*) new CAppMenuNavigateGame);
    ((CUnkRegistry*) this)->Unk0x0051c2f0(4, (CUnkMember*) new CAppMenuNavigateExit);
    ((CUnkRegistry*) this)->Unk0x0051c2f0(6, (CUnkMember*) new CAppMenuNavigateIntro);
    ((CUnkRegistry*) this)->Unk0x0051c2f0(5, (CUnkMember*) new CAppMenuNavigateNone);
}

// Makes the three ways to move through the race menu and hands them to the manager.
// FUNCTION: KNIGHTRIDER 0x0051c000
void CRaceMenuManager::Unk0x0051c000()
{
    ((CUnkRegistry*) this)->Unk0x0051c2f0(0, (CUnkMember*) new CRaceMenuNavigateTo);
    ((CUnkRegistry*) this)->Unk0x0051c2f0(1, (CUnkMember*) new CRaceMenuNavigateNext);
    ((CUnkRegistry*) this)->Unk0x0051c2f0(2, (CUnkMember*) new CRaceMenuNavigateBack);
}
