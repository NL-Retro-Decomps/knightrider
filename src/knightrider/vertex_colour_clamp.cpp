// Rounding the colours of packed vertices to their range again. All names are ours.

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

struct CUnkPackedColour {
    float r, g, b, a;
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
    void Unk0x004ac500(void* p_unused);

    CUnkPackedMesh* m_mesh; // 0x00
};

// FUNCTION: KNIGHTRIDER 0x004ac500
void CUnkPackedColours::Unk0x004ac500(void* p_unused)
{
    for (int i = 0; i < m_mesh->m_count; i++) {
        CUnkPackedPoint* point = &m_mesh->m_points[i];
        CUnkPackedColour colour;
        colour.r = point->m_red * (1.0f / 255.0f);
        colour.g = point->m_green * (1.0f / 255.0f);
        colour.b = point->m_blue * (1.0f / 255.0f);
        point->m_red = ToByte(colour.r);
        point->m_green = ToByte(colour.g);
        point->m_blue = ToByte(colour.b);
    }
}
