// A blend of two sets of four values. All names are ours.

struct CUnkQuad {
    CUnkQuad() {}
    void operator-=(const CUnkQuad& p)
    {
        m_a -= p.m_a;
        m_b -= p.m_b;
        m_c -= p.m_c;
        m_d -= p.m_d;
    }
    void operator+=(const CUnkQuad& p)
    {
        m_a += p.m_a;
        m_b += p.m_b;
        m_c += p.m_c;
        m_d += p.m_d;
    }
    void operator*=(float p)
    {
        m_a *= p;
        m_b *= p;
        m_c *= p;
        m_d *= p;
    }
    CUnkQuad operator-(const CUnkQuad& p) const
    {
        CUnkQuad r(*this);
        r -= p;
        return r;
    }
    CUnkQuad operator+(const CUnkQuad& p) const
    {
        CUnkQuad r(*this);
        r += p;
        return r;
    }
    CUnkQuad operator*(float p) const
    {
        CUnkQuad r(*this);
        r *= p;
        return r;
    }
    float m_a;
    float m_b;
    float m_c;
    float m_d;
};

class CUnkBlended {
public:
    void Unk0x00512a10(CUnkQuad* p_result, const CUnkQuad& p_from, const CUnkQuad& p_to, float p_part);
};

// The point between two sets, at a part of the way.
// FUNCTION: KNIGHTRIDER 0x00512a10
void CUnkBlended::Unk0x00512a10(CUnkQuad* p_result, const CUnkQuad& p_from, const CUnkQuad& p_to, float p_part)
{
    CUnkQuad step = p_to - p_from;
    step *= p_part;
    *p_result = p_from + step;
}
