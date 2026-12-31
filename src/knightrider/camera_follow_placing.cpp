// How the cameras that follow an object put the engine's camera in its place, frame by frame. The class names are the
// game's (from its RTTI); the names of the functions and members are ours.

#include "camera_property_static_base.h"

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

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
    void SetSum(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
    {
        m_x = p_a.m_x + p_b.m_x;
        m_y = p_a.m_y + p_b.m_y;
        m_z = p_a.m_z + p_b.m_z;
    }
    bool operator==(const CUnkTriple3& p_other) const
    {
        return m_x == p_other.m_x && m_y == p_other.m_y && m_z == p_other.m_z;
    }
    double Length() const
    {
        return sqrt(m_x * m_x + m_y * m_y + m_z * m_z);
    }
    void Normalise()
    {
        float length = Length();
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

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// The same three numbers, with the constructor that the original calls (tiny_methods.cpp).
struct CUnkThree : public CUnkTriple3 {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0
};

struct CUnkTurn {
    CUnkTurn() {}

    CUnkTriple3 Unk0x005b2e00(const CUnkTriple3& p_point) const; // turns a point
    void GetColumn(int p_column, CUnkTriple3& p_values) const
    {
        p_values.m_x = m_entry[0][p_column];
        p_values.m_y = m_entry[1][p_column];
        p_values.m_z = m_entry[2][p_column];
    }
    void SetColumn(int p_column, const CUnkTriple3& p_values)
    {
        m_entry[0][p_column] = p_values.m_x;
        m_entry[1][p_column] = p_values.m_y;
        m_entry[2][p_column] = p_values.m_z;
    }

    float m_entry[3][3]; // 0x00
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp

    void SetTurn(const CUnkTurn& p_turn) { m_turn = p_turn; }

    char m_unk0x00[0x2c];
    CUnkTurn m_turn;          // 0x2c
    CUnkTriple3 m_place;      // 0x50
    char m_unk0x5c[0x60 - 0x5c];
    CUnkTurn m_worldTurn;     // 0x60
    CUnkTriple3 m_worldPlace; // 0x84
};

struct CUnkFollowed {
    CUnkSceneNode* Node() { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x94];
    bool m_hasNode; // 0x94
    char m_unk0x95[0x98 - 0x95];
    CUnkSceneNode* m_node; // 0x98
};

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

struct CUnkCameraStep {
    int m_unk0x00;
    float Time() const { return m_time; }

    float m_time; // 0x04
};

extern int* g_unk0x00659444; // leaf_methods_elements.cpp: the engine's camera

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

class CDaviCameraPropertyDynamicFollowInside : public CDaviCameraPropertyDynamicFollow {
public:
    CDaviCameraPropertyDynamicFollowInside();
    virtual ~CDaviCameraPropertyDynamicFollowInside();
    void Unk0x0041e6b0(const CUnkCameraStep* p_step);

    CUnkTriple3 m_eye; // 0x10
};

class CDaviCameraPropertyDynamicFollowOutside : public CDaviCameraPropertyDynamicFollow {
public:
    CDaviCameraPropertyDynamicFollowOutside();
    virtual ~CDaviCameraPropertyDynamicFollowOutside();
    void Unk0x0041eda0(const CUnkCameraStep* p_step);

    CUnkTurn Unk0x0041e890(const CUnkTriple3& p_direction); // a turn along the direction
    CUnkTurn TurnTo(const CUnkTriple3& p_direction)
    {
        return reinterpret_cast<CAppCameraPropertyFollowVehicle*>(this)->Unk0x0041eb80(p_direction);
    }

    CUnkTriple3 m_target; // 0x10
    CUnkTriple3 m_eye;    // 0x1c
};

class CDaviCameraPropertyDynamicFollowSide : public CDaviCameraPropertyDynamicFollowOutside {
public:
    CDaviCameraPropertyDynamicFollowSide();
    virtual ~CDaviCameraPropertyDynamicFollowSide();
    void Unk0x0041f270(const CUnkCameraStep* p_step);

    bool m_otherSide; // 0x28
    float m_distance; // 0x2c
};

class CDaviCameraPropertyDynamicFollowRotate : public CDaviCameraPropertyDynamicFollowOutside {
public:
    CDaviCameraPropertyDynamicFollowRotate();
    virtual ~CDaviCameraPropertyDynamicFollowRotate();
    void Unk0x0041f040(const CUnkCameraStep* p_step);

    bool m_unk0x28;
    float m_angle;    // 0x2c
    float m_distance; // 0x30
    float m_speed;    // 0x34
};

// The camera looks out from a place inside the object.
// FUNCTION: KNIGHTRIDER 0x0041e6b0
void CDaviCameraPropertyDynamicFollowInside::Unk0x0041e6b0(const CUnkCameraStep* p_step)
{
    if (Followed()) {
        CUnkSceneNode* camera = reinterpret_cast<CUnkSceneNode*>(g_unk0x00659444);
        CUnkTriple3 place = Followed()->Node()->m_worldPlace;
        CUnkTurn turn = Followed()->Node()->m_worldTurn;
        CUnkTurn view;
        CUnkTriple3 side;
        CUnkTriple3 up;
        CUnkTriple3 front;
        turn.GetColumn(1, side);
        turn.GetColumn(2, up);
        turn.GetColumn(0, front);
        view.SetColumn(0, side);
        view.SetColumn(1, up);
        view.SetColumn(2, front);
        CUnkTriple3 offset;
        offset = turn.Unk0x005b2e00(m_eye);
        camera->SetTurn(view);
        // Only this order of the terms, found by trying, gives the original.
        camera->m_place = CUnkThree(place.m_x + offset.m_x, offset.m_y + place.m_y, offset.m_z + place.m_z);
        camera->Unk0x0056af70(0.0f, true);
    }
}

// The camera looks from one place near the object to another.
// Does not match yet: a copy of the turn and one store of the target come a few instructions later in the original.
// FUNCTION: KNIGHTRIDER 0x0041eda0
void CDaviCameraPropertyDynamicFollowOutside::Unk0x0041eda0(const CUnkCameraStep* p_step)
{
    if (Followed()) {
        CUnkSceneNode* camera = reinterpret_cast<CUnkSceneNode*>(g_unk0x00659444);
        CUnkTriple3 direction;
        Followed()->Node()->m_turn.GetColumn(1, direction);
        direction.Normalise();
        CUnkTriple3 place = Followed()->Node()->m_worldPlace;
        CUnkTurn turn;
        turn = Unk0x0041e890(direction);
        CUnkTriple3 target;
        target.SetSum(place, m_target);
        CUnkTriple3 eye = place + turn.Unk0x005b2e00(m_eye);
        if (target == eye) {
            turn = TurnTo(direction);
        }
        else {
            target = CUnkThree(target.m_x - eye.m_x, target.m_y - eye.m_y, target.m_z - eye.m_z);
            turn = TurnTo(target);
        }
        camera->SetTurn(turn);
        camera->m_place = eye;
        camera->Unk0x0056af70(0.0f, true);
    }
}

// The camera goes round the object.
// FUNCTION: KNIGHTRIDER 0x0041f040
void CDaviCameraPropertyDynamicFollowRotate::Unk0x0041f040(const CUnkCameraStep* p_step)
{
    if (Followed()) {
        CUnkSceneNode* camera = reinterpret_cast<CUnkSceneNode*>(g_unk0x00659444);
        CUnkTurn turn = Followed()->Node()->m_turn;
        CUnkTriple3 place = Followed()->Node()->m_worldPlace;
        m_angle += p_step->Time() * m_speed * 0.01745329238474369f;
        if (m_angle > 360.0f) {
            m_angle -= 360.0f;
        }
        if (m_angle < -360.0f) {
            m_angle += 360.0f;
        }
        CUnkTriple3 offset(
            static_cast<float>(sin(m_angle)) * m_distance, static_cast<float>(cos(m_angle)) * -m_distance, m_eye.m_z);
        CUnkTriple3 target(place.m_x + m_target.m_x, place.m_y + m_target.m_y, place.m_z + m_target.m_z);
        CUnkTriple3 eye = place + turn.Unk0x005b2e00(offset);
        target = target - eye;
        camera->SetTurn(TurnTo(target));
        camera->m_place = eye;
        camera->Unk0x0056af70(0.0f, true);
    }
}

// The camera stays at one side of the object.
// FUNCTION: KNIGHTRIDER 0x0041f270
void CDaviCameraPropertyDynamicFollowSide::Unk0x0041f270(const CUnkCameraStep* p_step)
{
    if (Followed()) {
        CUnkSceneNode* camera = reinterpret_cast<CUnkSceneNode*>(g_unk0x00659444);
        CUnkTurn turn = Followed()->Node()->m_turn;
        CUnkTriple3 place = Followed()->Node()->m_worldPlace;
        CUnkTriple3 offset(m_otherSide ? -m_distance : m_distance, 0.0f, m_eye.m_z);
        CUnkTriple3 target(place.m_x + m_target.m_x, place.m_y + m_target.m_y, place.m_z + m_target.m_z);
        CUnkTriple3 eye = place + turn.Unk0x005b2e00(offset);
        target = target - eye;
        camera->SetTurn(TurnTo(target));
        camera->m_place = eye;
        camera->Unk0x0056af70(0.0f, true);
    }
}
