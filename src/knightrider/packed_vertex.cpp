// Packing a corner: the place as three whole numbers and the colour as three bytes. All names are ours.

struct CUnkPlace3 {
    float x, y, z;
};

struct CUnkColour3 {
    float r, g, b;
};

struct CUnkFloat4 {
    float x, y, z, w;
};

struct CUnkInt4 {
    int x, y, z, w;
};

// GLOBAL: KNIGHTRIDER 0x0065aae0
CUnkFloat4 g_unk0x0065aae0;

// GLOBAL: KNIGHTRIDER 0x0065aac8
CUnkInt4 g_unk0x0065aac8;

static inline unsigned char ColourByte(float p_value)
{
    if (p_value <= 0.001f) {
        return 0;
    }
    if (p_value >= 0.999f) {
        return 255;
    }
    return static_cast<unsigned char>(p_value * 255.0f);
}

class CUnkPackedCorner {
public:
    CUnkPackedCorner(const CUnkPlace3& p_place, const CUnkColour3& p_colour);

    short m_x; // 0x00
    short m_y;
    short m_z;
    unsigned char m_r; // 0x06
    unsigned char m_g;
    unsigned char m_b;
};

// FUNCTION: KNIGHTRIDER 0x004b3300
CUnkPackedCorner::CUnkPackedCorner(const CUnkPlace3& p_place, const CUnkColour3& p_colour)
{
    g_unk0x0065aae0.x = p_place.x;
    g_unk0x0065aae0.y = p_place.y;
    g_unk0x0065aae0.z = p_place.z;
    g_unk0x0065aac8.x = static_cast<int>(g_unk0x0065aae0.x);
    g_unk0x0065aac8.y = static_cast<int>(g_unk0x0065aae0.y);
    g_unk0x0065aac8.z = static_cast<int>(g_unk0x0065aae0.z);
    g_unk0x0065aac8.w = static_cast<int>(g_unk0x0065aae0.w);
    m_x = static_cast<short>(g_unk0x0065aac8.x);
    m_y = static_cast<short>(g_unk0x0065aac8.y);
    m_z = static_cast<short>(g_unk0x0065aac8.z);
    m_r = ColourByte(p_colour.r);
    m_g = ColourByte(p_colour.g);
    m_b = ColourByte(p_colour.b);
}
