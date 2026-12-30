// The direction from a point to one of the corners, and how far that is. The names are ours.

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkVector3 {
    float m_x;
    float m_y;
    float m_z;

    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVector3 operator-(const CUnkVector3& p_other) const
    {
        return CUnkVector3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    float SquaredLength() const { return m_x * m_x + m_y * m_y + m_z * m_z; }
    float Length() const { return (float) sqrt(SquaredLength()); }
    void Normalize()
    {
        float length = Length();
        if (length > 0.000001f) {
            float scale = g_unk0x0060e420 / length;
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
};

class CUnkCorners {
public:
    void Unk0x004d6f90(CUnkVector3* p_second, CUnkVector3* p_first, CUnkVector3* p_fourth,
                       CUnkVector3* p_third); // small_lists.cpp
};

struct CUnkSoundBank;
CUnkSoundBank* Unk0x004d6cc0(); // voice_factory.cpp

class CUnkCornerWatcher {
public:
    float Unk0x004d8420();

    char m_unk0x00[0x20];
    CUnkVector3 m_place; // 0x20
    char m_unk0x2c[0x5c - 0x2c];
    CUnkVector3 m_toward; // 0x5c
};

// FUNCTION: KNIGHTRIDER 0x004d8420
float CUnkCornerWatcher::Unk0x004d8420()
{
    CUnkVector3 second;
    CUnkVector3 first;
    CUnkVector3 fourth;
    CUnkVector3 third;
    reinterpret_cast<CUnkCorners*>(Unk0x004d6cc0())->Unk0x004d6f90(&second, &first, &fourth, &third);

    CUnkVector3 offset = fourth - m_place;
    m_toward = offset;
    m_toward.Normalize();
    return offset.SquaredLength();
}
