// The constructor of the camera that follows a vehicle, how it stays above the ground and how it looks at its
// target. The class names are the game's (from its RTTI); the member names are ours. The vtable is annotated where the
// destructor is.

#include "camera_property_static_base.h"

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    void Normalise()
    {
        float length = static_cast<float>(sqrt(m_y * m_y + (m_x * m_x + m_z * m_z)));
        if (length > 0.000001f) {
            float scale = g_unk0x0060e420 / length;
            m_x *= scale;
            m_y *= scale;
            m_z *= scale;
        }
        else {
            m_x = 0.0f;
            m_y = 0.0f;
            m_z = 0.0f;
        }
    }

    float m_x;
    float m_y;
    float m_z;
};

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp

class CDaviCameraPropertyDynamic : public CDaviCameraProperty {
public:
    CDaviCameraPropertyDynamic();
    virtual ~CDaviCameraPropertyDynamic();
};

class CDaviCameraPropertyDynamicFollow : public CDaviCameraPropertyDynamic {
public:
    CDaviCameraPropertyDynamicFollow();
    virtual ~CDaviCameraPropertyDynamicFollow();

    int m_unk0x0c;
};

class CDaviCameraPropertyDynamicFollowOutside : public CDaviCameraPropertyDynamicFollow {
public:
    CDaviCameraPropertyDynamicFollowOutside(); // camera_dynamic_constructors.cpp
    virtual ~CDaviCameraPropertyDynamicFollowOutside();

    CUnkTriple3 m_unk0x10;
    CUnkTriple3 m_unk0x1c;
};

extern int* g_unk0x00659444; // leaf_methods_elements.cpp

// What tells how high the ground is.
class CUnkGround {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual float V48(int* p_unk);
};

struct CUnkCameraWorld {
    char m_unk0x00[0x64];
    CUnkGround* m_ground; // 0x64
};

struct CUnkCameraStep {
    int m_unk0x00;
    float m_time; // 0x04
    int m_unk0x08;
    CUnkCameraWorld* m_world; // 0x0c
};

struct CUnkFollowedNode {
    char m_unk0x00[0x50];
    CUnkTriple3 m_place; // 0x50
};

struct CUnkFollowed {
    CUnkFollowedNode* Node() { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x94];
    bool m_hasNode; // 0x94
    char m_unk0x95[0x98 - 0x95];
    CUnkFollowedNode* m_node; // 0x98
};

struct CUnkFollowedRef {
    char m_unk0x00[0x08];
    CUnkFollowed* m_object; // 0x08
};

struct CUnkTurn {
    float m_entry[3][3]; // 0x00
};

class CAppCameraPropertyFollowVehicle : public CDaviCameraPropertyDynamicFollowOutside {
public:
    CAppCameraPropertyFollowVehicle();
    virtual ~CAppCameraPropertyFollowVehicle();
    void Unk0x00402440(const CUnkCameraStep* p_step);
    void Unk0x00402fb0(const CUnkCameraStep* p_step);
    CUnkTurn Unk0x0041eb80(const CUnkTriple3& p_direction);

    int m_first;           // 0x28
    int m_second;          // 0x2c
    CUnkTriple3 m_unk0x30; // 0x30
    CUnkTriple3 m_unk0x3c; // 0x3c
    CUnkTriple3 m_unk0x48; // 0x48
    float m_unk0x54;       // 0x54
    float m_unk0x58;       // 0x58
    int m_unk0x5c;         // 0x5c
    int m_unk0x60;         // 0x60
    bool m_unk0x64;        // 0x64
    float m_unk0x68;       // 0x68
    float m_unk0x6c;       // 0x6c
    CUnkTriple3 m_unk0x70; // 0x70
    CUnkTriple3 m_unk0x7c; // 0x7c
    float m_lift;          // 0x88
    float m_wantedLift;    // 0x8c
};

// FUNCTION: KNIGHTRIDER 0x00401a00
CAppCameraPropertyFollowVehicle::CAppCameraPropertyFollowVehicle()
    : m_first(0), m_second(0), m_unk0x30(g_unk0x0065ce60), m_unk0x3c(g_unk0x0065ce60), m_unk0x48(g_unk0x0065ce60),
      m_unk0x54(50.0f), m_unk0x58(10.0f), m_unk0x5c(0), m_unk0x64(true), m_unk0x68(10.0f), m_unk0x6c(2.0f),
      m_unk0x70(g_unk0x0065ce60), m_unk0x7c(g_unk0x0065ce60), m_lift(0.0f), m_wantedLift(0.0f)
{
    m_unk0x10 = CUnkTriple3(0.0f, 10.0f, 10.0f);
    m_unk0x1c = CUnkTriple3(0.0f, -100.0f, 30.0f);
}

// Moves the camera slowly to the height it should have above the ground.
// FUNCTION: KNIGHTRIDER 0x00402440
void CAppCameraPropertyFollowVehicle::Unk0x00402440(const CUnkCameraStep* p_step)
{
    CUnkGround* ground = p_step->m_world->m_ground;
    if (ground) {
        float height = ground->V48(g_unk0x00659444);
        CUnkTriple3 place = reinterpret_cast<CUnkFollowedRef*>(m_second)->m_object->Node()->m_place;
        float above = m_unk0x48.m_z - place.m_z;
        if (height > 0.0f && above > height) {
            m_wantedLift = above - height;
        }
        else {
            m_wantedLift = 0.0f;
        }
        float time = p_step->m_time;
        float part = time * m_unk0x6c;
        if (part > g_unk0x0060e420) {
            part = g_unk0x0060e420;
        }
        m_lift = (g_unk0x0060e420 - part) * m_lift + part * m_wantedLift;
        m_unk0x48.m_z -= m_lift;
    }
}

#pragma auto_inline(off)
// LIKELY a method of a base class: other cameras call it with their own this pointer.
// STUB: KNIGHTRIDER 0x0041eb80
CUnkTurn CAppCameraPropertyFollowVehicle::Unk0x0041eb80(const CUnkTriple3& p_direction)
{
    return CUnkTurn();
}
#pragma auto_inline(on)

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // maker_factory_methods.cpp

    void SetTurn(const CUnkTurn& p_turn) { m_turn = p_turn; }

    char m_unk0x00[0x2c];
    CUnkTurn m_turn;     // 0x2c
    CUnkTriple3 m_place; // 0x50
};

// Puts the engine's camera in its place and turns it to what it looks at.
// FUNCTION: KNIGHTRIDER 0x00402fb0
void CAppCameraPropertyFollowVehicle::Unk0x00402fb0(const CUnkCameraStep* p_step)
{
    CUnkSceneNode* camera = reinterpret_cast<CUnkSceneNode*>(g_unk0x00659444);
    CUnkTriple3 direction = m_unk0x30 - m_unk0x3c;
    direction.Normalise();
    camera->SetTurn(Unk0x0041eb80(direction));
    camera->m_place = m_unk0x3c;
    camera->Unk0x0056af70(0.0f, true);
}
