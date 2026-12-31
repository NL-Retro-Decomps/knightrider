// What makes a controller of the level and gives it the node and the object it works on. CDaviGameObject,
// CGOController and CGOControllerType are the game's names (from its RTTI); the other names are ours.

#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node

// GLOBAL: KNIGHTRIDER 0x00635fa0
// ??_R0?AVCGOController@@@8

class CDaviGameState {
public:
    void AddRef() { m_refs++; }
    void Release() { reinterpret_cast<CDaviRC*>(this)->Release(); }

    void* m_table;
    int m_refs; // 0x04
};

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // game_state_tree.cpp
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviGameState* Get() const { return m_object; }

    CDaviGameState* m_object;
};

class CDaviObjectWithRefProp;

// What the pointers to a game object count: the object keeps one reference to it itself.
class CDaviRefProxy : public CDaviRC {
public:
    // This release is in place, unlike that of the other counted things here.
    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    CDaviObjectWithRefProp* m_object; // 0x08
    CDaviObjectWithRefProp* GetObject() const { return m_object; }
};

class CDaviObjectRefProp;
class CFixedProperty;

template <class T>
class CDaviObjectPtr;

class CDaviGameObject;

class CDaviObjectWithRefProp {
public:
    virtual void* Delete(unsigned int p_flags); // the deleting destructor

    void Unk0x004da6b0(); // ref_prop_on_demand.cpp
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp

    CDaviRefProxy* Proxy()
    {
        Unk0x004da6b0();
        return m_proxy;
    }

    CDaviRefProxy* m_proxy; // 0x04
};

// What the look-up of the referred object gives.
template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr();

    CDaviRCPtr<CDaviGameState> m_ref; // 0x00
};

typedef CDaviObjectPtr<CDaviGameObject> (CDaviObjectWithRefProp::*CUnkGetRef)();

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

// A weak pointer: it holds what stands for the object.
struct CUnkObjectHold {
    __forceinline void Set(CDaviObjectWithRefProp* p_object)
    {
        if (!p_object) {
            if (m_held) {
                reinterpret_cast<CDaviRC*>(m_held)->Release();
            }
            m_held = 0;
        }
        else {
            CDaviRCPtr<CDaviGameState> found(
                (p_object->*reinterpret_cast<CUnkGetRef>(&CDaviObjectWithRefProp::Unk0x004da710))().m_ref);
            reinterpret_cast<CUnk0x004c5b50*>(this)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(found.Get()));
        }
    }

    CUnkMarked* m_held;
};

// A weak pointer to a game object that the function holds for itself.
class CUnkControllerPtr {
public:
    CUnkControllerPtr(CDaviObjectWithRefProp* p_object) : m_proxy(!p_object ? 0 : p_object->Proxy()) {}
    ~CUnkControllerPtr()
    {
        if (m_proxy.Get() && m_proxy->GetObject()) {
            CDaviObjectWithRefProp* object = m_proxy->GetObject();
            if (object->m_proxy && object->m_proxy->Refs() - 1 == 1) {
                object->Delete(1);
            }
        }
    }

    CDaviObjectWithRefProp* operator->() const { return m_proxy->m_object; }
    CDaviObjectWithRefProp* Get() const { return !m_proxy.Get() ? 0 : m_proxy->GetObject(); }

    CDaviRCPtr<CDaviRefProxy> m_proxy; // 0x00
};

class CUnkTextNode;

class CUnkNodeFinder {
public:
    CUnkTextNode* Unk0x0052db80(CUnkTextNode* p_node, const DaviString& p_name); // scene_node_texts.cpp
};

class CDaviGameObject : public CDaviObjectWithRefProp {
public:
    CUnkTextNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x08[0x3c - 0x08];
    int m_unk0x3c; // 0x3c
    char m_unk0x40[0x94 - 0x40];
    bool m_hasNode;       // 0x94
    CUnkTextNode* m_node; // 0x98
};

class CGOController : public CDaviGameObject {
public:
    char m_unk0x9c[0xc8 - 0x9c];
    CUnkObjectHold m_target; // 0xc8
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // effect_and_wheel_makers.cpp
};

class CUnk0x004bdeb0 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void Unk0x30(CUnkLevelObjects* p_level, void* p_unk, CDaviObjectWithRefProp* p_controller);

    void* Unk0x004bdeb0(int p_unk); // small_methods.cpp
};

class CGOControllerType : public CUnk0x004bdeb0 {
public:
    CDaviObjectWithRefProp* Unk0x0052dc40(
        CUnkLevelObjects* p_level, void* p_unk, CDaviGameObject* p_object, CDaviIniFile* p_file);

    char m_unk0x04[0x0c - 0x04];
    int Number() const { return m_number; }

    int m_number; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0052dc40
CDaviObjectWithRefProp* CGOControllerType::Unk0x0052dc40(
    CUnkLevelObjects* p_level, void* p_unk, CDaviGameObject* p_object, CDaviIniFile* p_file)
{
    DaviString nodeName;
    CUnkTextNode* node = p_object->Node();
    nodeName = reinterpret_cast<IniSection*>(
                   reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("Controller"))
                   ->ReadString("NodeName", "NoName");
    if (_stricmp(nodeName.Text(), "NoName")) {
        CUnkTextNode* found = reinterpret_cast<CUnkNodeFinder*>(this)->Unk0x0052db80(node, nodeName);
        if (found) {
            node = found;
        }
    }
    DaviString name = reinterpret_cast<IniSection*>(
                   reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("Controller"))
                   ->ReadString("Name", "NoName");
    if (!_stricmp(name.Text(), "NoName")) {
        name = DaviString::Format("%s_%d", Unk0x0048dda0(node).Text(), Number());
    }
    CUnkControllerPtr controller(static_cast<CDaviObjectWithRefProp*>(Unk0x004bdeb0(reinterpret_cast<int>(&name))));
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(controller.operator->())
        ->Unk0x004b7820(reinterpret_cast<CDaviGameState*>(node),
            static_cast<CDaviGameObject*>(controller.operator->())->m_unk0x3c);
    dynamic_cast<CGOController*>(static_cast<CDaviGameObject*>(controller.Get()))->m_target.Set(p_object);
    p_level->Unk0x004b5560(controller.Get());
    Unk0x30(p_level, p_unk, controller.Get());
    return controller.Get();
}
