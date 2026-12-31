// The copies of a body's place, turn and speed that an object keeps, and the way back to the body. CPhysicalObject is
// the game's name (from its RTTI), the others are ours.

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTurn {
    CUnkTurn() {}

    float m_entry[3][3]; // 0x00
};

void Unk0x004d0980(CUnkVector3& p_vector); // tiny_methods2.cpp
void Unk0x004d09a0(CUnkVector3& p_vector); // tiny_methods2.cpp
CUnkTurn Unk0x004d1670(const void* p_place); // rotation_results.cpp

struct CUnkEngineAxis {
    CUnkEngineAxis() {}
    CUnkEngineAxis(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
    float m_unk0x0c;
};

class CUnkEngineMatrix {
public:
    CUnkEngineMatrix() {}

    float m_rows[4][4];
};

class CUnkEngineTurn {
public:
    CUnkEngineTurn(const CUnkEngineMatrix& p_matrix); // vectors_and_motions.cpp

    float m_unk0x00[4];
};

// What moves in the engine: how fast it turns and goes.
struct CUnkEngineCore {
    char m_unk0x00[0xb0];
    CUnkEngineAxis m_turning; // 0xb0
    CUnkEngineAxis m_going;   // 0xc0
};

class CUnkEngineBody {
public:
    void Unk0x0044a800(CUnkEngineMatrix& p_matrix) const; // vectors_and_motions.cpp

    char m_unk0x00[0x98];
    CUnkEngineCore* m_core; // 0x98
};

class CUnkMovingObject {
public:
    CUnkVector Unk0x004cd040(const CUnkVector& p_point) const; // rotation_results.cpp
};

struct CUnkBodyClock {
    char m_unk0x00[0x98];
    int m_tick; // 0x98
};

class CUnkFollowedBody {
public:
    void Unk0x004ccf60();

    char m_unk0x00[0x0c];
    CUnkEngineBody* m_body; // 0x0c
    char m_unk0x10[0x5c - 0x10];
    CUnkVector3 m_enginePlace; // 0x5c
    CUnkTurn m_turn;           // 0x68
    CUnkVector3 m_place;       // 0x8c
    CUnkVector m_speed;        // 0x98
    int m_tick;                // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    CUnkBodyClock* m_clock; // 0xc0
};

// FUNCTION: KNIGHTRIDER 0x004ccf60
void CUnkFollowedBody::Unk0x004ccf60()
{
    CUnkEngineMatrix matrix;
    m_body->Unk0x0044a800(matrix);
    CUnkVector3 place(matrix.m_rows[3][0], matrix.m_rows[3][1], matrix.m_rows[3][2]);
    m_enginePlace = place;
    m_place = place;
    Unk0x004d09a0(m_place);
    m_turn = Unk0x004d1670(&matrix);
    CUnkVector zero(0.0f, 0.0f, 0.0f);
    m_speed = reinterpret_cast<CUnkMovingObject*>(this)->Unk0x004cd040(zero);
    m_tick = m_clock->m_tick;
}
