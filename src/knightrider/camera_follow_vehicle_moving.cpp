// How the camera that follows a vehicle moves to where it wants to be, and how it stays out of the walls. The class names
// are the game's (from its RTTI); the names of the functions and members are ours.

#include "camera_property_static_base.h"
#include "davi_rc_ptr.h"

#include <math.h>

extern float g_unk0x0063d6f4; // the scale of the engine: 0.1

class CLeaf0x004023f0 {
public:
    float Unk0x004023f0(); // leaf_getters_100c.cpp: the length
};

struct CUnkDirection {
    float Unk0x00402ed0(); // leaf_methods_eight.cpp: makes the length one and gives what it was
};

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    float Dot(const CUnkTriple3& p_other) const
    {
        return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z;
    }
    void operator+=(const CUnkTriple3& p_other)
    {
        m_x = p_other.m_x + m_x;
        m_y = p_other.m_y + m_y;
        m_z = p_other.m_z + m_z;
    }
    float Length() { return reinterpret_cast<CLeaf0x004023f0*>(this)->Unk0x004023f0(); }
    // Makes the length one and gives what it was. LIKELY 0x00402ed0, put in place.
    float Normalise()
    {
        float length = Length();
        if (length > 0.000001f) {
            float scale = 1.0f / length;
            m_x *= scale;
            m_y *= scale;
            m_z *= scale;
        }
        else {
            m_x = 0.0f;
            m_y = 0.0f;
            m_z = 0.0f;
            length = 0.0f;
        }
        return length;
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// The same three numbers, with the constructor that the original calls (tiny_methods.cpp).
struct CUnkThree : public CUnkTriple3 {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0
};

struct CUnkPoint3 {
    CUnkPoint3 Unk0x00402e80(const CUnkPoint3& p_other) const; // small_arrays.cpp: the difference

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// The operators with the constructor as a call. That they are separate from operator- and the constructor above is a
// choice for the match: the original calls 0x0041fcd0 in some places and has it in place in others.
inline CUnkTriple3 Difference(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
{
    return CUnkThree(p_a.m_x - p_b.m_x, p_a.m_y - p_b.m_y, p_a.m_z - p_b.m_z);
}

inline CUnkTriple3 Sum(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
{
    return CUnkThree(p_a.m_x + p_b.m_x, p_a.m_y + p_b.m_y, p_a.m_z + p_b.m_z);
}

inline CUnkTriple3 Times(const CUnkTriple3& p_a, float p_scale)
{
    return CUnkThree(p_a.m_x * p_scale, p_a.m_y * p_scale, p_a.m_z * p_scale);
}

// The same difference as a call, also a choice for the match: the end of 0x00402980 calls 0x00402e80, its start does not.
inline CUnkTriple3 DifferenceByCall(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
{
    return reinterpret_cast<const CUnkTriple3&>(static_cast<const CUnkPoint3&>(
        reinterpret_cast<const CUnkPoint3&>(p_a).Unk0x00402e80(reinterpret_cast<const CUnkPoint3&>(p_b))));
}

struct CUnkVector3;
void Unk0x004d0980(CUnkVector3& p_vector); // tiny_methods2.cpp: from the scale of the game to that of the engine
void Unk0x004d09a0(CUnkVector3& p_vector); // tiny_methods2.cpp: and back

inline void ToEngine(CUnkTriple3& p_vector)
{
    Unk0x004d0980(reinterpret_cast<CUnkVector3&>(p_vector));
}

inline void FromEngine(CUnkTriple3& p_vector)
{
    Unk0x004d09a0(reinterpret_cast<CUnkVector3&>(p_vector));
}

inline float ToEngine(float p_length)
{
    return g_unk0x0063d6f4 * p_length;
}

inline float Root(float p_value)
{
    return (float) sqrt(fabs(p_value));
}

inline float FromEngine(float p_length)
{
    return p_length / g_unk0x0063d6f4;
}

struct CUnkColumn;

class CUnkColumnMatrix {
public:
    void Unk0x00402f30(unsigned int p_column, CUnkColumn& p_out) const;         // matrix_columns.cpp
    void Unk0x00402f70(unsigned int p_column, float p_x, float p_y, float p_z); // matrix_columns.cpp
};

struct CUnkTurn {
    CUnkTurn() {}

    void GetColumn(unsigned int p_column, CUnkTriple3& p_values) const
    {
        reinterpret_cast<const CUnkColumnMatrix*>(this)->Unk0x00402f30(
            p_column, reinterpret_cast<CUnkColumn&>(p_values));
    }

    float m_entry[3][3]; // 0x00
};

// A turn as four numbers, as in vehicle_motion_recording.cpp; there the entries are stored in place, here by calls.
class CUnkFourTurn {
public:
    CUnkFourTurn() {}
    CUnkFourTurn(const CUnkTurn& p_turn) { Unk0x00590750(p_turn); }

    void Unk0x00590750(const CUnkTurn& p_turn); // the engine's
    CUnkFourTurn Unk0x005901f0() const;         // the engine's: all four with the other sign

    float Dot(const CUnkFourTurn& p_other) const
    {
        return p_other.m_w * m_w + (p_other.m_x * m_x + (p_other.m_y * m_y + p_other.m_z * m_z));
    }

    void ToTurn(CUnkTurn& p_turn) const
    {
        float x2 = m_x + m_x;
        float y2 = m_y + m_y;
        float z2 = m_z + m_z;
        float wx = m_w * x2;
        float wy = m_w * y2;
        float wz = m_w * z2;
        float xx = m_x * x2;
        float xy = m_x * y2;
        float xz = m_x * z2;
        float yy = m_y * y2;
        float yz = m_y * z2;
        float zz = m_z * z2;
        CUnkColumnMatrix& matrix = reinterpret_cast<CUnkColumnMatrix&>(p_turn);
        matrix.Unk0x00402f70(0, 1.0f - (yy + zz), xy + wz, xz - wy);
        matrix.Unk0x00402f70(1, xy - wz, 1.0f - (xx + zz), yz + wx);
        matrix.Unk0x00402f70(2, xz + wy, yz - wx, 1.0f - (xx + yy));
    }

    float m_w; // 0x00
    float m_x; // 0x04
    float m_y; // 0x08
    float m_z; // 0x0c
};

// The engine's: what lies a part of the way from one turn to another.
CUnkFourTurn Unk0x005b2720(float p_part, const CUnkFourTurn& p_from, const CUnkFourTurn& p_to);

// The names of kitt_turbo_boost_rays.cpp.
struct CUnkRayPoint {
    void Set(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }

    float m_x, m_y, m_z, m_w;
};

struct CUnkRay {
    CUnkRayPoint m_start;     // 0x00
    CUnkRayPoint m_direction; // 0x10
    float m_length;           // 0x20
    int m_flags;              // 0x24
};

// What a ray hit.
struct CUnkRayHit {
    CUnkRayPoint m_normal; // 0x00
    void* m_object;        // 0x10
    int m_unk0x14[2];
    float m_distance; // 0x1c
};

// The physics engine's, as in physvehicle_rays.cpp, but with the listener as base and with destructors. That each of the
// three has an empty one is STRONGLY SUPPORTED: the table of IVP_Ray_Solver_Min (0x0060e418) has the deleting destructor
// of the listener (0x00402420) in its second slot, and 0x0043ff80, that of 0x0061002c, calls 0x00402970 without setting
// its own table first. So the linker folded them: all end with the table of the listener and nothing else.
// That 0x00440cd0 belongs to the solver is STRONGLY SUPPORTED: 0x00401dc0 and 0x00402530 give it a solver as its object,
// and it looks at 0x48 of it, which 0x0043fec0 fills. 0x00441090 gets the same kind of object from the same two.
class IVP_Ray_Hit_Listener {
public:
    virtual void Unk0x00() = 0;
    virtual ~IVP_Ray_Hit_Listener() {}
};

class IVP_Ray_Solver : public IVP_Ray_Hit_Listener {
public:
    IVP_Ray_Solver(const void* p_ray); // at 0x0043fec0
    virtual ~IVP_Ray_Solver() {}

    void Unk0x00440cd0(void* p_object); // the engine's: looks whether the ray hits the object
    void Unk0x00441090(void* p_world);  // the engine's: looks what the ray hits in the world

    char m_unk0x04[0x4c - 0x04];
};

class IVP_Ray_Solver_Min : public IVP_Ray_Solver {
public:
    IVP_Ray_Solver_Min(const void* p_ray) : IVP_Ray_Solver(p_ray) { m_distance = 1e20f; }
    virtual ~IVP_Ray_Solver_Min() {}
    virtual void Unk0x00();

    // Still the distance that the constructor set: nothing was hit.
    CUnkRayHit* Hit()
    {
        if (m_distance == 1e20f) {
            return 0;
        }
        return &m_hit;
    }

    float m_distance; // 0x4c
    CUnkRayHit m_hit; // 0x50
};

class CPhysicalWorldManager;

struct CUnkCameraWorld {
    char m_unk0x00[0x40];
    CPhysicalWorldManager* m_physics; // 0x40
};

// As in game_level_constructor.cpp, which has the same pointer at 0x14.
class CPhysicalWorldManager {
public:
    char m_unk0x00[0x14];
    void* m_sink; // 0x14: the world of the engine
};

struct CUnkCameraStep {
    float Time() const { return m_time; }

    int m_unk0x00;
    float m_time; // 0x04
    int m_unk0x08;
    CUnkCameraWorld* m_world; // 0x0c
};

struct CUnkFollowedBody {
    void* Node() const { return m_node; }

    char m_unk0x00[0x0c];
    void* m_node; // 0x0c: the object of the engine
};

struct CUnkBodyHolder {
    CUnkFollowedBody* Body() const { return m_body; }

    char m_unk0x00[0x14];
    CUnkFollowedBody* m_body; // 0x14
};

class CVehicle {
public:
    void* Node() const { return m_holder->Body()->Node(); }

    char m_unk0x00[0xc4];
    CUnkBodyHolder* m_holder; // 0xc4
};

// What stands for an object; all who point to the object share it.
class CDaviObjectRefProp : public CDaviRC {
public:
    CVehicle* m_object; // 0x08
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

    CDaviRCPtr<CDaviObjectRefProp> m_followed; // 0x0c
};

class CDaviCameraPropertyDynamicFollowOutside : public CDaviCameraPropertyDynamicFollow {
public:
    CDaviCameraPropertyDynamicFollowOutside();
    virtual ~CDaviCameraPropertyDynamicFollowOutside();

    CUnkTurn Unk0x0041e890(const CUnkTriple3& p_direction); // camera_turn_along.cpp: a turn along the direction

    CUnkTriple3 m_target; // 0x10
    CUnkTriple3 m_eye;    // 0x1c
};

// As in camera_follow_vehicle_constructor.cpp, which has the constructor. 0x00403250 reads the settings; the names between
// quotes are the game's own for them (static_members_401760.cpp).
class CAppCameraPropertyFollowVehicle : public CDaviCameraPropertyDynamicFollowOutside {
public:
    CAppCameraPropertyFollowVehicle();
    virtual ~CAppCameraPropertyFollowVehicle();
    void Unk0x00401dc0(const CUnkCameraStep* p_step); // vtable+0x1c of 0x0060e3d4
    void Unk0x00402530(const CUnkCameraStep* p_step); // vtable+0x24
    void Unk0x00402980(const CUnkCameraStep* p_step); // vtable+0x28

    int m_first;                             // 0x28
    CDaviRCPtr<CDaviObjectRefProp> m_second; // 0x2c: the vehicle
    CUnkTriple3 m_unk0x30;                   // 0x30: what the camera looks at
    CUnkTriple3 m_unk0x3c;                   // 0x3c: where the camera is
    CUnkTriple3 m_unk0x48;                   // 0x48: where it wants to be
    float m_unk0x54;                         // 0x54: "DisplacementSpeed", how fast its distance changes
    float m_unk0x58;                         // 0x58: "RotationSpeed", how fast it turns
    float m_unk0x5c; // 0x5c: "VerticalDeviationSpeedFactor", how much faster when its height is far from the wanted one
    float m_unk0x60; // 0x60: 0x00403250 puts a copy of 0x58 here
    bool m_unk0x64;  // 0x64: "TakeEvasiveAction"
    float m_unk0x68; // 0x68: "EvasiveActionRadius", how much further than the camera it looks for a wall
    float m_unk0x6c;       // 0x6c: how fast the step aside changes
    CUnkTriple3 m_unk0x70; // 0x70: the step aside
    CUnkTriple3 m_unk0x7c; // 0x7c: the step aside that is wanted
};

extern CUnkTriple3 g_unk0x0065ce60; // three zeroes

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00440cd0
// IVP_Ray_Solver::Unk0x00440cd0

void IVP_Ray_Solver::Unk0x00440cd0(void* p_object)
{
}

// LIBRARY: KNIGHTRIDER 0x00441090
// IVP_Ray_Solver::Unk0x00441090

void IVP_Ray_Solver::Unk0x00441090(void* p_world)
{
}
#pragma auto_inline(on)

// Looks from the vehicle to where the camera wants to be. When something is in the way the camera steps aside: to before
// what the ray hit, and as much higher as keeps its distance to what it looks at. The step changes slowly.
// FUNCTION: KNIGHTRIDER 0x00401dc0
void CAppCameraPropertyFollowVehicle::Unk0x00401dc0(const CUnkCameraStep* p_step)
{
    if (m_unk0x64) {
        CPhysicalWorldManager* physics = p_step->m_world->m_physics;
        CUnkTriple3 eye = m_unk0x48;
        CUnkTriple3 target = m_unk0x30;
        ToEngine(eye);
        ToEngine(target);
        CUnkTriple3 direction = Difference(target, eye);
        CUnkRay ray;
        ray.m_length = direction.Normalise();
        ray.m_start.Set(eye.m_x, eye.m_y, eye.m_z);
        ray.m_direction.Set(direction.m_x, direction.m_y, direction.m_z);
        ray.m_flags = 1;
        IVP_Ray_Solver_Min first(&ray);
        first.Unk0x00440cd0(m_second->m_object->Node());
        CUnkTriple3 from;
        CUnkRayHit* hit = first.Hit();
        if (hit) {
            float distance = hit->m_distance;
            from = Sum(eye, Times(direction, distance - ToEngine(2.5f)));
        }
        else {
            from = target;
        }
        direction = Difference(eye, from);
        ray.m_length = direction.Normalise() + ToEngine(m_unk0x68);
        ray.m_start.Set(from.m_x, from.m_y, from.m_z);
        ray.m_direction.Set(direction.m_x, direction.m_y, direction.m_z);
        ray.m_flags = 1;
        IVP_Ray_Solver_Min second(&ray);
        second.Unk0x00441090(physics->m_sink);
        hit = second.Hit();
        if (hit) {
            FromEngine(from);
            float distance = FromEngine(hit->m_distance) - m_unk0x68;
            CUnkTriple3 place;
            place.m_x = direction.m_x * distance + from.m_x;
            place.m_y = direction.m_y * distance + from.m_y;
            place.m_z = m_unk0x30.m_z;
            CUnkTriple3 wanted = Difference(m_unk0x48, m_unk0x30);
            CUnkTriple3 found = Difference(place, m_unk0x30);
            place.m_z += Root(wanted.Dot(wanted) - found.Dot(found));
            m_unk0x7c = place - m_unk0x48;
        }
        else {
            m_unk0x7c = g_unk0x0065ce60;
        }
        float part = p_step->Time() * m_unk0x6c;
        if (part > 1.0f) {
            part = 1.0f;
        }
        m_unk0x70 = Sum(Times(m_unk0x70, 1.0f - part), Times(m_unk0x7c, part));
        m_unk0x48 += m_unk0x70;
    }
}

// Looks from the vehicle to the camera, and puts the camera where that ray hits something. The first ray goes from the
// camera to what it looks at and finds the outside of the vehicle; the second one starts a little before that, or at what
// the camera looks at when the first hits nothing.
// At the end the second solver has its destructor in place, which sets its table and calls that of IVP_Ray_Solver; for the
// first one the compiler makes a call of the whole destructor. Both calls go to 0x00402970 in the original, folded. Which
// of the two gets a call depends on how many small functions are put in place before it: Node() was found by trying, and so
// were m_object without a function of its own and the variable for the distance.
// FUNCTION: KNIGHTRIDER 0x00402530
void CAppCameraPropertyFollowVehicle::Unk0x00402530(const CUnkCameraStep* p_step)
{
    CPhysicalWorldManager* physics = p_step->m_world->m_physics;
    CUnkTriple3 eye = m_unk0x3c;
    CUnkTriple3 target = m_unk0x30;
    ToEngine(eye);
    ToEngine(target);
    CUnkTriple3 direction = Difference(target, eye);
    CUnkRay ray;
    ray.m_length = direction.Normalise();
    ray.m_start.Set(eye.m_x, eye.m_y, eye.m_z);
    ray.m_direction.Set(direction.m_x, direction.m_y, direction.m_z);
    ray.m_flags = 1;
    IVP_Ray_Solver_Min first(&ray);
    first.Unk0x00440cd0(m_second->m_object->Node());
    CUnkTriple3 from;
    CUnkRayHit* hit = first.Hit();
    if (hit) {
        float distance = hit->m_distance;
        from = Sum(eye, Times(direction, distance - ToEngine(2.5f)));
    }
    else {
        from = target;
    }
    direction = Difference(eye, from);
    ray.m_length = direction.Normalise() + ToEngine(m_unk0x68);
    ray.m_start.Set(from.m_x, from.m_y, from.m_z);
    ray.m_direction.Set(direction.m_x, direction.m_y, direction.m_z);
    ray.m_flags = 1;
    IVP_Ray_Solver_Min second(&ray);
    second.Unk0x00441090(physics->m_sink);
    hit = second.Hit();
    if (hit) {
        FromEngine(from);
        m_unk0x3c = Sum(from, Times(direction, FromEngine(hit->m_distance)));
    }
}

// Turns the camera a part of the way from where it is to where it wants to be, around what it looks at, and brings its
// distance a part of the way to the wanted one. Found by trying: that the speed itself becomes the part of this step, and
// that the scaled direction at the end has no variable of its own.
// FUNCTION: KNIGHTRIDER 0x00402980
void CAppCameraPropertyFollowVehicle::Unk0x00402980(const CUnkCameraStep* p_step)
{
    CUnkTriple3 now = m_unk0x30 - m_unk0x3c;
    CUnkTriple3 wanted = m_unk0x30 - m_unk0x48;
    float distance = now.Normalise();
    float wantedDistance = wanted.Normalise();
    CUnkFourTurn from(Unk0x0041e890(now));
    CUnkFourTurn to(Unk0x0041e890(wanted));
    float speed = m_unk0x58;
    if (m_unk0x5c > 0.0f) {
        CUnkTriple3 level = now;
        level.m_z = wanted.m_z;
        level.Normalise();
        speed += (1.0f - now.Dot(level)) * m_unk0x5c;
    }
    speed *= p_step->Time();
    if (speed > 1.0f) {
        speed = 1.0f;
    }
    if (to.Dot(from) < 0.0f) {
        from = from.Unk0x005901f0();
    }
    CUnkFourTurn way = Unk0x005b2720(speed, from, to);
    CUnkTurn turn;
    way.ToTurn(turn);
    turn.GetColumn(1, now);
    reinterpret_cast<CUnkDirection&>(now).Unk0x00402ed0();
    float share = p_step->Time() * m_unk0x54;
    if (share > 1.0f) {
        share = 1.0f;
    }
    distance = (1.0f - share) * distance + wantedDistance * share;
    m_unk0x3c = DifferenceByCall(m_unk0x30, Times(now, distance));
}
