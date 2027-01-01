// What a level does in each step: it tells its objects, and takes the objects out that want to go. The names are ours;
// the function is in the table of CDaviGameLevel (0x00612cc8).

class NiNode;
class CFixedProperty;

// The counted pointer of davi_rc_ptr.h; its release is a call here (0x0043b940).
template <class T>
class CDaviRCPtr;

struct CUnkAttached;

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    CUnkAttached* m_object;
};

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60(); // leaf_getters_100d.cpp: how many use it
};

class CUnkHolder {
public:
    virtual void V00(int p_count);
};

struct CUnkAttached {
    int m_unk0x00;
    int m_refs; // 0x04
    CUnkHolder* m_holder;
};

// A reference to an object of the level; the last one but one deletes the object.
struct CUnkAttachedPtr {
    CUnkAttachedPtr(CUnkAttached* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    ~CUnkAttachedPtr()
    {
        if (m_object) {
            CUnkHolder* holder = m_object->m_holder;
            if (holder) {
                int uses = reinterpret_cast<CLeaf0x00401c60*>(holder)->Unk0x00401c60();
                if (uses == 1) {
                    holder->V00(uses);
                }
            }
        }
        reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(this)->~CDaviRCPtr<CFixedProperty>();
    }

    CUnkAttached* m_object; // 0x00
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp
    CUnkAttached* Prop()
    {
        Unk0x004da6b0();
        return m_prop;
    }

    int m_unk0x00;
    CUnkAttached* m_prop; // 0x04
};

class CUnkPhysicsClock {
public:
    void Unk0x004d13e0(float p_time); // mission_state_steps.cpp
};

struct CUnkHolderRef;

class CUnkObjectKeeper {
public:
    void Unk0x004b5710(const CUnkHolderRef& p_object); // level_object_removal.cpp
    void Unk0x004b4a30();                              // kept_row_compacting.cpp
};

class CUnkGameLevelBase;

// The times of a step, and the level that it is for.
struct CUnkStepEvent {
    float Time() const { return m_time; }
    float Delta() const { return m_delta; }

    float m_time;               // 0x00
    float m_delta;              // 0x04
    int m_unk0x08;              // 0x08
    CUnkGameLevelBase* m_level; // 0x0c
    int m_unk0x10;              // 0x10
};

// The level's own copy of it.
struct CUnkKeptStep {
    CUnkKeptStep(float p_time, float p_delta, int p_unk0x08, CUnkGameLevelBase* p_level, int p_unk0x10)
        : m_time(p_time), m_delta(p_delta), m_unk0x08(p_unk0x08), m_level(p_level), m_unk0x10(p_unk0x10)
    {
    }

    float m_time;               // 0x00
    float m_delta;              // 0x04
    int m_unk0x08;              // 0x08
    CUnkGameLevelBase* m_level; // 0x0c
    int m_unk0x10;              // 0x10
};

// The type of an object, as far as it counts the steps of its objects. LIKELY CDaviGameObjectType of object_types.h, as
// CUnkLevelType below: game_object_constructor.cpp stores the type at the same place.
struct CUnkSteppedType {
    int m_unk0x00;
    int m_steps; // 0x04
};

class CUnkSteppedObject {
public:
    virtual void V00();
    virtual void V04(CUnkStepEvent* p_event);

    char m_unk0x04[0x6c - 0x04];
    CUnkSteppedType* m_type; // 0x6c
    char m_unk0x70[0xa4 - 0x70];
    bool m_dirty; // 0xa4
    char m_unk0xa5[3];
    int m_step;    // 0xa8
    bool m_listed; // 0xac
    char m_unk0xad[0xc1 - 0xad];
    bool m_unk0xc1; // 0xc1
};

struct CUnkSteppedNode {
    CUnkSteppedObject* m_object; // 0x00
    CUnkSteppedNode* m_next;     // 0x04
};

// A type of game objects, LIKELY CDaviGameObjectType of object_types.h: the row is the one that 0x004b5470 fills.
class CUnkLevelType {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10(CUnkStepEvent* p_event);

    char m_unk0x04[0x15 - 0x04];
    bool m_on; // 0x15
};

// The same object as CDaviGameLevel in game_level_constructor.cpp.
class CUnkGameLevelBase {
public:
    void Unk0x004b4ec0(int p_value);

    int m_unk0x00[3];
    int m_objectCount;     // 0x0c
    int m_unk0x10;         // 0x10
    int m_removed;         // 0x14
    CUnkLevelType** m_types; // 0x18
    int m_typeCount;       // 0x1c
    char m_unk0x20[0x30 - 0x20];
    CUnkSteppedNode* m_stepped; // 0x30
    int m_unk0x34[2];
    CDaviObjectWithRefProp** m_leaving; // 0x3c
    CUnkPhysicsClock* m_physics;        // 0x40
    int m_unk0x44;
    bool m_physicsOn; // 0x48
    char m_unk0x49[3];
    int m_step;           // 0x4c
    float m_time;         // 0x50
    CUnkKeptStep* m_last; // 0x54
};

// The argument is a CUnkStepEvent. Every object in the list is told at most once for each step. The row of objects is
// closed up when more than a third of it is gaps.
// FUNCTION: KNIGHTRIDER 0x004b4ec0
void CUnkGameLevelBase::Unk0x004b4ec0(int p_value)
{
    CUnkStepEvent* event = reinterpret_cast<CUnkStepEvent*>(p_value);
    m_step++;
    m_time = event->Time();
    if (!m_last) {
        m_last = new CUnkKeptStep(event->m_time, event->m_delta, event->m_unk0x08, this, event->m_unk0x10);
    }
    else {
        m_last->m_time = event->Time();
        m_last->m_delta = event->Delta();
        m_last->m_unk0x08 = event->m_unk0x08;
        m_last->m_unk0x10 = event->m_unk0x10;
        m_last->m_level = event->m_level;
    }
    if (m_physicsOn && m_physics) {
        m_physics->Unk0x004d13e0(event->Delta());
    }
    for (CUnkSteppedNode* node = m_stepped; node; node = node->m_next) {
        CUnkSteppedObject* object = node->m_object;
        if (object->m_listed && !object->m_unk0xc1 && object->m_step != event->m_level->m_step) {
            object->m_type->m_steps++;
            object->m_step = event->m_level->m_step;
            object->V04(event);
            object->m_dirty = false;
        }
    }
    for (;;) {
        CDaviObjectWithRefProp* leaving = !m_leaving ? 0 : *m_leaving;
        if (!leaving) {
            break;
        }
        CUnkAttachedPtr object(leaving->Prop());
        reinterpret_cast<CUnkObjectKeeper*>(this)->Unk0x004b5710(reinterpret_cast<const CUnkHolderRef&>(object));
        m_removed++;
    }
    if (m_removed > m_objectCount / 3) {
        reinterpret_cast<CUnkObjectKeeper*>(this)->Unk0x004b4a30();
    }
    for (int i = 0; i < m_typeCount; i++) {
        CUnkLevelType* type = m_types[i];
        if (type && type->m_on) {
            type->V10(event);
        }
    }
}
