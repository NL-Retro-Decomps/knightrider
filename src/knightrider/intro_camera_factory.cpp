// What makes a camera animation of the intro. CDaviGameObjectIntroCameraAnimationType and CDaviGameState are the
// game's names (from its RTTI); the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node
void Unk0x004b7f70(void* p_node);       // maker_factory_methods.cpp

extern DaviString g_unk0x00659248; // static_names_split.cpp: the name of the camera
extern DaviString g_unk0x00659350; // static_names_split.cpp: the name of its target

class CUnkChildType;
extern CUnkChildType g_unk0x00659fd8; // child_removal.cpp
extern int g_unk0x0065cdb0;           // name_links.cpp: the type of a group

struct CUnkWalked;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

// The nested choice makes the compiler test the result again, as the original does.
inline CUnkWalker* Cast(const void* p_type, CUnkWalker* p_object)
{
    return p_object ? (p_object->Unk0x0043abd0(static_cast<const CUnkWalked*>(p_type)) ? p_object : 0) : 0;
}

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

class CUnkSceneNode {
public:
    virtual ~CUnkSceneNode();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    void AddRef() { m_refs++; }
    void Unk0x0056af70(float p_time, bool p_unk); // maker_factory_methods.cpp

    int m_refs; // 0x04
};

struct CUnkTurn {
    float m_values[9];
};

struct CUnkPlace {
    float m_x;
    float m_y;
    float m_z;
};

class CDaviGameState {
public:
    virtual ~CDaviGameState();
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
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void Unk0x9c(void* p_child, int p_unk); // vtable+0x9c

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
    char m_unk0x5c[0xe4 - 0x5c];
    CUnkWalker** m_children; // 0xe4
    char m_unk0xe8[0xec - 0xe8];
    unsigned int m_childCount; // 0xec
};

bool Unk0x0048deb0(CDaviRCPtr<CUnkSceneNode> p_scene, CDaviGameState* p_node); // start_position.cpp

// A camera of the engine; its constructor is annotated in maker_factory_methods.cpp.
class CUnkMarkerNode : public CDaviGameState {
public:
    CUnkMarkerNode();

    char m_unk0xf0[0x110 - 0xf0];
};

class CUnkNodeProperty {
public:
    char m_unk0x00[0x08];
    unsigned short m_flags; // 0x08
};

class CUnkPropertyHolder {
public:
    CUnkNodeProperty* Unk0x0058c6f0(const void* p_type); // the engine's
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

struct CUnkIntroCamera {
    char m_unk0x00[0x3c];
    int m_unk0x3c; // 0x3c
    char m_unk0x40[0xd0 - 0x40];
    DaviString m_unk0xd0;       // 0xd0
    CUnkWalker* m_camera;       // 0xd4
    CUnkWalker* m_cameraTarget; // 0xd8
};

class CUnk0x0043af40 {
public:
    int Unk0x0043af40(); // trivial_methods.cpp
};

class CUnk0x0043af50 {
public:
    int Unk0x0043af50(); // trivial_methods.cpp
};

class CUnk0x004bdeb0 {
public:
    void* Unk0x004bdeb0(int p_unk); // small_methods.cpp
};

class CDaviGameObjectIntroCameraAnimationType : public CUnk0x004bdeb0 {
public:
    CUnkIntroCamera* Unk0x0043a970(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);

    int Number() const { return m_number; }

    char m_unk0x00[0x0c];
    int m_number; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0043a970
CUnkIntroCamera* CDaviGameObjectIntroCameraAnimationType::Unk0x0043a970(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int, int)
{
    DaviString name = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.Get()).Text(), Number());
    CUnkIntroCamera* object = static_cast<CUnkIntroCamera*>(Unk0x004bdeb0(reinterpret_cast<int>(&name)));
    CDaviSettingCategory* settings =
        reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("IntroCameraAnimation");
    object->m_unk0xd0 = settings
                            ->Unk0x004dca10("Name", "None")
                            ->Unk0x004dd850();

    for (unsigned int i = 0; i < p_state->m_childCount; i++) {
        CUnkWalker* child = Cast(&g_unk0x0065cdb0, p_state->m_children[i]);
        if (child) {
            const char* name = reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(child)->Unk0x004820c0());
            if (!_stricmp(g_unk0x00659248.Text(), name)) {
                object->m_camera = child;
            }
            name = reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(child)->Unk0x004820c0());
            if (!_stricmp(g_unk0x00659350.Text(), name)) {
                object->m_cameraTarget = child;
            }
        }
    }

    CUnkMarkerNode* camera = new CUnkMarkerNode;
    camera->m_unk0x50 = p_state->m_unk0x50;
    camera->m_unk0x2c = p_state->m_unk0x2c;
    camera->Unk0x9c(reinterpret_cast<void*>(reinterpret_cast<CUnk0x0043af40*>(object)->Unk0x0043af40()), 0);
    camera->Unk0x9c(reinterpret_cast<void*>(reinterpret_cast<CUnk0x0043af50*>(object)->Unk0x0043af50()), 0);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(camera, object->m_unk0x3c);

    CDaviRCPtr<CUnkSceneNode> scene(p_state->m_unk0x18);
    Unk0x0048deb0(scene, p_state.Get());
    reinterpret_cast<CDaviGameState*>(scene.Get())->Unk0x9c(camera, 0);
    scene->Unk0x0056af70(0.0f, true);
    Unk0x004b7f70(reinterpret_cast<void*>(reinterpret_cast<CUnk0x0043af40*>(object)->Unk0x0043af40()));
    Unk0x004b7f70(reinterpret_cast<void*>(reinterpret_cast<CUnk0x0043af50*>(object)->Unk0x0043af50()));

    CUnkNodeProperty* property =
        reinterpret_cast<CUnkPropertyHolder*>(camera)->Unk0x0058c6f0(&g_unk0x00659fd8);
    if (property) {
        property->m_flags = (property->m_flags & 0xfffc) | 0xc;
    }
    return object;
}
