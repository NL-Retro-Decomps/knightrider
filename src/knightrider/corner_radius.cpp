// How sharp the corner at a waypoint is. All names are ours.

class CLeaf0x004023f0 {
public:
    float Unk0x004023f0(); // leaf_getters_100c.cpp: the length
};

struct CUnkPoint3 {
    CUnkPoint3 Unk0x00402e80(const CUnkPoint3& p_other) const; // small_arrays.cpp: the difference
    float Length() { return reinterpret_cast<CLeaf0x004023f0*>(this)->Unk0x004023f0(); }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 Unk0x0047a1a0(const CUnkTriple3& p_other) const; // small_vectors.cpp: the sum

    CUnkTriple3 operator+(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkTriple3 operator*(float p_scale) const { return CUnkTriple3(m_x * p_scale, m_y * p_scale, m_z * p_scale); }
    float Dot(const CUnkTriple3& p_other) const
    {
        return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z;
    }
    float Length() { return reinterpret_cast<CLeaf0x004023f0*>(this)->Unk0x004023f0(); }
    void Normalise()
    {
        float length = Length();
        if (length > 0.000001f) {
            float scale = 1.0f / length;
            m_x *= scale;
            m_y *= scale;
            m_z *= scale;
        }
        else {
            m_x = 0.0f;
            m_y = 0.0f;
            m_z = 0.0f;
        }
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// The same three numbers, with the constructor that the original calls (tiny_methods.cpp).
struct CUnkThree : public CUnkTriple3 {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0
};

// The original calls the constructor in the later sums and has it in place in the first ones.
inline CUnkTriple3 Sum(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
{
    return CUnkThree(p_a.m_x + p_b.m_x, p_a.m_y + p_b.m_y, p_a.m_z + p_b.m_z);
}

inline CUnkTriple3 Difference(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
{
    return CUnkThree(p_a.m_x - p_b.m_x, p_a.m_y - p_b.m_y, p_a.m_z - p_b.m_z);
}

inline CUnkTriple3 Scaled(const CUnkTriple3& p_a, float p_scale)
{
    return CUnkThree(p_a.m_x * p_scale, p_a.m_y * p_scale, p_a.m_z * p_scale);
}

// The radius of a corner that is none.
// GLOBAL: KNIGHTRIDER 0x00612868
extern const float g_unk0x00612868 = 100000.0f;

// The radius of the circle through three points, or 100000 when they are in line. It looks at them from above: the line
// through the middle of the first two that it goes along lies flat.
// Does not match yet: two sums for the middle of the last two load their sides the other way around.
// FUNCTION: KNIGHTRIDER 0x004ab940
float Unk0x004ab940(int* p_first, int* p_second, int* p_third)
{
    const CUnkTriple3& first = *reinterpret_cast<CUnkTriple3*>(p_first);
    const CUnkTriple3& second = *reinterpret_cast<CUnkTriple3*>(p_second);
    const CUnkTriple3& third = *reinterpret_cast<CUnkTriple3*>(p_third);
    float radius = g_unk0x00612868;
    CUnkTriple3 onward = third - second;
    CUnkTriple3 along = second - first;
    CUnkTriple3 middle = (first + second) * 0.5f;
    CUnkTriple3 other = Scaled(Sum(third, second), 0.5f);
    CUnkTriple3 apart = Difference(other, middle);
    CUnkTriple3 across(-along.m_y, along.m_x, 0.0f);
    across.Normalise();
    float share = across.Dot(onward);
    if (share != 0.0f) {
        float way = apart.Dot(onward) / share;
        CUnkTriple3 centre = middle.Unk0x0047a1a0(Scaled(across, way));
        return reinterpret_cast<const CUnkPoint3&>(centre)
            .Unk0x00402e80(reinterpret_cast<const CUnkPoint3&>(first))
            .Length();
    }
    return radius;
}
