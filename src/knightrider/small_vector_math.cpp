// Small vector calculations, a video player's release of its interfaces and two counted members. The class names
// that are not the game's RTTI names, and all member names, are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

#include <math.h>

struct CUnkVec0x00439850 {
    float m_x;
    float m_y;
    float m_z;

    CUnkVec0x00439850() {}
    CUnkVec0x00439850(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkVec0x00439850 operator-(const CUnkVec0x00439850& p_other) const
    {
        return CUnkVec0x00439850(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }

    CUnkVec0x00439850 operator+(const CUnkVec0x00439850& p_other) const
    {
        return CUnkVec0x00439850(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }

    CUnkVec0x00439850 operator*(float p_factor) const
    {
        return CUnkVec0x00439850(m_x * p_factor, m_y * p_factor, m_z * p_factor);
    }

    float Length() const { return static_cast<float>(sqrt(m_x * m_x + m_y * m_y + m_z * m_z)); }
};

class CUnk0x00439850 {
public:
    void Unk0x00439850(float p_part, const CUnkVec0x00439850& p_from, CUnkVec0x00439850& p_to);
};

// FUNCTION: KNIGHTRIDER 0x00439850
void CUnk0x00439850::Unk0x00439850(float p_part, const CUnkVec0x00439850& p_from, CUnkVec0x00439850& p_to)
{
    CUnkVec0x00439850 way = p_to - p_from;
    p_to.m_x = way.m_x * p_part + p_from.m_x;
    p_to.m_y = way.m_y * p_part + p_from.m_y;
    p_to.m_z = way.m_z * p_part + p_from.m_z;
}

// FUNCTION: KNIGHTRIDER 0x00527d00
void Unk0x00527d00(CUnkVec0x00439850& p_vector, float p_longest)
{
    float length = p_vector.Length();
    if (length > p_longest) {
        float factor = p_longest / length;
        p_vector.m_x *= factor;
        p_vector.m_y *= factor;
        p_vector.m_z *= factor;
    }
}

class CUnkComInterface {
public:
    virtual long __stdcall QueryInterface(void* p_id, void** p_object);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

class CDaviVideoPlayerPC {
public:
    void Unk0x004e27d0();

    char m_unk0x00[0x14];
    CUnkComInterface* m_unk0x14;
    CUnkComInterface* m_unk0x18;
    CUnkComInterface* m_unk0x1c;
    CUnkComInterface* m_unk0x20;
};

// FUNCTION: KNIGHTRIDER 0x004e27d0
void CDaviVideoPlayerPC::Unk0x004e27d0()
{
    if (m_unk0x20) {
        m_unk0x20->Release();
        m_unk0x20 = 0;
    }
    if (m_unk0x1c) {
        m_unk0x1c->Release();
        m_unk0x1c = 0;
    }
    if (m_unk0x18) {
        m_unk0x18->Release();
        m_unk0x18 = 0;
    }
    if (m_unk0x14) {
        m_unk0x14->Release();
        m_unk0x14 = 0;
    }
}

struct CUnkCountedPair0x004aca90 {
    ~CUnkCountedPair0x004aca90();

    CDaviRCPtr<CDaviRC> m_first;
    CDaviRCPtr<CDaviRC> m_second;
};

// FUNCTION: KNIGHTRIDER 0x004aca90
CUnkCountedPair0x004aca90::~CUnkCountedPair0x004aca90()
{
}
