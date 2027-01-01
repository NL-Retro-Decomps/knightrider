// What the mission compiler gathers from a level: the objects that the commands of a script work on. The names of the
// game's classes are those of its RTTI; the other names are ours.

#include "davi_rc_ptr.h"

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

struct IniSection;
struct CUnkAttachedPtr;
class CDaviGameState;
class NiNode;
class CFixedProperty;

// The rows here grow by calls, so only the declarations of davi_array.h.
template <class T>
class DaviArray {
public:
    void Reserve(int p_capacity);        // 0x0043c220
    int NextCapacity(int p_needed) const; // 0x0052ef10
};

// The linker kept one copy constructor for all counted pointers.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    CDaviGameState* m_object;
};

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050

    NiNode* m_object;
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940

    CFixedProperty* m_object;
};

class CUnkTarget0x0043b770;
class CDaviGameObject;

template <class T>
class CDaviObjectPtr {
public:
    ~CDaviObjectPtr();                        // 0x0043b680
    CDaviObjectPtr<T>& operator=(T* p_object); // 0x0043b770
};

class CLeaf0x004a8580 {
public:
    int Unk0x004a8580(); // leaf_getters_100d.cpp: the object of a reference
};

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60(); // leaf_getters_100d.cpp: how many use it
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp
};

struct CUnkHeldObject {
    virtual void Delete(int p_flags);
};

struct CUnkMadeProperty {
    CUnkHeldObject* Object() const { return m_object; }

    int m_unk0x00[2];
    CUnkHeldObject* m_object; // 0x08
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    CUnkMadeProperty* Property()
    {
        reinterpret_cast<CDaviObjectWithRefProp*>(this)->Unk0x004da6b0();
        return m_property;
    }

    CUnkMadeProperty* m_property; // 0x04
};

class CDaviGameObjectSPOSimWait : public CDaviGameObject {};
class CMovieCameraTrigger : public CDaviGameObject {};
class CAppGameObjectDedicated : public CDaviGameObject {};
class CGOSoundTrigger : public CDaviGameObject {};

class CVehicle {
public:
    virtual ~CVehicle();
};
class CKittVehicle : public CVehicle {};

class CVehicleDriver {
public:
    virtual ~CVehicleDriver();
};

// A pointer to an object through its reference.
template <class T>
struct CUnkObjectRef {
    T* Object() const { return reinterpret_cast<T*>(m_property->m_object); }
    T* GetByCall() { return reinterpret_cast<T*>(reinterpret_cast<CLeaf0x004a8580*>(this)->Unk0x004a8580()); }
    CDaviObjectPtr<CUnkTarget0x0043b770>& Target() { return *reinterpret_cast<CDaviObjectPtr<CUnkTarget0x0043b770>*>(this); }

    CUnkMadeProperty* m_property; // 0x00
};

class CHumanVehicleDriver : public CVehicleDriver {
public:
    char m_unk0x04[0xdc - 0x04];
    CUnkObjectRef<CVehicle> m_vehicle; // 0xdc: LIKELY such a reference, the object is at 0x08 of what it points to
};

// The reference that is added to a row: CUnkNewRef of level_object_attaching.cpp. LIKELY a CDaviObjectPtr in the original. Its
// end is in place for the first three rows and a call for the last.
struct CUnkNewRef : public CDaviRCPtr<NiNode> {
    CUnkNewRef(CUnkMadeProperty* p_property) : CDaviRCPtr<NiNode>(reinterpret_cast<NiNode*>(p_property)) {}
    ~CUnkNewRef()
    {
        if (m_object) {
            CUnkHeldObject* object = reinterpret_cast<CUnkMadeProperty*>(m_object)->Object();
            if (object) {
                if (reinterpret_cast<CLeaf0x00401c60*>(object)->Unk0x00401c60() == 1) {
                    object->Delete(1);
                }
            }
        }
        reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(this)->CDaviRCPtr<CFixedProperty>::~CDaviRCPtr();
    }
};

struct CUnkNewRefByCall : public CDaviRCPtr<NiNode> {
    CUnkNewRefByCall(CUnkMadeProperty* p_property) : CDaviRCPtr<NiNode>(reinterpret_cast<NiNode*>(p_property)) {}
    ~CUnkNewRefByCall()
    {
        reinterpret_cast<CDaviObjectPtr<CDaviGameObject>*>(this)->CDaviObjectPtr<CDaviGameObject>::~CDaviObjectPtr();
    }
};

struct CUnkAttachedRow {
    void Add(const CDaviRCPtr<NiNode>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CUnkAttachedPtr>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        m_count++;
    }

    void** m_items; // 0x00
    int m_count;
    int m_capacity;
};

// The level: CDaviGameLevel of game_level_constructor.cpp.
struct CUnkTargetLevel {
    int m_unk0x00[2];
    CUnkObjectRef<CDaviGameObject>* m_objects; // 0x08
    unsigned int m_count;                      // 0x0c
    char m_unk0x10[0x8c - 0x10];
    CUnkObjectRef<CVehicleDriver>* m_driver; // 0x8c
};

// The same as in mission_compiler_reset.cpp, which empties it. It is the CAppMissionCompiler: the table of that class (0x0060fb4c)
// has 0x00437660, which empties it, as its third function. That file has the rows with the types of what destroys their items
// (CUnkAttachedPtr, and CUnkPartRow for 0x94 and 0xa0), and an int at 0x78.
class CUnkMissionGathered {
public:
    void Unk0x00437760(CUnkTargetLevel* p_level);

    char m_unk0x00[0x78];
    CUnkTargetLevel* m_unk0x78;                   // 0x78: the level
    CUnkAttachedRow m_unk0x7c;                    // 0x7c: LIKELY what waits for the physics, from the class name
    CUnkObjectRef<CHumanVehicleDriver> m_unk0x88; // 0x88: the player
    CUnkObjectRef<CVehicle> m_unk0x8c;            // 0x8c: the vehicle of the player
    CUnkObjectRef<CKittVehicle> m_unk0x90;        // 0x90: the same when it is KITT
    CUnkAttachedRow m_unk0x94;                    // 0x94: the triggers of movie cameras
    CUnkAttachedRow m_unk0xa0;                    // 0xa0: the dedicated objects
    CUnkAttachedRow m_unk0xac;                    // 0xac: the triggers of sounds
};

// The local for the row of objects was found by trying: without it all registers in the loop differ.
// Does not match yet: only the registers that lead to the vehicle of the player (0x00437a6b) are one further here.
// FUNCTION: KNIGHTRIDER 0x00437760
void CUnkMissionGathered::Unk0x00437760(CUnkTargetLevel* p_level)
{
    m_unk0x78 = p_level;
    if (p_level) {
        for (unsigned int i = 0; i < m_unk0x78->m_count; i++) {
            CUnkObjectRef<CDaviGameObject>* objects = m_unk0x78->m_objects;
            CDaviGameObject* object = objects[i].GetByCall();
            CDaviGameObjectSPOSimWait* waiting = dynamic_cast<CDaviGameObjectSPOSimWait*>(object);
            CMovieCameraTrigger* camera = dynamic_cast<CMovieCameraTrigger*>(object);
            CAppGameObjectDedicated* dedicated = dynamic_cast<CAppGameObjectDedicated*>(object);
            CGOSoundTrigger* sound = dynamic_cast<CGOSoundTrigger*>(object);
            if (waiting) {
                m_unk0x7c.Add(CUnkNewRef(waiting->Property()));
            }
            else if (camera) {
                m_unk0x94.Add(CUnkNewRef(camera->Property()));
            }
            else if (dedicated) {
                m_unk0xa0.Add(CUnkNewRef(dedicated->Property()));
            }
            else if (sound) {
                m_unk0xac.Add(CUnkNewRefByCall(sound->Property()));
            }
        }
        m_unk0x88.Target() =
            reinterpret_cast<CUnkTarget0x0043b770*>(dynamic_cast<CHumanVehicleDriver*>(m_unk0x78->m_driver->GetByCall()));
        m_unk0x8c.Target() = reinterpret_cast<CUnkTarget0x0043b770*>(m_unk0x88.Object()->m_vehicle.Object());
        m_unk0x90.Target() = reinterpret_cast<CUnkTarget0x0043b770*>(dynamic_cast<CKittVehicle*>(m_unk0x8c.GetByCall()));
    }
}
