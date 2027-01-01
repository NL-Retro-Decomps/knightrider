// How the camera of the sky box keeps the sky box with the engine's camera. CDaviCameraPropertyStaticSkyBox,
// CDaviGameObjectSkyBox, CDaviGameObject, CDaviObjectWithRefProp and CDaviObjectRefProp are the game's names (from its
// RTTI), the others are ours.

#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "davi_rc_ptr.h"

extern int* g_unk0x00659444; // leaf_methods_elements.cpp: the engine's camera
extern int g_unk0x00659448;  // leaf_methods_elements.cpp: the player of the field of view
extern int g_unk0x0065944c;  // leaf_getters_50.cpp: LIKELY the scene that is drawn

class CDaviGameState {
public:
    void AddRef() { m_refs++; }
    void Release() { reinterpret_cast<CDaviRC*>(this)->Release(); }

    void* m_table;
    int m_refs; // 0x04
};

// The counted pointer whose copy is a call; CDaviGameState is the type that the copy has in our symbols.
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

class CDaviObjectRefProp;
class CDaviGameObject;

template <class T>
class CDaviObjectPtr;

// What the look-up of the referred object gives.
template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr();

    CDaviRCPtr<CDaviGameState> m_ref; // 0x00
};

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

// Through another return type, because the result is released by 0x0043b680, the destructor of a CDaviObjectPtr. See
// ai_goal_cutting_off.cpp.
typedef CDaviObjectPtr<CDaviGameObject> (CDaviObjectWithRefProp::*CUnkGetRef)();

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

struct CUnkMatrix;

class CUnkTurner {
public:
    void Unk0x004bd9e0(const CUnkMatrix& p_matrix); // leaf_methods_five.cpp
};

struct CUnkColour;

class CUnkPainter {
public:
    void Unk0x004bda20(const CUnkColour& p_colour); // tiny_methods.cpp
};

struct CUnkMineEvent;

class CUnkMinePart {
public:
    void Unk0x004b7510(CUnkMineEvent* p_event); // mine_states.cpp: the step of an object
};

struct CUnkNodeOwner;

class CUnk0x004b7660 {
public:
    void Unk0x004b7660(CUnkNodeOwner* p_owner); // list_member_owner.cpp
};

// A pointer by value.
class CUnk0x004a6b10 {
public:
    CUnk0x004a6b10(void* p_object) : m_object(p_object) {}

    void* m_object;
};

class CUnkSetMember {
public:
    void Unk0x004b7630(CUnk0x004a6b10 p_next); // kind_and_state_steps.cpp
};

// The level: CDaviGameLevel of game_level_constructor.cpp.
class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // level_object_adding.cpp
};

class CUnkPreFovPlayer {
public:
    void Unk0x00485630(float p_across, float p_upward); // leaf_methods_three.cpp

    float Across() const { return m_across; }
    float Upward() const { return m_upward; }

    char m_unk0x00[0x0c];
    float m_across; // 0x0c
    float m_upward; // 0x10
};

// The engine's camera.
class CUnkCameraNode {
public:
    const CUnkMatrix& Turn() const { return *reinterpret_cast<const CUnkMatrix*>(m_turn); }
    const CUnkColour& Colour() const { return *reinterpret_cast<const CUnkColour*>(m_colour); }

    char m_unk0x00[0x2c];
    char m_turn[0x24]; // 0x2c
    char m_unk0x50[0x16c - 0x50];
    char m_colour[0x1c]; // 0x16c
};

// sky_box_making.cpp describes it too.
class CDaviGameObjectSkyBox {
public:
    char m_unk0x00[0xc8];
    CUnkPreFovPlayer* m_camera; // 0xc8: the CDaviNiCamera of sky_box_making.cpp
};

class CUnkSky : public CDaviRC {
public:
    CDaviGameObjectSkyBox* m_box; // 0x08
};

class CUnk0x0052ee70 {
public:
    int Unk0x0052ee70(); // leaf_getters.cpp: the object of a pointer
};

// A weak pointer to the sky box: it holds what stands for the object.
template <>
class CDaviRCPtr<CUnkSky> {
public:
    ~CDaviRCPtr();

    CDaviGameObjectSkyBox* Object() const { return !m_object ? 0 : m_object->m_box; }
    CDaviGameObjectSkyBox* operator->() const { return m_object->m_box; }
    void Hold(CUnkMarked* p_value) { reinterpret_cast<CUnk0x004c5b50*>(this)->Unk0x004c5b50(p_value); }
    void Set(CDaviGameObjectSkyBox* p_box)
    {
        if (!p_box) {
            Hold(0);
        }
        else {
            CDaviRCPtr<CDaviGameState> found((reinterpret_cast<CDaviObjectWithRefProp*>(p_box)
                                                 ->*reinterpret_cast<CUnkGetRef>(
                                                     &CDaviObjectWithRefProp::Unk0x004da710))()
                                                 .m_ref);
            Hold(reinterpret_cast<CUnkMarked*>(found.Get()));
        }
    }

    CUnkSky* m_object;
};

class CUnkSkyStatics {
public:
    static CDaviRCPtr<CUnkSky> s_sky; // static_pointer_6591e4.cpp
};

// What a camera is given in each frame.
struct CUnkSkySource {
    char m_unk0x00[0x0c];
    CUnkLevelObjects* m_level; // 0x0c
};

CDaviGameObjectSkyBox* Unk0x004bd770(CUnkSkySource* p_source); // sky_box_making.cpp

class CDaviCameraPropertyStaticSkyBox {
public:
    void Unk0x0041fa60(CUnkSkySource* p_step); // vtable+0x0c of 0x0060ef10
};

// Makes the sky box and puts it in the level when there is none, and gives it the turn, the colour and the angles of view
// of the engine's camera.
// FUNCTION: KNIGHTRIDER 0x0041fa60
void CDaviCameraPropertyStaticSkyBox::Unk0x0041fa60(CUnkSkySource* p_step)
{
    if (!CUnkSkyStatics::s_sky.Object()) {
        CUnkSkyStatics::s_sky.Set(Unk0x004bd770(p_step));
        CUnkNodeOwner* scene = reinterpret_cast<CUnkNodeOwner*>(g_unk0x0065944c);
        reinterpret_cast<CUnk0x004b7660*>(CUnkSkyStatics::s_sky.operator->())->Unk0x004b7660(scene);
        reinterpret_cast<CUnkSetMember*>(reinterpret_cast<CUnk0x0052ee70*>(&CUnkSkyStatics::s_sky)->Unk0x0052ee70())
            ->Unk0x004b7630(scene);
        p_step->m_level->Unk0x004b5560(CUnkSkyStatics::s_sky.Object());
    }
    reinterpret_cast<CUnkTurner*>(CUnkSkyStatics::s_sky.operator->())
        ->Unk0x004bd9e0(reinterpret_cast<CUnkCameraNode*>(g_unk0x00659444)->Turn());
    reinterpret_cast<CUnkPainter*>(CUnkSkyStatics::s_sky.operator->())
        ->Unk0x004bda20(reinterpret_cast<CUnkCameraNode*>(g_unk0x00659444)->Colour());
    CUnkPreFovPlayer* view = reinterpret_cast<CUnkPreFovPlayer*>(g_unk0x00659448);
    CUnkSkyStatics::s_sky->m_camera->Unk0x00485630(view->Across(), view->Upward());
    reinterpret_cast<CUnkMinePart*>(CUnkSkyStatics::s_sky.operator->())
        ->Unk0x004b7510(reinterpret_cast<CUnkMineEvent*>(p_step));
}
