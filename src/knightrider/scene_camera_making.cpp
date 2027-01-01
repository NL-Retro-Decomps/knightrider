// The camera that is made for a scene. CDaviNiScene and CDaviNiCamera are the game's names (from its RTTI), the others
// are ours.

#include "ni_scene.h"

// Counted in the engine's own way: it goes when the last pointer goes.
class CUnkPlain {
public:
    virtual ~CUnkPlain();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object

    CUnkPlain* m_object;
};

struct CUnkTurn {
    void Unk0x005b2b60(float p_angle); // rotation_results.cpp, the engine's

    float m_entry[3][3];
};

struct CUnkPlace {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkBall {
    CUnkPlace m_centre; // 0x00
    float m_radius;     // 0x0c
};

// What a camera sees: the sides of its view and how near and far.
struct CUnkViewFrustum {
    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
    float m_near;
    float m_far;
};

struct CUnkPort {
    CUnkPort(float p_left, float p_right, float p_top, float p_bottom)
        : m_left(p_left), m_right(p_right), m_top(p_top), m_bottom(p_bottom)
    {
    }

    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp
};

class CUnkViewCamera : public CUnkPlain {
public:
    CUnkViewCamera();     // 0x0056f120, the engine's
    void Unk0x00571270(); // leaf_methods_three.cpp

    char m_unk0x08[0x2c - 0x08];
    CUnkTurn m_turn;   // 0x2c
    CUnkPlace m_place; // 0x50
    char m_unk0x5c[0x154 - 0x5c];
    CUnkViewFrustum m_frustum; // 0x154
    CUnkPort m_port;           // 0x16c
    CUnk0x00517f80 m_scene;    // 0x17c
    char m_unk0x180[0x1b0 - 0x180];
    CUnk0x00517f80 m_renderer; // 0x1b0
    char m_unk0x1b4[0x250 - 0x1b4];
};

struct CUnkApplication {
    char m_unk0x00[0x0c];
    CUnkPlain* m_renderer; // 0x0c
};

extern int g_unk0x0065a51c; // trivial_methods.cpp: the application

extern float g_unk0x00648e3c; // leaf_methods_three.cpp: never nearer than these
extern float g_unk0x00648e40;

// What a camera sees at first.
// GLOBAL: KNIGHTRIDER 0x00638368
float g_unk0x00638368 = -0.364983f;
// GLOBAL: KNIGHTRIDER 0x0063836c
float g_unk0x0063836c = 0.364983f;
// GLOBAL: KNIGHTRIDER 0x00638370
float g_unk0x00638370 = 0.364983f;
// GLOBAL: KNIGHTRIDER 0x00638374
float g_unk0x00638374 = -0.364983f;
extern float g_unk0x00638378; // rotator_and_wheel_steps.cpp
extern float g_unk0x0063837c;

class NiNode;

// The counted pointer to a node, whose constructor is a call (leaf_getters_100c.cpp).
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050

    NiNode* m_object;
};

class CUnkView {
public:
    void Unk0x00485480(); // leaf_methods_five.cpp: works the angles out
};

// The original calls the constructor of CDaviRC (0x00422330) here. With davi_rc.h the compiler puts it in place and
// calls that of a class below it, with and without DAVI_RC_CALLS_BASE_CONSTRUCTOR.
class CDaviRC {
public:
    CDaviRC();
    virtual ~CDaviRC();

    void AddRef() { m_refs++; }

    int m_refs; // 0x04
};

class CDaviNiCamera : public CDaviRC {
public:
    CDaviNiCamera(CUnkViewCamera* p_camera) : m_node(reinterpret_cast<NiNode*>(p_camera)), m_unk0x14(0), m_unk0x18(0)
    {
        reinterpret_cast<CUnkView*>(this)->Unk0x00485480();
    }
    virtual ~CDaviNiCamera();

    CDaviRCPtr<NiNode> m_node; // 0x08
    float m_first;             // 0x0c
    float m_second;            // 0x10
    int m_unk0x14;
    int m_unk0x18;
};

class CFixedProperty;

// The release of these pointers is a call.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940

    CFixedProperty* m_object;
};

template <>
class CDaviRCPtr<CDaviNiCamera> {
public:
    CDaviRCPtr(CDaviNiCamera* p_camera) : m_object(p_camera)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CDaviRCPtr() { reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(this)->~CDaviRCPtr<CFixedProperty>(); }

    CDaviNiCamera* m_object;
};

// The adding to a row of counted pointers, of which the linker kept one copy (davi_array_adds.cpp).
class CUnkAddItemA;

template <>
class DaviArray<CDaviRCPtr<CUnkAddItemA> > {
public:
    void Add(const CDaviRCPtr<CUnkAddItemA>& p_item); // 0x0048fdc0

    void* m_items;
    int m_count;
    int m_capacity;
};

class CUnkSceneGroup : public CUnkPlain {
public:
    CUnkBall Ball() const { return m_ball; }

    char m_unk0x08[0x1c - 0x08];
    CUnkBall m_ball; // 0x1c
};

// Makes a camera that looks at the scene from its middle, and keeps it with the others.
// FUNCTION: KNIGHTRIDER 0x0048a4b0
CDaviRCPtr<CDaviNiCamera> CDaviNiScene::Unk0x0048a4b0()
{
    CDaviRCPtr<CUnkViewCamera> camera = new CUnkViewCamera;
    camera->m_renderer.Unk0x00517f80(reinterpret_cast<CUnkApplication*>(g_unk0x0065a51c)->m_renderer);
    camera->m_scene.Unk0x00517f80(m_scene.Get());
    float nearest = g_unk0x00638378;
    float least = g_unk0x0063837c / g_unk0x00648e40;
    if (nearest < least) {
        nearest = least;
    }
    if (nearest < g_unk0x00648e3c) {
        nearest = g_unk0x00648e3c;
    }
    camera->m_frustum.m_left = g_unk0x00638368;
    camera->m_frustum.m_right = g_unk0x0063836c;
    camera->m_frustum.m_top = g_unk0x00638370;
    camera->m_frustum.m_bottom = g_unk0x00638374;
    camera->m_frustum.m_near = nearest;
    camera->m_frustum.m_far = g_unk0x0063837c;
    camera->Unk0x00571270();
    CUnkTurn turn;
    turn.Unk0x005b2b60(-1.5707964f);
    camera->m_turn = turn;
    camera->m_port = CUnkPort(0.0f, 1.0f, 1.0f, 0.0f);
    CUnkBall ball = m_scene->Ball();
    camera->m_place = ball.m_centre;
    reinterpret_cast<CUnkSceneNode*>(camera.Get())->Unk0x0056af70(0.0f, true);
    CDaviNiCamera* made = new CDaviNiCamera(camera.Get());
    {
        CDaviRCPtr<CDaviNiCamera> item(made);
        reinterpret_cast<DaviArray<CDaviRCPtr<CUnkAddItemA> >&>(m_user.m_cameras)
            .Add(reinterpret_cast<const CDaviRCPtr<CUnkAddItemA>&>(item));
    }
    return made;
}
