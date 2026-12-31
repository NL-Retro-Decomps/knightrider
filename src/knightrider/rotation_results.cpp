// Functions that give a rotation or a point as their result, copied from what another function gave. The names are
// ours.

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVector operator+(const CUnkVector& p_other) const
    {
        return CUnkVector(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkVector operator*(float p_scale) const { return CUnkVector(m_x * p_scale, m_y * p_scale, m_z * p_scale); }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// Four numbers, of which a rotation only uses three.
struct CUnkColumn {
    CUnkColumn(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
    float m_w; // 0x0c
};

struct CUnkTurn {
    CUnkTurn() {}

    CUnkVector Unk0x005b2e00(const CUnkVector& p_point) const;
    void SetColumn(int p_column, const CUnkColumn& p_values)
    {
        Set(0, p_column, p_values.m_x);
        Set(1, p_column, p_values.m_y);
        Set(2, p_column, p_values.m_z);
    }
    void Set(int p_row, int p_column, float p_value) { m_entry[p_row][p_column] = p_value; }
    void Unk0x005b3860(float p_x, float p_y, float p_z);
    CUnkTurn Unk0x005b2c70(const CUnkTurn& p_other) const;
    void Unk0x005b2b60(float p_angle);
    CUnkTurn Unk0x005b2ff0() const;
    CUnkTurn Unk0x005b3070() const;

    float m_entry[3][3]; // 0x00
};

// Three rows of four numbers.
struct CUnkPlaceRows {
    float m_entry[3][4]; // 0x00
};

#pragma auto_inline(off)
// The rotation in a place, which has a fourth number in each row.
// FUNCTION: KNIGHTRIDER 0x004d1670
CUnkTurn Unk0x004d1670(const void* p_place)
{
    const CUnkPlaceRows* rows = static_cast<const CUnkPlaceRows*>(p_place);
    CUnkTurn turn;
    turn.SetColumn(0, CUnkColumn(rows->m_entry[0][0], rows->m_entry[1][0], rows->m_entry[2][0]));
    turn.SetColumn(1, CUnkColumn(rows->m_entry[0][1], rows->m_entry[1][1], rows->m_entry[2][1]));
    turn.SetColumn(2, CUnkColumn(rows->m_entry[0][2], rows->m_entry[1][2], rows->m_entry[2][2]));
    return turn;
}
#pragma auto_inline(on)

CUnkVector operator*(const CUnkVector& p_vector, const CUnkTurn& p_turn); // body_state_copying.cpp

// FUNCTION: KNIGHTRIDER 0x004cbc50
CUnkTurn Unk0x004cbc50(const CUnkVector& p_angles)
{
    CUnkTurn rotation;
    rotation.Unk0x005b3860(p_angles.m_z, p_angles.m_x, p_angles.m_y);
    return rotation;
}

// FUNCTION: KNIGHTRIDER 0x004cbc90
CUnkVector Unk0x004cbc90(const CUnkVector& p_point, const CUnkTurn& p_rotation)
{
    return p_rotation.Unk0x005b2e00(p_point);
}

struct CUnkPlacedBody {
    char m_unk0x00[0x110];
    char m_place[0x30]; // 0x110
};

class CUnkBodyRotation {
public:
    CUnkTurn Unk0x00429780() const;

    char m_unk0x00[0x5c];
    CUnkPlacedBody* m_body; // 0x5c
};

// FUNCTION: KNIGHTRIDER 0x00429780
CUnkTurn CUnkBodyRotation::Unk0x00429780() const
{
    const void* place = m_body->m_place;
    return Unk0x004d1670(place);
}

struct CUnkWheelPlace {
    float m_entry[12];
};

struct CUnkWheelBody {
    char m_unk0x00[0x790];
    CUnkWheelPlace m_places[4]; // 0x790
};

struct CUnkWheelBodyOwner {
    char m_unk0x00[0xc4];
    CUnkWheelBody* m_body; // 0xc4
};

class CUnkWheelRotation {
public:
    void Unk0x004d1980();

    char m_unk0x00[0x04];
    CUnkWheelBodyOwner* m_owner; // 0x04
    int m_index;                 // 0x08
    char m_unk0x0c[0x20 - 0x0c];
    CUnkTurn m_rotation; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004d1980
void CUnkWheelRotation::Unk0x004d1980()
{
    CUnkWheelPlace place = m_owner->m_body->m_places[m_index];
    m_rotation = Unk0x004d1670(&place);
}

// A vector of the physics engine.
class CUnkEngineAxis {
public:
    CUnkEngineAxis(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}
    float Unk0x00443bf0(const CUnkEngineAxis& p_other) const;

    float m_x;
    float m_y;
    float m_z;
    float m_unk0x0c;
};

struct CUnkSpeedBody {
    char m_unk0x00[0x98];
    CUnkEngineAxis* m_speed; // 0x98
};

class CUnkSpeedGiver {
public:
    CUnkVector Unk0x004cd0b0() const;

    char m_unk0x00[0x0c];
    CUnkSpeedBody* m_body; // 0x0c
};

struct CUnkSpeedOwner {
    char m_unk0x00[0xc8];
    CUnkSpeedGiver* m_givers[4]; // 0xc8
};

class CUnkWheelSpeed {
public:
    float Unk0x004d1ba0() const;

    char m_unk0x00[0x04];
    CUnkSpeedOwner* m_owner; // 0x04
    int m_index;             // 0x08
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00443bf0
// CUnkEngineAxis::Unk0x00443bf0

float CUnkEngineAxis::Unk0x00443bf0(const CUnkEngineAxis& p_other) const
{
    return 0.0f;
}
#pragma auto_inline(on)

#pragma auto_inline(off)
// How much of the speed lies along each axis of the body.
// FUNCTION: KNIGHTRIDER 0x004cd0b0
CUnkVector CUnkSpeedGiver::Unk0x004cd0b0() const
{
    CUnkEngineAxis side(1.0f, 0.0f, 0.0f);
    CUnkEngineAxis front(0.0f, -1.0f, 0.0f);
    CUnkEngineAxis up(0.0f, 0.0f, 1.0f);
    CUnkEngineAxis* speed = m_body->m_speed;
    float x = speed->Unk0x00443bf0(side);
    float y = speed->Unk0x00443bf0(front);
    float z = speed->Unk0x00443bf0(up);
    CUnkVector result;
    result.m_x = x;
    result.m_y = y;
    result.m_z = z;
    return result;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004d1ba0
float CUnkWheelSpeed::Unk0x004d1ba0() const
{
    const CUnkSpeedGiver* giver = m_owner->m_givers[m_index];
    CUnkVector speed = giver->Unk0x004cd0b0();
    return speed.m_x;
}

struct CUnkRotatedPart {
    char m_unk0x00[0x2c];
    CUnkTurn m_rotation; // 0x2c
};

struct CUnkPartPlace {
    char m_unk0x00[0x40];
};

struct CUnkPartEntry {
    void Unk0x005074a0(void* p_unk, const CUnkTurn& p_rotation, const CUnkPartPlace* p_place, int p_unk2, int p_unk3);

    CUnkRotatedPart* m_part; // 0x00
    int m_place;             // 0x04
    char m_unk0x08[0x60 - 0x08];
};

struct CUnkPartFrame {
    char m_unk0x00[0x100];
    char m_unk0x100[0x0c];
    CUnkTurn m_rotation; // 0x10c
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x005b2b60
void CUnkTurn::Unk0x005b2b60(float p_angle)
{
}

// STUB: KNIGHTRIDER 0x005b2c70
CUnkTurn CUnkTurn::Unk0x005b2c70(const CUnkTurn& p_other) const
{
    return p_other;
}

// STUB: KNIGHTRIDER 0x005b2ff0
CUnkTurn CUnkTurn::Unk0x005b2ff0() const
{
    return *this;
}

// STUB: KNIGHTRIDER 0x005b3070
CUnkTurn CUnkTurn::Unk0x005b3070() const
{
    return *this;
}

// STUB: KNIGHTRIDER 0x005074a0
void CUnkPartEntry::Unk0x005074a0(
    void* p_unk, const CUnkTurn& p_rotation, const CUnkPartPlace* p_place, int p_unk2, int p_unk3)
{
}
#pragma auto_inline(on)

class CUnkPartRow {
public:
    void Unk0x004ffbb0(float p_angle);
    void Unk0x00506830(CUnkPartFrame* p_frame, int p_unk);

    char m_unk0x00[0x100];
    CUnkPartEntry* m_parts; // 0x100
    int m_count;            // 0x104
    char m_unk0x108[0x174 - 0x108];
    int m_unk0x174; // 0x174
};

// FUNCTION: KNIGHTRIDER 0x004ffbb0
void CUnkPartRow::Unk0x004ffbb0(float p_angle)
{
    CUnkTurn turn;
    turn.Unk0x005b2b60(p_angle);
    for (int i = 0; i < m_count; i++) {
        CUnkRotatedPart* part = m_parts[i].m_part;
        part->m_rotation = part->m_rotation.Unk0x005b2c70(turn);
    }
}

// FUNCTION: KNIGHTRIDER 0x00506830
void CUnkPartRow::Unk0x00506830(CUnkPartFrame* p_frame, int p_unk)
{
    CUnkTurn back = p_frame->m_rotation.Unk0x005b3070();
    for (int i = 0; i < m_count; i++) {
        m_parts[i].Unk0x005074a0(p_frame->m_unk0x100, back,
            reinterpret_cast<CUnkPartPlace*>(p_frame) + m_parts[i].m_place, m_unk0x174, p_unk);
    }
}

class CUnkTurnedSystem {
public:
    void Unk0x004e60a0(CUnkVector* p_point);
    void Unk0x004e6200(char* p_particle);

    char m_unk0x00[0x160];
    CUnkTurn m_rotation; // 0x160
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004e60a0
void CUnkTurnedSystem::Unk0x004e60a0(CUnkVector* p_point)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004e6200
void CUnkTurnedSystem::Unk0x004e6200(char* p_particle)
{
    CUnkVector* point = reinterpret_cast<CUnkVector*>(p_particle + 0x0c);
    Unk0x004e60a0(point);
    *point = *point * m_rotation.Unk0x005b2ff0();
}

class CUnkScaledPlace {
public:
    CUnkVector Unk0x004f1c60(const CUnkVector& p_point) const;

    CUnkTurn m_turn;    // 0x00
    CUnkVector m_place; // 0x24
    float m_scale;      // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004f1c60
CUnkVector CUnkScaledPlace::Unk0x004f1c60(const CUnkVector& p_point) const
{
    return m_turn.Unk0x005b2e00(p_point) * m_scale + m_place;
}

// The physics library's points have a fourth number.
struct CUnkPhysicsPoint {
    CUnkPhysicsPoint() {}
    CUnkPhysicsPoint(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }

    CUnkVector Vector() const { return CUnkVector(m_x, m_y, m_z); }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
    float m_unk0x0c;
};

class CUnkPhysicsCore {
public:
    void Unk0x00443710(const CUnkPhysicsPoint* p_point, CUnkPhysicsPoint* p_speed) const;
};

struct CUnkPhysicsReal {
    char m_unk0x00[0x98];
    CUnkPhysicsCore* m_core; // 0x98
};

class CUnkMovingObject {
public:
    CUnkVector Unk0x004cd040(const CUnkVector& p_point) const;

    char m_unk0x00[0x0c];
    CUnkPhysicsReal* m_real; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004cd040
CUnkVector CUnkMovingObject::Unk0x004cd040(const CUnkVector& p_point) const
{
    CUnkPhysicsPoint point(p_point.m_x, p_point.m_y, p_point.m_z);
    CUnkPhysicsPoint speed;
    m_real->m_core->Unk0x00443710(&point, &speed);
    return speed.Vector();
}

class CUnkFollowedBody {
public:
    void Unk0x004ccf60(); // phantom_follow.cpp
    const CUnkTurn& Turn()
    {
        if (m_step != m_world->m_step) {
            Unk0x004ccf60();
        }
        return m_turn;
    }

    struct World {
        char m_unk0x00[0x98];
        int m_step; // 0x98
    };

    char m_unk0x00[0x68];
    CUnkTurn m_turn; // 0x68
    char m_unk0x8c[0xa4 - 0x8c];
    int m_step; // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    World* m_world; // 0xc0
};

inline float SquaredLength(float p_x, float p_y)
{
    return p_y * p_y + p_x * p_x;
}

class CUnkUprightTest {
public:
    float Unk0x0042bf70() const;

    char m_unk0x00[0x04];
    CUnkFollowedBody* m_body; // 0x04
};

// Does not match yet: the original keeps both numbers in the floating point registers.
// FUNCTION: KNIGHTRIDER 0x0042bf70
float CUnkUprightTest::Unk0x0042bf70() const
{
    CUnkTurn turn = m_body->Turn();
    return SquaredLength(turn.m_entry[0][1], turn.m_entry[1][1]);
}

struct CUnkTriple3;
extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp

struct CUnkSphere {
    CUnkSphere(const CUnkVector& p_middle, float p_radius) : m_middle(p_middle), m_radius(p_radius) {}

    CUnkVector m_middle; // 0x00
    float m_radius;      // 0x0c
};

struct CUnkPlacing {
    CUnkPlacing(const CUnkTurn& p_turn, const CUnkVector& p_place, float p_scale)
        : m_turn(p_turn), m_place(p_place), m_scale(p_scale)
    {
    }

    CUnkTurn m_turn;    // 0x00
    CUnkVector m_place; // 0x24
    float m_scale;      // 0x30
};

struct CUnkBound {
    void Unk0x005b6510(const CUnkSphere& p_sphere, const CUnkPlacing& p_placing);

    char m_unk0x00[0x10];
};

class CDaviNiCorona {
public:
    void Unk0x005ff510();

    char m_unk0x00[0x1c];
    CUnkBound m_bound; // 0x1c
    char m_unk0x2c[0x60 - 0x2c];
    CUnkPlacing m_placing; // 0x60
};

// FUNCTION: KNIGHTRIDER 0x005ff510
void CDaviNiCorona::Unk0x005ff510()
{
    CUnkSphere sphere(reinterpret_cast<const CUnkVector&>(g_unk0x0065ce60), 5.0f);
    CUnkPlacing placing(m_placing.m_turn, m_placing.m_place, m_placing.m_scale);
    m_bound.Unk0x005b6510(sphere, placing);
}
