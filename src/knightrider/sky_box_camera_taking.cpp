// Giving out a camera for a sky box. CDaviGameObjectSkyBoxType, CDaviNiScene, CDaviNiCamera, CDaviRC and CDaviRCPtr are
// the game's names (from its RTTI and its templates), the others are ours.

#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkTriple3 {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTurn {
    CUnkTurn() {}

    float m_entry[3][3]; // 0x00
};

struct CUnkAboveTurn {
    void Unk0x005b2ba0(float p_angle); // upright_placing.cpp: a turn about the third axis
};

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp
extern float g_unk0x0065cca0;       // LIKELY pi, defined in corona_quad_sizing.cpp

class CUnkSkyGroup;

// A node of the engine.
class CUnkSkyNode {
public:
    virtual ~CUnkSkyNode();
    // clang-format off
    virtual void V04(); virtual void V08(); virtual void V0c(); virtual void V10(); virtual void V14();
    virtual void V18(); virtual void V1c(); virtual void V20(); virtual void V24(); virtual void V28();
    virtual void V2c(); virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c(); virtual void V50();
    virtual void V54(); virtual void V58(); virtual void V5c();
    // clang-format on
    virtual void Update(float p_time, bool p_all); // vtable+0x60

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    CUnkSkyGroup* m_parent; // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CUnkTurn m_turn;     // 0x2c
    CUnkTriple3 m_place; // 0x50
};

// A node with others below it.
class CUnkSkyGroup : public CUnkSkyNode {
public:
    // clang-format off
    virtual void V64(); virtual void V68(); virtual void V6c(); virtual void V70(); virtual void V74();
    virtual void V78(); virtual void V7c(); virtual void V80(); virtual void V84(); virtual void V88();
    virtual void V8c(); virtual void V90(); virtual void V94(); virtual void V98();
    // clang-format on
    virtual void Attach(CUnkSkyNode* p_child, bool p_first);      // vtable+0x9c
    virtual CDaviRCPtr<CUnkSkyNode> Detach(CUnkSkyNode* p_child); // vtable+0xa0
};

class CUnkMarkerNode {
public:
    CUnkMarkerNode(); // 0x00580770, the engine's
    virtual ~CUnkMarkerNode();

    char m_unk0x04[0x110 - 0x04];
};

// Found by trying: its release is in place here, while that of CDaviRC (0x00401c40) is a call.
class CDaviNiCamera : public CDaviRC {
public:
    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    CUnkSkyNode* m_node; // 0x08
};

// As in ni_scene.h, without the base and with the row in parts.
class CDaviNiScene {
public:
    CDaviRCPtr<CDaviNiCamera> Unk0x0048a4b0(); // scene_camera_making.cpp: one more camera

    // Through another type of the same function, so that the pointer it gives is released by a call, as in the original.
    // The camera stays, because 0x0048a4b0 also puts it in the scene's row of counted pointers.
    CDaviNiCamera* MakeCamera()
    {
        typedef CDaviRCPtr<CDaviRC> (CDaviNiScene::*Make)();
        return static_cast<CDaviNiCamera*>((this->*reinterpret_cast<Make>(&CDaviNiScene::Unk0x0048a4b0))().Get());
    }

    char m_unk0x00[0x08];
    CUnkSkyGroup* m_scene; // 0x08
    char m_unk0x0c[0x14 - 0x0c];
    CDaviNiCamera** m_cameras; // 0x14
    int m_cameraCount;         // 0x18
};

// STRONGLY SUPPORTED: 0x004bd2e0 is a function of this class. 0x004bd0e0, which is in its table (0x00613144), fills the same
// scene at 0x40, and 0x004bd770 calls 0x004bd2e0 on the type that it finds as "SkyBox".
class CDaviGameObjectSkyBoxType {
public:
    CDaviRCPtr<CDaviNiCamera> Unk0x004bd2e0();

    char m_unk0x00[0x34];
    float m_degrees;       // 0x34
    float m_height;        // 0x38
    DaviString m_model;    // 0x3c
    CDaviNiScene* m_scene; // 0x40, counted
    int m_unk0x44;
    int m_given; // 0x48
};

// The camera goes below a node of its own, which has the turn and the height of the type, and that goes in the scene.
// FUNCTION: KNIGHTRIDER 0x004bd2e0
CDaviRCPtr<CDaviNiCamera> CDaviGameObjectSkyBoxType::Unk0x004bd2e0()
{
    CDaviRCPtr<CDaviNiCamera> camera;
    CDaviNiScene* scene = m_scene;
    if (m_given >= scene->m_cameraCount) {
        // All are given out: a new one, at the place of the first.
        CDaviNiCamera* made = scene->MakeCamera();
        CUnkSkyNode* node = made->m_node;
        node->m_place = scene->m_cameras[0]->m_node->m_place;
        node->Update(-1.0f, true);
        m_given++;
        camera = made;
    }
    else {
        int next = m_given++;
        camera = scene->m_cameras[next];
    }
    camera->m_node->Update(-1.0f, true);
    CUnkSkyNode* node = camera->m_node;
    if (node->m_parent) {
        node->m_parent->Detach(node);
    }
    CUnkSkyGroup* group = reinterpret_cast<CUnkSkyGroup*>(new CUnkMarkerNode);
    CUnkTriple3 place = g_unk0x0065ce60;
    place.m_z += m_height;
    group->m_place = place;
    CUnkTurn turn;
    reinterpret_cast<CUnkAboveTurn&>(turn).Unk0x005b2ba0(g_unk0x0065cca0 * m_degrees * (1.0f / 180.0f));
    group->m_turn = turn;
    group->Attach(camera->m_node, false);
    m_scene->m_scene->Attach(group, false);
    group->Update(-1.0f, true);
    return camera;
}
