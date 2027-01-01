// Loading the scene of an overlay and collecting its elements. CAppOverlayController, CDaviNiScene, CDaviGameObject,
// CDGOOverlayElement, CDaviGameLevelStateCreateObjects, CDaviRC and CDaviRCPtr are the game's names (from its RTTI and
// its templates), the others are ours.

// CDaviRC as some files of the original use it: both functions are calls.
class CDaviRC {
public:
    virtual ~CDaviRC();

    void Release();    // 0x00401c40
    void DeleteThis(); // 0x00401c20
    void AddRef() { m_refs++; }
    // Release, put in place.
    void Unref()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    int m_refs; // 0x04
};

#include "davi_rc_ptr.h"
#include "davi_string.h"

class CFixedProperty;
class CDaviGameState;

// The counted pointers whose copy and assignment are calls. The linker folded the equal ones into one each; these are
// the types that they have in our symbols (ini_file_system.cpp, game_state_tree.cpp).
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    void operator=(const CDaviRCPtr<CFixedProperty>& p_other); // 0x0043b5a0

    CFixedProperty* m_object;
};

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    CDaviGameState* m_object;
};

// An object of the engine, which goes without the -1. Only its beginning: overlay_controller_destructors.cpp describes the
// object of the same pointer (0x10 of the controller) up to 0x180.
class CUnkOverlayThing {
public:
    virtual ~CUnkOverlayThing();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// CDaviNiCamera
struct CUnkSceneCamera {
    int m_unk0x00[2];
    CUnkOverlayThing* m_camera; // 0x08: the engine's camera
};

class CLeaf0x00485c40 {
public:
    int Unk0x00485c40(); // leaf_getters_50.cpp: the chosen item of a row

    int m_unk0x00[5];
};

// ni_scene.h describes it too, but without its base and its constructor, which are needed here. The members have the names
// from there.
class CDaviNiScene : public CDaviRC {
public:
    CDaviNiScene(); // counted_constructors_two.cpp
    virtual ~CDaviNiScene();

    bool Unk0x0048a290(const DaviString& p_path, DaviString& p_error, void* p_owner); // scene_file_loading.cpp
    void Release() { Unref(); }

    void* m_scene;          // 0x08
    CLeaf0x00485c40 m_user; // 0x0c: CUnkNodeUser, the index of the chosen camera and then the cameras
    char m_unk0x20[0x30 - 0x20];
};

class CUnkHeld : public CDaviRC {
public:
    void Release() { Unref(); }
};

struct CUnkNodeKind;

class CDaviGameLevelStateCreateObjects : public CUnkHeld {
public:
    CDaviGameLevelStateCreateObjects(CDaviRCPtr<CUnkHeld> p_level); // game_state_constructors.cpp
    virtual ~CDaviGameLevelStateCreateObjects();
    void Unk0x004b68e0(CUnkNodeKind* p_kind); // level_objects_making.cpp: makes all at once

    char m_unk0x08[0x64 - 0x08];
};

class CDaviGameObject;

class CLeaf0x00401c60 {
public:
    virtual void Delete(int p_flags);

    int Unk0x00401c60(); // leaf_getters_100d.cpp: how many use it
};

// What stands for an object.
class CUnkObjectProxy : public CDaviRC {
public:
    union {
        CDaviGameObject* m_object; // 0x08
        CLeaf0x00401c60* m_used;
    };
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    CUnkObjectProxy* Proxy()
    {
        reinterpret_cast<CDaviObjectWithRefProp*>(this)->Unk0x004da6b0();
        return m_proxy;
    }

    CUnkObjectProxy* m_proxy; // 0x04
};

class CDGOOverlayElement : public CDaviGameObject {
public:
    virtual ~CDGOOverlayElement();
};

// A weak pointer to an object, which deletes it when only the object itself and one other still use it.
struct CUnkElementPtr {
    // The argument is tested, not the member: found by trying, it keeps the proxy in a register as the original does.
    CUnkElementPtr(CUnkObjectProxy* p_proxy) : m_proxy(p_proxy)
    {
        if (p_proxy) {
            p_proxy->AddRef();
        }
    }
    ~CUnkElementPtr()
    {
        if (m_proxy && m_proxy->m_used) {
            CLeaf0x00401c60* object = m_proxy->m_used;
            if (object->Unk0x00401c60() == 1) {
                object->Delete(1);
            }
        }
        if (m_proxy) {
            m_proxy->Release();
        }
    }

    CUnkObjectProxy* m_proxy; // 0x00
};

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

// The row grows with the functions the linker kept for other rows.
struct IniSection;
struct CUnkAttachedPtr;

template <class T>
class DaviArray;

template <>
class DaviArray<CUnkAttachedPtr> {
public:
    void Reserve(int p_capacity); // row_growth_and_walks.cpp
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // ini_file.cpp
};

struct CUnkElementRow {
    void Add(const CUnkElementPtr& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CUnkAttachedPtr>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count)
            CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        m_count++;
    }

    CUnkElementPtr* m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
};

struct CUnkObjectEntry {
    CDaviGameObject* Object() const { return !m_proxy ? 0 : m_proxy->m_object; }

    CUnkObjectProxy* m_proxy;
};

// The level of the overlay.
class CUnkOverlayLevel : public CUnkHeld {
public:
    CUnkObjectEntry* m_objects; // 0x08
    int m_count;                // 0x0c
    char m_unk0x10[0x60 - 0x10];
    CDaviRCPtr<CFixedProperty> m_scene; // 0x60
};

class CAppOverlayController {
public:
    virtual ~CAppOverlayController();
    void Unk0x0041c2a0(const DaviString& p_path, CUnkNodeKind* p_kind); // vtable+0x04 of 0x0060edb8

    int m_unk0x04;
    CUnkOverlayLevel* m_level;             // 0x08
    CDaviRCPtr<CDaviNiScene> m_scene;      // 0x0c
    CDaviRCPtr<CUnkOverlayThing> m_camera; // 0x10
    CUnkElementRow m_elements;             // 0x14
};

// Reads the scene from a file, makes the objects in it, and keeps the overlay elements among them and the camera.
// FUNCTION: KNIGHTRIDER 0x0041c2a0
void CAppOverlayController::Unk0x0041c2a0(const DaviString& p_path, CUnkNodeKind* p_kind)
{
    m_scene = new CDaviNiScene();
    m_level->m_scene = reinterpret_cast<const CDaviRCPtr<CFixedProperty>&>(m_scene);
    DaviString error;
    // The 1 is LIKELY a flag, not a pointer: it goes unchanged through 0x0048a0d0 to the third parameter of 0x00485b00, which
    // reads only its lowest byte. The type void* is the one of ni_scene.h.
    m_scene->Unk0x0048a290(p_path, error, reinterpret_cast<void*>(1));
    CDaviRCPtr<CDaviGameLevelStateCreateObjects> state(new CDaviGameLevelStateCreateObjects(m_level));
    state->Unk0x004b68e0(p_kind);
    for (int i = 0; i < m_level->m_count; i++) {
        CDGOOverlayElement* element = dynamic_cast<CDGOOverlayElement*>(m_level->m_objects[i].Object());
        if (element) {
            m_elements.Add(CUnkElementPtr(element->Proxy()));
        }
    }
    m_camera = reinterpret_cast<CUnkSceneCamera*>(m_scene->m_user.Unk0x00485c40())->m_camera;
}
