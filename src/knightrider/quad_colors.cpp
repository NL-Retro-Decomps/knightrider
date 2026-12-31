// Gives the four corners of a quad the colour of its owner and its own strength. All names are ours.

struct CUnkColorA {
    float r;
    float g;
    float b;
    float a;
};

struct CUnkQuadOwner {
    char m_unk0x00[0x100];
    CUnkColorA m_color; // 0x100
};

struct CUnkQuadGeometry {
    char m_unk0x00[0x18];
    CUnkColorA* m_colors; // 0x18
    unsigned char m_changed; // 0x1c
};

class CUnkColoredQuad {
public:
    void Unk0x006002b0();

    char m_unk0x00[0x04];
    CUnkQuadOwner* m_owner; // 0x04
    char m_unk0x08[0x10 - 0x08];
    float m_fade; // 0x10
    char m_unk0x14[0x18 - 0x14];
    float m_strength; // 0x18
    char m_unk0x1c[0x270 - 0x1c];
    CUnkQuadGeometry* m_geometry; // 0x270
};

extern const float g_unk0x0060e420; // 1.0

inline float UnkWithinOne(float p_value)
{
    if (p_value < 0.0f) {
        return 0.0f;
    }
    if (p_value > g_unk0x0060e420) {
        return g_unk0x0060e420;
    }
    return p_value;
}

// FUNCTION: KNIGHTRIDER 0x006002b0
void CUnkColoredQuad::Unk0x006002b0()
{
    float alpha = UnkWithinOne(m_strength * m_fade);
    CUnkColorA* colors = m_geometry->m_colors;
    colors[0].a = alpha;
    colors[1].a = alpha;
    colors[2].a = alpha;
    colors[3].a = alpha;
    colors[0].r = m_owner->m_color.r;
    colors[1].r = m_owner->m_color.r;
    colors[2].r = m_owner->m_color.r;
    colors[3].r = m_owner->m_color.r;
    colors[0].g = m_owner->m_color.g;
    colors[1].g = m_owner->m_color.g;
    colors[2].g = m_owner->m_color.g;
    colors[3].g = m_owner->m_color.g;
    colors[0].b = m_owner->m_color.b;
    colors[1].b = m_owner->m_color.b;
    colors[2].b = m_owner->m_color.b;
    colors[3].b = m_owner->m_color.b;
    m_geometry->m_changed |= 4;
}
