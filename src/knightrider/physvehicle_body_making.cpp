// Making the body of an object of the physics, out of what its template says: a ball or a solid, where it is and how it
// is turned. CPhysicalObject and CListenerObject are the game's names (from its RTTI), the others are ours.

#pragma inline_depth(2)

struct CUnkVector3 {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08

    float X() const { return m_x; }
    float Y() const { return m_y; }
    float Z() const { return m_z; }
};

extern const float g_unk0x0063d6f4; // the scale of the engine: 0.1

void* operator new(unsigned int p_size);
void Unk0x004d0980(CUnkVector3& p_vector); // tiny_methods2.cpp: to the scale and the axes of the engine

struct CUnkTurn {
    CUnkTurn() {}

    float m_entry[3][3]; // 0x00
};

struct CUnkEngineAxis {
    CUnkEngineAxis() {}
    CUnkEngineAxis(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    void Set(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }
    void Add(const CUnkEngineAxis& p_other)
    {
        float x = m_x + p_other.m_x;
        float y = m_y + p_other.m_y;
        float z = m_z + p_other.m_z;
        Set(x, y, z);
    }

    float m_x;
    float m_y;
    float m_z;
    float m_unk0x0c;
};

struct CUnkRayRow {
    CUnkRayRow(); // small_base_destructors.cpp

    float m_unk0x00[4];
};

struct CUnkPlaceThreeRows {
    CUnkRayRow m_rows[3]; // 0x00
};

struct CUnkPlaceMatrix : public CUnkPlaceThreeRows {
    void Unk0x00445340();                              // place_from_turn.cpp
    void Unk0x00445f80(const CUnkEngineAxis& p_place); // the engine's: LIKELY moves it

    float m_position[4]; // 0x30
};

CUnkPlaceMatrix Unk0x004cbba0(const CUnkTurn& p_turn); // place_from_turn.cpp

class CUnkEngineMatrix;

class CUnkEngineTurn {
public:
    CUnkEngineTurn(const CUnkEngineMatrix& p_matrix); // vectors_and_motions.cpp

    float m_v[4];
};

class CListenerObject;
extern CListenerObject g_listenerObject; // listener_object.cpp

class CUnkPhantomBody {
public:
    void Unk0x00449ca0(int p_unk); // maker_factory_methods.cpp
};

// The body in the engine.
class CUnkMadeBody {
public:
    void Unk0x00449ea0(void* p_listener);
    void Unk0x0044b1f0();
    void Unk0x00449ee0(CListenerObject* p_listener);

    char m_unk0x00[0xa4];
    void* m_owner; // 0xa4
};

struct CUnkBodySettings;

class CUnkBodyWorld {
public:
    CUnkMadeBody* MakeBall(const float* p_radius, const CUnkBodySettings* p_settings, const CUnkEngineTurn* p_turn,
                           const CUnkEngineAxis* p_place)
    {
        return Unk0x00458e30(p_radius, p_settings, p_turn, p_place);
    }
    CUnkMadeBody* Make(void* p_surface, const CUnkBodySettings* p_settings, const CUnkEngineTurn* p_turn,
                       const CUnkEngineAxis* p_place)
    {
        return Unk0x00458dc0(p_surface, p_settings, p_turn, p_place);
    }
    CUnkMadeBody* Unk0x00458dc0(void* p_surface, const CUnkBodySettings* p_settings, const CUnkEngineTurn* p_turn,
                                const CUnkEngineAxis* p_place); // the engine's: out of a surface
    CUnkMadeBody* Unk0x00458e30(const float* p_radius, const CUnkBodySettings* p_settings, const CUnkEngineTurn* p_turn,
                                const CUnkEngineAxis* p_place); // the engine's: a ball
};

struct CUnkBodyWorldHolder {
    char m_unk0x00[0x14];
    CUnkBodyWorld* m_world; // 0x14
};

class CUnkMadeSurface {
public:
    virtual void Unk0x00();
    virtual void Unk0x04(CUnkEngineAxis* p_centre);
};

struct CUnkMadeShape {
    char m_unk0x00[0x0c];
    CUnkMadeSurface* m_surface; // 0x0c
};

class CLeaf0x004cd3d0 {
public:
    CLeaf0x004cd3d0* Unk0x004cd3d0(int p_unk); // leaf_getters_100c.cpp: the constructor of CPhysicalObjectCollisionCallback
};

struct CUnkBodyTemplateStart {
    int m_unk0x00;
};

struct CUnkBodySettings {
    char m_unk0x04[0x50 - 0x04];
    CUnkPlaceMatrix* m_centre; // 0x50
    char m_unk0x54[0x5c - 0x54];
};

// LIKELY the game's CPhysicalObjectTemplate: 0x004cc400, the constructor of that class (release_destructors.cpp), fills
// the same members from 0x60 on. Its name at 0x04 is then the start of what the engine gets.
struct CUnkBodyTemplate : public CUnkBodyTemplateStart, public CUnkBodySettings {
    int m_unk0x5c;
    char m_kind; // 0x60: 1 for a ball
    char m_unk0x61[3];
    float m_radius;         // 0x64
    CUnkMadeShape* m_shape; // 0x68
    char m_unk0x6c[0x78 - 0x6c];
    CUnkTurn m_turn;     // 0x78
    CUnkVector3 m_shift; // 0x9c: LIKELY of the centre of mass
    bool m_unk0xa8;
    bool m_unk0xa9;
    char m_unk0xaa[2];
    int m_handler; // 0xac
    int m_unk0xb0;
    int m_unk0xb4;
    int m_unk0xb8;
};

// 0x004cc7e0 is in the third slot of its table (0x00613658).
class CPhysicalObject {
public:
    CUnkMadeSurface* Surface() const { return m_shape->m_surface; }
    CUnkBodyWorld* World() const { return m_holder->m_world; }
    void Unk0x004cc7e0(int p_unk0, int p_unk1);

    char m_unk0x00[8];
    CUnkMadeShape* m_shape; // 0x08
    CUnkMadeBody* m_body;   // 0x0c
    char m_unk0x10[0x20 - 0x10];
    CLeaf0x004cd3d0* m_callback; // 0x20
    int m_handler;               // 0x24
    int m_unk0x28;
    char m_unk0x2c[4];
    int m_unk0x30;
    CUnkEngineAxis m_centre; // 0x34
    char m_unk0x44[0xa8 - 0x44];
    int m_unk0xa8;
    int m_unk0xac;
    char m_unk0xb0[0xc0 - 0xb0];
    CUnkBodyWorldHolder* m_holder; // 0xc0
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00445f80
// CUnkPlaceMatrix::Unk0x00445f80

void CUnkPlaceMatrix::Unk0x00445f80(const CUnkEngineAxis& p_place)
{
}

// LIBRARY: KNIGHTRIDER 0x00449ea0
// CUnkMadeBody::Unk0x00449ea0

void CUnkMadeBody::Unk0x00449ea0(void* p_listener)
{
}

// LIBRARY: KNIGHTRIDER 0x0044b1f0
// CUnkMadeBody::Unk0x0044b1f0

void CUnkMadeBody::Unk0x0044b1f0()
{
}

// LIBRARY: KNIGHTRIDER 0x00449ee0
// CUnkMadeBody::Unk0x00449ee0

void CUnkMadeBody::Unk0x00449ee0(CListenerObject* p_listener)
{
}

// LIBRARY: KNIGHTRIDER 0x00458dc0
// CUnkBodyWorld::Unk0x00458dc0

CUnkMadeBody* CUnkBodyWorld::Unk0x00458dc0(void* p_surface, const CUnkBodySettings* p_settings,
                                           const CUnkEngineTurn* p_turn, const CUnkEngineAxis* p_place)
{
    return 0;
}

// LIBRARY: KNIGHTRIDER 0x00458e30
// CUnkBodyWorld::Unk0x00458e30

CUnkMadeBody* CUnkBodyWorld::Unk0x00458e30(const float* p_radius, const CUnkBodySettings* p_settings,
                                           const CUnkEngineTurn* p_turn, const CUnkEngineAxis* p_place)
{
    return 0;
}
#pragma auto_inline(on)

// The place is copied member by member, and the two ways to make a body go through an inline function: these forms were
// found by searching. The template keeps a pointer to the local "moved", which is gone after this function; so it is in
// the original.
// FUNCTION: KNIGHTRIDER 0x004cc7e0
void CPhysicalObject::Unk0x004cc7e0(int p_unk0, int p_unk1)
{
    CUnkPlaceMatrix moved;
    CUnkBodyTemplate* from = reinterpret_cast<CUnkBodyTemplate*>(p_unk0);
    if ((from->m_shift.m_x != 0.0f || from->m_shift.m_y != 0.0f || from->m_shift.m_z != 0.0f) && from->m_shape) {
        CUnkEngineAxis centre;
        from->m_shape->m_surface->Unk0x04(&centre);
        CUnkVector3 shift = from->m_shift;
        Unk0x004d0980(shift);
        CUnkEngineAxis offset(shift.X(), shift.Y(), shift.Z());
        offset.Add(centre);
        m_centre = offset;
        moved.Unk0x00445340();
        moved.Unk0x00445f80(offset);
        from->m_centre = &moved;
    }
    const CUnkVector3& at = *reinterpret_cast<const CUnkVector3*>(p_unk1);
    CUnkVector3 place;
    place.m_x = at.m_x;
    place.m_y = at.m_y;
    place.m_z = at.m_z;
    m_shape = from->m_shape;
    Unk0x004d0980(place);
    CUnkEngineAxis enginePlace(place.X(), place.Y(), place.Z());
    CUnkTurn turn = from->m_turn;
    CUnkPlaceMatrix matrix = Unk0x004cbba0(turn);
    CUnkEngineTurn engineTurn(reinterpret_cast<const CUnkEngineMatrix&>(matrix));
    if (from->m_kind == 1) {
        float radius = g_unk0x0063d6f4 * from->m_radius;
        m_body = World()->MakeBall(&radius, from, &engineTurn, &enginePlace);
    }
    else {
        m_body = World()->Make(Surface(), from, &engineTurn, &enginePlace);
    }
    m_body->m_owner = this;
    if (from->m_handler) {
        m_handler = from->m_handler;
        CLeaf0x004cd3d0* callback = static_cast<CLeaf0x004cd3d0*>(operator new(0x0c));
        m_callback = callback ? callback->Unk0x004cd3d0(reinterpret_cast<int>(m_body)) : 0;
        m_body->Unk0x00449ea0(m_callback);
    }
    if (from->m_unk0xa8) {
        reinterpret_cast<CUnkPhantomBody*>(m_body)->Unk0x00449ca0(true);
    }
    m_unk0x30 = from->m_unk0xb0;
    if (from->m_unk0xa9) {
        m_body->Unk0x0044b1f0();
    }
    m_body->Unk0x00449ee0(&g_listenerObject);
    m_unk0x28 = from->m_unk0x5c;
    m_unk0xa8 = from->m_unk0xb4;
    m_unk0xac = from->m_unk0xb8;
}
