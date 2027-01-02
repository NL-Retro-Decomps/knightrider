// The constructor and destructor of CDaviMenuLevel. The names CDaviMenuLevel, CDaviGameLevel, CDaviMenuMouseLevel,
// CDaviNiScene and CDaviBindedAction are the game's (from its RTTI), the texts of the actions come from the program; the
// other names are ours. CDaviRC is declared here without bodies, so that its functions stay calls.

#include "davi_string.h"

class CDaviRC {
public:
    void DeleteThis();
    void Release();

    virtual ~CDaviRC();

    void AddRef() { m_refs++; }

    // The same as Release, put in place.
    __forceinline void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    // The same with DeleteThis in place too.
    __forceinline void DropWhole()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviBindedAction : public CDaviRC {};

template <class T>
class CDaviRCPtr;

// What the list of actions gives; its end is in place as a whole.
template <>
class CDaviRCPtr<CDaviBindedAction> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviBindedAction>& p_other);
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->DropWhole();
        }
    }

    CDaviBindedAction* m_object;
};

// The same, for where the original calls DeleteThis.
struct CUnkGivenAction {
    CUnkGivenAction(const CUnkGivenAction& p_other);
    ~CUnkGivenAction()
    {
        if (m_object) {
            m_object->Drop();
        }
    }

    CDaviBindedAction* m_object;
};

class CUnkActionList {
public:
    CDaviRCPtr<CDaviBindedAction> Unk0x004c74b0(int p_key, const DaviString& p_name); // found_or_made.cpp
};

typedef CUnkGivenAction (CUnkActionList::*CUnkGiveAction)(int p_key, const DaviString& p_name);

int Unk0x00484500(); // the application

static __forceinline CUnkActionList* Actions()
{
    return reinterpret_cast<CUnkActionList*>(Unk0x00484500() + 0x7c);
}

// A counted pointer whose destructor calls Release.
struct CUnkLevelPointer {
    CUnkLevelPointer() : m_object(0) {}
    ~CUnkLevelPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    // Both let go of the object and empty the pointer. The original calls Release for some members and has it in place for
    // others; that there are two functions for it is ours.
    void Clear()
    {
        if (m_object) {
            m_object->Release();
        }
        m_object = 0;
    }
    __forceinline void Drop()
    {
        if (m_object) {
            m_object->Drop();
        }
        m_object = 0;
    }

    __forceinline void operator=(CDaviRC* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Drop();
        }
        m_object = p_object;
    }
    template <class T>
    __forceinline void Take(const T& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            m_object->DropWhole();
        }
        m_object = p_other.m_object;
    }

    CDaviRC* m_object;
};

class CFixedProperty;
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr() : m_object(0) {}
    CDaviRCPtr(CDaviRC* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Drop();
        }
    }
    void operator=(const CDaviRCPtr<CFixedProperty>& p_other);

    CDaviRC* m_object;
};

class CDaviGameObject;
template <class T>
class CDaviObjectPtr {
public:
    CDaviObjectPtr() : m_object(0) {}
    ~CDaviObjectPtr();

    void* m_object;
};

struct CUnkAttachedPtr;
template <class T>
class DaviArray;

struct IniUse;

// The constructor that the linker kept for all rows of pointers.
template <>
class DaviArray<IniUse*> {
public:
    DaviArray();
};

// The list that is emptied through its own function, declared as a whole.
template <>
class DaviArray<CUnkAttachedPtr> {
public:
    DaviArray() { reinterpret_cast<DaviArray<IniUse*>*>(this)->DaviArray<IniUse*>::DaviArray<IniUse*>(); }
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    void* m_items;  // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// The same object as CUnkPick in menu_level_picking.cpp: the search for what lies on a line.
class CUnkLevelScene {
public:
    CUnkLevelScene();
    ~CUnkLevelScene();

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    bool m_unk0x10;
    bool m_unk0x11;
    char m_unk0x12[0x34 - 0x12];
    bool m_unk0x34;
    bool m_unk0x35;
    bool m_unk0x36;
    bool m_unk0x37;
};

class NiNode;

// The constructor is in leaf_getters_100c.cpp.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node);

    NiNode* m_object;
};

class CDaviNiScene : public CDaviRC {
public:
    CDaviNiScene(); // counted_constructors_two.cpp

    char m_unk0x08[0x30 - 0x08];
};

class CDaviMenuMouseLevel : public CDaviRC {
public:
    CDaviMenuMouseLevel(); // menu_mouse_level.cpp

    char m_unk0x08[0x84 - 0x08];
};

class CDaviGameLevel {
public:
    CDaviGameLevel(bool p_physics, CDaviRCPtr<NiNode> p_vizMgr, int p_unused); // game_level_constructor.cpp
    virtual ~CDaviGameLevel();

    char m_unk0x04[0x60 - 4];
    CDaviRCPtr<CFixedProperty> m_current; // 0x60
    char m_unk0x64[0x80 - 0x64];
};

// VTABLE: KNIGHTRIDER 0x00612320
class CDaviMenuLevel : public CDaviGameLevel {
public:
    CDaviMenuLevel();
    virtual ~CDaviMenuLevel();

    DaviArray<CUnkAttachedPtr> m_attached; // 0x80
    bool m_unk0x8c;                            // 0x8c
    int m_value;                               // 0x90: LIKELY the state of shift (menu_level_key_passing.cpp)
    CUnkLevelPointer m_target;                 // 0x94: the level of the mouse
    CDaviObjectPtr<CDaviGameObject> m_first;   // 0x98
    DaviString m_name;                         // 0x9c
    CDaviObjectPtr<CDaviGameObject> m_second;  // 0xa0
    CUnkLevelScene* m_scene;                   // 0xa4
    CUnkLevelPointer m_left;                   // 0xa8
    CUnkLevelPointer m_right;                  // 0xac
    CUnkLevelPointer m_up;                     // 0xb0
    CUnkLevelPointer m_down;                   // 0xb4
    CUnkLevelPointer m_select;                 // 0xb8
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0058d3d0
// CUnkLevelScene::CUnkLevelScene

CUnkLevelScene::CUnkLevelScene()
{
}

// LIBRARY: KNIGHTRIDER 0x0058d450
// CUnkLevelScene::~CUnkLevelScene

CUnkLevelScene::~CUnkLevelScene()
{
}
#pragma auto_inline(on)

// Makes the scene, the level of the mouse and the search, and takes the five actions of the menu from the application.
// FUNCTION: KNIGHTRIDER 0x0049e5a0
CDaviMenuLevel::CDaviMenuLevel() : CDaviGameLevel(false, 0, 0), m_unk0x8c(false), m_value(0), m_scene(0)
{
    m_current = CDaviRCPtr<CFixedProperty>(new CDaviNiScene);
    m_target = new CDaviMenuMouseLevel;
    m_scene = new CUnkLevelScene;
    m_scene->m_unk0x00 = 0;
    m_scene->m_unk0x04 = 0;
    m_scene->m_unk0x08 = 1;
    m_scene->m_unk0x10 = true;
    m_scene->m_unk0x11 = true;
    m_scene->m_unk0x34 = false;
    m_scene->m_unk0x35 = false;
    m_scene->m_unk0x37 = false;
    m_left.Take(Actions()->Unk0x004c74b0(0x3e9, "MenuLeft"));
    m_right.Take(Actions()->Unk0x004c74b0(0x3ea, "MenuRight"));
    m_up.Take(Actions()->Unk0x004c74b0(0x3eb, "MenuUp"));
    m_down.Take((Actions()->*reinterpret_cast<CUnkGiveAction>(&CUnkActionList::Unk0x004c74b0))(0x3ec, "MenuDown"));
    m_select.Take((Actions()->*reinterpret_cast<CUnkGiveAction>(&CUnkActionList::Unk0x004c74b0))(0x3ed, "MenuSelect"));
}

// FUNCTION: KNIGHTRIDER 0x0049e9f0
CDaviMenuLevel::~CDaviMenuLevel()
{
    m_current = CDaviRCPtr<CFixedProperty>();
    m_attached.Clear(false);
    m_target.Drop();
    if (m_scene) {
        delete m_scene;
    }
    m_scene = 0;
    m_left.Drop();
    m_right.Clear();
    m_up.Clear();
    m_down.Clear();
    m_select.Clear();
}

// SYNTHETIC: KNIGHTRIDER 0x0049e9d0
// CDaviMenuLevel::`scalar deleting destructor'
