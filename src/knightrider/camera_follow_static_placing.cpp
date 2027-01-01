// How the camera that stays in one place looks at the object it follows, frame by frame. The class names are the game's
// (from its RTTI); the names of the functions and members are ours.

#include "camera_property_static_base.h"

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0
extern float g_unk0x0065cca0;       // corona_quad_sizing.cpp: LIKELY pi
extern int* g_unk0x00659444;        // leaf_methods_elements.cpp: the engine's camera

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator+(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    double Length() const { return sqrt(m_x * m_x + (m_y * m_y + m_z * m_z)); }
    // One number at a time through a local: found by trying, it has each read again after the length, as the original.
    void Normalise()
    {
        float length = Length();
        if (length > 0.000001f) {
            float scale = g_unk0x0060e420 / length;
            float x = m_x;
            m_x = x * scale;
            float y = m_y;
            m_y = y * scale;
            float z = m_z;
            m_z = z * scale;
        }
        else {
            m_x = 0.0f;
            m_y = 0.0f;
            m_z = 0.0f;
        }
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTurn {
    CUnkTurn() {}
    // A turn about an axis.
    CUnkTurn(float p_angle, const CUnkTriple3& p_axis)
    {
        Unk0x005b2a80(p_angle, p_axis.m_x, p_axis.m_y, p_axis.m_z);
    }

    void Unk0x005b2a80(float p_angle, float p_x, float p_y, float p_z); // rotator_and_wheel_steps.cpp
    CUnkTurn Unk0x005b2c70(const CUnkTurn& p_other) const;              // rotation_results.cpp: one turn after the other

    float m_entry[3][3]; // 0x00
};

// The engine's camera.
class CUnkCameraNode {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c(), V30(), V34();
    virtual void V38(), V3c(), V40(), V44(), V48(), V4c(), V50(), V54(), V58(), V5c();
    virtual void Unk0x60(float p_time, bool p_unk); // vtable+0x60: LIKELY the update, as in leaf_methods_five.cpp

    void SetTurn(const CUnkTurn& p_turn) { m_turn = p_turn; }

    char m_unk0x04[0x2c - 0x04];
    CUnkTurn m_turn;     // 0x2c
    CUnkTriple3 m_place; // 0x50
    char m_unk0x5c[0x13c - 0x5c];
    CUnkTriple3 m_firstAxis;  // 0x13c
    CUnkTriple3 m_secondAxis; // 0x148
};

struct CUnkSceneNode {
    char m_unk0x00[0x84];
    CUnkTriple3 m_worldPlace; // 0x84
};

struct CUnkFollowed {
    CUnkSceneNode* Node() { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x94];
    bool m_hasNode; // 0x94
    char m_unk0x95[0x98 - 0x95];
    CUnkSceneNode* m_node; // 0x98
};

class CLeaf0x004a8580 {
public:
    int Unk0x004a8580(); // leaf_getters_100d.cpp: the object of a pointer
};

struct CUnkCameraStep {
    int m_unk0x00;
    float Time() const { return m_time; }

    float m_time; // 0x04
};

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

    CUnkFollowed* Followed()
    {
        return reinterpret_cast<CUnkFollowed*>(reinterpret_cast<CLeaf0x004a8580*>(&m_followed)->Unk0x004a8580());
    }

    int m_followed; // 0x0c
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

// camera_follow_static_constructor.cpp has the constructor and the settings.
class CDaviCameraPropertyDynamicFollowStatic : public CDaviCameraPropertyDynamicFollowOutside {
public:
    CDaviCameraPropertyDynamicFollowStatic();
    virtual ~CDaviCameraPropertyDynamicFollowStatic();
    void Unk0x0041f5e0(const CUnkCameraStep* p_step); // vtable+0x0c of 0x0060eed8

    CUnkTriple3 m_offset;      // 0x28: the place of the camera
    float m_horizontal;        // 0x34
    float m_vertical;          // 0x38
    float m_angle;             // 0x3c: of the swaying
    float m_speed;             // 0x40
    bool m_hasFixedTarget;     // 0x44
    CUnkTriple3 m_fixedTarget; // 0x48
};

// The camera looks from its own place at the object, or at a fixed place, and sways a little round two of its axes.
// Does not match yet: the first length reads z before y in the original, and here y before z; the second squares copies of
// y and z on the floating-point stack, and here z is squared in its own place.
// FUNCTION: KNIGHTRIDER 0x0041f5e0
void CDaviCameraPropertyDynamicFollowStatic::Unk0x0041f5e0(const CUnkCameraStep* p_step)
{
    if (Followed()) {
        CUnkCameraNode* camera = reinterpret_cast<CUnkCameraNode*>(g_unk0x00659444);
        CUnkTriple3 target = Followed()->Node()->m_worldPlace;
        target = target + m_target;
        if (m_hasFixedTarget) {
            target = m_fixedTarget;
        }
        CUnkTriple3 eye = m_offset;
        target = target - eye;
        camera->SetTurn(TurnTo(target));
        camera->m_place = eye;

        float whole = g_unk0x0065cca0 * 2.0f;
        float degree = whole * 0.0027777778f;
        m_angle += p_step->Time() * m_speed;
        if (m_angle > whole) {
            m_angle -= whole;
        }
        float first = (float) cos(m_angle) * m_vertical * degree;
        float second = (float) sin(m_angle) * m_horizontal * degree;
        eye = camera->m_firstAxis;
        eye.Normalise();
        target = camera->m_secondAxis;
        target.Normalise();
        {
            CUnkTurn firstTurn(first, eye);
            CUnkTurn secondTurn(second, target);
            camera->SetTurn(firstTurn.Unk0x005b2c70(secondTurn).Unk0x005b2c70(camera->m_turn));
        }
        camera->Unk0x60(-1.0f, true);
    }
}
