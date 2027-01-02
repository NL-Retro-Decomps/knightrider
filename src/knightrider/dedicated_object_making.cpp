// Making a dedicated object from its settings, with the particles, the corona, the animation, the lantern, the water,
// the trigger and the controller that the settings ask for. The names of the CDavi, CApp, CGO and CParticle classes and
// CFixedProperty are the game's (from its RTTI and its templates); the other names are ours. CDaviGameState is the game's
// too, but of another class than the one that has it here: corona_object.h explains it.

#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

// GLOBAL: KNIGHTRIDER 0x0063b5b0
// ??_R0?AVCDaviGameObjectCoronaType@@@8

// GLOBAL: KNIGHTRIDER 0x0063b570
// ??_R0?AVCDaviGameObjectCorona@@@8

// GLOBAL: KNIGHTRIDER 0x006435b0
// ??_R0?AVCGOTimeControllerAnimationType@@@8

// GLOBAL: KNIGHTRIDER 0x00643580
// ??_R0?AVCGOTimeControllerAnimation@@@8

// GLOBAL: KNIGHTRIDER 0x00643558
// ??_R0?AVCGOLanternType@@@8

// GLOBAL: KNIGHTRIDER 0x00643530
// ??_R0?AVCDaviGameObjectWaterType@@@8

// GLOBAL: KNIGHTRIDER 0x00643508
// ??_R0?AVCDaviGameObjectWater@@@8

// GLOBAL: KNIGHTRIDER 0x00634bc8
// ??_R0?AVCDaviGameObjectTriggerType@@@8

// GLOBAL: KNIGHTRIDER 0x00634cb0
// ??_R0?AVCDaviGameObjectTrigger@@@8

// GLOBAL: KNIGHTRIDER 0x00635f20
// ??_R0?AVCGOControllerType@@@8

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node

struct CUnkTickEvent;
void Unk0x005290f0(int p_unk, CUnkTickEvent* p_event); // sibling_shapes.cpp

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

class CDaviGameState;

// The node of the scene that the object is made for. The linker kept one copy of equal copy constructors, the one of
// game_state_tree.cpp: it is declared here.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340
    ~CDaviRCPtr();

    CDaviGameState* operator->() const { return m_object; }
    CDaviGameState* Get() const { return m_object; }

    CDaviGameState* m_object; // 0x00
};

class CDaviGameState {
public:
    virtual ~CDaviGameState();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void Update(float p_time, int p_unk); // vtable+0x60
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9c();
    virtual CDaviRCPtr<CDaviGameState> Detach(CDaviGameState* p_child); // vtable+0xa0: name guessed, LIKELY gives the child back

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    CDaviGameState* m_parent; // 0x18
    char m_unk0x1c[0xe4 - 0x1c];
    CDaviGameState** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_childCount; // 0xec
};

inline CDaviRCPtr<CDaviGameState>::~CDaviRCPtr()
{
    if (m_object) {
        m_object->Release();
    }
}

class CDaviObjectRefProp;
class CDaviGameObject;
class CFixedProperty;
class CUnkMarked;

template <class T>
class CDaviObjectPtr;

// The release that the linker kept for all of these pointers (ini_file_system.cpp).
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940

    CFixedProperty* m_object; // 0x00
};

// What the look-up of the referred object gives.
template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr(); // 0x0043b680

    CDaviRCPtr<CDaviGameState> m_ref; // 0x00
};

// An object that can be referred to. It holds one reference to its own CDaviObjectRefProp (object_ref_prop.cpp).
class CDaviObjectWithRefProp {
public:
    virtual void Unk0x00(int p_count); // vtable+0x00: the deleting destructor

    void Unk0x004da6b0();                           // ref_prop_on_demand.cpp: makes m_prop when there is none
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp

    CDaviObjectRefProp* Prop()
    {
        Unk0x004da6b0();
        return m_prop;
    }

    CDaviObjectRefProp* m_prop; // 0x04
};

// What stands for the object in the pointers to it.
class CDaviObjectRefProp {
public:
    virtual ~CDaviObjectRefProp();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs;                       // 0x04
    CDaviObjectWithRefProp* m_object; // 0x08
};

// 0x004da710 is declared with another return type in object_ref_prop.cpp. Here the result is released by 0x0043b680,
// the destructor of a CDaviObjectPtr, so the call goes through a pointer to a member with that return type.
typedef CDaviObjectPtr<CDaviGameObject> (CDaviObjectWithRefProp::*CUnkGetRef)();

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

class CUnk0x0052ee70 {
public:
    int Unk0x0052ee70(); // leaf_getters.cpp: the object of the pointer
};

struct CUnkNodeOwner;

class CUnk0x004b7660 {
public:
    void Unk0x004b7660(CUnkNodeOwner* p_owner); // list_member_owner.cpp
};

class CUnk0x004a6b10 {
public:
    CUnk0x004a6b10(void* p_object) : m_object(p_object) {}

    void* m_object;
};

class CUnkSetMember {
public:
    void Unk0x004b7630(CUnk0x004a6b10 p_next); // kind_and_state_steps.cpp
};

// A counted pointer to what stands for an object, for as long as a part is set. The original makes the copy with a call
// or in place, and releases it with a call of its destructor or of CDaviRC::Release: every combination occurs.
struct CUnkCopiedRef {
    CUnkCopiedRef(const CDaviRCPtr<CDaviGameState>& p_ref)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(p_ref);
    }

    CDaviRC* m_object;
};

struct CUnkCountedRef {
    CUnkCountedRef(const CDaviRCPtr<CDaviGameState>& p_ref) : m_object(reinterpret_cast<CDaviRC*>(p_ref.Get()))
    {
        if (m_object) {
            m_object->AddRef();
        }
    }

    CDaviRC* m_object;
};

template <class Ref>
struct CUnkDestroyedRef : public Ref {
    CUnkDestroyedRef(const CDaviRCPtr<CDaviGameState>& p_ref) : Ref(p_ref) {}
    ~CUnkDestroyedRef() { reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(this)->~CDaviRCPtr<CFixedProperty>(); }
};

template <class Ref>
struct CUnkReleasedRef : public Ref {
    CUnkReleasedRef(const CDaviRCPtr<CDaviGameState>& p_ref) : Ref(p_ref) {}
    ~CUnkReleasedRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }
};

// The pointer to a part of the object: it empties when the part goes. Which of the four combinations above a member
// has was read from the calls in 0x005282a0.
template <class Found>
class CUnkPartPtr {
public:
    __forceinline void Set(CDaviObjectWithRefProp* p_object)
    {
        if (!p_object) {
            if (m_ref) {
                reinterpret_cast<CDaviRC*>(m_ref)->Release();
            }
            m_ref = 0;
        }
        else {
            Found found((p_object->*reinterpret_cast<CUnkGetRef>(&CDaviObjectWithRefProp::Unk0x004da710))().m_ref);
            reinterpret_cast<CUnk0x004c5b50*>(this)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(found.m_object));
        }
    }

    CDaviObjectWithRefProp* Get() const { return !m_ref ? 0 : m_ref->m_object; }
    CDaviObjectWithRefProp* operator->() const { return m_ref->m_object; }

    void Attach(CDaviGameObject* p_object)
    {
        reinterpret_cast<CUnk0x004b7660*>(m_ref->m_object)->Unk0x004b7660(reinterpret_cast<CUnkNodeOwner*>(p_object));
    }
    void Follow(CDaviGameObject* p_object)
    {
        // The same object as above, here with a call.
        reinterpret_cast<CUnkSetMember*>(reinterpret_cast<CUnk0x0052ee70*>(this)->Unk0x0052ee70())
            ->Unk0x004b7630(p_object);
    }

    CDaviObjectRefProp* m_ref; // 0x00
};

// As in row_growth_and_walks.cpp. Its end deletes the object when only the object itself and this pointer still refer to
// it.
struct CUnkAttachedPtr {
    CUnkAttachedPtr(CDaviObjectWithRefProp* p_object)
    {
        if (!p_object) {
            m_object = 0;
        }
        else {
            m_object = p_object->Prop();
            if (m_object) {
                m_object->AddRef();
            }
        }
    }
    CUnkAttachedPtr(const CUnkAttachedPtr& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkAttachedPtr()
    {
        if (m_object) {
            CDaviObjectWithRefProp* object = m_object->m_object;
            if (object) {
                if (object->m_prop) {
                    if (object->m_prop->m_refs - 1 == 1) {
                        object->Unk0x00(object->m_prop->m_refs - 1);
                    }
                }
            }
        }
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviObjectRefProp* m_object; // 0x00
};

// The objects of a type: a growing row that the original puts in place.
class CUnkAttachedRow {
public:
    __forceinline int NextCapacity() const
    {
        int extra = m_count > 1 ? m_count : 1;
        int capacity = m_count + extra;
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }
    __forceinline void Reserve(int p_capacity)
    {
        CUnkAttachedPtr* items = (CUnkAttachedPtr*) operator new(p_capacity * sizeof(CUnkAttachedPtr));
        CUnkAttachedPtr* to = items;
        CUnkAttachedPtr* end = m_items + m_count;
        for (CUnkAttachedPtr* from = m_items; from != end; from++) {
            new (to) CDaviRCPtr<CDaviGameState>(*reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(from));
            DestroyItem(from);
            to++;
        }
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }
    __forceinline void Add(const CUnkAttachedPtr& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity());
        }
        new (m_items + m_count) CUnkAttachedPtr(p_item);
        m_count++;
    }

    CUnkAttachedPtr* m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

class CUnkHullPartRow {
public:
    int Unk0x0048f0b0(CDaviGameState* p_node); // shape_data_collecting.cpp
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: a path
};

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp
};

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // level_object_adding.cpp

    void* Type(const DaviString& p_name) { return reinterpret_cast<CUnk0x004b5270*>(this)->Unk0x004b5270(p_name); }
};

class CUnk0x00529090 {
public:
    void Unk0x00529090(CDaviRCPtr<CDaviRC> p_object); // counted_setters.cpp
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

class CUnkExtraDataHolder {
public:
    void Unk0x004b7c90(bool p_attached); // leaf_methods_three.cpp
};

class CUnkCollisionPart {
public:
    bool Unk0x004bc650(); // maker_factory_methods.cpp
};

// It starts with its table: 0x004bb4b0 deletes it through that (deleting_destructors3.cpp).
struct CUnkPhysicsBody {
    void* m_table; // 0x00
    void (*m_onTick)(int p_unk, CUnkTickEvent* p_event); // 0x04: name guessed
};

// SIZE 0x18
class CDaviGameObjectPhysics {
public:
    CDaviGameObjectPhysics(); // deleting_destructors3.cpp

    virtual void V00();
    virtual void V04();
    virtual void Read(CDaviGameObject* p_object, CDaviIniFile* p_file, CUnkLevelObjects* p_level,
                      CUnk0x004844c0* p_application, int p_unk); // vtable+0x08

    bool Unk0x004bc650() { return reinterpret_cast<CUnkCollisionPart*>(this)->Unk0x004bc650(); }

    char m_unk0x04[0x14 - 0x04];
    CUnkPhysicsBody* m_body; // 0x14
};

// SIZE 0x14
class CDaviSoundProperty {
public:
    CDaviSoundProperty(); // counted_deleting_destructors.cpp

    virtual ~CDaviSoundProperty();
    virtual void Read(CDaviIniFile* p_file); // vtable+0x04

    void AddRef() { m_refs++; }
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

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
};

// What a lantern type gives.
class CUnkLantern {
public:
    virtual ~CUnkLantern();

    void AddRef() { m_refs++; }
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

    int m_refs; // 0x04
};

struct CUnkSoundHandle {
    CUnkSoundHandle() {}
    CUnkSoundHandle(const CUnkSoundHandle& p_other) : m_sound(p_other.m_sound) {}

    void* m_sound;
};

class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value); // table_lookups.cpp

    void* m_value;
};

class CUnk0x004d2870 {
public:
    CUnkSoundHandle Unk0x004d2ba0(const DaviString& p_name, void* p_owner, int p_unk); // sound_settings.cpp

    char m_unk0x00[0x38];
    bool m_hasSound; // 0x38
};

extern CUnk0x004d2870* g_unk0x0065b5f4; // small_calls.cpp: the sounds

// 0x0052a080 reads these values from the settings with the names given here.
class CUnkLampState {
public:
    bool m_removePhysics; // 0x00: "RemovePhysicsObject"
    bool m_ignoreNoFade;  // 0x01: "IgnoreNoFade"
    float m_maxTime;      // 0x04: "MaxSimulationTime"
    float m_maxSinceHit;  // 0x08: "MaxTimeSinceFirstCollision"
    float m_delay;        // 0x0c: "DelayBeforeFade"
    float m_fadeTime;     // 0x10: "FadeTime"
    float m_mass;         // 0x14: "Mass"
};

// Which of the values of a CUnkLampState were set. 0x0052a080 sets a bit for each, in their order: 1 for the first, 0x40
// for the mass.
class CUnk0x0052a030 {
public:
    int Has(int p_bit) const { return m_flags & p_bit; }

    int m_flags; // 0x00
};

class CDaviGameObject : public CDaviObjectWithRefProp {
public:
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual bool V3c();
    virtual bool V40();

    CDaviGameState* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x08[0x94 - 0x08];
    bool m_hasNode;         // 0x94
    CDaviGameState* m_node; // 0x98
    char m_unk0x9c[0xc4 - 0x9c];
};

class CParticleSystem : public CDaviGameObject {};
class CDaviGameObjectCorona : public CDaviGameObject {};
class CDaviGameObjectWater : public CDaviGameObject {};
class CDaviGameObjectTrigger : public CDaviGameObject {};

class CGOTimeControllerAnimation : public CDaviGameObject {
public:
    char m_unk0xc4[0xd2 - 0xc4];
    bool m_updateAlways; // 0xd2: "UpdateAlways" (0x0052d510)
};

class CAppGameObjectDedicated : public CDaviGameObject {
public:
    void Unk0x004b7b40(bool p_value); // small_defaults.cpp

    CDaviGameObjectPhysics* m_physics;      // 0xc4
    CDaviRCPtr<CDaviSoundProperty> m_sound; // 0xc8
    int m_material;                         // 0xcc: "MaterialType"
    char m_unk0xd0[0xd4 - 0xd0];
    CUnkLampState m_state;   // 0xd4
    CUnk0x0052a030 m_given;  // 0xec
    int m_soundIndex;        // 0xf0
    CUnkPartPtr<CUnkDestroyedRef<CUnkCopiedRef> > m_particles; // 0xf4
    CUnkPartPtr<CUnkDestroyedRef<CUnkCountedRef> > m_water;    // 0xf8
    CUnkPartPtr<CUnkReleasedRef<CUnkCountedRef> > m_trigger;   // 0xfc
    CUnkPartPtr<CUnkReleasedRef<CUnkCopiedRef> > m_animation;  // 0x100
    CUnkPartPtr<CUnkReleasedRef<CUnkCopiedRef> > m_corona;     // 0x104
    CDaviRCPtr<CUnkLantern> m_lantern;                         // 0x108
    bool m_obstacle;                                           // 0x10c: "AIObstacle"
    char m_unk0x10d[0x11d - 0x10d];
    bool m_collisionTrigger; // 0x11d: "CollisionTrigger"
    bool m_fades;            // 0x11e: name guessed, not "NoFade"
};

// The type of an object: its first function makes one.
class CDaviGameObjectType {
public:
    virtual CDaviGameObject* Make(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, CUnkLevelObjects* p_level,
                                  CUnk0x004844c0* p_application); // vtable+0x00
};

class CParticleSystemType : public CDaviGameObjectType {};
class CGOTimeControllerAnimationType : public CDaviGameObjectType {};
class CDaviGameObjectWaterType : public CDaviGameObjectType {};
class CDaviGameObjectTriggerType : public CDaviGameObjectType {};
class CDaviGameObjectCoronaType : public CDaviGameObjectType {};

class CUnkStateMaker {
public:
    void* Unk0x004bded0(CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second,
                        int p_third); // state_maker_forward.cpp
};

class CUnkLanternOwner;

class CGOLanternType : public CDaviGameObjectType {
public:
    CDaviRC* Unk0x0052cd00(CDaviRCPtr<CUnkLanternOwner> p_owner, CDaviIniFile* p_settings, int p_unk0x0c,
                           int p_unk0x10); // lantern_loading.cpp
};

// 0x0052cd00 with the type that the copy of the pointer has in our symbols.
typedef CDaviRC* (CGOLanternType::*CUnkMakeLantern)(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_settings,
                                                    int p_unk0x0c, int p_unk0x10);

class CGOControllerType : public CDaviGameObjectType {
public:
    CDaviObjectWithRefProp* Unk0x0052dc40(CUnkLevelObjects* p_level, void* p_unk, CDaviGameObject* p_object,
                                          CDaviIniFile* p_file); // controller_factory.cpp
};

class CUnk0x004bdeb0 {
public:
    void* Unk0x004bdeb0(int p_unk); // small_methods.cpp: makes the object with this name
};

class CUnkLampReader {
public:
    bool Unk0x0052a640(int p_unk);                                                       // leaf_methods_three.cpp
    void Unk0x0052a5e0(int p_unk, CUnkLampState* p_state, CUnk0x0052a030* p_extra); // leaf_methods_three.cpp
};

class CAppGameObjectDedicatedType {
public:
    // vtable+0x00 (table 0x00615fb0): what CDaviGameObjectType has as Make.
    CDaviGameObject* Unk0x005282a0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, CUnkLevelObjects* p_level,
                                   CUnk0x004844c0* p_application);

    int Number() const { return m_number; }

    char m_unk0x00[0x0c];
    int m_number; // 0x0c
    char m_unk0x10[0x44 - 0x10];
    CDaviRCPtr<CDaviRC> m_data; // 0x44
    CUnkAttachedRow m_objects;  // 0x48
    CUnkHullPartRow m_parts;    // 0x54
};

static inline int AddressOfName(const DaviString& p_name)
{
    return reinterpret_cast<int>(&p_name);
}

static inline const char* NodeName(CDaviGameState* p_node)
{
    return reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(p_node)->Unk0x004820c0());
}

static inline CDaviSettingCategory* Section(CDaviIniFile* p_file, const char* p_name)
{
    return reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210(p_name);
}

static inline IniSection* Lines(CDaviIniFile* p_file, const char* p_name)
{
    return reinterpret_cast<IniSection*>(Section(p_file, p_name));
}

static inline void Place(CAppGameObjectDedicated* p_object, CDaviGameState* p_node, int p_unk)
{
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(p_object)->Unk0x004b7820(p_node, p_unk);
}

// The state's node is taken out of the scene when the settings of its name say so (0x0052a640), and nothing is made.
// Otherwise the settings come from the file that "IniFile" names, or from p_file when that is "None". A file that is not
// there does not lead to p_file: 0x004daca0 gives an empty one for it.
// The original calls the deleting destructor of the row's items at 0x00528f10. The depth for that was found by trying.
// Does not match yet: the loop over the children tests the child in memory, and the original loads it first. With the
// child in a variable that loop is the same as in the original, but the release after the first Detach (0x005282f4) is
// not: the original keeps the object in ecx, and the compiler then loads it into eax and copies it.
#pragma inline_depth(3)
// FUNCTION: KNIGHTRIDER 0x005282a0
CDaviGameObject* CAppGameObjectDedicatedType::Unk0x005282a0(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, CUnkLevelObjects* p_level, CUnk0x004844c0* p_application)
{
    if (reinterpret_cast<CUnkLampReader*>(this)->Unk0x0052a640(AddressOfName(NodeName(p_state.Get())))) {
        if (p_state->m_parent) {
            p_state->m_parent->Detach(p_state.Get());
        }
        return 0;
    }
    bool shown = true; // name guessed: whether the node goes to m_parts at the end
    DaviString unused; // the original makes this text and never uses it
    DaviString name = Lines(p_file, "General")->ReadString("Name", "NoName");
    if (!_strcmpi(name.Text(), "NoName")) {
        name = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.Get()).Text(), Number());
    }
    IniSection* settings = Lines(p_file, "general");
    DaviString fileName = settings->ReadString("IniFile", "None");
    CDaviIniFile* opened = 0;
    if (_strcmpi(fileName.Text(), "None")) {
        DaviString path = p_application->Unk0x004844c0(fileName, "Ini");
        opened = CDaviIniFileSystem::Default()->Open(path);
        // The result is not used, and the original does this before it tests the pointer.
        Section(opened, "general");
    }
    CDaviIniFile* file = opened ? opened : p_file;
    IniSection* general = Lines(file, "general");
    IniSection* physics = Lines(file, "Physics");
    CAppGameObjectDedicated* object = dynamic_cast<CAppGameObjectDedicated*>(static_cast<CDaviGameObject*>(
        reinterpret_cast<CUnk0x004bdeb0*>(this)->Unk0x004bdeb0(AddressOfName(name))));
    reinterpret_cast<CUnkLampReader*>(this)->Unk0x0052a5e0(
        AddressOfName(NodeName(p_state.Get())), &object->m_state, &object->m_given);
    if (object->m_given.Has(0x40)) {
        DaviString mass = DaviString::Format("%f", object->m_state.m_mass);
        reinterpret_cast<IniEntry*>(
            reinterpret_cast<CDaviSettingCategory*>(physics)->Unk0x004dca10("Mass", mass.Text()))
            ->SetValue(mass);
    }
    // The original reads these two, and "Breakable" below, without using them.
    general->GetBool("PoliceBlockade", false);
    general->GetBool("CheckPoint", false);
    if (general->GetBool("UpdateChunkPosition", false) == true) {
        Place(object, p_state.Get(), 1);
    }
    else {
        Place(object, p_state.Get(), 2);
    }
    object->m_obstacle = general->GetBool("AIObstacle", false);
    object->m_material = general->GetInt("MaterialType", 0);
    object->m_collisionTrigger = general->GetBool("CollisionTrigger", false);
    if (general->GetBool("Physics", false)) {
        object->m_physics = new CDaviGameObjectPhysics;
        object->m_physics->Read(object, file, p_level, p_application, 0);
    }
    if (object->m_physics) {
        // With "IgnoreNoFade" on, "NoFade" is not read.
        if (object->m_given.Has(2) && object->m_state.m_ignoreNoFade) {
            object->m_fades = true;
        }
        else {
            object->m_fades = !physics->GetBool("NoFade", false);
        }
        object->Unk0x004b7b40(!object->m_physics->Unk0x004bc650());
        if (!object->m_physics->Unk0x004bc650()) {
            Place(object, p_state.Get(), 1);
        }
    }
    if (g_unk0x0065b5f4->m_hasSound) {
        if (file->FindSection("Sound")) {
            object->m_sound = new CDaviSoundProperty;
            object->m_sound->Read(file);
        }
        IniSection* trigger = file->FindSection("SoundTrigger");
        if (trigger) {
            DaviString type = trigger->GetString("SoundType", "");
            if (type.Length()) {
                CUnk0x004d2870* system = g_unk0x0065b5f4;
                object->m_soundIndex =
                    reinterpret_cast<int>(system->Unk0x004d2ba0(type, CUnk0x004cbf90(0).m_value, 0).m_sound);
            }
        }
    }
    if (general->GetBool("Particles", false)) {
        CParticleSystemType* type =
            dynamic_cast<CParticleSystemType*>(static_cast<CDaviGameObjectType*>(p_level->Type("ParticleSystem")));
        object->m_particles.Set(dynamic_cast<CParticleSystem*>(type->Make(p_state, file, p_level, p_application)));
        object->m_particles.Attach(object);
        object->m_particles.Follow(object);
        p_level->Unk0x004b5560(object->m_particles.Get());
    }
    if (general->GetBool("Coronas", false)) {
        CDaviGameObjectCoronaType* type =
            dynamic_cast<CDaviGameObjectCoronaType*>(static_cast<CDaviGameObjectType*>(p_level->Type("Corona")));
        object->m_corona.Set(dynamic_cast<CDaviGameObjectCorona*>(
            static_cast<CDaviGameObject*>(reinterpret_cast<CUnkStateMaker*>(type)->Unk0x004bded0(
                p_state, reinterpret_cast<int>(file), reinterpret_cast<int>(p_level),
                reinterpret_cast<int>(p_application)))));
        p_level->Unk0x004b5560(object->m_corona.Get());
    }
    if (general->GetBool("TimeAnimation", false) || general->GetBool("Animation", false)) {
        shown = false;
        CDaviGameObjectType* found = static_cast<CDaviGameObjectType*>(p_level->Type("GOTimeControllerAnimation"));
        CGOTimeControllerAnimationType* type = dynamic_cast<CGOTimeControllerAnimationType*>(found);
        object->m_animation.Set(
            dynamic_cast<CGOTimeControllerAnimation*>(type->Make(p_state, file, p_level, p_application)));
        if (!static_cast<CGOTimeControllerAnimation*>(object->m_animation.operator->())->m_updateAlways) {
            object->m_animation.Attach(object);
        }
        object->m_animation.Follow(object);
        p_level->Unk0x004b5560(object->m_animation.Get());
    }
    if (general->GetBool("Lantern", false)) {
        CGOLanternType* type =
            dynamic_cast<CGOLanternType*>(static_cast<CDaviGameObjectType*>(p_level->Type("Lantern")));
        object->m_lantern = reinterpret_cast<CUnkLantern*>(
            (type->*reinterpret_cast<CUnkMakeLantern>(&CGOLanternType::Unk0x0052cd00))(
                p_state, file, reinterpret_cast<int>(p_level), reinterpret_cast<int>(p_application)));
    }
    if (general->GetBool("Water", false)) {
        shown = false;
        CDaviGameObjectWaterType* type =
            dynamic_cast<CDaviGameObjectWaterType*>(static_cast<CDaviGameObjectType*>(p_level->Type("Water")));
        object->m_water.Set(dynamic_cast<CDaviGameObjectWater*>(type->Make(p_state, file, p_level, p_application)));
        object->m_water.Attach(object);
        object->m_water.Follow(object);
        p_level->Unk0x004b5560(object->m_water.Get());
    }
    if (general->GetBool("Trigger", false)) {
        CDaviGameObjectTriggerType* type =
            dynamic_cast<CDaviGameObjectTriggerType*>(static_cast<CDaviGameObjectType*>(p_level->Type("Trigger")));
        CDaviGameObject* made = type->Make(p_state, file, p_level, p_application);
        object->m_trigger.Set(dynamic_cast<CDaviGameObjectTrigger*>(made));
        reinterpret_cast<CUnk0x00529090*>(reinterpret_cast<CUnk0x0052ee70*>(&object->m_trigger)->Unk0x0052ee70())
            ->Unk0x00529090(m_data);
        object->m_trigger.Attach(object);
        object->m_trigger.Follow(object);
        p_level->Unk0x004b5560(object->m_trigger.Get());
    }
    general->GetBool("Breakable", false);
    if (physics->GetBool("RemoveGraphics", false)) {
        p_state->Update(-1.0f, 1);
        for (unsigned int i = 0; i < p_state->m_childCount; i++) {
            CDaviGameState* child = p_state->m_children[i];
            if (child) {
                p_state->Detach(child);
            }
        }
    }
    if (object->Node()) {
        reinterpret_cast<CUnkExtraDataHolder*>(object)->Unk0x004b7c90(true);
    }
    if (object->m_physics) {
        object->m_physics->m_body->m_onTick = &Unk0x005290f0;
    }
    object->Unk0x004b7b40(object->V3c());
    if (object->V40()) {
        m_objects.Add(CUnkAttachedPtr(object));
    }
    CDaviGameState* node = object->Node();
    if (node && shown) {
        m_parts.Unk0x0048f0b0(node);
    }
    if (general->GetBool("Controller", false)) {
        IniSection* controller = Lines(file, "Controller");
        DaviString typeName = controller->ReadString("Type", "NoType");
        CGOControllerType* type =
            dynamic_cast<CGOControllerType*>(static_cast<CDaviGameObjectType*>(p_level->Type(typeName)));
        if (type) {
            type->Unk0x0052dc40(p_level, p_application, object, file);
        }
    }
    return object;
}
