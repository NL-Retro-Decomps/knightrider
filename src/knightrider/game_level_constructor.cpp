// The constructor of a level. CDaviGameLevel, CDaviWaypointSystem and NiNode are the game's names (from its RTTI), the
// others are ours. Other files describe the same object under other class names, those of the functions they call.

#include "davi_rc_ptr.h"

class DaviString;

// The counted base. It is declared here, so that its constructor is put in place; davi_rc.h holds the real one.
class CDaviRC {
public:
    CDaviRC() { m_refs = 0; }
    virtual ~CDaviRC();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct IniUse;

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0
int CompareIniUse(IniUse* p_use, const DaviString& p_name); // ini_use_compare.cpp: compares names

// Only the name under which the pointer to the manager of the level (+0x64) is passed: the callers make that pointer with
// the constructor at 0x00490050, which pairs as the one of CDaviRCPtr<NiNode>. See m_vizMgr below.
class NiNode : public CDaviRC {
};

class CUnkWorld {
public:
    float Scale() const { return m_scale; }

    char m_unk0x00[8];
    float m_scale; // 0x08
    char m_unk0x0c[0x1c - 0x0c];
};

extern CUnkWorld* g_unk0x0065b5e8; // handlers_and_factories.cpp
CUnkWorld* Unk0x004cba90();        // makes it

inline CUnkWorld* World()
{
    if (!g_unk0x0065b5e8) {
        return Unk0x004cba90();
    }
    return g_unk0x0065b5e8;
}

// As in leaf_methods_three.cpp and game_level_physics_loading.cpp.
struct CUnkPointXyz {
    CUnkPointXyz(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
};

class CUnkPointSink;

// The physics of a level, by the name that one of its functions has in leaf_methods_three.cpp.
class CUnkPointSource {
public:
    void Unk0x004d0940(CUnkPointXyz p_way); // leaf_methods_three.cpp
};

// The same object, by the game's name (from its RTTI): physical_world_making.cpp has the whole class.
class CPhysicalWorldManager {
public:
    CPhysicalWorldManager() throw();
    void Unk0x004d0560(float p_scale);

    char m_unk0x00[0x14];
    CUnkPointSink* m_sink; // 0x14
    char m_unk0x18[0x9c - 0x18];
};

class CDaviWaypointSystem {
public:
    CDaviWaypointSystem(); // member_constructors2.cpp

    char m_unk0x00[0x20];
};

// The same object as CUnkShadow in game_level_destructor.cpp and CUnkShadowLayers in game_level_drawing.cpp:
// page_window.cpp names its constructor so. That file calls the second argument a kind, but here it is the manager of
// the level (+0x64); level_player_change.cpp writes it into the same place, +0x04 of the object.
class CUnkPageWindow {
public:
    CUnkPageWindow(int p_first, int p_vizMgr, int p_third) throw(); // page_window.cpp

    char m_unk0x00[0x25c];
};

int Unk0x00484500(); // trivial_methods.cpp: the application

struct CUnkApplication {
    char m_unk0x00[0x0c];
    int m_unk0x0c; // 0x0c
};

inline int Renderer()
{
    return reinterpret_cast<CUnkApplication*>(Unk0x00484500())->m_unk0x0c;
}

class CUnk0x004dd960 {
public:
    CUnk0x004dd960(); // small_families.cpp

    char m_unk0x00[0x18];
};

struct CUnkLevelRow {
    CUnkLevelRow() : m_items(0), m_count(0), m_capacity(0) {}

    void* m_items;  // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// A row that is sorted by name.
struct CUnkLevelSortedRow : public CUnkLevelRow {
    typedef int (*Compare)(IniUse*, const DaviString&);

    CUnkLevelSortedRow(Compare p_compare) : m_descending(0), m_compare(p_compare), m_unique(true) {}

    int m_descending;  // 0x0c
    Compare m_compare; // 0x10
    bool m_unique;     // 0x14
};

// The functions of the last two slots are written in the files named here, under the class names that their callers use,
// so these two slots do not pair yet. The first two share their empty functions with many other tables.
// VTABLE: KNIGHTRIDER 0x00612cc8
class CDaviGameLevel : public CDaviRC {
public:
    CDaviGameLevel(bool p_physics, CDaviRCPtr<NiNode> p_vizMgr, int p_unused);
    virtual ~CDaviGameLevel();
    virtual void V04() {}                         // 0x004cbac0
    virtual void V08(int p_unused) {}             // 0x004b9a60
    virtual void V0c(int p_event);                // 0x004b4ec0, game_level_updating.cpp
    virtual void V10(int p_event, int p_turn);    // 0x004b5060, game_level_drawing.cpp

    CUnkLevelRow m_objects;      // 0x08
    int m_removed;               // 0x14
    CUnkLevelSortedRow m_types;  // 0x18
    void* m_stepped;             // 0x30
    void* m_drawn;               // 0x34
    void* m_shown;               // 0x38
    void* m_leaving;             // 0x3c
    CPhysicalWorldManager* m_physics; // 0x40
    CDaviRCPtr<CDaviRC> m_materials; // 0x44
    bool m_physicsOn;            // 0x48
    bool m_done;                 // 0x49: 0x004b4b80 sets it when the types and the materials are ready
    bool m_updated;              // 0x4a: 0x004b4d60 (keyed_action_dropping.cpp) sets it
    bool m_report;               // 0x4b: the destructor lets the physics write its report
    int m_step;                  // 0x4c
    float m_time;                // 0x50
    void* m_last;                // 0x54
    CDaviWaypointSystem* m_waypoints; // 0x58
    CUnkPageWindow* m_unk0x5c;   // 0x5c
    CDaviRCPtr<CDaviRC> m_view;  // 0x60
    // STRONGLY SUPPORTED: the CDaviGameLevelVizMgr of the program, a CDaviRC (RTTI). The constructor below releases it the
    // CDaviRC way, with the -1, and 0x004b5560 hands each game object to its virtual function at +0x28.
    CDaviRCPtr<NiNode> m_vizMgr; // 0x64
    CUnk0x004dd960 m_unk0x68;    // 0x68
};

// Does not match yet: the original writes the table and the first three members before it loads p_vizMgr, here p_vizMgr
// is loaded first. The rest of the code is the same.
// FUNCTION: KNIGHTRIDER 0x004b45f0
CDaviGameLevel::CDaviGameLevel(bool p_physics, CDaviRCPtr<NiNode> p_vizMgr, int p_unused)
    : m_removed(0), m_types(CompareIniUse), m_stepped(0), m_drawn(0), m_shown(0), m_leaving(0), m_physics(0),
      m_physicsOn(false), m_done(false), m_updated(false), m_report(false), m_step(0), m_time(-1.0f), m_last(0),
      m_unk0x5c(0), m_vizMgr(p_vizMgr)
{
    if (p_physics) {
        m_physics = new CPhysicalWorldManager;
        m_physics->Unk0x004d0560(g_unk0x0060e420 / World()->Scale());
        // The pull of the earth, in metres for each second squared (LIKELY: the value is -9.81).
        reinterpret_cast<CUnkPointSource*>(m_physics)->Unk0x004d0940(CUnkPointXyz(0.0f, 0.0f, -9.81f));
    }
    m_waypoints = new CDaviWaypointSystem;
    m_unk0x5c = new CUnkPageWindow(Renderer(), reinterpret_cast<int>(p_vizMgr.Get()), 0);
}
