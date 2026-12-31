// The direction of the road at each chunk of a ring. All names are ours.

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkRoadVector {
    CUnkRoadVector() {}
    CUnkRoadVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkRoadVector operator-(const CUnkRoadVector& p_other) const
    {
        return CUnkRoadVector(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkRoadVector operator+(const CUnkRoadVector& p_other) const
    {
        return CUnkRoadVector(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    float SquaredLength() const
    {
        float z = m_z;
        float y = m_y;
        float x = m_x;
        return x * x + y * y + z * z;
    }
    float Length() const { return static_cast<float>(sqrt(SquaredLength())); }
    void operator*=(float p_scale)
    {
        m_x *= p_scale;
        m_y *= p_scale;
        m_z *= p_scale;
    }
    void Normalize()
    {
        float length = Length();
        if (length > 1e-06f) {
            *this *= g_unk0x0060e420 / length;
        }
        else {
            m_x = 0.0f;
            m_y = 0.0f;
            m_z = 0.0f;
        }
    }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkRoadChunk {
    char m_unk0x00[0x08];
    CUnkRoadVector m_point; // 0x08
    char m_unk0x14[0x50 - 0x14];
    CUnkRoadVector m_direction; // 0x50
};

class CUnkRoadRing {
public:
    void Unk0x004ade90();

    // The chunk at an index that may be a little outside the ring.
    // A function of its own: with the sum written in Around, the compiler keeps it for the second call.
    static int Wrap(int p_index, int p_count) { return (p_index + p_count * 10) % p_count; }
    CUnkRoadChunk* Around(int p_index) const { return m_chunks[Wrap(p_index, m_count)]; }

    char m_unk0x00[0x08];
    CUnkRoadChunk** m_chunks; // 0x08
    int m_count;              // 0x0c
};

// Each direction is level: from the chunk before to the chunk after.
// FUNCTION: KNIGHTRIDER 0x004ade90
void CUnkRoadRing::Unk0x004ade90()
{
    int count = m_count;
    for (int i = 0; i < count; i++) {
        CUnkRoadVector before = Around(i - 1)->m_point;
        CUnkRoadVector after = Around(i + 1)->m_point;
        CUnkRoadChunk* chunk = m_chunks[i];
        CUnkRoadVector point = chunk->m_point;
        chunk->m_direction = (point - before) + (after - point);
        chunk->m_direction.m_z = 0.0f;
        chunk->m_direction.Normalize();
    }
}
