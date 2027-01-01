// The constructor of the briefing, with the two cameras that it uses. The names of the classes of cameras are the game's
// (from its RTTI); which names are ours is in briefing_state.h. The vtable is annotated where the destructor is.

#define DAVI_RC_CALLS_DELETE_THIS

#include "briefing_state.h"

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

class CDaviGameObjectIntroCameraAnimation;

// The constructors are in camera_dynamic_constructors.cpp and camera_follow_static_constructor.cpp; the members have the
// names of camera_animation_following.cpp.
class CDaviCameraPropertyDynamicFollowOutside : public CDaviRC {
public:
    void SetTarget(const CUnkTriple3& p_value) { m_target = p_value; }
    void SetEye(const CUnkTriple3& p_value) { m_eye = p_value; }

    int m_unk0x08[2];
    CUnkTriple3 m_target; // 0x10
    CUnkTriple3 m_eye;    // 0x1c
};

class CDaviCameraPropertyDynamicFollowStatic : public CDaviCameraPropertyDynamicFollowOutside {
public:
    CDaviCameraPropertyDynamicFollowStatic();

    char m_unk0x28[0x54 - 0x28];
};

class CAppCameraPropertyAnimation : public CDaviCameraPropertyDynamicFollowOutside {
public:
    CAppCameraPropertyAnimation();

    CDaviGameObjectIntroCameraAnimation* m_animation; // 0x28
};

// The name that leaf_methods_three.cpp has for this state.
class CUnkResultScreen {
public:
    void Unk0x0040b9d0(); // leaf_methods_three.cpp
};

// FUNCTION: KNIGHTRIDER 0x0040b6f0
CAppGameStateBriefing::CAppGameStateBriefing(CAppGameStateGame* p_game, int p_count)
    : CAppGameState(0, CDaviRCPtr<CUnkHeld>()), m_game(p_game), m_sound(-1), m_unk0x60(0), m_unk0x8c(false),
      m_count(p_count)
{
    m_unk0x15 = false;
    m_follow = new CDaviCameraPropertyDynamicFollowStatic;
    m_follow->SetTarget(CUnkTriple3(0.0f, 0.0f, 0.0f));
    m_follow->SetEye(CUnkTriple3(0.0f, -100.0f, 30.0f));
    m_animation = new CAppCameraPropertyAnimation;
    m_animation->SetTarget(CUnkTriple3(0.0f, 0.0f, 0.0f));
    m_animation->SetEye(CUnkTriple3(0.0f, 0.0f, 0.0f));
    reinterpret_cast<CUnkResultScreen*>(this)->Unk0x0040b9d0();
}
