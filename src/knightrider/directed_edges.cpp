// Gives an edge its direction, from the low end to the high one. All names are ours.

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}
    CUnkVector3 operator-(const CUnkVector3& p) const { return CUnkVector3(x - p.x, y - p.y, z - p.z); }
    CUnkVector3 operator*(float p_by) const { return CUnkVector3(x * p_by, y * p_by, z * p_by); }
    float Length() const { return (float) sqrt(x * x + y * y + z * z); }
    void Normalize()
    {
        float length = Length();
        if (length > 0.000001f) {
            float by = g_unk0x0060e420 / length;
            x *= by;
            y *= by;
            z *= by;
        }
        else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }

    float x;
    float y;
    float z;
};

struct CUnkDirectedEdge {
    CUnkVector3 m_first; // 0x00
    char m_unk0x0c[0x18 - 0x0c];
    CUnkVector3 m_second; // 0x18
    char m_unk0x24[0x50 - 0x24];
    float m_length; // 0x50
};

// FUNCTION: KNIGHTRIDER 0x004e2a70
void __stdcall Unk0x004e2a70(const CUnkDirectedEdge* p_edge, CUnkVector3* p_low, CUnkVector3* p_high,
    CUnkVector3* p_way)
{
    if (p_edge->m_first.z < p_edge->m_second.z) {
        *p_way = p_edge->m_second - p_edge->m_first;
        *p_low = p_edge->m_second;
    }
    else {
        *p_way = p_edge->m_first - p_edge->m_second;
        *p_high = p_edge->m_second;
    }
    p_way->Normalize();
    *p_way = *p_way * p_edge->m_length;
}
