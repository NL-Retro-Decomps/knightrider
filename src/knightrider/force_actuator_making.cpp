// Making the forces and turning forces that act on a body. CForceSystemActuators and CPhysicalActuatorForce are the game's
// names (from its RTTI), the others are ours.

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVector3 operator+(const CUnkVector3& p_other) const
    {
        return CUnkVector3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }

    float m_x;
    float m_y;
    float m_z;
};

void Unk0x004d09a0(CUnkVector3& p_vector); // tiny_methods2.cpp: from the scale of the engine to that of the game

// The same three floats, by the name that the function below has in route_force_adding.cpp.
struct CUnkSpot;

class CUnkBodyForces {
public:
    int Unk0x004d2270(const CUnkSpot& p_spot); // route_force_adding.cpp
};

// A place on a body for the engine, as in route_force_adding.cpp.
class CUnkRouteAnchor {
public:
    void Unk0x0045b1b0(void* p_object, float p_x, float p_y, float p_z);

    int m_unk0x00[5];
};

// What the engine needs to make a force that turns a body: the two ends of the axis and three numbers.
class CUnkTurnTemplate {
public:
    CUnkTurnTemplate();

    int m_unk0x00;
    CUnkRouteAnchor* m_from; // 0x04
    CUnkRouteAnchor* m_to;   // 0x08
    float m_unk0x0c;
    float m_unk0x10;
    float m_unk0x14;
    int m_unk0x18[4];
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0045b090
// CUnkTurnTemplate::CUnkTurnTemplate

CUnkTurnTemplate::CUnkTurnTemplate()
{
}
#pragma auto_inline(on)

class CUnkTurnForce;

// The world of the engine.
class CUnkBodyWorld {
public:
    CUnkTurnForce* Unk0x00458880(CUnkTurnTemplate* p_template);
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00458880
// CUnkBodyWorld::Unk0x00458880

CUnkTurnForce* CUnkBodyWorld::Unk0x00458880(CUnkTurnTemplate* p_template)
{
    return 0;
}
#pragma auto_inline(on)

// What the engine made for the body.
struct CUnkMadeBody {
    char m_unk0x00[0x18];
    CUnkBodyWorld* m_world; // 0x18
};

// The body, by the name of route_force_adding.cpp.
struct CUnkForcedBody {
    char m_unk0x00[0x0c];
    CUnkMadeBody* m_object; // 0x0c
    char m_unk0x10[0x34 - 0x10];
    CUnkVector3 m_centre; // 0x34

    CUnkMadeBody* Object() const { return m_object; }
};

// The same three floats, by the name of static_arrays.cpp.
struct CUnkPoint3 {
    float m_x;
    float m_y;
    float m_z;
};

// The places around the centre of a body where a force can act, at most 30 from it along x and y and with z always 0.
// There are nine; the last four of the 13 are the corners once more.
extern CUnkPoint3 g_unk0x0065b530[13]; // listener_object.cpp

// deleting_destructors.cpp has the destructor.
class CForceSystemActuators {
public:
    virtual ~CForceSystemActuators();

    void Unk0x004d23d0();

    CUnkForcedBody* m_body;  // 0x04
    int m_actuators[3];      // 0x08: a row
    CUnkTurnForce* m_unk0x14; // around the x axis
    CUnkTurnForce* m_unk0x18; // around the y axis
    CUnkTurnForce* m_unk0x1c; // around the z axis
};

// Makes a force for each of the 13 entries of the table of places, so two at each corner, and one turning force around
// each axis.
// Found by trying forms: the object is read through a function, its world is not.
// Does not match yet, only because of where the table of places is: two instructions (0x004d2420 and 0x004d2434) have an
// address just before it. There that is 0x0065b528, the byte that 0x004cc560 sets when it destroys CListenerObject::s_object, and
// 0x0065b52c, that object itself; here it is other data. The code is the same.
// Tried without effect: the table in listener_object.cpp, directly after that object. Our compiler puts the byte last.
// FUNCTION: KNIGHTRIDER 0x004d23d0
void CForceSystemActuators::Unk0x004d23d0()
{
    CUnkVector3 centre(m_body->m_centre.m_x, m_body->m_centre.m_y, m_body->m_centre.m_z);
    Unk0x004d09a0(centre);
    CUnkVector3 spots[13];
    int i;
    for (i = 0; i < 13; i++) {
        spots[i] = centre + reinterpret_cast<const CUnkVector3&>(g_unk0x0065b530[i]);
    }
    for (i = 0; i < 13; i++) {
        reinterpret_cast<CUnkBodyForces*>(this)->Unk0x004d2270(reinterpret_cast<const CUnkSpot&>(spots[i]));
    }

    CUnkRouteAnchor from;
    CUnkRouteAnchor to;
    from.Unk0x0045b1b0(m_body->Object(), -1.0f, 0.0f, 0.0f);
    to.Unk0x0045b1b0(m_body->Object(), 1.0f, 0.0f, 0.0f);
    CUnkTurnTemplate settings;
    settings.m_unk0x10 = 0.0f;
    settings.m_unk0x0c = 5.0f;
    settings.m_unk0x14 = 75000.0f;
    settings.m_from = &from;
    settings.m_to = &to;
    m_unk0x14 = m_body->Object()->m_world->Unk0x00458880(&settings);

    from.Unk0x0045b1b0(m_body->Object(), 0.0f, -1.0f, 0.0f);
    to.Unk0x0045b1b0(m_body->Object(), 0.0f, 1.0f, 0.0f);
    settings.m_unk0x0c = 5.0f;
    settings.m_unk0x14 = 75000.0f;
    m_unk0x18 = m_body->Object()->m_world->Unk0x00458880(&settings);

    from.Unk0x0045b1b0(m_body->Object(), 0.0f, 0.0f, -1.0f);
    to.Unk0x0045b1b0(m_body->Object(), 0.0f, 0.0f, 1.0f);
    settings.m_unk0x0c = 5.0f;
    settings.m_unk0x14 = 75000.0f;
    m_unk0x1c = m_body->Object()->m_world->Unk0x00458880(&settings);
}
