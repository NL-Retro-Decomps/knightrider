// Two more object type methods that make an object, give it a name and read its settings. The class names are the
// game's (from its RTTI); names with Unk in them, the members and the functions are ours.

#include "app_game_object_dedicated.h"
#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

// The setting names, defined in static_names_split.cpp.
extern DaviString g_unk0x00659348;

// GLOBAL: KNIGHTRIDER 0x00631e40
const char* g_unk0x00631e40 = "StaticCamera01";

// GLOBAL: KNIGHTRIDER 0x00631e44
const char* g_unk0x00631e44 = "StaticCameraTarget01";

// VTABLE: KNIGHTRIDER 0x006130fc
// class CUnkPhantomCallback

// GLOBAL: KNIGHTRIDER 0x0063b0bc
bool g_unk0x0063b0bc = true;

DaviString Unk0x0048dda0(void* p_node);

class CDaviGameState;

// The node of the scene that a camera moves.
class CUnkSceneNode {
public:
    virtual ~CUnkSceneNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    void Unk0x0056af70(float p_time, bool p_unk);
    void Attach(CDaviGameState* p_child, bool p_unk) { Unk0x9c(p_child, p_unk); }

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
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94();
    virtual void Unk0x98();
    virtual void Unk0x9c(CDaviGameState* p_child, bool p_unk);

    int m_refs; // 0x04
};

struct CUnkPlace {
    float x;
    float y;
    float z;
};

struct CUnkTurn {
    float m_unk0x00[9];
};

class CDaviGameState {
public:
    virtual ~CDaviGameState();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    CUnkSceneNode* m_unk0x18; // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CUnkTurn m_unk0x2c;  // 0x2c
    CUnkPlace m_unk0x50; // 0x50
    char m_unk0x5c[0x60 - 0x5c];
    CUnkTurn m_unk0x60;  // 0x60
    CUnkPlace m_unk0x84; // 0x84
};

// A node that is only there to be looked at.
class CUnkMarkerNode : public CDaviGameState {
public:
    CUnkMarkerNode();

    char m_unk0x90[0x110 - 0x90];
};

// The linker kept one copy of equal copy constructors: they are declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
template <>
CDaviRCPtr<CUnkSceneNode>::CDaviRCPtr(const CDaviRCPtr<CUnkSceneNode>& p_other);

bool Unk0x0048deb0(CDaviRCPtr<CUnkSceneNode> p_scene, CDaviGameState* p_node);
bool Unk0x004c01a0(CDaviRCPtr<CDaviGameState> p_node, bool p_unk); // node_iterators.cpp

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7a00(int p_unk);
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk);
};

class CDaviGameObject {
public:
    char m_unk0x00[0x3c];
    int m_unk0x3c; // 0x3c

    void Unk0x004b9740(void* p_unk, bool p_value);
};

class CUnk0x004bdeb0 {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void* Unk0x14(int p_unk);
    void* Unk0x004bdeb0(int p_unk);
    int Number() const { return m_unk0x0c; }

    char m_unk0x04[0x0c - 0x04];
    int m_unk0x0c; // 0x0c: the number of the next object
};

// A callback that a phantom's body is given.
class CUnkPhantomCallback {
public:
    CUnkPhantomCallback(void* p_owner) { m_owner = p_owner; }
    virtual void Unk0x00();

    void* m_owner; // 0x04
};

struct CUnkPhantomShape {
    CUnkPhantomShape();

    int m_unk0x00; // 0x00
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c; // 0x0c
    int m_unk0x10; // 0x10
};

class CUnkPhantomWorld {
public:
    void Unk0x0045a960(CUnkPhantomCallback* p_callback);
};

class CUnkPhantomBody {
public:
    void Unk0x0044af90(CUnkPhantomShape* p_shape);
    void Unk0x00449ca0(int p_unk);

    char m_unk0x00[0x1c];
    CUnkPhantomWorld* m_unk0x1c; // 0x1c
};

struct CUnkPhantomHolder {
    char m_unk0x00[0x0c];
    CUnkPhantomBody* m_unk0x0c; // 0x0c
};

class CUnkPhantom : public CDaviGameObject {
public:
    char m_unk0x40[0xd8 - 0x40];
    CUnkPhantomHolder* m_unk0xd8;    // 0xd8
    CUnkPhantomCallback* m_callback; // 0xdc
};

class CDaviGameObjectPhantomType : public CUnk0x004bdeb0 {
public:
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30(void* p_object, CDaviIniFile* p_file, int p_a, int p_b);

    CUnkPhantom* Unk0x004baf30(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

class CUnkCameraTarget : public CDaviGameObject {
public:
    char m_unk0x40[0xc4 - 0x40];
    DaviString m_name; // 0xc4
};

class CStaticCameraTargetType : public CUnk0x004bdeb0 {
public:
    CUnkCameraTarget* Unk0x004327a0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

class CUnkCollisionPart {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08(void* p_object, CDaviIniFile* p_file, int p_a, int p_b, int p_unk);

    bool Unk0x004bc650();
};

class CUnkCollisionObject : public CDaviGameObject {
public:
    char m_unk0x40[0xc4 - 0x40];
    CUnkCollisionPart m_part; // 0xc4
};

class CDaviGameObjectCollisionFilterType : public CUnk0x004bdeb0 {
public:
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual int Unk0x34(CDaviIniFile* p_file);

    CUnkCollisionObject* Unk0x0052e730(
        CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

// FUNCTION: KNIGHTRIDER 0x0052e730
CUnkCollisionObject* CDaviGameObjectCollisionFilterType::Unk0x0052e730(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    DaviString name = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.Get()).Text(), Number());
    CUnkCollisionObject* object = static_cast<CUnkCollisionObject*>(Unk0x004bdeb0(reinterpret_cast<int>(&name)));
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(p_state.Get(), 2);
    object->m_part.Unk0x08(object, p_file, p_a, p_b, Unk0x34(p_file));
    if (Unk0x004c01a0(p_state, false)) {
        reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(0, object->m_unk0x3c);
    }
    if (object->m_part.Unk0x004bc650()) {
        reinterpret_cast<CAppGameObjectDedicated*>(object)->Unk0x004b7b40(false);
        if (g_unk0x0063b0bc) {
            reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7a00(3);
        } else {
            reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7a00(2);
        }
    }
    return object;
}

class CUnkCamera {
public:
    char m_unk0x00[0xc4];
    CDaviRCPtr<CDaviGameState> m_node; // 0xc4
    DaviString m_name;                 // 0xc8
    DaviString m_targetName;           // 0xcc
};

class CStaticCameraType : public CUnk0x004bdeb0 {
public:
    CUnkCamera* Unk0x004324b0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

// FUNCTION: KNIGHTRIDER 0x004324b0
CUnkCamera* CStaticCameraType::Unk0x004324b0(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    DaviString name = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.Get()).Text(), Number());
    CUnkCamera* camera = static_cast<CUnkCamera*>(Unk0x004bdeb0(reinterpret_cast<int>(&name)));
    CDaviSettingCategory* settings = reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("StaticCamera");
    camera->m_name = settings->Unk0x004dca10("Name", g_unk0x00631e40)->Unk0x004dd850();
    camera->m_targetName = settings->Unk0x004dca10("TargetName", g_unk0x00659348.Text())->Unk0x004dd850();
    camera->m_node = p_state.Get();
    CDaviRCPtr<CUnkSceneNode> scene(p_state->m_unk0x18);
    Unk0x0048deb0(scene, p_state.Get());
    scene->Unk0x0056af70(0.0f, true);
    return camera;
}

// FUNCTION: KNIGHTRIDER 0x004327a0
CUnkCameraTarget* CStaticCameraTargetType::Unk0x004327a0(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    DaviString name = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.Get()).Text(), Number());
    CUnkCameraTarget* target = static_cast<CUnkCameraTarget*>(Unk0x004bdeb0(reinterpret_cast<int>(&name)));
    CDaviSettingCategory* settings =
        reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("StaticCameraTarget");
    target->m_name = settings->Unk0x004dca10("Name", g_unk0x00631e44)
                         ->Unk0x004dd850();
    CDaviRCPtr<CDaviGameState> node(new CUnkMarkerNode);
    node->m_unk0x84 = p_state->m_unk0x84;
    node->m_unk0x50 = p_state->m_unk0x50;
    node->m_unk0x60 = p_state->m_unk0x60;
    node->m_unk0x2c = p_state->m_unk0x2c;
    CDaviRCPtr<CUnkSceneNode> scene(p_state->m_unk0x18);
    scene->Attach(node.Get(), false);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(target)->Unk0x004b7820(node.Get(), target->m_unk0x3c);
    Unk0x0048deb0(scene, p_state.Get());
    scene->Unk0x0056af70(0.0f, true);
    return target;
}

// The mover that the phantom's physics part is built with. Its constructor is in release_destructors.cpp.
class CPhysicalObjectTemplate {
public:
    CPhysicalObjectTemplate();
    virtual ~CPhysicalObjectTemplate();

    char m_unk0x04[0x10 - 0x04];
    int m_unk0x10; // 0x10
    char m_unk0x14[0xbc - 0x14];
};

// The part at 0xc4 of a phantom object that builds with a mover. Names guessed.
class CUnkPhantomPhysicsPart {
public:
    virtual void Unk0x00(int p_a);
    virtual void Unk0x04(void* p_object, CDaviIniFile* p_file, int p_a, int p_b, int p_unk);

    void* m_unk0x04; // 0x04
    char m_unk0x08[0x0c - 0x08];
    CPhysicalObjectTemplate* m_mover; // 0x0c
};

class CUnkPhantomWithPhysics {
public:
    char m_unk0x00[0xc4];
    CUnkPhantomPhysicsPart m_physics; // 0xc4
};

// Builds the phantom's physics part with a mover that lasts only as long as the building.
// FUNCTION: KNIGHTRIDER 0x004baeb0
void CDaviGameObjectPhantomType::Unk0x30(void* p_object, CDaviIniFile* p_file, int p_a, int p_b)
{
    CUnkPhantomPhysicsPart* physics = &reinterpret_cast<CUnkPhantomWithPhysics*>(p_object)->m_physics;
    physics->m_unk0x04 = p_object;
    physics->m_mover = new CPhysicalObjectTemplate;
    physics->Unk0x04(p_object, p_file, p_a, p_b, 0);
    physics->m_mover->m_unk0x10 = 1;
    physics->Unk0x00(p_a);
    delete physics->m_mover;
    physics->m_mover = 0;
}

// Does not match yet: the phantom's data is loaded before the three fields of the shape are set.
// FUNCTION: KNIGHTRIDER 0x004baf30
CUnkPhantom* CDaviGameObjectPhantomType::Unk0x004baf30(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    DaviString name = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.Get()).Text(), Number());
    CUnkPhantom* phantom = static_cast<CUnkPhantom*>(Unk0x14(reinterpret_cast<int>(&name)));
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(phantom)->Unk0x004b7820(p_state.Get(), 2);
    Unk0x30(phantom, p_file, p_a, p_b);
    CUnkPhantomShape shape;
    shape.m_unk0x00 = 1;
    shape.m_unk0x0c = 0;
    shape.m_unk0x10 = 0;
    CUnkPhantomBody* body = phantom->m_unk0xd8->m_unk0x0c;
    body->Unk0x0044af90(&shape);
    CUnkPhantomCallback* callback = new CUnkPhantomCallback(phantom);
    phantom->m_callback = callback;
    body->m_unk0x1c->Unk0x0045a960(callback);
    body->Unk0x00449ca0(true);
    if (Unk0x004c01a0(p_state, true)) {
        reinterpret_cast<CDaviGameObjectSPOSimWait*>(phantom)->Unk0x004b7820(0, phantom->m_unk0x3c);
    }
    return phantom;
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004bc650
bool CUnkCollisionPart::Unk0x004bc650()
{
    void* p_first = *(void**)((char*)this + 0x14);
    void* p_second = *(void**)((char*)p_first + 0xc);
    void* p_third = *(void**)((char*)p_second + 0x98);
    return (*(int*)p_third & 0xc) == 4;
}

// STUB: KNIGHTRIDER 0x00580770
CUnkMarkerNode::CUnkMarkerNode()
{
}

// STUB: KNIGHTRIDER 0x0045a940
CUnkPhantomShape::CUnkPhantomShape()
{
}

// STUB: KNIGHTRIDER 0x0045a960
void CUnkPhantomWorld::Unk0x0045a960(CUnkPhantomCallback* p_callback)
{
}

// STUB: KNIGHTRIDER 0x0044af90
void CUnkPhantomBody::Unk0x0044af90(CUnkPhantomShape* p_shape)
{
}

// STUB: KNIGHTRIDER 0x00449ca0
void CUnkPhantomBody::Unk0x00449ca0(int p_unk)
{
}
#pragma auto_inline(on)

// Three effect types make their objects in the same way.

void Unk0x004e9570(void* p_unk, CDaviIniFile* p_file); // effect_factory_methods.cpp
DaviString Unk0x004e9130(void* p_unk);                 // effect_and_level_forwards.cpp
DaviString Unk0x004e9160(void* p_unk);                 // effect_and_level_forwards.cpp
class CDaviGameState;
void Unk0x004e9200(CDaviGameState* p_node, bool p_children); // effect_factory_methods.cpp

// What an effect is drawn with.
class CUnkEffectMesh {
public:
    virtual ~CUnkEffectMesh();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    CUnkEffectMesh* m_parent; // 0x18
};

// The run-time type of the scene graph's objects, a chain up to the root.
struct CUnkMeshType {
    const char* m_name;         // 0x00
    const CUnkMeshType* m_base; // 0x04
};

class CUnkMeshThing {
public:
    virtual void v00();
    virtual const CUnkMeshType* GetType();
};

class CUnkMeshGroup : public CUnkMeshThing {
public:
    char m_unk0x04[0xe4 - 0x04];
    CUnkMeshThing** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
};

bool Unk0x004e91c0(void* p_unk, const DaviString& p_name); // effect_and_level_forwards.cpp
extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

static inline bool IsMeshType(CUnkMeshThing* p_object, const void* p_type)
{
    for (const CUnkMeshType* type = p_object->GetType(); type; type = type->m_base) {
        if (type == p_type) {
            return true;
        }
    }
    return false;
}

static inline CUnkMeshThing* AsMeshType(const void* p_type, CUnkMeshThing* p_object)
{
    return p_object ? (IsMeshType(p_object, p_type) ? p_object : 0) : 0;
}

#pragma auto_inline(off)

// Without members. That it is there is LIKELY: a copy of the node copies one byte more.
class CUnkModelNodeBase {};

// A node of a model with its name.
struct CUnkModelNode : public CUnkModelNodeBase {
    CUnkEffectMesh* Unk0x004f9860();
    CUnkEffectMesh* Unk0x004f97d0(void* p_node);

    DaviString m_name;                  // 0x00
    CDaviRCPtr<CUnkEffectMesh> m_node; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004f9860
CUnkEffectMesh* CUnkModelNode::Unk0x004f9860()
{
    return Unk0x004f97d0(m_node.Get());
}

// The first object of the graph below that bears the node's name.
// FUNCTION: KNIGHTRIDER 0x004f97d0
CUnkEffectMesh* CUnkModelNode::Unk0x004f97d0(void* p_node)
{
    if (Unk0x004e91c0(p_node, m_name)) {
        return static_cast<CUnkEffectMesh*>(p_node);
    }
    CUnkMeshGroup* group = static_cast<CUnkMeshGroup*>(p_node);
    for (unsigned int i = 0; i < group->m_size; i++) {
        CUnkMeshThing* child = group->m_children[i];
        if (child) {
            CUnkMeshThing* below = AsMeshType(&g_unk0x0065cdb0, group->m_children[i]);
            if (below) {
                CUnkEffectMesh* found = Unk0x004f97d0(below);
                if (found) {
                    return found;
                }
            }
        }
    }
    return 0;
}

CUnkModelNode Unk0x004f96a0(void* p_state, const DaviString& p_name);

// What a name with backslashes says: the part before the last one is dots, each of which after the first goes one
// node up, and the rest is the name.
// FUNCTION: KNIGHTRIDER 0x004f96a0
CUnkModelNode Unk0x004f96a0(void* p_state, const DaviString& p_name)
{
    CUnkModelNode model;
    model.m_node = static_cast<CUnkEffectMesh*>(p_state);
    const char* slash = strchr(p_name.Text(), '\\');
    if (!slash) {
        model.m_name = p_name;
    }
    else {
        const char* rest = slash + 1;
        model.m_name = rest;
        if (!strchr(rest, '\\')) {
            int dots = 0;
            const char* at = slash - 1;
            while (at >= p_name.Text() && *at == '.') {
                dots++;
                at--;
            }
            if (at < p_name.Text() && dots >= 2) {
                for (int i = dots - 2; i >= 0; i--) {
                    if (model.m_node->m_parent) {
                        model.m_node = model.m_node->m_parent;
                    }
                }
            }
        }
    }
    return model;
}
#pragma auto_inline(on)

class CUnkEffectObject {
public:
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
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40(void* p_state, CDaviIniFile* p_file);
    virtual bool Unk0x44();

    void Unk0x004f43f0(void* p_state, CDaviIniFile* p_file, int p_a, int p_unk);
    void Unk0x004fa1d0(void* p_state, CDaviIniFile* p_file);
    bool Unk0x004ec850(void* p_state);
    bool Unk0x004ec920(void* p_state);
    void Unk0x004f0bf0(void* p_state);

    char m_unk0x04[0xcc - 0x04];
    int m_unk0xcc;                  // 0xcc
    char m_unk0xd0[0xd4 - 0xd0];
    CDaviRCPtr<CUnkEffectMesh> m_unk0xd4; // 0xd4
    CDaviRCPtr<CUnkEffectMesh> m_unk0xd8; // 0xd8
    char m_unk0xdc[0xe0 - 0xdc];
    float m_interval;  // 0xe0
    float m_fadeSpeed; // 0xe4
    char m_unk0xe8[0xf0 - 0xe8];
    int m_rings; // 0xf0
    int m_sides; // 0xf4
    char m_unk0xf8[4];
    float m_radius; // 0xfc
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004f43f0
void CUnkEffectObject::Unk0x004f43f0(void* p_state, CDaviIniFile* p_file, int p_a, int p_unk)
{
}

// FUNCTION: KNIGHTRIDER 0x004fa1d0
void CUnkEffectObject::Unk0x004fa1d0(void* p_state, CDaviIniFile* p_file)
{
    IniSection* section = reinterpret_cast<IniSection*>(
        reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("TRAIL"));
    m_rings = section->GetInt("NrRings", m_rings);
    m_sides = section->GetInt("NrSides", m_sides);
    m_radius = section->GetFloat("Radius", m_radius);
    m_interval = section->GetFloat("Interval", m_interval);
    m_fadeSpeed = section->GetFloat("FadeSpeed", m_fadeSpeed);
    DaviString name = section->ReadString("CloneMaterialFrom", "");
    if (name.Length() != 0) {
        CUnkModelNode model = Unk0x004f96a0(p_state, name);
        CUnkEffectMesh* mesh = model.Unk0x004f9860();
        if (mesh) {
            m_unk0xd4 = mesh;
            Unk0x004e9200(reinterpret_cast<CDaviGameState*>(mesh), false);
        }
    }
}
#pragma auto_inline(on)

inline int AddressOfName(const DaviString& p_name)
{
    return reinterpret_cast<int>(&p_name);
}

class CEffectParticleSystemType : public CUnk0x004bdeb0 {
public:
    CUnkEffectObject* Unk0x004f2de0(
        CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

class CEffectPlanetoidType : public CUnk0x004bdeb0 {
public:
    CUnkEffectObject* Unk0x004f90d0(
        CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

class CEffectTrailType : public CUnk0x004bdeb0 {
public:
    CUnkEffectObject* Unk0x004f9f40(
        CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

// FUNCTION: KNIGHTRIDER 0x004f2de0
CUnkEffectObject* CEffectParticleSystemType::Unk0x004f2de0(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    Unk0x004e9570(p_state.Get(), p_file);
    CUnkEffectObject* object = static_cast<CUnkEffectObject*>(
        Unk0x14(AddressOfName(DaviString::Format("EffectParticleSystem%d", Number()))));
    object->Unk0x004f43f0(p_state.Get(), p_file, p_a, 0);
    object->Unk0x40(p_state.Get(), p_file);
    reinterpret_cast<CAppGameObjectDedicated*>(object)->Unk0x004b7b40(object->Unk0x44());
    return object;
}

// FUNCTION: KNIGHTRIDER 0x004f90d0
CUnkEffectObject* CEffectPlanetoidType::Unk0x004f90d0(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    Unk0x004e9570(p_state.Get(), p_file);
    CUnkEffectObject* object = static_cast<CUnkEffectObject*>(
        Unk0x14(AddressOfName(DaviString::Format("EffectPlanetoid%d", Number()))));
    object->Unk0x40(p_state.Get(), p_file);
    object->m_unk0xd4 = Unk0x004f96a0(p_state.Get(), Unk0x004e9130(p_state.Get())).Unk0x004f9860();
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(p_state.Get(), object->m_unk0xcc);
    reinterpret_cast<CAppGameObjectDedicated*>(object)->Unk0x004b7b40(object->Unk0x44());
    return object;
}

// FUNCTION: KNIGHTRIDER 0x004f9f40
CUnkEffectObject* CEffectTrailType::Unk0x004f9f40(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    Unk0x004e9570(p_state.Get(), p_file);
    CUnkEffectObject* object = static_cast<CUnkEffectObject*>(
        Unk0x14(AddressOfName(DaviString::Format("EffectTrail%d", Number()))));
    object->Unk0x40(p_state.Get(), p_file);
    object->m_unk0xd8 = Unk0x004f96a0(p_state.Get(), Unk0x004e9130(p_state.Get())).Unk0x004f9860();
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(p_state.Get(), object->m_unk0xcc);
    object->Unk0x004fa1d0(p_state.Get(), p_file);
    reinterpret_cast<CAppGameObjectDedicated*>(object)->Unk0x004b7b40(object->Unk0x44());
    return object;
}

// The reader of the bolt's points, at 0x118.
class CUnkBoltPoints {
public:
    void Unk0x004ec1b0(CDaviIniFile* p_file);
};

#pragma auto_inline(off)
struct IniSection;

class CUnkBeamShape {
public:
    void Unk0x004ec1d0(IniSection* p_section); // lightning_beam_settings.cpp
};

// FUNCTION: KNIGHTRIDER 0x004ec1b0
void CUnkBoltPoints::Unk0x004ec1b0(CDaviIniFile* p_file)
{
    reinterpret_cast<CUnkBeamShape*>(this)->Unk0x004ec1d0(
        reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("BOLT")));
}

// FUNCTION: KNIGHTRIDER 0x004ec850
bool CUnkEffectObject::Unk0x004ec850(void* p_state)
{
    bool done = false;
    DaviString name = Unk0x004e9130(p_state);
    if (name.Length() != 0) {
        CUnkModelNode model = Unk0x004f96a0(p_state, name);
        CUnkEffectMesh* mesh = model.Unk0x004f9860();
        if (mesh) {
            m_unk0xd4 = mesh;
            Unk0x004e9200(reinterpret_cast<CDaviGameState*>(mesh), false);
            done = true;
        }
    }
    return done;
}

// FUNCTION: KNIGHTRIDER 0x004ec920
bool CUnkEffectObject::Unk0x004ec920(void* p_state)
{
    bool done = false;
    DaviString name = Unk0x004e9160(p_state);
    if (name.Length() != 0) {
        CUnkModelNode model = Unk0x004f96a0(p_state, name);
        CUnkEffectMesh* mesh = model.Unk0x004f9860();
        if (mesh) {
            m_unk0xd8 = mesh;
            Unk0x004e9200(reinterpret_cast<CDaviGameState*>(mesh), false);
            done = true;
        }
    }
    else {
        m_unk0xd8 = static_cast<CUnkEffectMesh*>(p_state);
    }
    return done;
}

class CUnkSceneGroup;

class CEffectGlowableTexture {
public:
    void Unk0x004f0cb0(CUnkSceneGroup* p_node, int p_depth); // effect_glowing_shapes.cpp
};

// FUNCTION: KNIGHTRIDER 0x004f0bf0
void CUnkEffectObject::Unk0x004f0bf0(void* p_state)
{
    DaviString name = Unk0x004e9130(p_state);
    if (name.Length() != 0) {
        CUnkModelNode model = Unk0x004f96a0(p_state, name);
        CUnkEffectMesh* mesh = model.Unk0x004f9860();
        if (mesh) {
            reinterpret_cast<CEffectGlowableTexture*>(this)->Unk0x004f0cb0(reinterpret_cast<CUnkSceneGroup*>(mesh), 0);
            Unk0x004e9200(reinterpret_cast<CDaviGameState*>(mesh), false);
        }
    }
    else {
        reinterpret_cast<CEffectGlowableTexture*>(this)->Unk0x004f0cb0(static_cast<CUnkSceneGroup*>(p_state), 0);
    }
}
#pragma auto_inline(on)


class CUnkModeUser {
public:
    bool Unk0x004e9980() const; // tiny_methods2.cpp
};

class CUnkGlowEffect {
public:
    void Unk0x004f0f00(); // effect_updates.cpp
};

class CUnkReadThenDone {
public:
    void Unk0x004b8340(IniSection* p_section, void* p_unk); // tiny_calls2.cpp
};

// The animation of a texture's glow; its constructor is not written yet.
class CUnkGlowAnimation : public CDaviRC {
public:
    CUnkGlowAnimation();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    char m_unk0x08[0x1c - 0x08];
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004b86b0
CUnkGlowAnimation::CUnkGlowAnimation()
{
}
#pragma auto_inline(on)

class CEffectBolt {
public:
    void Unk0x004eca10(void* p_state, CDaviIniFile* p_file); // bolt_skins_reading.cpp
};

class CEffectBoltType : public CUnk0x004bdeb0 {
public:
    CUnkEffectObject* Unk0x004ebea0(
        CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

class CEffectRealTimeEnvMapType : public CUnk0x004bdeb0 {
public:
    CUnkEffectObject* Unk0x004f95e0(
        CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

class CEffectGlowableTextureType : public CUnk0x004bdeb0 {
public:
    CUnkEffectObject* Unk0x004f0980(
        CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

// FUNCTION: KNIGHTRIDER 0x004ebea0
CUnkEffectObject* CEffectBoltType::Unk0x004ebea0(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    Unk0x004e9570(p_state.Get(), p_file);
    CUnkEffectObject* object = static_cast<CUnkEffectObject*>(
        Unk0x14(AddressOfName(DaviString::Format("EffectBolt%d", Number()))));
    object->Unk0x40(p_state.Get(), p_file);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(p_state.Get(), object->m_unk0xcc);
    reinterpret_cast<CUnkBoltPoints*>(reinterpret_cast<char*>(object) + 0x118)->Unk0x004ec1b0(p_file);
    object->Unk0x004ec850(p_state.Get());
    object->Unk0x004ec920(p_state.Get());
    reinterpret_cast<CEffectBolt*>(object)->Unk0x004eca10(p_state.Get(), p_file);
    if (object->m_unk0xd8.Get()) {
        reinterpret_cast<CDaviGameObject*>(object)->Unk0x004b9740(object->m_unk0xd8.Get(), true);
    }
    reinterpret_cast<CAppGameObjectDedicated*>(object)->Unk0x004b7b40(
        reinterpret_cast<CUnkModeUser*>(object)->Unk0x004e9980());
    return object;
}

// FUNCTION: KNIGHTRIDER 0x004f95e0
CUnkEffectObject* CEffectRealTimeEnvMapType::Unk0x004f95e0(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    Unk0x004e9570(p_state.Get(), p_file);
    CUnkEffectObject* object = static_cast<CUnkEffectObject*>(
        Unk0x14(AddressOfName(DaviString::Format("EffectRealTimeEnvMap%d", Number()))));
    object->Unk0x40(p_state.Get(), p_file);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(p_state.Get(), object->m_unk0xcc);
    reinterpret_cast<CAppGameObjectDedicated*>(object)->Unk0x004b7b40(object->Unk0x44());
    return object;
}

// Does not match yet: the section and the animation are kept in each other's registers.
// FUNCTION: KNIGHTRIDER 0x004f0980
CUnkEffectObject* CEffectGlowableTextureType::Unk0x004f0980(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    Unk0x004e9570(p_state.Get(), p_file);
    CUnkEffectObject* object = static_cast<CUnkEffectObject*>(
        Unk0x14(AddressOfName(DaviString::Format("EffectGlowableTexture%d", Number()))));
    object->Unk0x40(p_state.Get(), p_file);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(p_state.Get(), object->m_unk0xcc);
    IniSection* section = p_file->FindSection("GlowAnimation");
    if (section) {
        CUnkGlowAnimation* animation = new CUnkGlowAnimation;
        *reinterpret_cast<CDaviRCPtr<CUnkGlowAnimation>*>(&object->m_unk0xd4) = animation;
        reinterpret_cast<CUnkReadThenDone*>(animation)->Unk0x004b8340(section, p_state.Get());
        object->Unk0x004f0bf0(p_state.Get());
        reinterpret_cast<CUnkGlowEffect*>(object)->Unk0x004f0f00();
    }
    reinterpret_cast<CAppGameObjectDedicated*>(object)->Unk0x004b7b40(object->Unk0x44());
    return object;
}

class CUnk0x004e9ce0 {
public:
    void Unk0x004e9ce0(); // small_methods.cpp
};

// The controller of an effect's animation, seen as the object it is made into. Its members are in
// effect_animation_controller.h.
class CEffectAnimationController : public CUnkEffectObject {
public:
    void Unk0x004e9cf0(void* p_state, int p_level); // effect_controller_collecting.cpp
    void Unk0x004e9fc0(CDaviIniFile* p_file, void* p_state); // effect_animation_settings.cpp
};

class CEffectAnimationControllerType : public CUnk0x004bdeb0 {
public:
    CEffectAnimationController* Unk0x004e9a60(
        CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

// FUNCTION: KNIGHTRIDER 0x004e9a60
CEffectAnimationController* CEffectAnimationControllerType::Unk0x004e9a60(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    Unk0x004e9570(p_state.Get(), p_file);
    DaviString name = DaviString::Format("%s_%d", "EffectAnimationController", Number());
    CEffectAnimationController* object =
        static_cast<CEffectAnimationController*>(Unk0x004bdeb0(reinterpret_cast<int>(&name)));
    object->Unk0x40(p_state.Get(), p_file);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(p_state.Get(), object->m_unk0xcc);
    object->Unk0x004e9cf0(p_state.Get(), p_a);
    // In this class 0xd8 is no pointer but the number of controllers that were found, and 0xe3 below is m_running.
    if (!object->m_unk0xd8.Get()) {
        reinterpret_cast<CUnk0x004e9ce0*>(object)->Unk0x004e9ce0();
    } else {
        object->Unk0x004e9fc0(p_file, p_state.Get());
    }
    if (*(reinterpret_cast<const char*>(object) + 0xe3)) {
        reinterpret_cast<CDaviGameObject*>(object)->Unk0x004b9740(p_state.Get(), true);
    }
    reinterpret_cast<CAppGameObjectDedicated*>(object)->Unk0x004b7b40(object->Unk0x44());
    return object;
}

// Three more object types that make their objects: water, a race animation and a time controller's animation.

void Unk0x004b7f70(void* p_node);

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

struct CUnkNodeKind {
    const char* m_name;
    const CUnkNodeKind* m_base;
};

// A node of the engine's tree, as far as the walk shows it.
class CUnkWalkedNode {
public:
    virtual void V00();
    virtual const CUnkNodeKind* GetType() const; // vtable+0x04

    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkNodeKind* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    int m_refs; // 0x04
    char m_unk0x08[0xe4 - 0x08];
    CUnkWalkedNode** m_children; // 0xe4: of a group
    int m_unk0xe8;
    unsigned int m_count; // 0xec
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

static inline CUnkWalkedNode* CastGroup(CUnkWalkedNode* p_node)
{
    return p_node ? (p_node->IsKindOf(&g_unk0x0065cdb0) ? p_node : 0) : 0;
}

// A property of a node, of which only the flags are used.
struct CUnkNodeProperty {
    char m_unk0x00[8];
    unsigned short m_flags; // 0x08
};

class CUnkPropertyHolder {
public:
    CUnkNodeProperty* Unk0x0058c6f0(const void* p_type); // the engine's
};

class CUnkChildType;
extern CUnkChildType g_unk0x00659fd8; // child_removal.cpp

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004b7f70
void Unk0x004b7f70(void* p_node)
{
    CUnkWalkedNode* node = static_cast<CUnkWalkedNode*>(p_node);
    CUnk0x004820c0* named = static_cast<CUnk0x004820c0*>(p_node);
    if (!named->Unk0x004820c0()) {
        return;
    }
    if (!strcmp(reinterpret_cast<const char*>(named->Unk0x004820c0()), "Scene Root")) {
        return;
    }
    if (CastGroup(node)) {
        CUnkNodeProperty* property = reinterpret_cast<CUnkPropertyHolder*>(node)->Unk0x0058c6f0(&g_unk0x00659fd8);
        if (property) {
            property->m_flags = property->m_flags & 0xfff8 | 8;
        }
    }
    CUnkWalkedNode* group = CastGroup(node);
    if (group) {
        for (unsigned int i = 0; i < group->m_count; i++) {
            if (group->m_children[i]) {
                Unk0x004b7f70(group->m_children[i]);
            }
        }
    }
}

// The object of a time controller's animation, as far as it is set up here.
class CUnkTimeAnimation : public CDaviGameObject {
public:
    void Unk0x0052d360(void* p_state);
    void Unk0x0052d510(CDaviIniFile* p_file);
};

// STUB: KNIGHTRIDER 0x0052d510
void CUnkTimeAnimation::Unk0x0052d510(CDaviIniFile* p_file)
{
}
#pragma auto_inline(on)

class CDaviRaceGameObjectAnimationType;

class CDaviRaceGameObjectAnimation {
public:
    CDaviRaceGameObjectAnimation(void* p_name, CDaviRaceGameObjectAnimationType* p_type); // object_constructors.cpp

    char m_unk0x00[0x3c];
    int m_unk0x3c; // 0x3c
    char m_unk0x40[0x94 - 0x40];
    bool m_unk0x94;  // 0x94
    void* m_unk0x98; // 0x98
    char m_unk0x9c[0xc4 - 0x9c];

    void* Unk0x98() const { return m_unk0x94 ? m_unk0x98 : 0; }
};

class CGOTimeControllerAnimationType : public CUnk0x004bdeb0 {
public:
    CUnkTimeAnimation* Unk0x0052d0e0(
        CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

class CDaviRaceGameObjectAnimationType : public CUnk0x004bdeb0 {
public:
    CDaviRaceGameObjectAnimation* Unk0x0052c660(
        CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

// FUNCTION: KNIGHTRIDER 0x0052d0e0
CUnkTimeAnimation* CGOTimeControllerAnimationType::Unk0x0052d0e0(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    DaviString name = DaviString::Format("%s_%d", "GOTimeControllerAnimation", Number());
    CUnkTimeAnimation* object = static_cast<CUnkTimeAnimation*>(Unk0x004bdeb0(reinterpret_cast<int>(&name)));
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(p_state.Get(), object->m_unk0x3c);
    object->Unk0x0052d360(p_state.Get());
    object->Unk0x0052d510(p_file);
    object->Unk0x004b9740(p_state.Get(), true);
    return object;
}

// FUNCTION: KNIGHTRIDER 0x0052c660
CDaviRaceGameObjectAnimation* CDaviRaceGameObjectAnimationType::Unk0x0052c660(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    DaviString name;
    name = DaviString::Format("Animation%d", Number());
    CDaviRaceGameObjectAnimation* object = new CDaviRaceGameObjectAnimation(&name, this);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(p_state.Get(), object->m_unk0x3c);
    static_cast<CUnkSceneNode*>(object->Unk0x98())->Unk0x0056af70(0.0f, true);
    Unk0x004b7f70(object->Unk0x98());
    return object;
}

// The water object; its constructor is in davi_game_object_water.cpp.
struct CDaviGameObjectWater {
    CDaviGameObjectWater(void* p_name, void* p_type, float p_a, float p_b, float p_c, float p_d);

    char m_unk0x00[0x3c];
    int m_unk0x3c; // 0x3c
    char m_unk0x40[0xf8 - 0x40];
};

class CDaviGameObjectWaterType : public CUnk0x004bdeb0 {
public:
    CDaviGameObjectWater* Unk0x0052bff0(
        CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

class CUnkStatics0x0052be50 {
public:
    static DaviString s_unk0x0065c37c; // static_members_52be50.cpp
};

// FUNCTION: KNIGHTRIDER 0x0052bff0
CDaviGameObjectWater* CDaviGameObjectWaterType::Unk0x0052bff0(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    DaviString name = DaviString::Format("%s%_d", Unk0x0048dda0(p_state.Get()).Text(), Number());
    IniSection* settings = reinterpret_cast<IniSection*>(
        reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210(CUnkStatics0x0052be50::s_unk0x0065c37c.Text()));
    CDaviGameObjectWater* object = new CDaviGameObjectWater(&name,
        this,
        settings->GetFloatOrAdd("waveamp", 5.0f),
        settings->GetFloatOrAdd("wavetime", 5.0f),
        settings->GetFloatOrAdd("waveperiodX", 3.0f),
        settings->GetFloatOrAdd("waveperiodY", 3.0f));
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(p_state.Get(), object->m_unk0x3c);
    reinterpret_cast<CDaviGameObject*>(object)->Unk0x004b9740(p_state.Get(), true);
    return object;
}


class CDaviGameObjectDummyType {
public:
    void* Unk0x004b99a0(CDaviRCPtr<CDaviGameState> p_state, int p_unk0, int p_unk1, int p_unk2);
};

// A dummy has no object of its own: only the node of the state is shown.
// FUNCTION: KNIGHTRIDER 0x004b99a0
void* CDaviGameObjectDummyType::Unk0x004b99a0(CDaviRCPtr<CDaviGameState> p_state, int p_unk0, int p_unk1, int p_unk2)
{
    CDaviRCPtr<CUnkSceneNode> scene(p_state->m_unk0x18);
    Unk0x0048deb0(scene, p_state.Get());
    scene->Unk0x0056af70(0.0f, true);
    return 0;
}
