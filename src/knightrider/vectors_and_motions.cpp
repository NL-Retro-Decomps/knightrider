// Small sums with vectors of the vehicles, the effects and the camera. CPhysicalControllerMotion, CRayCastWheelInfo,
// CEffectParticleLaunchPad and CEffectParticleLaunchPadSettings are the game's names (from its RTTI), the others are
// ours.

#include "launch_pad_settings.h"

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0
extern const float g_unk0x0060f730; // float_constants.cpp: 0.1

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVector3 operator+(const CUnkVector3& p_other) const
    {
        return CUnkVector3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkVector3 operator-(const CUnkVector3& p_other) const
    {
        return CUnkVector3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkVector3 operator*(float p_scale) const { return CUnkVector3(m_x * p_scale, m_y * p_scale, m_z * p_scale); }
    void operator+=(const CUnkVector3& p_other)
    {
        m_x += p_other.m_x;
        m_y += p_other.m_y;
        m_z += p_other.m_z;
    }
    float Length() const { return static_cast<float>(sqrt(m_x * m_x + m_y * m_y + m_z * m_z)); }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTriple3;
extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp

template <class T>
inline const T& Larger(const T& p_a, const T& p_b)
{
    return p_a < p_b ? p_b : p_a;
}

struct CUnkBall {
    CUnkBall(const CUnkVector3& p_centre, float p_radius) : m_centre(p_centre), m_radius(p_radius) {}

    CUnkVector3 m_centre; // 0x00
    float m_radius;       // 0x0c
};

// The ball around two points, with some room.
// FUNCTION: KNIGHTRIDER 0x004ed650
CUnkBall Unk0x004ed650(const CUnkVector3& p_from, const CUnkVector3& p_to)
{
    CUnkVector3 centre = (p_from + p_to) * 0.5f;
    float radius = (p_from - p_to).Length() * 0.5f;
    float tenth = radius;
    tenth *= g_unk0x0060f730;
    float room = Larger(tenth, 50.0f);
    return CUnkBall(centre, radius + room);
}

float Unk0x004de9a0(float p_from, float p_to); // driver_settings.cpp

struct CUnkEmitSettings {
    char m_unk0x00[0x18];
    float m_share; // 0x18
    char m_unk0x1c[0x54 - 0x1c];
    float m_slowest; // 0x54
    float m_fastest; // 0x58
};

// As in particle_pad_speed.cpp, where 0x004f15a0 uses all of both.
class CUnkScaledPlace {
public:
    float m_turn[3][3];  // 0x00
    CUnkVector3 m_place; // 0x24
    float m_scale;       // 0x30
};

// CONFIRMED that it is this class: 0x004f1dc0 is in the vtables of three classes below it (0x0061454c, 0x00614584 and
// 0x006145a0).
class CEffectParticleLaunchPad {
public:
    void Unk0x004f1dc0(CUnkVector3* p_place, CUnkVector3* p_speed, const CUnkEmitSettings* p_settings);
    CUnkVector3 Unk0x004f1730();

    char m_unk0x00[0x08];
    CUnkScaledPlace m_before; // 0x08
    CUnkScaledPlace m_now;    // 0x3c
    float m_time;             // 0x70
    char m_unk0x74[0x84 - 0x74];
    CEffectParticleLaunchPadSettings* m_settings; // 0x84
};

#pragma auto_inline(off)
// How fast it moves: the way from the place it had, over the time since.
// FUNCTION: KNIGHTRIDER 0x004f1730
CUnkVector3 CEffectParticleLaunchPad::Unk0x004f1730()
{
    if (m_time > 0.0f) {
        CUnkVector3 now = m_now.m_place;
        CUnkVector3 before = m_before.m_place;
        return (now - before) * (g_unk0x0060e420 / m_time);
    }
    return reinterpret_cast<const CUnkVector3&>(g_unk0x0065ce60);
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004f1dc0
void CEffectParticleLaunchPad::Unk0x004f1dc0(
    CUnkVector3* p_place, CUnkVector3* p_speed, const CUnkEmitSettings* p_settings)
{
    m_settings->Unk0x004f1070(&m_now, p_place, p_speed);
    *p_speed = *p_speed * Unk0x004de9a0(p_settings->m_slowest, p_settings->m_fastest);
    float share = p_settings->m_share;
    *p_speed += Unk0x004f1730() * share;
}

// The engine's vectors and matrices.
struct CUnkEngineAxis {
    CUnkEngineAxis() {}
    CUnkEngineAxis(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
    float m_unk0x0c;
};

// A turn in three rows. CONFIRMED that there are two sizes: 0x004cd770 makes one of 0x30 bytes, 0x004cc1d0 one of 0x40,
// both with 0x004454e0.
class CUnkEngineMatrix3 {
public:
    CUnkEngineMatrix3() {}
    CUnkEngineMatrix3(const CUnkEngineAxis& p_first, int p_unk, const CUnkEngineAxis& p_second);

    float m_rows[3][4]; // 0x00
};

// The same with a place.
class CUnkEngineMatrix : public CUnkEngineMatrix3 {
public:
    CUnkEngineMatrix() {}
    CUnkEngineMatrix(const CUnkEngineAxis& p_first, int p_unk, const CUnkEngineAxis& p_second)
        : CUnkEngineMatrix3(p_first, p_unk, p_second)
    {
    }
    void Unk0x00445e20(const CUnkEngineAxis& p_from, CUnkEngineAxis& p_to) const;
    float At(int p_row, int p_index) const { return m_rows[p_row][p_index]; }
    void Column(int p_index, CUnkEngineAxis& p_to) const
    {
        p_to.m_x = At(0, p_index);
        p_to.m_y = At(1, p_index);
        p_to.m_z = At(2, p_index);
    }

    float m_position[4]; // 0x30
};

class CUnkEngineTurn {
public:
    CUnkEngineTurn(const CUnkEngineMatrix& p_matrix);

    float m_unk0x00[4];
};

class CUnkEngineBody {
public:
    void Unk0x0044a800(CUnkEngineMatrix& p_matrix) const;
    void Unk0x0044b180(const CUnkEngineAxis& p_place, const CUnkEngineAxis& p_push);

    char m_unk0x00[0x110];
    CUnkEngineMatrix m_matrix; // 0x110
};

void Unk0x004d0980(CUnkVector3& p_vector); // tiny_methods2.cpp

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x004454e0
// CUnkEngineMatrix3::CUnkEngineMatrix3

CUnkEngineMatrix3::CUnkEngineMatrix3(const CUnkEngineAxis& p_first, int p_unk, const CUnkEngineAxis& p_second)
{
}

// LIBRARY: KNIGHTRIDER 0x00445e20
// CUnkEngineMatrix::Unk0x00445e20

void CUnkEngineMatrix::Unk0x00445e20(const CUnkEngineAxis& p_from, CUnkEngineAxis& p_to) const
{
}

// LIBRARY: KNIGHTRIDER 0x004494a0
// CUnkEngineTurn::CUnkEngineTurn

CUnkEngineTurn::CUnkEngineTurn(const CUnkEngineMatrix& p_matrix)
{
}

// LIBRARY: KNIGHTRIDER 0x0044a800
// CUnkEngineBody::Unk0x0044a800

void CUnkEngineBody::Unk0x0044a800(CUnkEngineMatrix& p_matrix) const
{
}

// LIBRARY: KNIGHTRIDER 0x0044b180
// CUnkEngineBody::Unk0x0044b180

void CUnkEngineBody::Unk0x0044b180(const CUnkEngineAxis& p_place, const CUnkEngineAxis& p_push)
{
}
#pragma auto_inline(on)

class CUnkPushedObject {
public:
    void Unk0x004cccb0(const CUnkVector3& p_place, const CUnkVector3& p_push);

    char m_unk0x00[0x0c];
    CUnkEngineBody* m_body; // 0x0c
};

// Pushes the body at a place. Which argument is which is STRONGLY SUPPORTED: the first goes through the whole matrix of
// the body (0x00445e20), as the place of an actuator does (physvehicle_actuator_push.cpp).
// FUNCTION: KNIGHTRIDER 0x004cccb0
void CUnkPushedObject::Unk0x004cccb0(const CUnkVector3& p_place, const CUnkVector3& p_push)
{
    CUnkEngineMatrix matrix;
    m_body->Unk0x0044a800(matrix);
    CUnkVector3 place = p_place;
    CUnkVector3 push = p_push;
    Unk0x004d0980(place);
    Unk0x004d0980(push);
    CUnkEngineAxis enginePlace(place.m_x, place.m_y, place.m_z);
    CUnkEngineAxis enginePush(push.m_x, push.m_y, push.m_z);
    CUnkEngineAxis turned;
    matrix.Unk0x00445e20(enginePlace, turned);
    m_body->Unk0x0044b180(turned, enginePush);
}

class CPhysicalControllerMotion {
public:
    virtual void Unk0x004cc1d0(int p_unk0, int p_unk1);
    void Unk0x00441780(const CUnkEngineTurn& p_turn);
    void Unk0x004cc260(int p_unk0, int p_unk1); // physvehicle_turning.cpp

    char m_unk0x04[0x5c - 0x04];
    CUnkEngineBody* m_body; // 0x5c: the moving part itself (CUnkEngineCore in physvehicle_turning.cpp), not the body around it
    float m_angle;          // 0x60
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00441780
// CPhysicalControllerMotion::Unk0x00441780

void CPhysicalControllerMotion::Unk0x00441780(const CUnkEngineTurn& p_turn)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004cc1d0
void CPhysicalControllerMotion::Unk0x004cc1d0(int p_unk0, int p_unk1)
{
    CUnkEngineAxis front;
    CUnkEngineAxis up;
    const CUnkEngineMatrix& at = m_body->m_matrix;
    at.Column(1, front);
    at.Column(2, up);
    up.m_x = -static_cast<float>(sin(m_angle));
    CUnkEngineMatrix matrix(front, 1, up);
    CUnkEngineTurn turn(matrix);
    Unk0x00441780(turn);
    Unk0x004cc260(p_unk0, p_unk1);
}

class CRayCastWheelInfo {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual bool IsTouching(); // vtable+0x14
    const CUnkVector3& Place()
    {
        if (!m_unk0x11) {
            Unk0x004d19e0();
        }
        return m_place;
    }

    char m_unk0x04[0x11 - 0x04];
    bool m_unk0x11; // 0x11
    char m_unk0x12[0x50 - 0x12];
    CUnkVector3 m_place; // 0x50

private:
    void Unk0x004d19e0();
};

struct CUnkTouchingCar {
    char m_unk0x00[0xd8];
    CRayCastWheelInfo* m_wheels[4]; // 0xd8
};

class CUnkSmokingCar {
public:
    CUnkVector3 Unk0x004290b0();

    char m_unk0x00[0x9c];
    CUnkTouchingCar* m_car; // 0x9c
    int m_side;             // 0xa0
    char m_unk0xa4[0x110 - 0xa4];
    CUnkVector3 m_place; // 0x110
};

// FUNCTION: KNIGHTRIDER 0x004290b0
CUnkVector3 CUnkSmokingCar::Unk0x004290b0()
{
    int back = 2;
    int front = 0;
    CUnkTouchingCar* car = m_car;
    if (m_side == 2) {
        back = 3;
        front = 1;
    }
    int index = back;
    bool touching = true;
    if (!car->m_wheels[back]->IsTouching()) {
        if (car->m_wheels[front]->IsTouching()) {
            index = front;
        }
        else {
            touching = false;
        }
    }
    CUnkVector3 place;
    if (touching) {
        place = car->m_wheels[index]->Place();
        m_place = place;
    }
    else {
        place = m_place;
    }
    return place;
}
