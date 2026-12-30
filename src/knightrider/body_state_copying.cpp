// A vehicle takes over where its body is, how it is turned and how it moves. The names are ours.

struct CUnkVector {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkTurn {
    float m_entries[9];
};

CUnkVector operator*(const CUnkVector& p_vector, const CUnkTurn& p_turn);

#pragma auto_inline(off)

struct CUnkWorldState {
    char m_unk0x00[0x98];
    int m_step; // 0x98
};

class CUnkFollowedBody {
public:
    void Unk0x004ccf60(); // phantom_follow.cpp

    void BringUpToDate()
    {
        if (m_step != m_world->m_step) {
            Unk0x004ccf60();
        }
    }
    const CUnkTurn& Turn()
    {
        BringUpToDate();
        return m_turn;
    }
    const CUnkVector& Place()
    {
        BringUpToDate();
        return m_place;
    }
    const CUnkVector& Motion()
    {
        BringUpToDate();
        return m_motion;
    }

    char m_unk0x00[0x68];
    CUnkTurn m_turn;     // 0x68
    CUnkVector m_place;  // 0x8c
    CUnkVector m_motion; // 0x98
    int m_step;          // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    CUnkWorldState* m_world; // 0xc0
};

struct CUnkBodyHolder {
    char m_unk0x00[0x14];
    CUnkFollowedBody* m_body; // 0x14
};

class CUnkBodyCopier {
public:
    void Unk0x0050af70();

    char m_unk0x00[0xc4];
    CUnkBodyHolder* m_holder; // 0xc4
    char m_unk0xc8[0x1f8 - 0xc8];
    CUnkVector m_place;       // 0x1f8
    CUnkTurn m_turn;          // 0x204
    CUnkVector m_motion;      // 0x228
    CUnkVector m_localMotion; // 0x234
};

// FUNCTION: KNIGHTRIDER 0x0050af70
void CUnkBodyCopier::Unk0x0050af70()
{
    CUnkFollowedBody* body = m_holder->m_body;
    m_place = body->Place();
    m_turn = body->Turn();
    m_motion = body->Motion();
    m_localMotion = body->Motion() * body->Turn();
}

// STUB: KNIGHTRIDER 0x005b2e80
CUnkVector operator*(const CUnkVector& p_vector, const CUnkTurn& p_turn)
{
    return p_vector;
}
