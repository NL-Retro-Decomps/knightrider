// Gives a light another colour, at once or slowly. All names are ours.

extern const float g_unk0x00613b5c; // -1.0

struct CUnkTriple {
    bool operator==(const CUnkTriple& p) const { return m_x == p.m_x && m_y == p.m_y && m_z == p.m_z; }
    float Grey() const { return m_x * 0.299f + m_y * 0.587f + m_z * 0.114f; }
    void operator*=(float p_by)
    {
        m_x *= p_by;
        m_y *= p_by;
        m_z *= p_by;
    }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkSpeeding {
    void Colour(const CUnkTriple& p_colour)
    {
        m_colour = p_colour;
        m_changes++;
    }
    void Level(float p_level)
    {
        m_speed = p_level;
        m_changes++;
    }

    char m_unk0x00[0xec];
    int m_changes; // 0xec
    char m_unk0xf0[0xfc - 0xf0];
    float m_speed; // 0xfc
    CUnkTriple m_colour; // 0x100
};

class CUnkTracked {
public:
    void Unk0x00510a20(CUnkTriple& p_position, float& p_speed) const; // tiny_methods3.cpp
};

class CUnkShade {
public:
    float Unk0x00510810(const float* p_colour) const; // leaf_methods_thirteen.cpp
};

struct CUnkFadeTime {
    void Start(float p_length)
    {
        m_length = p_length;
        m_end = g_unk0x00613b5c;
        m_speed = 1.0f;
        m_on = true;
    }

    float m_length; // 0x00
    float m_end; // 0x04
    float m_speed; // 0x08
    bool m_on; // 0x0c
};

struct CUnkRamp {
    float At(float p_value) const { return Map(p_value, m_low, m_high, m_from, m_to); }
    static float Map(float p_value, float p_low, float p_high, float p_from, float p_to)
    {
        return Between(p_from, p_to, p_value - p_low, p_high - p_low);
    }
    static float Between(float p_from, float p_to, float p_value, float p_range)
    {
        if (p_value <= 0.0f) {
            return p_from;
        }
        if (p_value >= p_range) {
            return p_to;
        }
        float part = p_value / p_range;
        return part * (p_to - p_from) + p_from;
    }

    float m_low; // 0x00
    float m_high; // 0x04
    float m_from; // 0x08
    float m_to; // 0x0c
};

class CUnkColouredLight {
public:
    void Unk0x00510880(const CUnkTriple& p_colour, float p_level);
    void Unk0x00510bd0(const CUnkTriple& p_colour, float p_time);

    char m_unk0x00[0x0c];
    bool m_still; // 0x0c
    char m_unk0x0d[0x1c - 0x0d];
    CUnkSpeeding* m_body; // 0x1c
    CUnkTriple m_wanted; // 0x20
    CUnkTriple m_start; // 0x2c
    CUnkTriple m_position; // 0x38
    float m_wantedLevel; // 0x44
    float m_startLevel; // 0x48
    CUnkFadeTime m_fade; // 0x4c
    char m_unk0x5c;
    bool m_fades; // 0x5d
    char m_unk0x5e[0x6c - 0x5e];
    float m_until; // 0x6c
    char m_unk0x70[0x88 - 0x70];
    int m_kind; // 0x88
    bool m_limits; // 0x8c
    CUnkRamp m_ramp; // 0x90
};

#pragma auto_inline(off)
// A colour that is too bright is made darker. The three factors are those of the brightness of a colour.
// FUNCTION: KNIGHTRIDER 0x00510880
void CUnkColouredLight::Unk0x00510880(const CUnkTriple& p_colour, float p_level)
{
    m_position = p_colour;
    if (m_limits) {
        CUnkTriple colour = p_colour;
        float grey = colour.Grey();
        if (grey > m_ramp.m_low) {
            float by = m_ramp.At(grey);
            colour.m_x = by * colour.m_x;
            colour.m_y = by * colour.m_y;
            colour.m_z = by * colour.m_z;
        }
        if (m_kind == 1) {
            m_body->Colour(colour);
        }
        m_body->Level(p_level);
    }
    else {
        if (m_kind == 1) {
            m_body->Colour(p_colour);
        }
        m_body->Level(p_level);
    }
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00510bd0
void CUnkColouredLight::Unk0x00510bd0(const CUnkTriple& p_colour, float p_time)
{
    if (m_fades && !m_still) {
        float left = m_until - p_time;
        if (left >= 0.01f && !(p_colour == m_wanted)) {
            m_fade.Start(left);
            reinterpret_cast<CUnkTracked*>(this)->Unk0x00510a20(m_start, m_startLevel);
            m_wanted = p_colour;
            m_wantedLevel = reinterpret_cast<CUnkShade*>(this)->Unk0x00510810(&m_wanted.m_x);
            return;
        }
    }
    Unk0x00510880(p_colour, reinterpret_cast<CUnkShade*>(this)->Unk0x00510810(&p_colour.m_x));
    m_wanted = p_colour;
    m_fade.Start(g_unk0x00613b5c);
    m_still = false;
}
