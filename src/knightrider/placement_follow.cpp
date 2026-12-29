// Giving an object the place and the direction of a scene node. The names are ours.

struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkMatrix3 {
    float m_values[9];
};

struct CUnkNodeSystem {
    char m_unk0x00[0x98];
    int m_stamp; // 0x98
};

class CUnkFollowedBody {
public:
    void Unk0x004ccf60();
};

struct CUnkFollowedNode {
    void Refresh()
    {
        if (m_stamp != m_system->m_stamp) {
            reinterpret_cast<CUnkFollowedBody*>(this)->Unk0x004ccf60();
        }
    }

    const CUnkTriple3& Position()
    {
        Refresh();
        return m_position;
    }

    const CUnkMatrix3& Direction()
    {
        Refresh();
        return m_direction;
    }

    char m_unk0x00[0x2c];
    bool m_valid; // 0x2c
    char m_unk0x2d[0x68 - 0x2d];
    CUnkMatrix3 m_direction; // 0x68
    CUnkTriple3 m_position;  // 0x8c
    char m_unk0x98[0xa4 - 0x98];
    int m_stamp; // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    CUnkNodeSystem* m_system; // 0xc0
};

struct CUnkPlacedTarget {
    void SetPosition(const CUnkTriple3& p_position) { m_position = p_position; }
    void SetDirection(const CUnkMatrix3& p_direction) { m_direction = p_direction; }

    char m_unk0x00[0x2c];
    CUnkMatrix3 m_direction; // 0x2c
    CUnkTriple3 m_position;  // 0x50
};

struct CUnkTargetHandle {
    CUnkPlacedTarget* Object() const { return m_used ? m_object : 0; }

    char m_unk0x00[0x94];
    bool m_used; // 0x94
    CUnkPlacedTarget* m_object; // 0x98
};

struct CUnkFollowSettings {
    char m_unk0x00[0x48];
    bool m_follows; // 0x48
};

struct CUnkFollowContext {
    char m_unk0x00[0x0c];
    CUnkFollowSettings* m_settings; // 0x0c
};

class CUnkPlacementFollower {
public:
    void Unk0x004c0e10(const CUnkFollowContext* p_context);

    char m_unk0x00[0x04];
    CUnkTargetHandle* m_target; // 0x04
    char m_unk0x08[0x14 - 0x08];
    CUnkFollowedNode* m_node; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004c0e10
void CUnkPlacementFollower::Unk0x004c0e10(const CUnkFollowContext* p_context)
{
    if (p_context->m_settings->m_follows && m_node && m_node->m_valid) {
        m_target->Object()->SetPosition(m_node->Position());
        m_target->Object()->SetDirection(m_node->Direction());
    }
}
