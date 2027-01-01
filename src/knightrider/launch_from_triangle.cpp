// Where a particle starts on a geometry and which way it goes. CEffectParticleLaunchPad and
// CEffectParticleLaunchPadGeometry are the game's names (from its RTTI), the others are ours.

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkTriple3 operator*(float p_scale) const { return CUnkTriple3(m_x * p_scale, m_y * p_scale, m_z * p_scale); }
    void operator+=(const CUnkTriple3& p_other)
    {
        m_x += p_other.m_x;
        m_y += p_other.m_y;
        m_z += p_other.m_z;
    }
    void operator*=(float p_scale)
    {
        m_x *= p_scale;
        m_y *= p_scale;
        m_z *= p_scale;
    }
    float SquaredLength() const { return m_x * m_x + m_y * m_y + m_z * m_z; }
    CUnkTriple3 Unk0x0047a1a0(const CUnkTriple3& p_other) const; // small_vectors.cpp: the sum

    float m_x;
    float m_y;
    float m_z;
};

CUnkTriple3 Unk0x00488920(float p_scale, const CUnkTriple3& p_vector); // small_vectors.cpp: the product

// The same three numbers, where the original calls the constructor.
class CUnkThree {
public:
    CUnkThree(float p_a, float p_b, float p_c); // tiny_methods.cpp

    const CUnkTriple3& Triple() const { return reinterpret_cast<const CUnkTriple3&>(*this); }

    float m_values[3];
};

struct CUnkVector {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkTurn {
    CUnkTriple3 Unk0x005b2e00(const CUnkTriple3& p_point) const; // the engine's: turns a point

    float m_entry[3][3];
};

class CUnkScaledPlace {
public:
    CUnkVector Unk0x004f1c60(const CUnkVector& p_point) const; // rotation_results.cpp: puts a point in its place

    CUnkTurn m_turn;     // 0x00
    CUnkTriple3 m_place; // 0x24
    float m_scale;       // 0x30
};

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

// The fractions of square roots, by the first bits of a number.
// GLOBAL: KNIGHTRIDER 0x0065c9ac
unsigned int* g_unk0x0065c9ac;

int Unk0x004de960(int p_from, int p_to);       // menu_pages_and_goal_steps.cpp: any number of these
float Unk0x004de9a0(float p_from, float p_to); // driver_settings.cpp: any number between the two

// One over the root of a number, with the root taken from the table. Gives zero for zero.
inline float OneOverRoot(float p_value)
{
    unsigned int bits = *reinterpret_cast<unsigned int*>(&p_value);
    if (bits == 0) {
        return 0.0f;
    }
    short exponent = static_cast<short>((bits >> 23) - 127);
    bits &= 0x7fffff;
    if (exponent & 1) {
        bits |= 0x800000;
    }
    exponent >>= 1;
    bits = g_unk0x0065c9ac[bits >> 16] | ((exponent + 127) << 23);
    return g_unk0x0060e420 / *reinterpret_cast<float*>(&bits);
}

inline CUnkThree Cross(const CUnkTriple3& p_a, const CUnkTriple3& p_b)
{
    return CUnkThree(p_a.m_y * p_b.m_z - p_a.m_z * p_b.m_y, p_a.m_z * p_b.m_x - p_a.m_x * p_b.m_z,
        p_a.m_x * p_b.m_y - p_a.m_y * p_b.m_x);
}

inline CUnkThree Product(float p_scale, const CUnkTriple3& p_vector)
{
    return CUnkThree(p_scale * p_vector.m_x, p_scale * p_vector.m_y, p_scale * p_vector.m_z);
}

struct CUnkEmitSettings {
    char m_unk0x00[0x18];
    float m_share; // 0x18
    char m_unk0x1c[0x54 - 0x1c];
    float m_slowest; // 0x54
    float m_fastest; // 0x58
};

struct CUnkTrianglesData {
    char m_unk0x00[0x34];
    unsigned short m_triangles; // 0x34

    unsigned short Triangles() const { return m_triangles; }
};

// A geometry of the engine.
class CUnkPadShape {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c();
    virtual void V30(), V34(), V38(), V3c(), V40(), V44(), V48(), V4c(), V50(), V54(), V58(), V5c();
    virtual void V60(), V64(), V68(), V6c(), V70(), V74(), V78(), V7c(), V80(), V84(), V88(), V8c();
    virtual void V90(), V94(), V98(), V9c(), Va0(), Va4(), Va8(), Vac(), Vb0(), Vb4();
    virtual void Triangle(int p_index, CUnkTriple3*& p_first, CUnkTriple3*& p_second, CUnkTriple3*& p_third); // 0xb8

    char m_unk0x04[0xe8 - 0x04];
    CUnkTrianglesData* m_data; // 0xe8
};

class CEffectParticleLaunchPad {
public:
    CUnkTriple3 Unk0x004f15a0(const CUnkTriple3& p_point) const; // particle_pad_speed.cpp: how fast a point moves

    char m_unk0x00[0x3c];
    CUnkScaledPlace m_now; // 0x3c
    char m_unk0x70[0x88 - 0x70];
};

class CEffectParticleLaunchPadGeometry : public CEffectParticleLaunchPad {
public:
    void Unk0x004f1900(CUnkTriple3* p_place, CUnkTriple3* p_speed, const CUnkEmitSettings* p_settings);

    CUnkPadShape* m_geometry; // 0x88
};

// Any point of any triangle, and a speed straight away from it, to which a share of the pad's own speed is added.
// The form of the sums with the normal and of the last line was found by searching.
// FUNCTION: KNIGHTRIDER 0x004f1900
void CEffectParticleLaunchPadGeometry::Unk0x004f1900(
    CUnkTriple3* p_place, CUnkTriple3* p_speed, const CUnkEmitSettings* p_settings)
{
    int index = Unk0x004de960(0, m_geometry->m_data->Triangles() - 1);
    CUnkTriple3* corner[3];
    m_geometry->Triangle(index, corner[0], corner[1], corner[2]);
    CUnkTriple3 sum;
    float total;
    for (int i = 0; i < 3; i++) {
        float weight = Unk0x004de9a0(0.01f, 0.99f);
        if (i > 0) {
            total += weight;
            sum += *corner[i] * weight;
        }
        else {
            sum = *corner[i] * weight;
            total = weight;
        }
    }
    CUnkTriple3 point = sum * (g_unk0x0060e420 / total);
    CUnkTriple3 first = *corner[1] - *corner[0];
    CUnkTriple3 second = *corner[2] - *corner[1];
    CUnkTriple3 normal = Cross(first, second).Triple();
    float scale = OneOverRoot(normal.SquaredLength());
    normal.m_x = normal.m_x * scale;
    normal.m_y = normal.m_y * scale;
    normal.m_z = normal.m_z * scale;
    normal = m_now.m_turn.Unk0x005b2e00(normal);
    float speed = Unk0x004de9a0(p_settings->m_slowest, p_settings->m_fastest);
    *reinterpret_cast<CUnkVector*>(p_place) = m_now.Unk0x004f1c60(reinterpret_cast<const CUnkVector&>(point));
    float share = p_settings->m_share;
    *p_speed = Unk0x00488920(speed, normal).Unk0x0047a1a0(CUnkTriple3(Product(share, Unk0x004f15a0(point)).Triple()));
}
