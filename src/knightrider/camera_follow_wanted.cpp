// Where the camera that follows a vehicle wants to be and what it wants to look at. CAppCameraPropertyFollowVehicle is the
// game's name (from its RTTI); the others are ours.

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator+(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTurn {
    CUnkTriple3 Unk0x005b2e00(const CUnkTriple3& p_point) const; // the engine's: turns a point

    void GetColumn(int p_column, CUnkTriple3& p_to) const
    {
        p_to.m_x = m_entry[0][p_column];
        p_to.m_y = m_entry[1][p_column];
        p_to.m_z = m_entry[2][p_column];
    }

    float m_entry[3][3]; // 0x00
};

struct CUnkFollowedNode {
    char m_unk0x00[0x2c];
    CUnkTurn m_turn;     // 0x2c
    CUnkTriple3 m_place; // 0x50
};

struct CUnkFollowed {
    CUnkFollowedNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x94];
    bool m_hasNode;           // 0x94
    CUnkFollowedNode* m_node; // 0x98
};

struct CUnkFollowedRef {
    char m_unk0x00[0x08];
    CUnkFollowed* m_vehicle; // 0x08
};

class CDaviCameraPropertyDynamicFollowOutside {
public:
    CUnkTurn Unk0x0041e890(const CUnkTriple3& p_direction); // camera_turn_along.cpp

    char m_unk0x00[0x10];
    CUnkTriple3 m_target;   // 0x10
    CUnkTriple3 m_position; // 0x1c
};

class CAppCameraPropertyFollowVehicle : public CDaviCameraPropertyDynamicFollowOutside {
public:
    void Unk0x00401c70(int p_unused);

    char m_unk0x28[0x2c - 0x28];
    CUnkFollowedRef* m_followed; // 0x2c
    CUnkTriple3 m_looksAt;       // 0x30
    CUnkTriple3 m_unk0x3c;       // 0x3c
    CUnkTriple3 m_wanted;        // 0x48
};

// The two places in the settings are seen from the vehicle; here they are turned with it.
// FUNCTION: KNIGHTRIDER 0x00401c70
void CAppCameraPropertyFollowVehicle::Unk0x00401c70(int p_unused)
{
    m_wanted = m_position;
    m_looksAt = m_target;
    CUnkTriple3 along;
    m_followed->m_vehicle->Node()->m_turn.GetColumn(1, along);
    CUnkTurn turn = Unk0x0041e890(along);
    CUnkTriple3 place = m_followed->m_vehicle->Node()->m_place;
    m_wanted = place + turn.Unk0x005b2e00(m_wanted);
    m_looksAt = place + turn.Unk0x005b2e00(m_looksAt);
}
