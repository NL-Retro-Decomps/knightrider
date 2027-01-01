// The camera that takes its place from the camera animation of the intro. The class names are the game's (from its
// RTTI); the names of the functions and members are ours.

#include "camera_property_static_base.h"

class CUnkChildType;
extern CUnkChildType g_unk0x00659fd8; // child_removal.cpp
extern int* g_unk0x00659444;          // leaf_methods_elements.cpp: the engine's camera

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTurn {
    float m_entry[3][3]; // 0x00
};

struct CUnkAnimationLength {
    char m_unk0x00[0x18];
    float m_end; // 0x18
};

class CUnkAnimationHolder {
public:
    CUnkAnimationLength* Unk0x0058c6f0(const CUnkChildType* p_type); // the engine's: the animation of a node
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp

    void SetTurn(const CUnkTurn& p_turn) { m_turn = p_turn; }

    char m_unk0x00[0x2c];
    CUnkTurn m_turn;     // 0x2c
    CUnkTriple3 m_place; // 0x50
};

// The three getters of the animation: its time and the nodes of the camera and of what it looks at
// (trivial_methods.cpp).
class CUnk0x0043af30 {
public:
    float Unk0x0043af30();
};

class CUnk0x0043af40 {
public:
    int Unk0x0043af40();
};

class CUnk0x0043af50 {
public:
    int Unk0x0043af50();
};

class CDaviGameObjectIntroCameraAnimation {
public:
    CUnkAnimationHolder* GetObject() const { return m_loaded ? m_object : 0; }
    float Time() { return reinterpret_cast<CUnk0x0043af30*>(this)->Unk0x0043af30(); }
    CUnkSceneNode* Camera()
    {
        return reinterpret_cast<CUnkSceneNode*>(reinterpret_cast<CUnk0x0043af40*>(this)->Unk0x0043af40());
    }
    CUnkSceneNode* CameraTarget()
    {
        return reinterpret_cast<CUnkSceneNode*>(reinterpret_cast<CUnk0x0043af50*>(this)->Unk0x0043af50());
    }

    char m_unk0x00[0x94];
    bool m_loaded;                 // 0x94
    CUnkAnimationHolder* m_object; // 0x98
};

struct CUnkFollowed;

struct CUnkFollowedRef {
    char m_unk0x00[0x08];
    CUnkFollowed* m_object; // 0x08
};

// A pointer to an object through the reference that the object shares with all who point to it.
struct CUnkFollowedPtr {
    CUnkFollowed* Get() const
    {
        if (!m_ref) {
            return 0;
        }
        return m_ref->m_object;
    }

    CUnkFollowedRef* m_ref; // 0x00
};

struct CUnkCameraStep;

// The functions are declared where they are written (camera_follow_vehicle_constructor.cpp).
class CAppCameraPropertyFollowVehicle {
public:
    CUnkTurn Unk0x0041eb80(const CUnkTriple3& p_direction);
};

class CDaviCameraPropertyDynamic : public CDaviCameraProperty {
public:
    CDaviCameraPropertyDynamic();
    virtual ~CDaviCameraPropertyDynamic();
};

class CDaviCameraPropertyDynamicFollow : public CDaviCameraPropertyDynamic {
public:
    CDaviCameraPropertyDynamicFollow();
    virtual ~CDaviCameraPropertyDynamicFollow();

    CUnkFollowed* Followed() const { return m_followed.Get(); }

    CUnkFollowedPtr m_followed; // 0x0c
};

class CDaviCameraPropertyDynamicFollowOutside : public CDaviCameraPropertyDynamicFollow {
public:
    CDaviCameraPropertyDynamicFollowOutside();
    virtual ~CDaviCameraPropertyDynamicFollowOutside();

    CUnkTurn TurnTo(const CUnkTriple3& p_direction)
    {
        return reinterpret_cast<CAppCameraPropertyFollowVehicle*>(this)->Unk0x0041eb80(p_direction);
    }

    CUnkTriple3 m_target; // 0x10
    CUnkTriple3 m_eye;    // 0x1c
};

class CAppCameraPropertyAnimation : public CDaviCameraPropertyDynamicFollowOutside {
public:
    CAppCameraPropertyAnimation();
    virtual ~CAppCameraPropertyAnimation();
    void Unk0x0043afb0(const CUnkCameraStep* p_step); // vtable+0x0c of 0x0060fe5c

    CDaviGameObjectIntroCameraAnimation* m_animation; // 0x28
};

// Puts the engine's camera where the camera of the animation is and turns it to the target, until the animation ends.
// When the object of the animation is not loaded, the original too calls 0x0058c6f0 with null (0x0043afe9).
// FUNCTION: KNIGHTRIDER 0x0043afb0
void CAppCameraPropertyAnimation::Unk0x0043afb0(const CUnkCameraStep* p_step)
{
    if (Followed() && m_animation) {
        CUnkAnimationLength* length = m_animation->GetObject()->Unk0x0058c6f0(&g_unk0x00659fd8);
        if (length) {
            float end = length->m_end;
            if (m_animation->Time() >= end) {
                return;
            }
        }
        CUnkTriple3 place = m_animation->Camera()->m_place;
        CUnkTriple3 target = m_animation->CameraTarget()->m_place;
        CUnkSceneNode* camera = reinterpret_cast<CUnkSceneNode*>(g_unk0x00659444);
        camera->SetTurn(TurnTo(target - place));
        camera->m_place = place;
        camera->Unk0x0056af70(-1.0f, true);
    }
}
