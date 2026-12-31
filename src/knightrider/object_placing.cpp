// Putting an object of the physics somewhere, at rest. CPhysicalObject is the game's name (from its RTTI), the others
// are ours.

struct CUnkVector {
    float m_x, m_y, m_z;
};

struct CUnkVector3;
void Unk0x004d0980(CUnkVector3& p_vector);

struct CUnkTurn {
    CUnkTurn() {}
    float m_entry[3][3];
};

struct CUnkRayRow {
    CUnkRayRow();
    float m_unk0x00[4];
};

struct CUnkPlaceThreeRows {
    CUnkRayRow m_rows[3];
};

struct CUnkPlaceMatrix : public CUnkPlaceThreeRows {
    float m_position[4];
};

CUnkPlaceMatrix Unk0x004cbba0(const CUnkTurn& p_turn);
CUnkTurn Unk0x004cbc50(const CUnkVector& p_angles);
class CUnkEngineMatrix;

class CUnkEngineTurn {
public:
    CUnkEngineTurn(const CUnkEngineMatrix& p_matrix);
    float m_v[4];
};

struct CUnkSpot {
    CUnkSpot() {}
    CUnkSpot(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}
    float m_x, m_y, m_z, m_w;
};

struct CUnkMotion {
    void Stop()
    {
        m_x = 0.0f;
        m_y = 0.0f;
        m_z = 0.0f;
    }
    float m_x, m_y, m_z, m_w;
};

class CUnkEngineCore {
public:
    void Unk0x0044b010(const float* p_turn, const float* p_place, int p_unk);
    char m_unk0x00[0xb0];
};

struct CUnkCoreParts {
    char m_unk0x00[0xb0];
    CUnkMotion m_spin;
    CUnkMotion m_speed;
};

class CUnkHolderOfCore {
public:
    void Unk0x0044b010(const float* p_turn, const float* p_place, int p_unk);
    char m_unk0x00[0x98];
    CUnkCoreParts* m_core;
};

class CPhysicalObject {
public:
    void Unk0x004ccd80(const CUnkVector& p_place, const CUnkVector& p_angles);
    void Unk0x004cce80(const CUnkVector& p_place, const CUnkTurn& p_turn);
    char m_unk0x00[0xc];
    CUnkHolderOfCore* m_holder;
    char m_unk0x10[0xa4 - 0x10];
    int m_tick;
};

// FUNCTION: KNIGHTRIDER 0x004ccd80
void CPhysicalObject::Unk0x004ccd80(const CUnkVector& p_place, const CUnkVector& p_angles)
{
    CUnkVector place = p_place;
    Unk0x004d0980(reinterpret_cast<CUnkVector3&>(place));
    CUnkSpot spot(place.m_x, place.m_y, place.m_z);
    const CUnkTurn& angles = Unk0x004cbc50(p_angles);
    CUnkPlaceMatrix matrix = Unk0x004cbba0(angles);
    CUnkEngineTurn turn(reinterpret_cast<const CUnkEngineMatrix&>(matrix));
    m_holder->m_core->m_speed.Stop();
    m_holder->m_core->m_spin.Stop();
    reinterpret_cast<CUnkEngineCore*>(m_holder)->Unk0x0044b010(turn.m_v, &spot.m_x, 0);
    m_tick = 0;
}

// FUNCTION: KNIGHTRIDER 0x004cce80
void CPhysicalObject::Unk0x004cce80(const CUnkVector& p_place, const CUnkTurn& p_turn)
{
    CUnkVector place = p_place;
    Unk0x004d0980(reinterpret_cast<CUnkVector3&>(place));
    CUnkSpot spot(place.m_x, place.m_y, place.m_z);
    CUnkPlaceMatrix matrix = Unk0x004cbba0(p_turn);
    CUnkEngineTurn turn(reinterpret_cast<const CUnkEngineMatrix&>(matrix));
    m_holder->m_core->m_speed.Stop();
    m_holder->m_core->m_spin.Stop();
    reinterpret_cast<CUnkEngineCore*>(m_holder)->Unk0x0044b010(turn.m_v, &spot.m_x, 0);
    m_tick = 0;
}
