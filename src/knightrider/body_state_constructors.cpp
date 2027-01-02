// The constructor of the state of a body with four corners. The names are ours.

struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;
};

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp

class CUnkAxes {
public:
    CUnkAxes(); // small_vectors.cpp

    char m_unk0x00[0x40];
};

// SPECULATIVE: a class of its own. Found by trying: with the same four stores in the body of the constructor 0x0050ea30 does not
// match.
struct CUnkFourAmounts {
    CUnkFourAmounts()
    {
        m_all[0] = 0;
        m_all[1] = 0;
        m_all[2] = 0;
        m_all[3] = 0;
    }

    int m_all[4];
};

class CUnkBodyState {
public:
    CUnkBodyState();

    CUnkAxes m_corners[4];  // 0x00
    CUnkTriple3 m_position; // 0x100
    float m_first[3];       // 0x10c
    float m_second[3];      // 0x118
    float m_third[3];       // 0x124
    CUnkTriple3 m_velocity; // 0x130
    CUnkTriple3 m_spin;     // 0x13c
    CUnkFourAmounts m_amounts; // 0x148
};

// FUNCTION: KNIGHTRIDER 0x0050ea30
CUnkBodyState::CUnkBodyState() : m_position(g_unk0x0065ce60), m_velocity(g_unk0x0065ce60), m_spin(g_unk0x0065ce60)
{
    m_first[0] = 0;
    m_second[0] = 0;
    m_third[0] = 0;
    m_first[1] = 0;
    m_second[1] = 0;
    m_third[1] = 0;
    m_first[2] = 0;
    m_second[2] = 0;
    m_third[2] = 0;
}
