// Changing the colours of the packed vertices of a chunk by a colour change. All names are ours.

struct CUnkPackedPoint {
    char m_unk0x00[0x06];
    unsigned char m_red;   // 0x06
    unsigned char m_green; // 0x07
    unsigned char m_blue;  // 0x08
    char m_unk0x09;
};

struct CUnkPackedMesh {
    char m_unk0x00[0x08];
    CUnkPackedPoint* m_points; // 0x08
    int m_count;               // 0x0c
};

struct CUnkReadColour {
    CUnkReadColour() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}

    float r;
    float g;
    float b;
    float a;
};

class CUnkColourChange {
public:
    void Unk0x004abfd0(const CUnkReadColour* p_from, CUnkReadColour* p_to); // constructors_with_steps.cpp
};

static inline unsigned char ToByte(float p_value)
{
    if (p_value <= 0.001f) {
        return 0;
    }
    if (p_value >= 0.999f) {
        return 0xff;
    }
    return static_cast<unsigned char>(p_value * 255.0f);
}

class CUnkPackedColours {
public:
    void Unk0x004ac370(CUnkColourChange* p_change);

    CUnkPackedMesh* m_mesh; // 0x00
};

// FUNCTION: KNIGHTRIDER 0x004ac370
void CUnkPackedColours::Unk0x004ac370(CUnkColourChange* p_change)
{
    for (int i = 0; i < m_mesh->m_count; i++) {
        CUnkReadColour from;
        CUnkReadColour to;
        const CUnkPackedPoint* point = &m_mesh->m_points[i];
        from.r = point->m_red * (1.0f / 255.0f);
        from.g = point->m_green * (1.0f / 255.0f);
        from.b = point->m_blue * (1.0f / 255.0f);
        p_change->Unk0x004abfd0(&from, &to);
        CUnkPackedPoint* changed = &m_mesh->m_points[i];
        changed->m_red = ToByte(to.r);
        changed->m_green = ToByte(to.g);
        changed->m_blue = ToByte(to.b);
    }
}
