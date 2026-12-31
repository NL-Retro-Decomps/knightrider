// A scene node of an effect is placed and given one colour. The names are ours.

struct CUnkTypeLink {
    int m_unk0x00;
    CUnkTypeLink* m_base; // 0x04
};

struct CUnkRotation {
    float m_entries[9];
};

struct CUnkPosition {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkColour {
    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

struct CUnkColourData {
    char m_unk0x00[0x24];
    CUnkColour* m_colours; // 0x24
    char m_unk0x28[0x2e - 0x28];
    unsigned short m_changed; // 0x2e
};

class CUnkSceneNode {
public:
    virtual void v00();
    virtual CUnkTypeLink* Type();

    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp

    bool IsKindOf(const void* p_type)
    {
        for (CUnkTypeLink* type = Type(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x04[0x2c - 4];
    CUnkRotation m_rotation; // 0x2c
    CUnkPosition m_position; // 0x50
    char m_unk0x5c[0xe8 - 0x5c];
    CUnkColourData* m_data; // 0xe8
};

extern int g_unk0x0065d0b0; // kind_and_state_steps.cpp: a type

static inline CUnkSceneNode* CastNode(CUnkSceneNode* p_node)
{
    return p_node ? (p_node->IsKindOf(&g_unk0x0065d0b0) ? p_node : 0) : 0;
}

class CUnkEffectHolder {
public:
    void Unk0x004348a0(const CUnkPosition& p_position, const CUnkRotation& p_rotation, const CUnkColour& p_colour);

    char m_unk0x00[8];
    CUnkSceneNode* m_node; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004348a0
void CUnkEffectHolder::Unk0x004348a0(const CUnkPosition& p_position, const CUnkRotation& p_rotation,
                                     const CUnkColour& p_colour)
{
    CUnkSceneNode* node = CastNode(m_node);
    node->m_rotation = p_rotation;
    node->m_position = p_position;
    CUnkColour* colours = node->m_data->m_colours;
    colours[3] = p_colour;
    colours[2] = p_colour;
    colours[1] = p_colour;
    colours[0] = p_colour;
    node->m_data->m_changed = 0xffff;
    node->Unk0x0056af70(0.0f, true);
}
