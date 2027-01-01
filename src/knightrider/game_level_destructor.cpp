// The destructor of a level. CDaviGameLevel and CDaviRC are the game's names (from its RTTI), the others are ours.
// CDaviRC is declared here without bodies, so that its functions stay calls.

class CDaviObjectVirtual {
public:
    virtual ~CDaviObjectVirtual() {}
};

class CDaviRC : public CDaviObjectVirtual {
public:
    void DeleteThis(); // 0x00401c20
    void Release();    // 0x00401c40

    // The same as Release, put in place.
    __forceinline void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    int m_refs; // 0x04
};

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60(); // leaf_getters_100d.cpp: how many use it
};

class CUnkHolder {
public:
    virtual void V00(int p_count);
};

class CUnkAttached : public CDaviRC {
public:
    CUnkHolder* m_holder; // 0x08
};

class CDaviGameState;
class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

template <class T>
class CDaviRCPtr;

// The copy of a counted pointer, which the program folded into one function (0x004b4340).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CUnkAttached* m_object; // 0x00
};

// A reference to an object of the level; the last one but one deletes the object.
struct CUnkAttachedPtr : public CDaviRCPtr<CDaviGameState> {
    CUnkAttachedPtr(const CUnkAttachedPtr& p_other) : CDaviRCPtr<CDaviGameState>(p_other) {}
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
        if (m_object) {
            m_object->Release();
        }
    }
    void Hold(CUnkMarked* p_value) { reinterpret_cast<CUnk0x004c5b50*>(this)->Unk0x004c5b50(p_value); }
    // Both ways do the same; this form was found by trying.
    void operator=(CUnkAttached* p_value)
    {
        if (!p_value) {
            Hold(0);
        }
        else {
            Hold(reinterpret_cast<CUnkMarked*>(p_value));
        }
    }
    CUnkHolder* Get() const { return !m_object ? 0 : m_object->m_holder; }
};

struct CUnkHolderRef;

class CUnkObjectKeeper {
public:
    void Unk0x004b5710(const CUnkHolderRef& p_object); // level_object_removal.cpp
};

struct IniEntry;
struct CUnkMenuValue;

// The rows are emptied through functions that the linker kept for others, so they are declared as a whole.
template <class T>
class DaviArray {
public:
    void Clear(bool p_free);
};

template <class T, class Kept>
struct CUnkLevelRow {
    ~CUnkLevelRow() { Clear(true); }
    void Clear(bool p_free) { reinterpret_cast<DaviArray<Kept>*>(this)->Clear(p_free); }

    int Count() const { return m_count; }
    T& operator[](int p_index) { return m_items[p_index]; }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// A type of game objects, LIKELY CDaviGameObjectType of object_types.h: its destructor is at the same place.
class CUnkLevelType {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual ~CUnkLevelType(); // vtable+0x18
};

class CUnkPhysicsRoom {
public:
    void Unk0x004d0870(); // physics_room_clear.cpp
};

class CUnkPhysicsWorld {
public:
    void Unk0x004d14a0(); // physics_world_report.cpp
};

// The physics of a level, the same object as CUnkPointSource in game_level_constructor.cpp, which has its members.
class CUnkPointSource {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual ~CUnkPointSource(); // vtable+0x10
};

class CDaviWaypointSystem {
public:
    virtual ~CDaviWaypointSystem();
};

// The same object as CUnkPageWindow in game_level_constructor.cpp and CUnkShadowLayers in game_level_drawing.cpp:
// shadow_release.cpp names its destructor so.
class CUnkShadow {
public:
    ~CUnkShadow(); // shadow_release.cpp

    char m_unk0x00[0x25c];
};

// Two kinds of counted pointers: one puts the release in place, the other calls it.
struct CUnkDropped {
    ~CUnkDropped()
    {
        if (m_object) {
            m_object->Drop();
        }
    }
    void Empty()
    {
        if (m_object) {
            m_object->Drop();
        }
        m_object = 0;
    }

    CDaviRC* m_object; // 0x00
};

struct CUnkReleased {
    ~CUnkReleased()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviRC* m_object; // 0x00
};

// The same object as CDaviGameLevel in game_level_constructor.cpp, which explains the members.
class CDaviGameLevel : public CDaviRC {
public:
    virtual ~CDaviGameLevel();
    virtual void V04() {}                         // 0x004cbac0
    virtual void V08(int p_unused) {}             // 0x004b9a60
    virtual void V0c(int p_event);                // 0x004b4ec0, game_level_updating.cpp
    virtual void V10(int p_event, int p_turn);    // 0x004b5060, game_level_drawing.cpp

    CUnkLevelRow<CUnkAttachedPtr, CUnkAttachedPtr> m_objects; // 0x08
    int m_removed;                                            // 0x14
    CUnkLevelRow<CUnkLevelType*, IniEntry*> m_types;          // 0x18
    char m_unk0x24[0x40 - 0x24];
    CUnkPointSource* m_physics; // 0x40
    CUnkReleased m_materials;   // 0x44
    bool m_physicsOn;           // 0x48
    bool m_done;                // 0x49
    bool m_updated;             // 0x4a
    bool m_report;              // 0x4b
    int m_step;                 // 0x4c
    float m_time;               // 0x50
    void* m_last;               // 0x54
    CDaviWaypointSystem* m_waypoints; // 0x58
    CUnkShadow* m_unk0x5c;            // 0x5c
    CUnkDropped m_view;               // 0x60
    CUnkDropped m_vizMgr;             // 0x64
    CUnkLevelRow<CUnkMenuValue, CUnkMenuValue> m_unk0x68; // 0x68
    char m_unk0x74[0x80 - 0x74];
};

// FUNCTION: KNIGHTRIDER 0x004b47b0
CDaviGameLevel::~CDaviGameLevel()
{
    int i;
    for (i = 0; i < m_objects.Count(); i++) {
        CUnkAttachedPtr object(m_objects[i]);
        if (object.Get()) {
            m_objects[i] = 0;
            reinterpret_cast<CUnkObjectKeeper*>(this)->Unk0x004b5710(reinterpret_cast<const CUnkHolderRef&>(object));
        }
    }
    if (m_vizMgr.m_object) {
        m_vizMgr.m_object->Release();
    }
    m_vizMgr.m_object = 0;
    for (i = 0; i < m_types.Count(); i++) {
        delete m_types[i];
    }
    m_types.Clear(false);
    if (m_physics) {
        if (m_report) {
            reinterpret_cast<CUnkPhysicsWorld*>(m_physics)->Unk0x004d14a0();
        }
        reinterpret_cast<CUnkPhysicsRoom*>(m_physics)->Unk0x004d0870();
        delete m_physics;
    }
    if (m_materials.m_object) {
        m_materials.m_object->Drop();
    }
    m_materials.m_object = 0;
    m_view.Empty();
    delete m_waypoints;
    m_waypoints = 0;
    delete m_unk0x5c;
    m_unk0x5c = 0;
    operator delete(m_last);
    m_last = 0;
}

// SYNTHETIC: KNIGHTRIDER 0x004b4790
// CDaviGameLevel::`scalar deleting destructor'
