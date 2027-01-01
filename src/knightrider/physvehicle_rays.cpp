// The rays that stand for the wheels of a car: where the wheels are, and what the rays hit. CPhysicalRayController,
// IVP_Ray_Solver_Min and IVP_Ray_Solver are the game's names (from its RTTI); the other names are ours.

#pragma inline_depth(2)

struct CUnkRayRow {
    CUnkRayRow(); // small_base_destructors.cpp

    float m_unk0x00[4];
};

// A point of the engine, or a direction.
struct CUnkEngineAxis {
    CUnkEngineAxis() {}
    CUnkEngineAxis(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    void Set(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }
    void SetAlong(const CUnkEngineAxis& p_from, const CUnkEngineAxis& p_way, float p_length)
    {
        m_x = p_way.m_x * p_length + p_from.m_x;
        m_y = p_way.m_y * p_length + p_from.m_y;
        m_z = p_way.m_z * p_length + p_from.m_z;
    }
    float X() const { return m_x; }
    float Y() const { return m_y; }
    float Z() const { return m_z; }
    float& operator[](int p_axis) { return (&m_x)[p_axis]; }

    float m_x;
    float m_y;
    float m_z;
    float m_unk0x0c;
};

struct CUnkRayRows {
    CUnkRayRow m_rows[3]; // 0x00
};

struct CUnkRayPlace : public CUnkRayRows {
    void Unk0x00445db0(const CUnkEngineAxis& p_from, CUnkEngineAxis& p_to) const; // the engine's

    float m_position[4]; // 0x30
};

// A turn in three rows; with a place behind them it is a CUnkEngineMatrix (vectors_and_motions.cpp).
class CUnkEngineMatrix3 {
public:
    CUnkEngineMatrix3(const CUnkEngineAxis& p_first, int p_unk, const CUnkEngineAxis& p_second); // vectors_and_motions.cpp
    void Unk0x00445970(const CUnkEngineMatrix3& p_from, CUnkEngineMatrix3& p_to) const;          // the engine's

    float m_rows[3][4];
};

// The place of a body, kept for as long as nothing moves.
struct CUnkKeptPlace {
    void Unk0x00447a40();                                                            // the engine's: refreshes it
    void Unk0x00447ce0(const CUnkEngineAxis& p_from, CUnkEngineAxis& p_to) const; // the engine's

    int m_tick;  // 0x00
    int m_users; // 0x04
    char m_unk0x08[0x1c - 0x08];
    CUnkEngineMatrix3 m_matrix; // 0x1c
};

class CUnkPlaceKeeper {
public:
    CUnkKeptPlace* Unk0x00447930(void* p_body); // the engine's
};

struct CUnkEngineWorld {
    char m_unk0x00[0x94];
    CUnkPlaceKeeper* m_keeper; // 0x94
    char m_unk0x98[0x110 - 0x98];
    int m_tick; // 0x110
};

class CUnkRayBody {
public:
    void Unk0x0044a7b0(CUnkRayPlace& p_place) const; // the engine's

    CUnkKeptPlace* Place()
    {
        if (!m_place) {
            m_place = m_world->m_keeper->Unk0x00447930(this);
        }
        m_place->m_users++;
        if (m_moving < 8 && m_world->m_tick > m_place->m_tick) {
            m_place->Unk0x00447a40();
        }
        return m_place;
    }

    char m_unk0x00[0x18];
    CUnkEngineWorld* m_world; // 0x18
    char m_unk0x1c[0x40 - 0x1c];
    CUnkKeptPlace* m_place; // 0x40
    char m_unk0x44[0x78 - 0x44];
    int m_moving : 8; // 0x78
};

class CUnkRayWheel {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual float Unk0x28();
};

struct CUnkRaySpring {
    CUnkEngineAxis m_start;     // 0x00
    CUnkEngineAxis m_direction; // 0x10
    char m_unk0x20[0x38 - 0x20];
    float m_rest; // 0x38: LIKELY, 0x004cd770 takes it off the length
    char m_unk0x3c[0x40 - 0x3c];
    float m_grip; // 0x40: LIKELY, 0x004ce630 puts there what it makes of the slip angle (through 0x004d18c0)
    char m_unk0x44[0x4c - 0x44];
    CUnkEngineAxis m_axle; // 0x4c
    float m_angle; // 0x5c
    char m_unk0x60[0x78 - 0x60];
    float m_length; // 0x78
    char m_unk0x7c[0x8c - 0x7c];
};

void Unk0x004cd6f0(float* p_vector, int p_axis, float p_angle); // leaf_methods_three.cpp: turns it around an axis

struct CUnkRayMaterial {
    virtual float Unk0x00();
};

struct CUnkHitObject {
    char m_unk0x00[0x8c];
    CUnkRayMaterial* m_material; // 0x8c
};

// What a ray hit.
struct CUnkRayHit {
    float m_unk0x00[4];
    CUnkHitObject* m_object; // 0x10
    void* m_unk0x14;
    int m_unk0x18;
    float m_distance; // 0x1c: 0x00441220 writes the same value to m_distance of the solver
};

class IVP_Ray_Solver {
public:
    IVP_Ray_Solver(const void* p_ray); // at 0x0043fec0
    virtual void Unk0x00();
    virtual void Unk0x04();

    char m_unk0x04[0x4c - 0x04];
};

// The original's table has a second slot, 0x00402420: the deleting destructor of its other base, IVP_Ray_Hit_Listener
// (ray_hit_listener.cpp). Here it is a plain function, because 0x004cd940 makes no call to destroy its four solvers.
// VTABLE: KNIGHTRIDER 0x0060e418
class IVP_Ray_Solver_Min : public IVP_Ray_Solver {
public:
    IVP_Ray_Solver_Min(const void* p_ray) : IVP_Ray_Solver(p_ray) { m_distance = 1e20f; }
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

// Solves a number of rays in one go.
class CUnkRayGroup {
public:
    CUnkRayGroup(int p_count, IVP_Ray_Solver_Min** p_solvers, void* p_unk0x1c, void* p_objects); // at 0x004410d0
    void Unk0x004410b0(void* p_unk);

    char m_unk0x00[0x24];
};

struct CUnkRaySetup {
    char m_ray[0x28];
};

struct CUnkRayInput {
    char m_unk0x00[0x24];
    int m_unk0x24;
    char m_unk0x28[0xa0 - 0x28];

    // Four rays of 0x28 bytes in a row; m_unk0x24 is inside the first.
    const CUnkRaySetup* Ray(int p_index) const { return reinterpret_cast<const CUnkRaySetup*>(this) + p_index; }
};

struct CUnkRayUser {
    char m_unk0x00[8];
    void* m_unk0x08;
};

// Its constructor and its bases are in small_base_destructors.cpp.
class CPhysicalRayController {
public:
    virtual void V00();
    void Unk0x004cd770();
    void Unk0x004cd940(CUnkRayUser* p_user, int p_count, CUnkRayInput* p_rays, CUnkRayHit* p_hits, float* p_frictions);

    char m_unk0x04[0x1c - 0x04];
    CUnkRaySpring m_springs[4]; // 0x1c
    char m_unk0x24c[0x6c4 - 0x24c];
    CUnkRayBody* m_body; // 0x6c4
    char m_unk0x6c8[0x6e4 - 0x6c8];
    int m_axis;  // 0x6e4
    int m_ahead; // 0x6e8
    char m_unk0x6ec[0x720 - 0x6ec];
    void* m_unk0x720[4];
    CUnkHitObject* m_objects[4]; // 0x730
    CUnkRayWheel* m_wheels[4];   // 0x740
    CUnkEngineAxis m_ends[4];    // 0x750
    CUnkEngineMatrix3 m_places[4]; // 0x790
    int m_unk0x850;
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x004410d0
// CUnkRayGroup::CUnkRayGroup

CUnkRayGroup::CUnkRayGroup(int p_count, IVP_Ray_Solver_Min** p_solvers, void* p_unk0x1c, void* p_objects)
{
}

// LIBRARY: KNIGHTRIDER 0x004410b0
// CUnkRayGroup::Unk0x004410b0

void CUnkRayGroup::Unk0x004410b0(void* p_unk)
{
}

// LIBRARY: KNIGHTRIDER 0x00445db0
// CUnkRayPlace::Unk0x00445db0

void CUnkRayPlace::Unk0x00445db0(const CUnkEngineAxis& p_from, CUnkEngineAxis& p_to) const
{
}

// LIBRARY: KNIGHTRIDER 0x00445970
// CUnkEngineMatrix3::Unk0x00445970

void CUnkEngineMatrix3::Unk0x00445970(const CUnkEngineMatrix3& p_from, CUnkEngineMatrix3& p_to) const
{
}

// LIBRARY: KNIGHTRIDER 0x00447a40
// CUnkKeptPlace::Unk0x00447a40

void CUnkKeptPlace::Unk0x00447a40()
{
}

// LIBRARY: KNIGHTRIDER 0x00447ce0
// CUnkKeptPlace::Unk0x00447ce0

void CUnkKeptPlace::Unk0x00447ce0(const CUnkEngineAxis& p_from, CUnkEngineAxis& p_to) const
{
}

// LIBRARY: KNIGHTRIDER 0x00447930
// CUnkPlaceKeeper::Unk0x00447930

CUnkKeptPlace* CUnkPlaceKeeper::Unk0x00447930(void* p_body)
{
    return 0;
}

// LIBRARY: KNIGHTRIDER 0x0044a7b0
// CUnkRayBody::Unk0x0044a7b0

void CUnkRayBody::Unk0x0044a7b0(CUnkRayPlace& p_place) const
{
}
#pragma auto_inline(on)

// Puts the wheels where the springs hold them. The last line of the loop LIKELY changes nothing: a CRayCastWheelInfo
// reads the value it gives out of a spring of this controller (0x004d1870), and that is the one it is written back to.
// Does not match yet: at the end of the loop two values are read before the grip is stored, in the original after it.
// FUNCTION: KNIGHTRIDER 0x004cd770
void CPhysicalRayController::Unk0x004cd770()
{
    CUnkKeptPlace* kept = m_body->Place();
    CUnkRayPlace place;
    m_body->Unk0x0044a7b0(place);
    for (int i = 0; i < 4; i++) {
        CUnkRaySpring& spring = m_springs[i];
        CUnkEngineAxis from;
        from.SetAlong(spring.m_start, spring.m_direction, spring.m_length - spring.m_rest);
        CUnkEngineAxis end;
        place.Unk0x00445db0(from, end);
        kept->Unk0x00447ce0(end, m_ends[i]);
        CUnkEngineAxis side;
        side.Set(spring.m_axle.X(), spring.m_axle.Y(), spring.m_axle.Z());
        CUnkEngineAxis axle;
        axle.Set(side.X(), side.Y(), side.Z());
        CUnkEngineAxis ahead(0.0f, 0.0f, 0.0f);
        ahead[m_ahead] = -1.0f;
        Unk0x004cd6f0(&ahead.m_x, m_axis, spring.m_angle);
        CUnkEngineMatrix3 turned(axle, m_axis, ahead);
        kept->m_matrix.Unk0x00445970(turned, m_places[i]);
        m_springs[i].m_grip = m_wheels[i]->Unk0x28();
    }
    kept->m_users--;
}

// Lets the four rays look for what they hit.
// FUNCTION: KNIGHTRIDER 0x004cd940
void CPhysicalRayController::Unk0x004cd940(CUnkRayUser* p_user, int p_count, CUnkRayInput* p_rays, CUnkRayHit* p_hits,
                                           float* p_frictions)
{
    p_rays->m_unk0x24 = m_unk0x850;
    IVP_Ray_Solver_Min first(p_rays->Ray(0));
    IVP_Ray_Solver_Min second(p_rays->Ray(1));
    IVP_Ray_Solver_Min third(p_rays->Ray(2));
    IVP_Ray_Solver_Min fourth(p_rays->Ray(3));
    IVP_Ray_Solver_Min* solvers[4] = {&first, &second, &third, &fourth};
    CUnkRayGroup group(4, solvers, m_unk0x720, m_objects);
    group.Unk0x004410b0(p_user->m_unk0x08);
    for (int i = 0; i < p_count; i++) {
        CUnkRayHit* hit = solvers[i]->Hit();
        if (hit) {
            p_hits[i] = *hit;
            p_frictions[i] = hit->m_object->m_material->Unk0x00();
            m_objects[i] = hit->m_object;
            m_unk0x720[i] = hit->m_unk0x14;
        }
        else {
            p_hits[i].m_object = 0;
            p_frictions[i] = 0.0f;
            m_objects[i] = 0;
            m_unk0x720[i] = 0;
        }
    }
}
