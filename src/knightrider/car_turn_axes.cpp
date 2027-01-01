// How far a car in its ski mode (LIKELY: on the two wheels of one side) leans over the road, and the axes that follow
// from it. CSkiModeController is the game's name (from its RTTI), the others are ours.
// CUnkRevvingCar and CUnkBodyRotation are both CSkiModeController (STRONGLY SUPPORTED: slot 4 of its vtable 0x0060f51c
// is 0x00429470, which leads here by 0x00429290, 0x00429220 and 0x00429150, and the offsets agree with
// ski_mode_constructor.cpp). They keep the names that the other files use.

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    CUnkVector3 operator-() const { return CUnkVector3(-x, -y, -z); }
    float Dot(const CUnkVector3& p_other) const { return x * p_other.x + y * p_other.y + z * p_other.z; }
    void SetCross(const CUnkVector3& p_a, const CUnkVector3& p_b)
    {
        x = p_a.y * p_b.z - p_a.z * p_b.y;
        y = p_a.z * p_b.x - p_a.x * p_b.z;
        z = p_a.x * p_b.y - p_a.y * p_b.x;
    }

    float x;
    float y;
    float z;
};

struct CUnkTurn {
    CUnkTurn() {}
    void Column(int p_column, CUnkVector3& p_to) const
    {
        p_to.x = m_entry[0][p_column];
        p_to.y = m_entry[1][p_column];
        p_to.z = m_entry[2][p_column];
    }

    float m_entry[3][3]; // 0x00
};

class CUnkBodyRotation {
public:
    CUnkTurn Unk0x00429780() const; // rotation_results.cpp
};

class CUnkRevvingCar {
public:
    float Unk0x00428eb0(CUnkVector3 p_normal);

    char m_unk0x00[0x11c];
    CUnkVector3 m_axis;     // 0x11c: ahead x normal, so a direction to the side, along the road
    CUnkVector3 m_side;     // 0x128
    CUnkVector3 m_up;       // 0x134
    CUnkVector3 m_sameAxis; // 0x140
    CUnkVector3 m_normal;   // 0x14c
    CUnkVector3 m_against;  // 0x158: minus the part of the normal that is square to ahead
};

// p_normal is the way the road faces at a wheel that touches it (0x004290b0, wheel_contact.cpp). The result is minus the
// share of the normal along the side of the car, a cosine: 0x00429150 (car_turn_saving.cpp) takes its acos.
// Does not match yet: the original mixes the stores of the members with the last sum; here more of them come first.
// FUNCTION: KNIGHTRIDER 0x00428eb0
float CUnkRevvingCar::Unk0x00428eb0(CUnkVector3 p_normal)
{
    CUnkTurn turn = reinterpret_cast<CUnkBodyRotation*>(this)->Unk0x00429780();
    CUnkVector3 side;
    turn.Column(0, side);
    CUnkVector3 ahead;
    turn.Column(1, ahead);
    CUnkVector3 up;
    turn.Column(2, up);
    CUnkVector3 axis;
    axis.SetCross(ahead, p_normal);
    CUnkVector3 across;
    across.SetCross(axis, ahead);
    CUnkVector3 against = -across;
    m_axis = axis;
    m_side = side;
    m_up = up;
    m_sameAxis = axis;
    m_normal = p_normal;
    m_against = against;
    return side.Dot(against);
}
