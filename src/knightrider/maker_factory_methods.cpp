// Two more object type methods that make an object, give it a name and read its settings. The class names are the
// game's (from its RTTI); names with Unk in them, the members and the functions are ours.

#include "app_game_object_dedicated.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

// The setting names, defined in static_names_split.cpp.
extern DaviString g_unk0x00659348;

// GLOBAL: KNIGHTRIDER 0x00631e40
const char* g_unk0x00631e40 = "StaticCamera01";

// GLOBAL: KNIGHTRIDER 0x0063b0bc
bool g_unk0x0063b0bc = true;

DaviString Unk0x0048dda0(void* p_node);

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

    int m_refs; // 0x04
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
};

// The linker kept one copy of equal copy constructors: they are declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
template <>
CDaviRCPtr<CUnkSceneNode>::CDaviRCPtr(const CDaviRCPtr<CUnkSceneNode>& p_other);

void Unk0x0048deb0(CDaviRCPtr<CUnkSceneNode> p_scene, CDaviGameState* p_node);
bool Unk0x004c01a0(CDaviRCPtr<CDaviGameState> p_node, bool p_unk);

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7a00(int p_unk);
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk);
};

class CDaviGameObject {
public:
    char m_unk0x00[0x3c];
    int m_unk0x3c; // 0x3c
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

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004bc650
bool CUnkCollisionPart::Unk0x004bc650()
{
    void* p_first = *(void**)((char*)this + 0x14);
    void* p_second = *(void**)((char*)p_first + 0xc);
    void* p_third = *(void**)((char*)p_second + 0x98);
    return (*(int*)p_third & 0xc) == 4;
}

// STUB: KNIGHTRIDER 0x004c01a0
bool Unk0x004c01a0(CDaviRCPtr<CDaviGameState> p_node, bool p_unk)
{
    return false;
}

// STUB: KNIGHTRIDER 0x0048deb0
void Unk0x0048deb0(CDaviRCPtr<CUnkSceneNode> p_scene, CDaviGameState* p_node)
{
}
#pragma auto_inline(on)
