// A phantom passes a call on to its body and then puts its node where the body is. CDaviGameObjectPhantom is
// the game's name (from its RTTI); the other names, the members and the functions are ours.

struct CUnkVector {
    float x, y, z;
};

struct CUnkMatrix {
    float m_entry[3][3];
};

// The part of a NiAVObject that is written here.
class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk);

    char m_unk0x00[0x2c];
    CUnkMatrix m_rotate;    // 0x2c
    CUnkVector m_translate; // 0x50
};

class CUnkBodyClock {
public:
    char m_unk0x00[0x98];
    int m_tick; // 0x98
};

class CUnkFollowedBody {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14(int p_unk1, int p_unk2);
    virtual void Unk0x18(int p_unk1, int p_unk2);

    void Unk0x004ccf60();

    void Refresh()
    {
        if (m_tick != m_clock->m_tick) {
            Unk0x004ccf60();
        }
    }
    const CUnkVector& Position()
    {
        Refresh();
        return m_position;
    }
    const CUnkMatrix& Rotation()
    {
        Refresh();
        return m_rotation;
    }

    char m_unk0x04[0x68 - 0x04];
    CUnkMatrix m_rotation; // 0x68
    CUnkVector m_position; // 0x8c
    char m_unk0x98[0xa4 - 0x98];
    int m_tick; // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    CUnkBodyClock* m_clock; // 0xc0
};

class CUnkPhantomWorld {
public:
    char m_unk0x00[0x54];
    float* m_time; // 0x54
};

class CDaviGameObjectPhantom {
public:
    void Unk0x004bb1f0(int p_unk1, int p_unk2);
    void Unk0x004bb300(int p_unk1, int p_unk2);

    CUnkSceneNode* Node() const { return m_hasNode ? m_node : 0; }

    void Follow()
    {
        if (m_hasNode && m_node) {
            Node()->m_translate = m_body->Position();
            Node()->m_rotate = m_body->Rotation();
            float time = *m_world->m_time;
            Node()->Unk0x0056af70(time, true);
        }
    }

    char m_unk0x00[0x34];
    CUnkPhantomWorld* m_world; // 0x34
    char m_unk0x38[0x94 - 0x38];
    bool m_hasNode;           // 0x94
    CUnkSceneNode* m_node;    // 0x98
    char m_unk0x9c[0xd8 - 0x9c];
    CUnkFollowedBody* m_body; // 0xd8
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0056af70
void CUnkSceneNode::Unk0x0056af70(float p_time, bool p_unk)
{
}

// STUB: KNIGHTRIDER 0x004ccf60
void CUnkFollowedBody::Unk0x004ccf60()
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004bb1f0
void CDaviGameObjectPhantom::Unk0x004bb1f0(int p_unk1, int p_unk2)
{
    m_body->Unk0x18(p_unk1, p_unk2);
    Follow();
}

// FUNCTION: KNIGHTRIDER 0x004bb300
void CDaviGameObjectPhantom::Unk0x004bb300(int p_unk1, int p_unk2)
{
    m_body->Unk0x14(p_unk1, p_unk2);
    Follow();
}
